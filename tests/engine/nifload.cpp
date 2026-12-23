// Loads NIF, KF and KFM files with the modern build's engine (Gamebryo 1.2.2 + port.patch), without a renderer, and
// reports per file what the stream made of it. Built and driven by tests/engine/nifload.py.
//
//   nifload <list file>      one path per line; one result line per path on stdout:
//   <path> \t <status> \t <version> \t <objects> \t <roots> \t <detail>
//   nifload --bind <list>    per NIF / KF: what its animation controllers and sequence slots were given (below)
//   nifload --emit <file>... per emitter controller: raw 10.1 keys, converted keys, sampled values against the raw
//   nifload --drive <nif> <kf> [dup]   SceneModelAnimation's stepping of a .kf over its model; particles emitted
//   nifload --rand <nif> [kf] [frames=M] [seed=N]   rand() draws of the particle code per frame and per emission
//
// status: ok, trailing (loaded, bytes left after the top-level object list), overrun (a block read past the end),
// unknown (a block type with no loader), notnif, fail, crash (an access violation while loading; the file's last
// block is in detail). For NIF / KF the load is NiStream's own sequence (header, type table, groups, blocks, top
// objects, link, post-link, post-process), instrumented to record where each block starts.

#include <NiMain.h>
#include <NiAnimation.h>
#include <NiParticle.h>
#include <NiOldParticle.h>
#include <NiCollision.h>
#include <NiKFMTool.h>
#include <NiControllerSequence.h>
#include <NiTriStripsData.h>
#include <NiInterpController.h>
#include <NiPSysEmitterCtlr.h>
#include <NiPSysEmitterCtlrData.h>
#include <NiFloatInterpolator.h>
#include <NiBoolInterpolator.h>
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

// A read-only stream over a buffer that knows its position and notices reads past the end.
class TrackStream : public NiBinaryStream {
public:
    TrackStream(const char* data, unsigned int size) : m_data(data), m_size(size), m_pos(0), m_overrun(false) {}
    virtual operator bool() const { return true; }
    virtual unsigned int Read(void* buffer, unsigned int bytes) {
        if (m_pos + bytes > m_size || m_pos + bytes < m_pos) {
            m_overrun = true;
            unsigned int left = m_pos < m_size ? m_size - m_pos : 0;
            memset(buffer, 0, bytes);
            memcpy(buffer, m_data + m_pos, left);
            m_pos = m_size;
            return left;
        }
        memcpy(buffer, m_data + m_pos, bytes);
        m_pos += bytes;
        return bytes;
    }
    virtual unsigned int Write(const void*, unsigned int) { return 0; }
    const char* m_data;
    unsigned int m_size;
    unsigned int m_pos;
    bool m_overrun;
};

static const unsigned int MAX_BLOCKS = 1 << 16;

// NiStream::LoadStream with the start offset of each block recorded.
class DiagStream : public NiStream {
public:
    TrackStream* m_track;
    unsigned int m_blockOffset[MAX_BLOCKS];
    const char* m_blockType[MAX_BLOCKS];
    unsigned int m_blocksRead;
    int m_phase;  // 0 header, 1 blocks, 2 top objects, 3 link, 4 post-link, 5 post-process, 6 done
    unsigned int m_endOfObjects;
    unsigned int m_overrunBlock;
    unsigned int m_stripsData;
    unsigned int m_multiStrip;

    DiagStream() : m_track(0), m_blocksRead(0), m_phase(0), m_endOfObjects(0), m_overrunBlock(0xffffffff), m_stripsData(0), m_multiStrip(0),
        m_preLink(0), m_postLoad(0) {}

    // --bind / --emit: called with every block of the file after the blocks are read (before link) and after
    // post-process (before the load data is freed).
    void (*m_preLink)(DiagStream&);
    void (*m_postLoad)(DiagStream&);

    bool NotNif() const { return m_uiLastError == NOT_NIF_FILE; }
    unsigned int LinkIndex() const { return m_uiLink; }
    unsigned int PostLinkIndex() const { return m_uiPostLink; }
    unsigned int BlockCount() const { return m_kObjects.GetSize(); }
    NiObject* Block(unsigned int i) const { return m_kObjects.GetAt(i); }

    virtual bool LoadStream() {
        m_phase = 0;
        if (!LoadHeader())
            return false;
        m_uiLoad = m_uiLink = m_uiPostLink = 0;
        RemoveAllObjects();
        bool bNew = (GetFileVersion() >= GetVersion(5, 0, 0, 1));
        if (bNew && !LoadRTTI())
            return false;
        if (GetFileVersion() >= GetVersion(5, 0, 0, 6))
            LoadObjectGroups();
        m_phase = 1;
        unsigned int uiObjects = m_kObjects.GetAllocatedSize();
        for (; m_uiLoad < uiObjects; m_uiLoad++) {
            if (m_uiLoad < MAX_BLOCKS)
                m_blockOffset[m_uiLoad] = m_track->m_pos;
            if (bNew) {
                NiObject* pkObject = m_kObjects.GetAt(m_uiLoad);
                if (m_uiLoad < MAX_BLOCKS)
                    m_blockType[m_uiLoad] = pkObject->GetRTTI()->GetName();
                m_blocksRead = m_uiLoad + 1;
                pkObject->LoadBinary(*this);
            } else {
                m_blocksRead = m_uiLoad + 1;
                if (m_uiLoad < MAX_BLOCKS)
                    m_blockType[m_uiLoad] = "(pre-5.0 block)";
                if (!LoadObject()) {
                    FreeLoadData();
                    return false;
                }
            }
            if (m_track->m_overrun && m_overrunBlock == 0xffffffff)
                m_overrunBlock = m_uiLoad;
        }
        m_phase = 2;
        LoadTopLevelObjects();
        m_endOfObjects = m_track->m_pos;
        if (m_preLink)
            m_preLink(*this);
        m_phase = 3;
        for (; m_uiLink < uiObjects; m_uiLink++)
            m_kObjects.GetAt(m_uiLink)->LinkObject(*this);
        m_phase = 4;
        for (; m_uiPostLink < uiObjects; m_uiPostLink++)
            m_kObjects.GetAt(m_uiPostLink)->PostLinkObject(*this);
        m_phase = 5;
        if (ms_pkPostProcessFunctions->GetEffectiveSize() > 0) {
            for (unsigned int ui = 0; ui < m_kTopObjects.GetSize(); ui++) {
                NiObject* pkTop = m_kTopObjects.GetAt(ui);
                if (!pkTop)
                    continue;
                for (unsigned int uj = 0; uj < ms_pkPostProcessFunctions->GetSize(); uj++) {
                    PostProcessFunction pfn = ms_pkPostProcessFunctions->GetAt(uj);
                    if (pfn)
                        pfn(*this, pkTop);
                }
            }
        }
        SetSelectiveUpdateFlagsForOldVersions();
        // Engine change 7: the image draws every strip array of a strips object from the same start index, so it
        // matters only for strips data with more than one strip.
        for (unsigned int i = 0; i < uiObjects; i++) {
            NiObject* pkObject = m_kObjects.GetAt(i);
            if (pkObject && NiIsKindOf(NiTriStripsData, pkObject)) {
                m_stripsData++;
                if (((NiTriStripsData*)pkObject)->GetStripCount() > 1)
                    m_multiStrip++;
            }
        }
        if (m_postLoad)
            m_postLoad(*this);
        FreeLoadData();
        m_phase = 6;
        return true;
    }
};

static char* ReadWholeFile(const char* path, unsigned int& size) {
    FILE* f = fopen(path, "rb");
    if (!f)
        return NULL;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    char* data = (char*)malloc(n > 0 ? n : 1);
    size = (unsigned int)fread(data, 1, n, f);
    fclose(f);
    return data;
}

// The block types of a 10.x file's header, read directly (so they are known even when the load fails), as
// "Type*count,..." for those the engine has no loader for.
static void UnknownTypes(const char* data, unsigned int size, char* out, size_t outSize) {
    out[0] = 0;
    const char* nl = (const char*)memchr(data, '\n', size < 128 ? size : 128);
    if (!nl)
        return;
    unsigned int p = (unsigned int)(nl - data) + 1;
    if (p + 12 > size)
        return;
    unsigned int version = *(const unsigned int*)(data + p);
    p += 4;
    if (version >= NiStream::GetVersion(10, 0, 1, 8))
        p += 4;
    unsigned int objects = *(const unsigned int*)(data + p);
    p += 4;
    if (version < NiStream::GetVersion(5, 0, 0, 1))
        return;
    unsigned short types = *(const unsigned short*)(data + p);
    p += 2;
    for (unsigned short t = 0; t < types && p + 4 <= size; t++) {
        unsigned int len = *(const unsigned int*)(data + p);
        p += 4;
        if (len >= 256 || p + len > size)
            return;
        char name[256];
        memcpy(name, data + p, len);
        name[len] = 0;
        p += len;
        NiObject* obj = NiStream::CreateObjectByRTTI(name);
        if (obj == NULL) {
            if (out[0])
                strncat(out, ",", outSize - strlen(out) - 1);
            strncat(out, name, outSize - strlen(out) - 1);
        } else {
            NiObjectPtr spDelete = obj;
        }
    }
    (void)objects;
}

static char g_detail[4096];
static char g_roots[1024];

static const char* LoadNif(const char* path, DiagStream& stream, TrackStream& track, int& crashed) {
    crashed = 0;
    __try {
        bool ok = stream.Load(&track);
        return ok ? "loaded" : "failed";
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        crashed = 1;
        return "crash";
    }
}

static void DoNif(const char* path) {
    unsigned int size = 0;
    char* data = ReadWholeFile(path, size);
    if (!data) {
        printf("%s\tfail\t\t0\t\tcannot open\n", path);
        return;
    }
    char unknown[1024];
    UnknownTypes(data, size, unknown, sizeof(unknown));

    TrackStream track(data, size);
    DiagStream* stream = new DiagStream;
    stream->m_track = &track;
    int crashed = 0;
    const char* result = LoadNif(path, *stream, track, crashed);

    char version[32] = "";
    unsigned int v = stream->GetFileVersion();
    sprintf(version, "%u.%u.%u.%u", v >> 24, (v >> 16) & 0xff, (v >> 8) & 0xff, v & 0xff);

    g_roots[0] = 0;
    if (!crashed && stream->m_phase == 6) {
        for (unsigned int i = 0; i < stream->GetObjectCount(); i++) {
            NiObject* top = stream->GetObjectAt(i);
            if (g_roots[0])
                strcat(g_roots, "+");
            strcat(g_roots, top ? top->GetRTTI()->GetName() : "NULL");
            if (strlen(g_roots) > 900)
                break;
        }
    }

    const char* status;
    g_detail[0] = 0;
    if (crashed) {
        status = "crash";
        static const char* phases[] = {"header", "blocks", "top objects", "link", "post-link", "post-process"};
        unsigned int b = stream->m_blocksRead ? stream->m_blocksRead - 1 : 0;
        if (stream->m_phase == 3)
            b = stream->LinkIndex();
        else if (stream->m_phase == 4)
            b = stream->PostLinkIndex();
        bool known = stream->m_phase >= 1 && b < MAX_BLOCKS && stream->m_blocksRead;
        sprintf(g_detail, "%s, block %u %s at 0x%x", phases[stream->m_phase < 6 ? stream->m_phase : 5], b,
                known ? stream->m_blockType[b] : "-", known ? stream->m_blockOffset[b] : 0);
        if (stream->m_phase >= 3) {
            size_t n = strlen(g_detail);
            if (track.m_overrun)
                sprintf(g_detail + n, "; blocks overran the file (first in block %u %s)", stream->m_overrunBlock,
                        stream->m_overrunBlock < MAX_BLOCKS ? stream->m_blockType[stream->m_overrunBlock] : "-");
            else if (stream->m_endOfObjects != size)
                sprintf(g_detail + n, "; blocks + top objects end at 0x%x of 0x%x", stream->m_endOfObjects, size);
            else
                sprintf(g_detail + n, "; blocks parsed to the end of the file");
        }
    } else if (strcmp(result, "loaded") != 0) {
        unsigned int err = stream->GetLastError();
        status = unknown[0] ? "unknown" : (stream->NotNif() ? "notnif" : "fail");
        sprintf(g_detail, "error %u: %s", err, stream->GetLastErrorMessage());
    } else if (track.m_overrun) {
        status = "overrun";
        unsigned int b = stream->m_overrunBlock;
        if (b != 0xffffffff && b < MAX_BLOCKS)
            sprintf(g_detail, "first overrun in block %u %s at 0x%x (file 0x%x bytes)", b, stream->m_blockType[b],
                    stream->m_blockOffset[b], size);
        else
            sprintf(g_detail, "overrun after the blocks (file 0x%x bytes)", size);
    } else if (stream->m_endOfObjects != size) {
        status = "trailing";
        sprintf(g_detail, "%u bytes after the top-level object list (ends 0x%x, file 0x%x)",
                size - stream->m_endOfObjects, stream->m_endOfObjects, size);
    } else {
        status = "ok";
    }
    if (!crashed && stream->m_phase == 6 && stream->m_stripsData) {
        size_t n = strlen(g_detail);
        _snprintf(g_detail + n, sizeof(g_detail) - n - 1, "%sstrips data %u, with more than one strip %u",
                  n ? "; " : "", stream->m_stripsData, stream->m_multiStrip);
    }
    if (unknown[0]) {
        size_t n = strlen(g_detail);
        _snprintf(g_detail + n, sizeof(g_detail) - n - 1, "%sno loader: %s", n ? "; " : "", unknown);
    }
    printf("%s\t%s\t%s\t%u\t%s\t%s\n", path, status, version, stream->m_blocksRead, g_roots, g_detail);
    if (!crashed)
        delete stream;  // a crashed stream is leaked: its objects may be half made
    free(data);
}

static int DoKfmBody(const char* path, char* detail, size_t detailSize) {
    {
        NiKFMTool* tool = new NiKFMTool;  // the game's way: default constructor, then StreamFile
        NiKFMTool::KFM_RC rc = tool->StreamFile(false, path, false);
        if (rc != NiKFMTool::KFM_SUCCESS) {
            _snprintf(detail, detailSize, "StreamFile: %s", NiKFMTool::LookupReturnCode(rc));
            delete tool;
            return -1;
        }
        unsigned int* codes = NULL;
        unsigned int count = 0;
        tool->GetEventCodes(codes, count);
        // Every sequence's .kf next to the .kfm, as the game composes the path (directory + default KF path (NULL)
        // + file name), and that it makes a controller sequence.
        char dir[MAX_PATH];
        strcpy(dir, path);
        char* slash = strrchr(dir, '/');
        char* bslash = strrchr(dir, '\\');
        if (bslash > slash)
            slash = bslash;
        if (slash)
            slash[1] = 0;
        else
            dir[0] = 0;
        unsigned int missing = 0, failed = 0, made = 0;
        char firstBad[512] = "";
        for (unsigned int i = 0; i < count; i++) {
            const char* file = NULL;
            int index = 0;
            tool->GetFilename(codes[i], file, index);
            char kf[MAX_PATH];
            _snprintf(kf, sizeof(kf), "%s%s%s", dir, tool->GetDefaultKFPath() ? tool->GetDefaultKFPath() : "",
                      file ? file : "");
            // The game's archives make one directory; unpacked, a .kf can sit in another archive's folder
            // (NIFLOAD_DIRS: the folders, ';'-separated).
            const char* dirs = getenv("NIFLOAD_DIRS");
            while (GetFileAttributesA(kf) == INVALID_FILE_ATTRIBUTES && dirs && *dirs) {
                const char* end = strchr(dirs, ';');
                size_t len = end ? (size_t)(end - dirs) : strlen(dirs);
                _snprintf(kf, sizeof(kf), "%.*s/%s", (int)len, dirs, file ? file : "");
                dirs = end ? end + 1 : dirs + len;
            }
            if (GetFileAttributesA(kf) == INVALID_FILE_ATTRIBUTES) {
                missing++;
                if (!firstBad[0])
                    _snprintf(firstBad, sizeof(firstBad), "missing %s", kf);
                continue;
            }
            NiControllerSequencePtr spSeq = NiControllerSequence::CreateSequenceFromFile(kf, index);
            if (spSeq == NULL) {
                failed++;
                if (!firstBad[0])
                    _snprintf(firstBad, sizeof(firstBad), "no sequence from %s index %d", kf, index);
            } else {
                made++;
            }
        }
        _snprintf(detail, detailSize, "sequences %u, made %u, kf missing %u, kf failed %u, defaultpaths %d, model %s%s%s",
                  count, made, missing, failed, tool->GetDefaultPaths() ? 1 : 0,
                  tool->GetModelPath() ? tool->GetModelPath() : "NULL", firstBad[0] ? "; " : "", firstBad);
        delete[] codes;
        delete tool;
        return (missing || failed) ? 1 : 0;
    }
}

static int DoKfmGuarded(const char* path, char* detail, size_t detailSize) {
    __try {
        return DoKfmBody(path, detail, detailSize);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        _snprintf(detail, detailSize, "access violation");
        return -2;
    }
}

static void DoKfm(const char* path) {
    char detail[1024] = "";
    int r = DoKfmGuarded(path, detail, sizeof(detail));
    const char* status = r == 0 ? "ok" : r == 1 ? "kfbad" : r == -1 ? "fail" : "crash";
    printf("%s\t%s\tkfm\t\t\t%s\n", path, status, detail);
}

// ---------------------------------------------------------------------------------------------------------------
// --bind: what the loaded file's animation controllers and sequences end up with.
//
//   <path> \t <status> \t ctlrs=N unbound=N [Type:n,...] seqs=N slots=N empty=N ctlr_no_interp=N interp_no_ctlr=N
//            multi=N emitters=N emitters_bound=N raw_emitter_data=N key_mismatch=N
//
// unbound: interpolator controllers with a NULL interpolator in one of their channels (by class);
// empty: sequence slots with neither interpolator nor controller; ctlr_no_interp / interp_no_ctlr: half-filled slots;
// multi: controllers that fill more than one slot of a sequence; key_mismatch: emitter controllers whose birth-rate /
// active keys are not exactly the keys of some NiPSysEmitterCtlrData block of the file (read before link).

struct RawEmitterKeys {
    unsigned int numRate, numActive;
    int rateType, activeType;
    float rateTime[64], rateValue[64];
    float activeTime[64];
    bool activeValue[64];
};

static RawEmitterKeys g_raw[256];
static unsigned int g_rawCount;

static void CaptureFloatKeys(NiFloatKey* keys, unsigned int n, NiFloatKey::KeyType type, unsigned char size,
                             RawEmitterKeys& out) {
    out.numRate = n;
    out.rateType = (int)type;
    for (unsigned int i = 0; i < n && i < 64; i++) {
        out.rateTime[i] = keys->GetKeyAt(i, size)->GetTime();
        out.rateValue[i] = keys->GetKeyAt(i, size)->GetValue();
    }
}

static void CaptureBoolKeys(NiBoolKey* keys, unsigned int n, NiBoolKey::KeyType type, unsigned char size,
                            RawEmitterKeys& out) {
    out.numActive = n;
    out.activeType = (int)type;
    for (unsigned int i = 0; i < n && i < 64; i++) {
        out.activeTime[i] = keys->GetKeyAt(i, size)->GetTime();
        out.activeValue[i] = keys->GetKeyAt(i, size)->GetBool();
    }
}

static bool SameKeys(const RawEmitterKeys& a, const RawEmitterKeys& b) {
    if (a.numRate != b.numRate || a.numActive != b.numActive || a.rateType != b.rateType)
        return false;
    for (unsigned int i = 0; i < a.numRate && i < 64; i++)
        if (a.rateTime[i] != b.rateTime[i] || a.rateValue[i] != b.rateValue[i])
            return false;
    for (unsigned int i = 0; i < a.numActive && i < 64; i++)
        if (a.activeTime[i] != b.activeTime[i] || a.activeValue[i] != b.activeValue[i])
            return false;
    return true;
}

static void BindPreLink(DiagStream& s) {
    g_rawCount = 0;
    for (unsigned int i = 0; i < s.BlockCount(); i++) {
        NiObject* o = s.Block(i);
        if (o && NiIsKindOf(NiPSysEmitterCtlrData, o) && g_rawCount < 256) {
            NiPSysEmitterCtlrData* d = (NiPSysEmitterCtlrData*)o;
            RawEmitterKeys& r = g_raw[g_rawCount++];
            memset(&r, 0, sizeof(r));
            unsigned int n;
            NiFloatKey::KeyType ft;
            NiBoolKey::KeyType bt;
            unsigned char size;
            NiFloatKey* fk = d->GetBirthRateKeys(n, ft, size);
            if (fk)
                CaptureFloatKeys(fk, n, ft, size, r);
            NiBoolKey* bk = d->GetEmitterActiveKeys(n, bt, size);
            if (bk)
                CaptureBoolKeys(bk, n, bt, size, r);
        }
    }
}

static bool EmitterKeys(NiPSysEmitterCtlr* c, RawEmitterKeys& r) {
    memset(&r, 0, sizeof(r));
    NiFloatInterpolator* fi = NiDynamicCast(NiFloatInterpolator, c->GetInterpolator(0));
    NiBoolInterpolator* bi = NiDynamicCast(NiBoolInterpolator, c->GetInterpolator(1));
    if (!fi || !bi)
        return false;
    unsigned int n;
    NiFloatKey::KeyType ft;
    NiBoolKey::KeyType bt;
    unsigned char size;
    NiFloatKey* fk = fi->GetKeys(n, ft, size);
    if (fk)
        CaptureFloatKeys(fk, n, ft, size, r);
    NiBoolKey* bk = bi->GetKeys(n, bt, size);
    if (bk)
        CaptureBoolKeys(bk, n, bt, size, r);
    return true;
}

struct TypeCount {
    const char* name;
    unsigned int n;
};

static void AddType(TypeCount* types, unsigned int& count, const char* name) {
    for (unsigned int i = 0; i < count; i++)
        if (strcmp(types[i].name, name) == 0) {
            types[i].n++;
            return;
        }
    if (count < 64) {
        types[count].name = name;
        types[count].n = 1;
        count++;
    }
}

static char g_bindLine[4096];

static void BindPostLoad(DiagStream& s) {
    unsigned int ctlrs = 0, unbound = 0, seqs = 0, slots = 0, empty = 0, ctlrNoInterp = 0, interpNoCtlr = 0,
                 multi = 0, multiFar = 0, emitters = 0, emittersBound = 0, mismatch = 0;
    TypeCount types[64];
    unsigned int typeCount = 0;
    for (unsigned int i = 0; i < s.BlockCount(); i++) {
        NiObject* o = s.Block(i);
        if (!o)
            continue;
        if (NiIsKindOf(NiInterpController, o)) {
            NiInterpController* c = (NiInterpController*)o;
            ctlrs++;
            bool bad = false;
            for (unsigned short us = 0; us < c->GetInterpolatorCount(); us++)
                if (c->GetInterpolator(us) == NULL)
                    bad = true;
            if (bad) {
                unbound++;
                AddType(types, typeCount, c->GetRTTI()->GetName());
            }
            if (NiIsKindOf(NiPSysEmitterCtlr, o)) {
                emitters++;
                RawEmitterKeys r;
                if (EmitterKeys((NiPSysEmitterCtlr*)o, r)) {
                    emittersBound++;
                    bool found = false;
                    for (unsigned int k = 0; k < g_rawCount && !found; k++)
                        found = SameKeys(r, g_raw[k]);
                    if (!found)
                        mismatch++;
                }
            }
        }
        if (NiIsKindOf(NiControllerSequence, o)) {
            NiControllerSequence* q = (NiControllerSequence*)o;
            seqs++;
            for (unsigned int k = 0; k < q->GetArraySize(); k++) {
                slots++;
                NiInterpolator* interp = q->GetInterpolatorAt(k);
                NiInterpController* c = q->GetControllerAt(k);
                if (!interp && !c)
                    empty++;
                else if (!interp)
                    ctlrNoInterp++;
                else if (!c)
                    interpNoCtlr++;
                if (c)
                    for (unsigned int j = 0; j < k; j++)
                        if (q->GetControllerAt(j) == c) {
                            multi++;
                            if (j + 1 != k)
                                multiFar++;
                            break;
                        }
            }
        }
    }
    char typeList[1024] = "";
    for (unsigned int i = 0; i < typeCount; i++) {
        size_t n = strlen(typeList);
        _snprintf(typeList + n, sizeof(typeList) - n - 1, "%s%s:%u", n ? "," : "", types[i].name, types[i].n);
    }
    _snprintf(g_bindLine, sizeof(g_bindLine) - 1,
              "ctlrs=%u unbound=%u [%s] seqs=%u slots=%u empty=%u ctlr_no_interp=%u interp_no_ctlr=%u multi=%u "
              "multi_not_adjacent=%u emitters=%u emitters_bound=%u raw_emitter_data=%u key_mismatch=%u",
              ctlrs, unbound, typeList, seqs, slots, empty, ctlrNoInterp, interpNoCtlr, multi, multiFar, emitters, emittersBound,
              g_rawCount, mismatch);
}

static void DoBind(const char* path) {
    unsigned int size = 0;
    char* data = ReadWholeFile(path, size);
    if (!data) {
        printf("%s\tfail\tcannot open\n", path);
        return;
    }
    TrackStream track(data, size);
    DiagStream* stream = new DiagStream;
    stream->m_track = &track;
    stream->m_preLink = BindPreLink;
    stream->m_postLoad = BindPostLoad;
    g_bindLine[0] = 0;
    int crashed = 0;
    const char* result = LoadNif(path, *stream, track, crashed);
    printf("%s\t%s\t%s\n", path, crashed ? "crash" : (strcmp(result, "loaded") == 0 ? "ok" : "fail"), g_bindLine);
    if (!crashed)
        delete stream;
    free(data);
}

// ---------------------------------------------------------------------------------------------------------------
// --emit <kf or nif>: every emitter controller of the file: its raw 10.1 keys (from the NiPSysEmitterCtlrData block,
// before link), the keys of the interpolators it got, and the birth rate / active state the interpolators give at
// sampled times next to what the raw keys say (linear birth-rate keys, step active keys).

static RawEmitterKeys g_emitRaw[256];
static unsigned int g_emitRawCount;

static void EmitPreLink(DiagStream& s) {
    BindPreLink(s);
    memcpy(g_emitRaw, g_raw, sizeof(g_raw));
    g_emitRawCount = g_rawCount;
}

static float RawRate(const RawEmitterKeys& r, float t) {
    if (r.numRate == 0)
        return 0.0f;
    if (t <= r.rateTime[0])
        return r.rateValue[0];
    for (unsigned int i = 1; i < r.numRate; i++)
        if (t <= r.rateTime[i]) {
            float u = (t - r.rateTime[i - 1]) / (r.rateTime[i] - r.rateTime[i - 1]);
            return r.rateValue[i - 1] + u * (r.rateValue[i] - r.rateValue[i - 1]);
        }
    return r.rateValue[r.numRate - 1];
}

static bool RawActive(const RawEmitterKeys& r, float t) {
    if (r.numActive == 0)
        return false;
    bool v = r.activeValue[0];
    for (unsigned int i = 0; i < r.numActive; i++)
        if (r.activeTime[i] <= t)
            v = r.activeValue[i];
    return v;
}

static void PrintKeys(const char* what, const RawEmitterKeys& r) {
    printf("    %s birth rate (type %d, %u):", what, r.rateType, r.numRate);
    for (unsigned int i = 0; i < r.numRate && i < 64; i++)
        printf(" %.3f=%.3f", r.rateTime[i], r.rateValue[i]);
    printf("\n    %s active (type %d, %u):", what, r.activeType, r.numActive);
    for (unsigned int i = 0; i < r.numActive && i < 64; i++)
        printf(" %.3f=%d", r.activeTime[i], r.activeValue[i] ? 1 : 0);
    printf("\n");
}

static void EmitPostLoad(DiagStream& s) {
    unsigned int e = 0;
    for (unsigned int i = 0; i < s.BlockCount(); i++) {
        NiObject* o = s.Block(i);
        if (!o)
            continue;
        if (NiIsKindOf(NiControllerSequence, o)) {
            NiControllerSequence* q = (NiControllerSequence*)o;
            printf("  sequence %s: %u slots\n", q->GetName(), q->GetArraySize());
            for (unsigned int k = 0; k < q->GetArraySize(); k++) {
                const char *obj, *prop, *ctype, *cid, *iid;
                q->GetInterpInfoAt(k, obj, prop, ctype, cid, iid);
                NiInterpolator* interp = q->GetInterpolatorAt(k);
                NiInterpController* c = q->GetControllerAt(k);
                if (c && NiIsKindOf(NiPSysEmitterCtlr, c))
                    printf("    slot %u: %s / %s / %s / %s / %s: interp %s, ctlr %s\n", k, obj ? obj : "-",
                           prop ? prop : "-", ctype ? ctype : "-", cid ? cid : "-", iid ? iid : "-",
                           interp ? interp->GetRTTI()->GetName() : "NULL", c ? c->GetRTTI()->GetName() : "NULL");
                else if (!interp || !c)
                    printf("    slot %u: interp %s, ctlr %s\n", k, interp ? interp->GetRTTI()->GetName() : "NULL",
                           c ? c->GetRTTI()->GetName() : "NULL");
            }
        }
        if (!NiIsKindOf(NiPSysEmitterCtlr, o))
            continue;
        NiPSysEmitterCtlr* c = (NiPSysEmitterCtlr*)o;
        printf("  emitter controller %u (block %u), modifier %s:\n", e++, i,
               c->GetModifierName() ? c->GetModifierName() : "NULL");
        RawEmitterKeys got;
        if (!EmitterKeys(c, got)) {
            printf("    interpolators: birth rate %s, active %s\n",
                   c->GetInterpolator(0) ? c->GetInterpolator(0)->GetRTTI()->GetName() : "NULL",
                   c->GetInterpolator(1) ? c->GetInterpolator(1)->GetRTTI()->GetName() : "NULL");
            continue;
        }
        const RawEmitterKeys* raw = NULL;
        for (unsigned int k = 0; k < g_emitRawCount && !raw; k++)
            if (SameKeys(got, g_emitRaw[k]))
                raw = &g_emitRaw[k];
        if (!raw) {
            printf("    NO raw data block with these keys\n");
            PrintKeys("interp", got);
            continue;
        }
        PrintKeys("raw", *raw);
        NiFloatInterpolator* fi = (NiFloatInterpolator*)c->GetInterpolator(0);
        NiBoolInterpolator* bi = (NiBoolInterpolator*)c->GetInterpolator(1);
        float lo = c->GetBeginKeyTime(), hi = c->GetEndKeyTime();
        printf("    controller range %.3f..%.3f; samples t: rate(interp) rate(raw) active(interp) active(raw)\n", lo, hi);
        unsigned int bad = 0;
        for (int step = 0; step <= 20; step++) {
            float t = step == 20 ? hi : lo + (hi - lo) * step / 20.0f;  // the last key's time exactly
            float rate = -1.0f;
            bool active = false;
            fi->Update(t, NULL, rate);
            bi->Update(t, NULL, active);
            float rr = RawRate(*raw, t);
            bool ra = RawActive(*raw, t);
            bool ok = fabsf(rate - rr) <= 1e-3f * (1.0f + fabsf(rr)) && active == ra;
            if (!ok)
                bad++;
            if (step % 4 == 0 || !ok)
                printf("      %.3f: %.3f %.3f %d %d%s\n", t, rate, rr, active ? 1 : 0, ra ? 1 : 0, ok ? "" : "  DIFFERS");
        }
        printf("    %u of 21 samples differ\n", bad);
    }
}

static void DoEmit(const char* path) {
    unsigned int size = 0;
    char* data = ReadWholeFile(path, size);
    if (!data) {
        printf("%s: cannot open\n", path);
        return;
    }
    printf("%s\n", path);
    TrackStream track(data, size);
    DiagStream* stream = new DiagStream;
    stream->m_track = &track;
    stream->m_preLink = EmitPreLink;
    stream->m_postLoad = EmitPostLoad;
    int crashed = 0;
    const char* result = LoadNif(path, *stream, track, crashed);
    if (crashed || strcmp(result, "loaded") != 0)
        printf("  load %s\n", result);
    if (!crashed)
        delete stream;
    free(data);
}

// ---------------------------------------------------------------------------------------------------------------
// --drive <nif> <kf> [dup]: render/SceneModel.cpp's SceneModelAnimation over a model and one of its .kf: one entry
// per controller (dup: one per sequence slot, so a two-interpolator controller twice, as the tree had it), the
// controllers cloned (the copy constructor's path for sequences with particle controllers), each stepped at 30 Hz
// through the sequence with SetTarget / ForceNextUpdate / Update / SetTarget(NULL). Prints the particles each
// emitter's system holds at a few times and at the end (nothing ages them: the count is what was emitted, up to the
// system's maximum).

#include <NiParticleSystem.h>

static NiObject* FirstOfKind(NiStream& s, const NiRTTI* rtti) {
    for (unsigned int i = 0; i < s.GetObjectCount(); i++)
        if (s.GetObjectAt(i) && s.GetObjectAt(i)->IsKindOf(rtti))
            return s.GetObjectAt(i);
    return NULL;
}

static int DoDrive(const char* nif, const char* kf, bool dup) {
    NiStream ns, ks;
    if (!ns.Load(nif) || !ks.Load(kf)) {
        printf("load failed\n");
        return 1;
    }
    NiAVObject* root = (NiAVObject*)FirstOfKind(ns, &NiAVObject::m_RTTI);
    NiControllerSequence* seq = (NiControllerSequence*)FirstOfKind(ks, &NiControllerSequence::m_RTTI);
    if (!root || !seq) {
        printf("no root or sequence\n");
        return 1;
    }
    NiTimeControllerPtr ctlr[1024];
    NiObjectNET* target[1024];
    const char* names[1024];
    unsigned int n = 0;
    for (unsigned int i = 0; i < seq->GetArraySize() && n < 1024; i++) {
        NiInterpController* c = seq->GetControllerAt(i);
        if (!c)
            continue;
        if (!dup && i > 0 && seq->GetControllerAt(i - 1) == c)  // as SceneModel.cpp
            continue;
        char* name;
        seq->GetObjectNameAt(i, name);
        c->SetAnimType(NiTimeController::APP_TIME);
        c->SetCycleType(NiTimeController::CLAMP);
        ctlr[n] = (NiTimeController*)c->Clone();
        target[n] = root->GetObjectByName(name ? name : "");
        names[n] = c->GetRTTI()->GetName();
        delete[] name;
        n++;
    }
    float end = seq->GetEndKeyTime();
    printf("%s + %s (%s): %u entries, %.3f s\n", nif, kf, dup ? "one per slot" : "one per controller", n, end);
    for (unsigned int i = 0; i < n; i++) {
        if (!NiIsKindOf(NiPSysEmitterCtlr, ctlr[i]))
            continue;
        NiPSysEmitterCtlr* e = (NiPSysEmitterCtlr*)(NiTimeController*)ctlr[i];
        NiParticleSystem* ps = NiDynamicCast(NiParticleSystem, target[i]);
        printf("  emitter entry %u: target %s, modifier %s %s\n", i,
               target[i] ? (ps ? "particle system" : target[i]->GetRTTI()->GetName()) : "NOT FOUND",
               e->GetModifierName(), ps ? (ps->GetModifierByName(e->GetModifierName()) ? "found" : "NOT FOUND") : "-");
    }
    for (int step = 0;; step++) {
        float t = step / 30.0f;
        if (t > end)
            t = end;
        for (unsigned int i = 0; i < n; i++) {
            if (!target[i])
                continue;
            ctlr[i]->SetTarget(target[i]);
            ctlr[i]->ForceNextUpdate();
            ctlr[i]->Update(t);
            ctlr[i]->SetTarget(NULL);
        }
        for (unsigned int i = 0; i < n; i++) {
            NiParticleSystem* ps = NiDynamicCast(NiParticleSystem, target[i]);
            if (ps && NiIsKindOf(NiPSysEmitterCtlr, ctlr[i]))
                ((NiPSysData*)ps->GetModelData())->ResolveAddedParticles();
        }
        bool last = t >= end;
        if (step % 15 == 0 || last) {
            printf("  t=%.3f:", t);
            for (unsigned int i = 0; i < n; i++) {
                NiParticleSystem* ps = NiDynamicCast(NiParticleSystem, target[i]);
                if (ps && NiIsKindOf(NiPSysEmitterCtlr, ctlr[i]))
                    printf(" [%s %u/%u]", ps->GetName(), ps->GetNumParticles(), ps->GetMaxNumParticles());
            }
            printf("\n");
        }
        if (last)
            break;
    }
    return 0;
}

// ---------------------------------------------------------------------------------------------------------------
// --tod <nif>: render/SceneLighting.cpp's SetTimeOfDay over TimeOfDay.nif: the light controllers (class, cycle,
// frequency, phase, range, interpolator keys), then root->Update(time * 0.01, true) every 100 and the "Fog", "Sky",
// "Scene" lights' diffuse colours (and the ambient light's) as SetTimeOfDay reads them.

#include <NiLight.h>
#include <NiAmbientLight.h>
#include <NiPoint3Interpolator.h>
#include <NiColorInterpolator.h>
#include <NiPosData.h>

static NiLight* TodLight(NiAVObject* root, const char* name) {
    NiAVObject* o = root->GetObjectByName(name);
    NiNode* node = o ? NiDynamicCast(NiNode, o) : NULL;
    return node && node->GetAt(0) ? NiDynamicCast(NiLight, node->GetAt(0)) : NULL;
}

static void TodDumpControllers(NiObjectNET* obj) {
    for (NiTimeController* c = obj->GetControllers(); c; c = c->GetNext()) {
        printf("  %s on %s: cycle %d freq %g phase %g range %g..%g\n", c->GetRTTI()->GetName(),
               obj->GetName() ? (const char*)obj->GetName() : "?", (int)c->GetCycleType(), c->GetFrequency(),
               c->GetPhase(), c->GetBeginKeyTime(), c->GetEndKeyTime());
        NiInterpController* ic = NiDynamicCast(NiInterpController, c);
        for (unsigned short i = 0; ic && i < ic->GetInterpolatorCount(); i++) {
            NiInterpolator* in = ic->GetInterpolator(i);
            printf("    interp %u: %s\n", i, in ? in->GetRTTI()->GetName() : "none");
            NiPoint3Interpolator* p3 = in ? NiDynamicCast(NiPoint3Interpolator, in) : NULL;
            if (p3) {
                unsigned int n;
                NiAnimationKey::KeyType t;
                unsigned char sz;
                NiPosKey* k = p3->GetKeys(n, t, sz);
                printf("    %u keys type %d\n", n, (int)t);
                for (unsigned int j = 0; j < n; j++) {
                    NiPosKey* kk = k->GetKeyAt(j, sz);
                    NiPoint3 v = kk->GetPos();
                    printf("      t=%g (%.4f %.4f %.4f)\n", kk->GetTime(), v.x, v.y, v.z);
                }
            }
        }
    }
    NiAVObject* av = NiDynamicCast(NiAVObject, obj);
    NiNode* node = av ? NiDynamicCast(NiNode, av) : NULL;
    for (unsigned int i = 0; node && i < node->GetArrayCount(); i++)
        if (node->GetAt(i))
            TodDumpControllers(node->GetAt(i));
}

static int DoTod(const char* nif) {
    NiStream s;
    if (!s.Load(nif)) {
        printf("load failed\n");
        return 1;
    }
    NiAVObject* root = (NiAVObject*)FirstOfKind(s, &NiAVObject::m_RTTI);
    TodDumpControllers(root);
    for (int tod = 0; tod <= 2400; tod += 100) {
        root->Update(tod * 0.01f, true);
        printf("tod %4d:", tod);
        const char* names[] = {"Fog", "Sky", "Scene"};
        for (const char* n : names) {
            NiLight* l = TodLight(root, n);
            if (l) {
                NiColor c = l->GetDiffuseColor();
                printf(" %s(%.4f %.4f %.4f)", n, c.r, c.g, c.b);
                NiDirectionalLight* d = NiDynamicCast(NiDirectionalLight, l);
                if (d) {
                    NiPoint3 w = d->GetWorldDirection();
                    printf(" dir(%.3f %.3f %.3f)", w.x, w.y, w.z);
                }
            }
        }
        printf("\n");
    }
    return 0;
}

// ---------------------------------------------------------------------------------------------------------------
// --rand <nif> [kf] [frames=M] [seed=N]: the CRT rand() draws the particle code makes. rand() is replaced by a
// counting copy (the same LCG, state seeded with N); the model's own controllers run through root->Update(t), the
// .kf's (if given) as --drive steps them; M frames of 1/30 s. First a line per particle system (emitter class and
// parameters, modifiers that draw: rotation with a random axis, gravity turbulence and gravity object, spawn), then
// per frame: the CRT state after the frame, the frame's draws, and per EmitParticles call the system, the count
// asked for, the particles added and the draws it made.

static unsigned int g_randState;
static unsigned long long g_randCalls;

static int CountingRand() {
    g_randCalls++;
    g_randState = g_randState * 214013u + 2531011u;
    return (int)((g_randState >> 16) & 0x7fff);
}

static bool HookRand() {
    unsigned char* p = (unsigned char*)&rand;
    while (p[0] == 0xE9)  // incremental-link thunk
        p = p + 5 + *(int*)(p + 1);
    DWORD old;
    if (!VirtualProtect(p, 16, PAGE_EXECUTE_READWRITE, &old))
        return false;
#ifdef _WIN64
    p[0] = 0x48; p[1] = 0xB8;  // mov rax, imm64; jmp rax
    void* target = (void*)&CountingRand;
    memcpy(p + 2, &target, 8);
    p[10] = 0xFF; p[11] = 0xE0;
#else
    p[0] = 0xE9;
    *(int*)(p + 1) = (int)((unsigned char*)&CountingRand - (p + 5));
#endif
    VirtualProtect(p, 16, old, &old);
    FlushInstructionCache(GetCurrentProcess(), p, 16);
    return true;
}

struct PSysDataPeek : public NiPSysData {
    static unsigned short Added(NiPSysData* d) { return ((PSysDataPeek*)d)->m_usNumAddedParticles; }
};

static int g_randFrame;

template <class T> struct EmitSpy : public T {
    virtual void EmitParticles(float fTime, unsigned short usNum, const float* pfAges) {
        NiPSysData* d = (NiPSysData*)this->m_pkTarget->GetModelData();
        unsigned short a0 = PSysDataPeek::Added(d);
        unsigned long long c0 = g_randCalls;
        T::EmitParticles(fTime, usNum, pfAges);
        unsigned short added = (unsigned short)(PSysDataPeek::Added(d) - a0);
        unsigned long long draws = g_randCalls - c0;
        printf("  emit %-40s asked %u added %u draws %llu (%.2f per added)\n", (const char*)this->m_pkTarget->GetName(),
               usNum, added, draws, added ? (double)draws / added : 0.0);
    }
    static void* VTable() {
        static EmitSpy s;
        return *(void**)&s;
    }
};

static void CollectSystems(NiAVObject* o, NiParticleSystem** out, unsigned int& n, unsigned int cap) {
    if (!o)
        return;
    NiParticleSystem* ps = NiDynamicCast(NiParticleSystem, o);
    if (ps && n < cap)
        out[n++] = ps;
    NiNode* node = NiDynamicCast(NiNode, o);
    for (unsigned int i = 0; node && i < node->GetArrayCount(); i++)
        CollectSystems(node->GetAt(i), out, n, cap);
}

static void DescribeSystem(NiParticleSystem* ps) {
    printf("system %s: max %u, %u modifiers\n", (const char*)ps->GetName(), ps->GetMaxNumParticles(),
           ps->GetModifierCount());
    for (unsigned int i = 0; i < ps->GetModifierCount(); i++) {
        NiPSysModifier* m = ps->GetModifierAt(i);
        if (!m)
            continue;
        printf("  [%u] %s \"%s\" order %u active %d", i, m->GetRTTI()->GetName(), m->GetName(), m->GetOrder(),
               (int)m->GetActive());
        if (NiIsKindOf(NiPSysEmitter, m)) {
            NiPSysEmitter* e = (NiPSysEmitter*)m;
            printf(" speed %g+-%g dec %g+-%g plan %g+-%g life %g+-%g radius %g", e->GetSpeed(), e->GetSpeedVar(),
                   e->GetDeclination(), e->GetDeclinationVar(), e->GetPlanarAngle(), e->GetPlanarAngleVar(),
                   e->GetLifeSpan(), e->GetLifeSpanVar(), e->GetInitialRadius());
            if (NiIsKindOf(NiPSysBoxEmitter, m))
                printf(" box %g x %g x %g", ((NiPSysBoxEmitter*)m)->GetEmitterWidth(),
                       ((NiPSysBoxEmitter*)m)->GetEmitterHeight(), ((NiPSysBoxEmitter*)m)->GetEmitterDepth());
            if (NiIsKindOf(NiPSysSphereEmitter, m))
                printf(" sphere r %g", ((NiPSysSphereEmitter*)m)->GetEmitterRadius());
            if (NiIsKindOf(NiPSysCylinderEmitter, m))
                printf(" cylinder r %g h %g", ((NiPSysCylinderEmitter*)m)->GetEmitterRadius(),
                       ((NiPSysCylinderEmitter*)m)->GetEmitterHeight());
            if (NiIsKindOf(NiPSysVolumeEmitter, m))
                printf(" emitter object %s", ((NiPSysVolumeEmitter*)m)->GetEmitterObj() ? "set" : "NULL");
        } else if (NiIsKindOf(NiPSysRotationModifier, m)) {
            printf(" random axis %d speed %g", (int)((NiPSysRotationModifier*)m)->GetRandomInitialAxis(),
                   ((NiPSysRotationModifier*)m)->GetRotationSpeed());
        } else if (NiIsKindOf(NiPSysGravityModifier, m)) {
            NiPSysGravityModifier* g = (NiPSysGravityModifier*)m;
            printf(" object %s type %d strength %g decay %g turbulence %g scale %g",
                   g->GetGravityObj() ? "set" : "NULL", (int)g->GetType(), g->GetStrength(), g->GetDecay(),
                   g->GetTurbulence(), g->GetTurbulenceScale());
        } else if (NiIsKindOf(NiPSysSpawnModifier, m)) {
            NiPSysSpawnModifier* s = (NiPSysSpawnModifier*)m;
            printf(" generations %u percentage %g num %u..%u", s->GetNumSpawnGenerations(), s->GetPercentageSpawned(),
                   s->GetMinNumToSpawn(), s->GetMaxNumToSpawn());
        } else if (NiIsKindOf(NiPSysAgeDeathModifier, m)) {
            printf(" spawn on death %d", (int)((NiPSysAgeDeathModifier*)m)->GetSpawnOnDeath());
        }
        printf("\n");
    }
}

static int DoRand(int argc, char** argv) {
    const char* nif = argv[2];
    const char* kf = NULL;
    int frames = 60;
    unsigned int seed = 1;
    for (int i = 3; i < argc; i++) {
        if (strncmp(argv[i], "frames=", 7) == 0)
            frames = atoi(argv[i] + 7);
        else if (strncmp(argv[i], "seed=", 5) == 0)
            seed = (unsigned int)strtoul(argv[i] + 5, NULL, 0);
        else
            kf = argv[i];
    }
    if (!HookRand()) {
        printf("rand hook failed\n");
        return 1;
    }
    g_randState = 1;
    if (rand() != 41 || g_randCalls != 1) {  // srand(1); rand() == 41
        printf("rand hook not effective\n");
        return 1;
    }
    NiStream ns, ks;
    if (!ns.Load(nif) || (kf && !ks.Load(kf))) {
        printf("load failed\n");
        return 1;
    }
    NiAVObject* root = (NiAVObject*)FirstOfKind(ns, &NiAVObject::m_RTTI);
    NiParticleSystem* systems[256];
    unsigned int ns_ = 0;
    CollectSystems(root, systems, ns_, 256);
    for (unsigned int i = 0; i < ns_; i++) {
        DescribeSystem(systems[i]);
        for (unsigned int j = 0; j < systems[i]->GetModifierCount(); j++) {
            NiPSysModifier* m = systems[i]->GetModifierAt(j);
            if (m && NiIsExactKindOf(NiPSysBoxEmitter, m))
                *(void**)m = EmitSpy<NiPSysBoxEmitter>::VTable();
            else if (m && NiIsExactKindOf(NiPSysSphereEmitter, m))
                *(void**)m = EmitSpy<NiPSysSphereEmitter>::VTable();
            else if (m && NiIsExactKindOf(NiPSysCylinderEmitter, m))
                *(void**)m = EmitSpy<NiPSysCylinderEmitter>::VTable();
            else if (m && NiIsExactKindOf(NiPSysMeshEmitter, m))
                *(void**)m = EmitSpy<NiPSysMeshEmitter>::VTable();
        }
    }
    NiTimeControllerPtr ctlr[1024];
    NiObjectNET* target[1024];
    unsigned int n = 0;
    NiControllerSequence* seq = kf ? (NiControllerSequence*)FirstOfKind(ks, &NiControllerSequence::m_RTTI) : NULL;
    for (unsigned int i = 0; seq && i < seq->GetArraySize() && n < 1024; i++) {
        NiInterpController* c = seq->GetControllerAt(i);
        if (!c || (i > 0 && seq->GetControllerAt(i - 1) == c))
            continue;
        char* name;
        seq->GetObjectNameAt(i, name);
        c->SetAnimType(NiTimeController::APP_TIME);
        ctlr[n] = (NiTimeController*)c->Clone();
        target[n] = root->GetObjectByName(name ? name : "");
        delete[] name;
        n++;
    }
    g_randState = seed;
    g_randCalls = 0;
    for (g_randFrame = 0; g_randFrame < frames; g_randFrame++) {
        float t = g_randFrame / 30.0f;
        printf("frame %d t=%.4f\n", g_randFrame, t);
        unsigned long long c0 = g_randCalls;
        for (unsigned int i = 0; i < n; i++) {
            if (!target[i])
                continue;
            ctlr[i]->SetTarget(target[i]);
            ctlr[i]->ForceNextUpdate();
            ctlr[i]->Update(t);
            ctlr[i]->SetTarget(NULL);
        }
        root->Update(t);
        printf("  end state %u draws %llu particles", g_randState, g_randCalls - c0);
        for (unsigned int i = 0; i < ns_; i++)
            printf(" %u", systems[i]->GetNumParticles());
        printf("\n");
    }
    return 0;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: nifload <list file>\n");
        return 2;
    }
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    NiStaticDataManager::Init();
    if (strcmp(argv[1], "--tod") == 0 && argc >= 3)
        return DoTod(argv[2]);
    if (strcmp(argv[1], "--rand") == 0 && argc >= 3)
        return DoRand(argc, argv);
    if (strcmp(argv[1], "--drive") == 0 && argc >= 4)
        return DoDrive(argv[2], argv[3], argc >= 5 && strcmp(argv[4], "dup") == 0);
    if (strcmp(argv[1], "--emit") == 0) {
        for (int i = 2; i < argc; i++)
            DoEmit(argv[i]);
        return 0;
    }
    bool bind = strcmp(argv[1], "--bind") == 0;
    if (bind && argc < 3)
        return 2;
    FILE* list = fopen(argv[bind ? 2 : 1], "r");
    if (!list)
        return 2;
    char line[1024];
    while (fgets(line, sizeof(line), list)) {
        size_t n = strlen(line);
        while (n && (line[n - 1] == '\n' || line[n - 1] == '\r'))
            line[--n] = 0;
        if (!n)
            continue;
        const char* ext = strrchr(line, '.');
        if (bind) {
            if (!ext || _stricmp(ext, ".kfm") != 0)
                DoBind(line);
        } else if (ext && _stricmp(ext, ".kfm") == 0)
            DoKfm(line);
        else
            DoNif(line);
        fflush(stdout);
    }
    fclose(list);
    // No NiStaticDataManager::Shutdown: crashed streams were leaked on purpose.
    return 0;
}
