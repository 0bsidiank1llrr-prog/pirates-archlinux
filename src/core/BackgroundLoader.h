#ifndef CORE_BACKGROUNDLOADER_H
#define CORE_BACKGROUNDLOADER_H

#include <NiMain.h>

#include "core/AssetIndex.h"
#include "core/Thread.h"
#include "game/GameTypes.h"

// ---- File loaders: one file read into memory, on the background loader's thread or on demand

enum eFileLoaderState {
    FLS_Unopened = 0,
    FLS_Loaded = 1,
    FLS_Opened = 2,  // its length is known; not read yet
    FLS_Failed = 3,
};

enum {
    FILE_LOADER_BUFFER_SIZE = 0x8000,  // the stream buffer of the file loaders' streams
};

// A file read whole into a buffer; the image names it in its messages.
class FFileLoader {
public:
    // Opens the file for its length; with allocate, makes the buffer and leaves the file open for Load.
    FFileLoader(const char* path, bool allocate);
    virtual ~FFileLoader();

    // Reads the file into the buffer (under s_fileLoadMutex), then OnLoaded.
    virtual void Load();
    // The length of the file once it is loaded, otherwise 0.
    virtual unsigned int GetSize();
    // What the file is to its user (loading it first when that has not happened yet); NULL when it failed. The
    // loader no longer frees what it has handed out.
    virtual void* GetBuffer();
    // What has to be freed once the user is done with GetBuffer's result.
    virtual void* GetAllocation() {
        return m_buffer;
    }
    virtual void OnLoaded() {}

    void SetState(int state);

    char* m_path;
    unsigned char* m_buffer;
    AssetStream m_file;
    int m_length;
    int m_state;  // eFileLoaderState
    bool m_bHandedOut;
};

// A .bmp: the rows are turned top-down when it has loaded, and a palette is made for 8 bits or fewer.
class FBMPLoader : public FFileLoader {
public:
    explicit FBMPLoader(const char* path);
    virtual ~FBMPLoader();

    virtual unsigned int GetSize();
    virtual void* GetBuffer();  // the pixels
    virtual void OnLoaded();

    // The palette made for an image of 8 bits or fewer.
    NiPalettePtr GetPalette();

    BITMAPFILEHEADER* m_pFileHeader;
    BITMAPINFOHEADER* m_pInfo;
    NiPalettePtr m_spPalette;
};

// A .tga's header, field by field as the file has it, without the packing.
struct TgaHeader {
    unsigned char idLength;
    unsigned char colorMapType;
    unsigned char imageType;
    unsigned short colorMapStart;
    unsigned short colorMapLength;
    unsigned char colorMapDepth;
    unsigned short xOrigin;
    unsigned short yOrigin;
    unsigned short width;
    unsigned short height;
    unsigned char bitsPerPixel;
};

enum {
    TGA_HEADER_SIZE = 18,  // in the file; the pixels follow (the loader assumes no image id)
};

// A .tga without an image id: its pixels are turned from BGR to RGB when it has loaded.
class FTGALoader : public FFileLoader {
public:
    explicit FTGALoader(const char* path) : FFileLoader(path, true) {}
    virtual ~FTGALoader() {}

    virtual unsigned int GetSize();
    virtual void* GetBuffer();  // the pixels
    virtual void OnLoaded();

    TgaHeader m_header;
};

// Owned by a .nif loader and deleted with it; nothing in the game sets one, so all that is known of its type is
// that the deleting destructor is the second virtual function.
class UnusedNifLoaderPart {
public:
    virtual void UnusedSlot0() = 0;
    virtual ~UnusedNifLoaderPart() {}
};

// A .nif, loaded through its own NiStream; the buffer is the scene root.
class FNIFLoader : public FFileLoader {
public:
    explicit FNIFLoader(const char* path);
    virtual ~FNIFLoader();

    virtual void Load();
    virtual void* GetBuffer();
    virtual void* GetAllocation() {
        return m_pNode;
    }
    virtual void OnLoaded();

    NiNode* m_pNode;
    UnusedNifLoaderPart* m_pUnused4C;
};

// Makes the loader for a file, by its extension.
class FFileLoaderFactory {
public:
    virtual FFileLoader* Create(const char* path);
};

// ---- The background loader: a thread that loads files for "contexts" (any object used as a key, a terrain for
// instance). A context is given files by index, started, and polled until its files are in.

struct BackgroundContext {
    BackgroundContext();
    ~BackgroundContext() {
        for (unsigned int i = 0; i < m_paths.GetSize(); i++) {
            free(m_paths.GetAt(i));
        }
    }

    bool m_bQueued;  // started, waiting for the thread
    bool m_bLoaded;  // the thread has made its loaders
    NiTArray<FFileLoader*> m_loaders;
    NiTArray<char*> m_paths;  // _strdup copies, by index
    Mutex m_mutex;
    void* m_key;
};

enum {
    BACKGROUND_LOADER_IDLE_MS = 20,     // the thread's wait when nothing is queued
    BACKGROUND_LOADER_BLOCKED_MS = 35,  // CopyBuffer's wait for a context's loaders
};

// The image names it in its messages.
class FFileBackgroundLoader : public Thread {
public:
    // Takes the factory, and deletes it.
    explicit FFileBackgroundLoader(FFileLoaderFactory* factory);
    virtual ~FFileBackgroundLoader();

    virtual void Run();

    // False when the object has no context (that is reported) or its loaders are not made yet.
    bool IsContextLoaded(void* context);
    // Queues the context's files unless that has already happened; false when the object has no context.
    bool StartLoadingContext(void* context);
    // True when every file of the context has a loader and every loader has loaded.
    bool IsContextFinished(void* context);
    // Adds a file to the context (made on first use) at index; false when the index already has one.
    bool AddFile(void* context, unsigned int index, const char* path);
    // NULL (reported) when the object has no context or the index no loader.
    FFileLoader* GetLoader(void* context, unsigned int index);
    // Waits for the context's loaders and hands the buffer of the one at index to *buffer; false when there is
    // none. A buffer handed out is given back with DestroyBuffer.
    bool CopyBuffer(void* context, unsigned int index, void** buffer);
    void DestroyBuffer(void* buffer);
    // Deletes the context's loaders and takes it off the queue; its files stay.
    void DestroyLoaders(void* context);
    void DestroyAllLoaders();
    // The object's context, made when create is set (otherwise a missing one is reported); locked when lock is set.
    BackgroundContext* GetContext(void* context, bool create, bool lock);

    // CopyBuffer straight into a typed pointer of the caller's (the landscapes' maps).
    template <class T>
    bool CopyBuffer(void* context, unsigned int index, T** buffer) {
        return CopyBuffer(context, index, reinterpret_cast<void**>(buffer));
    }

    Mutex m_mutex;
    NiTPointerList<BackgroundContext*> m_queue;  // started contexts, under m_mutex
    FFileLoaderFactory* m_pFactory;
    NiTPointerMap<void*, BackgroundContext*> m_contexts;
    NiTPointerMap<void*, void*> m_allocations;  // a buffer handed out -> what to free for it
};

extern FFileBackgroundLoader* g_pBackgroundLoader;
bool OutputBackgroundLoaderRemarksF(int level, const char* format, ...);

// The name of the index'th of a set of files: path with a suffix before its extension (H, C, S for 0, 1, 2).
char* MakeIndexedFilePath(const char* path, char* indexedPath, int index);

#endif
