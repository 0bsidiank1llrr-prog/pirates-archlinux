#ifndef CORE_FILESTREAM_H
#define CORE_FILESTREAM_H

#include "core/String.h"
#include "game/GameTypes.h"

class VirtualStream;

enum eFileResult {
    FR_Ok = 0,
    FR_OpenFailed = 1,
    FR_BadMode = 3,
    FR_MappingFailed = 5,
    FR_ViewFailed = 6,
};

enum {
    FILE_STREAM_BUFFER_SIZE = 0x8000,
};

// A file opened through Win32. Reads and writes go to a memory-mapped view when one is mapped, else through the
// buffered stream Open puts in front of the file, else straight to the handle.
class FileStream {
public:
    FileStream() : m_handle(NULL), m_mapping(NULL), m_view(NULL), m_viewEnd(NULL), m_cursor(NULL), m_buffer(NULL) {
    }

    virtual ~FileStream() {
        Close();
    }

    virtual int OpenWide(const wchar_t* path, eFileMode mode, eFileFlags flags, int bufferSize);
    virtual int Open(const char* path, eFileMode mode, eFileFlags flags, int bufferSize);
    virtual int Close();
    virtual DWORD GetLength() {
        return m_length;
    }
    virtual void SetLength(DWORD length);
    virtual bool IsOpen() {
        return m_handle != NULL;
    }
    virtual DWORD Seek(LONG distance, DWORD method);
    virtual DWORD Read(void* dest, DWORD count);
    virtual DWORD Write(const void* data, DWORD count);

    int MapIntoMemory();
    int Unmap();
    DWORD SeekInMemory(LONG distance, DWORD method);
    void SetPath(const char* path);
    DWORD ReadUnbuffered(void* dest, DWORD count);

    HANDLE GetHandle() const {
        return m_handle;
    }
    eFileMode GetMode() const {
        return m_mode;
    }

protected:
    HANDLE m_handle;
    HANDLE m_mapping;
    unsigned char* m_view;
    unsigned char* m_viewEnd;
    unsigned char* m_cursor;
    VirtualStream* m_buffer;
    String m_path;
    eFileMode m_mode;
    DWORD m_length;
};

// The buffered stream FileStream::Open puts in front of a file.
class VirtualStream {
public:
    VirtualStream() : m_bufferSize(0), m_length(0), m_filled(0), m_index(0) {
    }
    virtual ~VirtualStream() {
    }
    virtual void Flush() = 0;
    virtual DWORD Read(void* dest, DWORD count) = 0;
    virtual DWORD Seek(LONG distance, DWORD method) = 0;
    virtual DWORD Write(const void* data, DWORD count) = 0;
    virtual void* AllocateBuffer() = 0;

    void Reset(int bufferSize, DWORD length) {
        m_bufferSize = bufferSize;
        m_length = length;
        m_filled = 0;
        m_index = 0;
        AllocateBuffer();
    }

protected:
    int m_bufferSize;
    DWORD m_length;
    int m_position;  // where the file's readable range starts
    DWORD m_filled;  // bytes of the buffer read from the file
    DWORD m_index;   // the next byte of the buffer to read, or the bytes waiting to be written
};

class BufferedStream : public VirtualStream {
public:
    BufferedStream(FileStream* stream, int bufferSize);
    virtual ~BufferedStream();
    virtual void Flush();
    virtual DWORD Read(void* dest, DWORD count);
    virtual DWORD Seek(LONG distance, DWORD method);
    virtual DWORD Write(const void* data, DWORD count);
    virtual void* AllocateBuffer();

private:
    DWORD ClampPosition(LONG distance, DWORD method, DWORD position);
    void FlushBuffer();

    FileStream* m_stream;
    unsigned char* m_buffer;
};

// Path helpers the file code inlines.
inline void PathToBackslashes(String& path) {
    for (char* p = path.m_chars; p < path.m_chars + path.Length(); p++) {
        if (*p == '/') {
            *p = '\\';
        }
    }
}

inline void PathAppendBackslash(String& path) {
    if (path.m_chars[path.Length() - 1] != '\\') {
        path += "\\";
    }
}

bool DoesPathExist(const char* path);
int CopyFileOnDisk(const char* existingPath, const char* newPath, bool overwrite);
// The whole file: a length word, then the bytes; NULL when it cannot be read. Freed with operator delete[].
unsigned long* ReadAllBytes(const char* path, eFileFlags flags);
String GetUserGameDirectory();

#endif
