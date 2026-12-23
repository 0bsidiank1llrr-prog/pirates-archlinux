#include "core/BackgroundLoader.h"

#include <new>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "core/Remarks.h"
#include "render/EngineExtras.h"
#include "render/Renderer.h"

const char* g_backgroundLoaderRemarkGroup = "BackgroundLoader";
// Registered when the program starts, as the original's static initialiser does (the id is not used).
static const char* s_backgroundLoaderRemarkGroupId = RegisterRemarkGroup(g_backgroundLoaderRemarkGroup);
FFileBackgroundLoader* g_pBackgroundLoader;

// Held while a file loader reads its file.
static Mutex s_fileLoadMutex;

bool OutputBackgroundLoaderRemarksF(int level, const char* format, ...) {
    if (!g_bOutputRemarks || (level != RL_Always && g_remarkLevels == 0)) {
        return false;
    }
    va_list args;
    va_start(args, format);
    return OutputRemarksVF(g_backgroundLoaderRemarkGroup, level, format, args);
}

// ---- FFileLoader

void FFileLoader::SetState(int state) {
    m_state = state;
    if (state == FLS_Failed) {
        char text[512];
        sprintf(text, "Error background loading file (file=%s)", m_path);
        NiMessageBox(text, "Loading Error", NULL);
    }
}

FFileLoader::FFileLoader(const char* path, bool allocate) : m_bHandedOut(false), m_state(FLS_Unopened) {
    AssetStream file;
    m_path = new char[strlen(path) + 1];
    strcpy(m_path, path);
    m_buffer = NULL;
    if (file.Open(m_path, FM_Read, FF_None, FILE_LOADER_BUFFER_SIZE) != 0) {
        SetState(FLS_Failed);
    } else {
        m_length = file.GetLength();
        file.Close();
        SetState(FLS_Opened);
        if (allocate) {
            m_buffer = new unsigned char[m_length];
            m_file.Open(m_path, FM_Read, FF_None, FILE_LOADER_BUFFER_SIZE);
        }
    }
}

void FFileLoader::Load() {
    s_fileLoadMutex.Lock();
    int chunk = m_length;
    int offset = 0;
    while (offset < m_length) {
        int remaining = m_length - offset;
        if (chunk > remaining) {
            chunk = remaining;
        }
        int read;
        try {
            read = m_file.Read(m_buffer + offset, chunk);
        } catch (...) {
            char text[1024];
            sprintf(text, "Caught unhandled exception while loading file (%s)\n", m_path);
            NiMessageBox(text, "Loading Error", NULL);
            SetState(FLS_Failed);
#ifdef PIRATES_BUGFIX
            // The original keeps the mutex: no other thread can load a file after this.
            ReleaseMutex(s_fileLoadMutex.m_handle);
#endif
            return;
        }
        if (read <= 0) {
            SetState(FLS_Failed);
#ifdef PIRATES_BUGFIX
            ReleaseMutex(s_fileLoadMutex.m_handle);
#endif
            return;
        }
        offset += read;
    }
    m_file.Close();
    ReleaseMutex(s_fileLoadMutex.m_handle);
    OnLoaded();
    if (m_state == FLS_Opened) {
        m_state = FLS_Loaded;
    }
}

void* FFileLoader::GetBuffer() {
    switch (m_state) {
    case FLS_Unopened:
        OutputBackgroundLoaderRemarksF(RL_Detail,
                                       "Warning (performance): thread in FFileLoader has not begun loading (file=%s). "
                                       "Attempting load.\n",
                                       m_path);
        Load();
        return GetBuffer();
    case FLS_Loaded:
        m_bHandedOut = true;
        return m_buffer;
    case FLS_Opened:
        OutputBackgroundLoaderRemarksF(RL_Always, "Error: internal mutex error in FFileLoader (file=%s)\n", m_path);
        return NULL;
    default:
        OutputBackgroundLoaderRemarksF(RL_Always, "Error: while FFileLoader loading (file=%s)\n", m_path);
        return NULL;
    }
}

unsigned int FFileLoader::GetSize() {
    if (m_state != FLS_Loaded) {
        return 0;
    }
    return m_length;
}

FFileLoader::~FFileLoader() {
    m_file.Close();
    if (m_path != NULL) {
        delete[] m_path;
        m_path = NULL;
    }
    if (!m_bHandedOut && m_buffer != NULL) {
#ifdef PIRATES_BUGFIX
        // Made with new[].
        delete[] m_buffer;
#else
        delete m_buffer;
#endif
    }
}

// ---- FBMPLoader

void* FBMPLoader::GetBuffer() {
    switch (m_state) {
    case FLS_Unopened:
        OutputBackgroundLoaderRemarksF(RL_Detail,
                                       "Warning (performance): thread in FBMPLoader has not begun loading (file=%s). "
                                       "Attempting load.\n",
                                       m_path);
        Load();
        return GetBuffer();
    case FLS_Loaded:
        m_bHandedOut = true;
        return m_buffer + m_pFileHeader->bfOffBits;
    case FLS_Opened:
        OutputBackgroundLoaderRemarksF(RL_Always, "Error: internal mutex error in FBMPLoader (file=%s)\n", m_path);
        return NULL;
    default:
        OutputBackgroundLoaderRemarksF(RL_Info, "Error: while FBMPLoader loading (file=%s)\n", m_path);
        return NULL;
    }
}

void FBMPLoader::OnLoaded() {
    m_pInfo = reinterpret_cast<BITMAPINFOHEADER*>(m_buffer + sizeof(BITMAPFILEHEADER));
    m_pFileHeader = reinterpret_cast<BITMAPFILEHEADER*>(m_buffer);
    int width = m_pInfo->biWidth;
    int bitCount = m_pInfo->biBitCount;
    int rowBytes = width * bitCount / 8;
    int stride = ((width + 3) & ~3) * bitCount / 8;
    int imageBytes = m_pInfo->biHeight * width * bitCount / 8;
    unsigned char* bits = m_buffer + m_pFileHeader->bfOffBits;
    unsigned char* flipped = new unsigned char[imageBytes];
    for (int y = m_pInfo->biHeight - 1; y >= 0; y--) {
        memcpy(flipped + imageBytes - (y + 1) * rowBytes, bits + y * stride, rowBytes);
    }
    memcpy(bits, flipped, imageBytes);
    if (m_pInfo->biBitCount <= 8) {
        unsigned int colors = m_pInfo->biClrUsed;
        if (colors == 0) {
            colors = 1 << m_pInfo->biBitCount;
        }
        m_spPalette = new NiPalette(false, colors);
        NiPalette::PaletteEntry* entries = m_spPalette->GetEntries();
        const RGBQUAD* table = reinterpret_cast<const RGBQUAD*>(m_pInfo + 1);
        for (int i = 0; i < (int)colors; i++) {
            entries[i].m_ucRed = table[i].rgbRed;
            entries[i].m_ucGreen = table[i].rgbGreen;
            entries[i].m_ucBlue = table[i].rgbBlue;
            entries[i].m_ucAlpha = 0xff;
        }
    }
    if (flipped != NULL) {
        delete[] flipped;
    }
}

// ---- FTGALoader

void* FTGALoader::GetBuffer() {
    switch (m_state) {
    case FLS_Unopened:
        OutputBackgroundLoaderRemarksF(RL_Detail,
                                       "Warning (performance): thread in FTGALoader has not begun loading (file=%s). "
                                       "Attempting load.\n",
                                       m_path);
        Load();
        return GetBuffer();
    case FLS_Loaded:
        m_bHandedOut = true;
        return m_buffer + TGA_HEADER_SIZE;
    case FLS_Opened:
        OutputBackgroundLoaderRemarksF(RL_Always, "Error: internal mutex error in FTGALoader (file=%s)\n", m_path);
        return NULL;
    default:
        OutputBackgroundLoaderRemarksF(RL_Always, "Error: while FTGALoader loading (file=%s)\n", m_path);
        return NULL;
    }
}

void FTGALoader::OnLoaded() {
    const unsigned char* data = m_buffer;
    m_header.idLength = data[0];
    m_header.colorMapType = data[1];
    m_header.imageType = data[2];
    m_header.colorMapStart = *reinterpret_cast<const unsigned short*>(data + 3);
    m_header.colorMapLength = *reinterpret_cast<const unsigned short*>(data + 5);
    m_header.colorMapDepth = data[7];
    m_header.xOrigin = *reinterpret_cast<const unsigned short*>(data + 8);
    m_header.yOrigin = *reinterpret_cast<const unsigned short*>(data + 10);
    m_header.width = *reinterpret_cast<const unsigned short*>(data + 12);
    m_header.height = *reinterpret_cast<const unsigned short*>(data + 14);
    m_header.bitsPerPixel = data[16];
    unsigned char* pixel = m_buffer + TGA_HEADER_SIZE;
    int bytesPerPixel = m_header.bitsPerPixel >> 3;
    int size = m_header.width * m_header.height * bytesPerPixel;
    for (int i = 0; i < size; i += bytesPerPixel) {
        unsigned char blue = pixel[0];
        pixel[0] = pixel[2];
        pixel[2] = blue;
        pixel += bytesPerPixel;
    }
}

// ---- FNIFLoader

FNIFLoader::FNIFLoader(const char* path) : FFileLoader(path, false) {
    m_pNode = NULL;
    m_pUnused4C = NULL;
}

void FNIFLoader::Load() {
    NiStream stream;
    stream.SetTexturePalette(g_pBackgroundStream->GetTexturePalette());
    stream.Load(m_path);
    NiObject* top = stream.GetObjectAt(0);
    if (top != NULL) {
        m_pNode = NiDynamicCast(NiNode, top);
        if (m_pNode != NULL) {
            m_pNode->UpdateProperties();
            m_pNode->UpdateEffects();
            m_pNode->Update(0.0f);
            // The stream lets go of the root without deleting it; nothing holds it until it is handed out.
            m_pNode->IncRefCount();
            stream.RemoveAllObjects();
            DropReferenceKeepObject(m_pNode);  // the count goes back down without deleting (the image's dec)
        }
    }
    OnLoaded();
    if (m_state == FLS_Opened) {
        m_state = FLS_Loaded;
    }
}

void FNIFLoader::OnLoaded() {
    if (m_pNode == NULL) {
        OutputBackgroundLoaderRemarksF(RL_Info, "Error loading file from memory buffer: %s", m_path);
    }
}

void* FNIFLoader::GetBuffer() {
    switch (m_state) {
    case FLS_Unopened:
        OutputBackgroundLoaderRemarksF(RL_Detail,
                                       "Warning (performance): thread in FNIFLoader has not begun loading (file=%s). "
                                       "Attempting load.\n",
                                       m_path);
        Load();
        return GetBuffer();
    case FLS_Loaded:
        m_bHandedOut = true;
        return m_pNode;
    case FLS_Opened:
        OutputBackgroundLoaderRemarksF(RL_Always, "Error: internal mutex error in FNIFLoader (file=%s)\n", m_path);
        return NULL;
    default:
        OutputBackgroundLoaderRemarksF(RL_Always, "Error: while FNIFLoader loading (file=%s)\n", m_path);
        return NULL;
    }
}

FNIFLoader::~FNIFLoader() {
    if (m_pUnused4C != NULL) {
        delete m_pUnused4C;
        m_pUnused4C = NULL;
    }
}

unsigned int FTGALoader::GetSize() {
    return m_header.bitsPerPixel * m_header.height * m_header.width >> 3;
}

FBMPLoader::FBMPLoader(const char* path) : FFileLoader(path, true), m_pFileHeader(NULL), m_pInfo(NULL) {
    m_spPalette = NULL;
}

FBMPLoader::~FBMPLoader() {
    m_spPalette = NULL;
}

unsigned int FBMPLoader::GetSize() {
    return (unsigned int)(m_pInfo->biBitCount * m_pInfo->biHeight * m_pInfo->biWidth) * 0.125f;
}

NiPalettePtr FBMPLoader::GetPalette() {
    NiPalettePtr spPalette = m_spPalette;
    return spPalette;
}

// ---- The factory

FFileLoader* FFileLoaderFactory::Create(const char* path) {
    size_t length = strlen(path);
    if (length > 4) {
        const char* extension = path + length - 4;
        if (_stricmp(extension, ".bmp") == 0) {
            return new FBMPLoader(path);
        }
        if (_stricmp(extension, ".tga") == 0) {
            return new FTGALoader(path);
        }
        if (_stricmp(extension, ".nif") == 0) {
            return new FNIFLoader(path);
        }
    }
    return new FFileLoader(path, true);
}

// ---- FFileBackgroundLoader

FFileBackgroundLoader::FFileBackgroundLoader(FFileLoaderFactory* factory) : Thread(0, 0) {
    m_pFactory = factory;
}

FFileBackgroundLoader::~FFileBackgroundLoader() {
    DestroyAllLoaders();
    NiTMapIterator pos = m_contexts.GetFirstPos();
    while (pos != NULL) {
        void* key;
        BackgroundContext* context;
        m_contexts.GetNext(pos, key, context);
        delete context;
    }
    m_contexts.RemoveAll();
    if (m_pFactory != NULL) {
        delete m_pFactory;
        m_pFactory = NULL;
    }
    StopAndWait();
}

FFileLoader* FFileBackgroundLoader::GetLoader(void* key, unsigned int index) {
    BackgroundContext* context = GetContext(key, false, true);
    if (context == NULL) {
        return NULL;
    }
    if (index >= context->m_loaders.GetSize()) {
        OutputBackgroundLoaderRemarksF(RL_Info, "Error: index out of bounds in FFileBackgroundLoader: (index=%d).\n",
                                       index);
        ReleaseMutex(context->m_mutex.m_handle);
        return NULL;
    }
    ReleaseMutex(context->m_mutex.m_handle);
    return context->m_loaders.GetAt(index);
}

bool FFileBackgroundLoader::AddFile(void* key, unsigned int index, const char* path) {
    BackgroundContext* context = GetContext(key, true, true);
    if (index < context->m_paths.GetSize() && context->m_paths.GetAt(index) != NULL) {
        OutputBackgroundLoaderRemarksF(
            RL_Info,
            "Error: file already exists at index while adding file to FFileBackgroundLoader: (context=0x%x, "
            "index=%d, file=%s).\n",
            key, index, path);
        ReleaseMutex(context->m_mutex.m_handle);
        return false;
    }
    char* copy = _strdup(path);
    context->m_paths.SetAtGrow(index, copy);
    OutputBackgroundLoaderRemarksF(RL_Detail, "Adding file (context=0x%x, index=%d, filename=%s)", key, index, path);
    ReleaseMutex(context->m_mutex.m_handle);
    return true;
}

bool FFileBackgroundLoader::IsContextFinished(void* key) {
    BackgroundContext* context = GetContext(key, false, true);
    if (context == NULL) {
        OutputBackgroundLoaderRemarksF(RL_Warning, "Querying non-existant context (context=0x%x).", key);
        return false;
    }
    unsigned int count = context->m_loaders.GetSize();
    if (count < context->m_paths.GetSize()) {
        ReleaseMutex(context->m_mutex.m_handle);
        return false;
    }
    for (unsigned int i = 0; i < count; i++) {
        FFileLoader* loader = context->m_loaders.GetAt(i);
        if (loader != NULL && loader->m_state != FLS_Loaded) {
            ReleaseMutex(context->m_mutex.m_handle);
            return false;
        }
    }
    ReleaseMutex(context->m_mutex.m_handle);
    return true;
}

bool FFileBackgroundLoader::StartLoadingContext(void* key) {
    BackgroundContext* context = GetContext(key, false, false);
    if (context == NULL) {
        OutputBackgroundLoaderRemarksF(RL_Warning, "Attempt to start loading non-existant context (context=0x%x).",
                                       key);
        return false;
    }
    if (context->m_mutex.Lock(0) == WAIT_OBJECT_0) {
        if (!context->m_bQueued && !context->m_bLoaded) {
            m_mutex.Lock();
            context->m_bQueued = true;
            context->m_bLoaded = false;
            m_queue.AddTail(context);
            ReleaseMutex(m_mutex.m_handle);
            OutputBackgroundLoaderRemarksF(RL_Detail, "Starting to load context files (context=0x%x)", key);
            ReleaseMutex(context->m_mutex.m_handle);
            return true;
        }
        ReleaseMutex(context->m_mutex.m_handle);
    }
    return true;
}

bool FFileBackgroundLoader::IsContextLoaded(void* key) {
    BackgroundContext* context = GetContext(key, false, true);
    if (context == NULL) {
        OutputBackgroundLoaderRemarksF(RL_Warning, "Querying non-existant context (context=0x%x).", key);
        return false;
    }
    bool loaded = context->m_bLoaded;
    ReleaseMutex(context->m_mutex.m_handle);
    return loaded;
}

bool FFileBackgroundLoader::CopyBuffer(void* key, unsigned int index, void** buffer) {
    BackgroundContext* context = GetContext(key, false, true);
    if (context == NULL) {
        OutputBackgroundLoaderRemarksF(RL_Always, "Attempt to copy buffer from non-existant context (context=0x%x).",
                                       key);
        return false;
    }
    while (!context->m_bLoaded) {
        ReleaseMutex(context->m_mutex.m_handle);
        OutputBackgroundLoaderRemarksF(RL_Warning, "Blocked on context 0x%x\n", key);
        Thread::Pause(BACKGROUND_LOADER_BLOCKED_MS);
        context->m_mutex.Lock();
    }
#ifdef PIRATES_BUGFIX
    // The original lets index reach the count and reads one past the last loader.
    if (index < context->m_loaders.GetSize() && context->m_loaders.GetAt(index) != NULL) {
#else
    if (index <= context->m_loaders.GetSize() && context->m_loaders.GetAt(index) != NULL) {
#endif
        OutputBackgroundLoaderRemarksF(RL_Detail, "Copying pointer (context=0x%x, index=%d)", key, index);
        FFileLoader* loader = context->m_loaders.GetAt(index);
        *buffer = loader->GetBuffer();
        m_allocations.SetAt(*buffer, loader->GetAllocation());
        ReleaseMutex(context->m_mutex.m_handle);
        return true;
    }
    OutputBackgroundLoaderRemarksF(
        RL_Always, "Attempt to copy non-existant buffer from FFileBackgroundLoader (context=0x%x, index=%d).", key,
        index);
    ReleaseMutex(context->m_mutex.m_handle);
    return false;
}

void FFileBackgroundLoader::DestroyBuffer(void* buffer) {
    void* allocation;
    if (m_allocations.GetAt(buffer, allocation)) {
        if (allocation != NULL) {
            operator delete(allocation);
        }
        m_allocations.RemoveAt(buffer);
        return;
    }
    OutputBackgroundLoaderRemarksF(RL_Warning, "Attempt to destroy unknown pointer: 0x%x", buffer);
}

void FFileBackgroundLoader::DestroyLoaders(void* key) {
    BackgroundContext* context = GetContext(key, false, true);
    if (context == NULL) {
        OutputBackgroundLoaderRemarksF(RL_Warning, "Attempt destroy loaders for non-existant context (context=0x%x).",
                                       key);
        return;
    }
    OutputBackgroundLoaderRemarksF(RL_Detail, "Destroying loaders (context=0x%x).", key);
    for (unsigned int i = 0; i < context->m_loaders.GetSize(); i++) {
        delete context->m_loaders.GetAt(i);
    }
    context->m_loaders.RemoveAll();
    context->m_bLoaded = false;
    ReleaseMutex(context->m_mutex.m_handle);
    m_mutex.Lock();
    m_queue.Remove(context);
    ReleaseMutex(m_mutex.m_handle);
}

void FFileBackgroundLoader::DestroyAllLoaders() {
    NiTMapIterator pos = m_contexts.GetFirstPos();
    while (pos != NULL) {
        void* key;
        BackgroundContext* context;
        m_contexts.GetNext(pos, key, context);
        DestroyLoaders(key);
    }
}

BackgroundContext* FFileBackgroundLoader::GetContext(void* key, bool create, bool lock) {
    BackgroundContext* context;
    if (!m_contexts.GetAt(key, context) || context == NULL) {
        if (!create) {
            OutputBackgroundLoaderRemarksF(RL_Warning, "Context expected, but not found for 0x%x", key);
            return NULL;
        }
        OutputBackgroundLoaderRemarksF(RL_Detail, "Creating context for 0x%x", key);
        context = new BackgroundContext;
        context->m_bLoaded = false;
        context->m_bQueued = false;
        context->m_loaders.RemoveAll();
        context->m_paths.RemoveAll();
        context->m_key = key;
        m_contexts.SetAt(key, context);
    }
    if (lock) {
        context->m_mutex.Lock();
    }
    return context;
}

BackgroundContext::BackgroundContext() : m_loaders(0, 1), m_paths(0, 1) {
}

void FFileBackgroundLoader::Run() {
    SetPriority(0);
    while (!m_stopRequested) {
        BackgroundContext* context = NULL;
        m_mutex.Lock();
        if (m_queue.GetSize() != 0) {
            context = m_queue.RemoveHead();
        }
        ReleaseMutex(m_mutex.m_handle);
        if (context == NULL) {
            Thread::Pause(BACKGROUND_LOADER_IDLE_MS);
        } else {
            context->m_mutex.Lock();
            context->m_bQueued = false;
            context->m_bLoaded = true;
            for (unsigned int i = 0; i < context->m_paths.GetSize(); i++) {
                char* path = context->m_paths.GetAt(i);
                if (path != NULL) {
                    FFileLoader* loader = m_pFactory->Create(path);
                    loader->Load();
                    context->m_loaders.SetAtGrow(i, loader);
                }
            }
            ReleaseMutex(context->m_mutex.m_handle);
        }
    }
}

char* MakeIndexedFilePath(const char* path, char* indexedPath, int index) {
    strncpy(indexedPath, path, strrchr(path, '.') - path);
    indexedPath[strrchr(path, '.') - path] = '\0';
    switch (index) {
    case 0:
        strcat(indexedPath, "H");
        break;
    case 1:
        strcat(indexedPath, "C");
        break;
    case 2:
        strcat(indexedPath, "S");
        break;
    default:
        strcat(indexedPath, "S");
        break;
    }
    strcat(indexedPath, strrchr(path, '.'));
    strcat(indexedPath, "");
    return indexedPath;
}
