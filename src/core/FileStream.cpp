#include "core/FileStream.h"

#include <new>
#include <shlobj.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "core/Remarks.h"
#include "core/String.h"
#include "game/GameGlobals.h"

static const char* s_fileIoRemarksGroup = "FileIO";
// Registered when the program starts, as the original's static initialiser does (the id is not used).
static const char* s_fileIoRemarksGroupId = RegisterRemarkGroup(s_fileIoRemarksGroup);
static String s_userGameDirectory;

static bool OutputFileIoRemarksF(int level, const char* format, ...) {
    if (!g_bOutputRemarks || (level != 0 && g_remarkLevels == 0)) {
        return false;
    }
    va_list args;
    va_start(args, format);
    return OutputRemarksVF(s_fileIoRemarksGroup, level, format, args);
}

int FileStream::Close() {
    OutputFileIoRemarksF(3, "Closing %s", m_path.m_chars);
    Unmap();
    if (m_buffer != NULL) {
        delete m_buffer;
        m_buffer = NULL;
    }
    if (m_handle != NULL) {
        CloseHandle(m_handle);
        m_handle = NULL;
    }
    m_path.Clear();
    return FR_Ok;
}

int FileStream::Open(const char* path, eFileMode mode, eFileFlags flags, int bufferSize) {
    if (path == NULL) {
        return FR_OpenFailed;
    }
    SetPath(path);
    m_mode = mode;
    DWORD attributes = (flags & FF_RandomAccess) ? FILE_FLAG_RANDOM_ACCESS | FILE_ATTRIBUTE_NORMAL
                                                 : FILE_FLAG_SEQUENTIAL_SCAN | FILE_ATTRIBUTE_NORMAL;
    DWORD access;
    DWORD disposition;
    switch (mode & FM_ReadWrite) {
        case FM_Read:
            access = GENERIC_READ;
            disposition = OPEN_EXISTING;
            break;
        case FM_Write:
            access = GENERIC_READ | GENERIC_WRITE;
            disposition = CREATE_ALWAYS;
            break;
        case FM_ReadWrite:
            access = GENERIC_READ | GENERIC_WRITE;
            disposition = OPEN_ALWAYS;
            break;
        default:
            return FR_BadMode;
    }
    HANDLE handle = CreateFileA(m_path.m_chars, access, FILE_SHARE_READ, NULL, disposition, attributes, NULL);
    if (handle == INVALID_HANDLE_VALUE) {
        return FR_OpenFailed;
    }
    m_handle = handle;
    m_length = GetFileSize(handle, NULL);
    OutputFileIoRemarksF(2, "Opening %s (%.1fKb)", m_path.m_chars, (float)m_length * (1.0f / 1024.0f));
    if (bufferSize != 0 && m_mode != FM_ReadWrite) {
        m_buffer = new BufferedStream(this, bufferSize);
    }
    return FR_Ok;
}

int FileStream::OpenWide(const wchar_t* path, eFileMode mode, eFileFlags flags, int bufferSize) {
    char narrowPath[MAX_PATH];
    sprintf(narrowPath, "%S", path);
    return Open(narrowPath, mode, flags, bufferSize);
}

int FileStream::MapIntoMemory() {
    if (m_handle == NULL) {
        return FR_MappingFailed;
    }
    DWORD length = GetLength();
    DWORD access;
    DWORD protection;
    if (m_mode == FM_Read) {
        access = FILE_MAP_READ;
        protection = PAGE_READONLY;
    } else if (m_mode > FM_Read && m_mode <= FM_ReadWrite) {
        access = FILE_MAP_WRITE;
        protection = PAGE_READWRITE;
        if (length == 0) {
            SetLength(1);
        }
    }
    m_mapping = CreateFileMappingA(m_handle, NULL, protection, 0, 0, NULL);
    if (m_mapping == NULL) {
        return FR_MappingFailed;
    }
    m_view = (unsigned char*)MapViewOfFile(m_mapping, access, 0, 0, 0);
    if (m_view == NULL) {
        Unmap();
        return FR_ViewFailed;
    }
    if (m_buffer != NULL) {
        delete m_buffer;
        m_buffer = NULL;
    }
    m_cursor = m_view;
    m_viewEnd = m_view + length;
    return FR_Ok;
}

int FileStream::Unmap() {
    BOOL unmapped = TRUE;
    if (m_view != NULL) {
        unmapped = UnmapViewOfFile(m_view);
        m_cursor = NULL;
        m_viewEnd = NULL;
        m_view = NULL;
    }
    if (m_mapping != NULL) {
        CloseHandle(m_mapping);
        m_mapping = NULL;
    }
    return unmapped ? FR_Ok : FR_ViewFailed;
}

DWORD FileStream::Read(void* dest, DWORD count) {
    if (m_handle == NULL) {
        return 0;
    }
    if (m_mapping != NULL) {
        memcpy(dest, m_cursor, count);
        m_cursor += count;
        return count;
    }
    if (m_buffer != NULL) {
        return m_buffer->Read(dest, count);
    }
    return ReadFile(m_handle, dest, count, &count, NULL) ? count : 0;
}

DWORD FileStream::ReadUnbuffered(void* dest, DWORD count) {
    DWORD done = count;
    return ReadFile(m_handle, dest, count, &done, NULL) ? done : 0;
}

DWORD FileStream::Write(const void* data, DWORD count) {
    if (m_handle == NULL) {
        return 0;
    }
    if (m_mapping != NULL) {
        memcpy(m_cursor, data, count);
        m_cursor += count;
        return count;
    }
    if (m_buffer != NULL) {
        return m_buffer->Write(data, count);
    }
    return WriteFile(m_handle, data, count, &count, NULL) ? count : 0;
}

DWORD FileStream::Seek(LONG distance, DWORD method) {
    if (m_handle == NULL) {
        return 0;
    }
    if (m_mapping != NULL) {
        return SeekInMemory(distance, method);
    }
    if (m_buffer != NULL) {
        return m_buffer->Seek(distance, method);
    }
    DWORD position = SetFilePointer(m_handle, distance, NULL, method);
    if (position == INVALID_SET_FILE_POINTER) {
        position = GetLength();
    }
    return position;
}

DWORD FileStream::SeekInMemory(LONG distance, DWORD method) {
    switch (method) {
        case FILE_BEGIN:
            m_cursor = m_view + distance;
            break;
        case FILE_CURRENT:
            m_cursor = m_cursor + distance;
            break;
        case FILE_END:
            m_cursor = m_viewEnd + distance;
            break;
    }
    if (m_cursor < m_view) {
        m_cursor = m_view;
    } else if (m_cursor > m_viewEnd) {
        m_cursor = m_viewEnd;
    }
    return m_cursor - m_view;
}

void FileStream::SetLength(DWORD length) {
    if (m_handle != NULL) {
        Seek(length, FILE_BEGIN);
        SetEndOfFile(m_handle);
        Seek(0, FILE_BEGIN);
        m_length = GetFileSize(m_handle, NULL);
    }
}

bool DoesPathExist(const char* path) {
    String fixedPath;
    fixedPath = path;
    PathToBackslashes(fixedPath);
    return GetFileAttributesA(fixedPath.m_chars) != INVALID_FILE_ATTRIBUTES;
}

// Returns 0 on success, 1 on failure, as CopyFile does.
int CopyFileOnDisk(const char* existingPath, const char* newPath, bool overwrite) {
    return CopyFileA(existingPath, newPath, !overwrite) ? 0 : 1;
}

// The whole file in one allocation: its length, then its bytes. NULL when the file cannot be opened or read.
unsigned long* ReadAllBytes(const char* path, eFileFlags flags) {
    FileStream stream;
    if (path != NULL) {
        stream.Open(path, FM_Read, flags, FILE_STREAM_BUFFER_SIZE);
        if (stream.IsOpen()) {
            unsigned long* data = NULL;
            DWORD read = 0;
            DWORD length = stream.GetLength();
            if (length != 0) {
                data = (unsigned long*)new unsigned char[sizeof(unsigned long) + length];
                if (data != NULL) {
                    data[0] = length;
                    read = stream.Read(data + 1, length);
                }
            }
            stream.Close();
            if (read == 0 && data != NULL) {
                delete[] data;
                data = NULL;
            }
            return data;
        }
    }
    return NULL;
}

// "<My Documents>\My Games\<name of the current directory>\", created on the first call. An empty string when
// there is no My Documents folder.
String GetUserGameDirectory() {
    if (s_userGameDirectory.Length() == 0) {
        if (!SHGetSpecialFolderPathA(NULL, s_userGameDirectory.GetBuffer(MAX_PATH), CSIDL_PERSONAL, TRUE)) {
            s_userGameDirectory.Clear();
        } else {
            String gameFolder;
            s_userGameDirectory.ReleaseBuffer();
            if (s_userGameDirectory.m_chars[s_userGameDirectory.Length() - 1] != '\\') {
                s_userGameDirectory.AppendChar('\\');
            }
            s_userGameDirectory += "My Games\\";
            CreateDirectoryA(s_userGameDirectory.m_chars, NULL);
            GetCurrentDirectoryA(MAX_PATH, gameFolder.GetBuffer(MAX_PATH));
            gameFolder.ReleaseBuffer();
            gameFolder.TrimEnd('\\');
            int slash = gameFolder.ReverseFind('\\');
            if (slash >= 0) {
                gameFolder = gameFolder.Mid(slash + 1, gameFolder.Length() - (slash + 1));
            }
            gameFolder.AppendChar('\\');
            s_userGameDirectory += gameFolder;
            CreateDirectoryA(s_userGameDirectory.m_chars, NULL);
        }
    }
    return s_userGameDirectory;
}

// ---------------------------------------------------------------------------------------------------------------

BufferedStream::BufferedStream(FileStream* stream, int bufferSize) : m_stream(stream), m_buffer(NULL) {
    m_position = 0;
    Reset(bufferSize, stream->GetLength());
}

BufferedStream::~BufferedStream() {
    FlushBuffer();
    if (m_buffer != NULL) {
        delete[] m_buffer;
        m_buffer = NULL;
    }
}

void BufferedStream::Flush() {
    FlushBuffer();
}

// Where a seek may land: from m_position on, and when reading not past the last byte.
DWORD BufferedStream::ClampPosition(LONG distance, DWORD method, DWORD position) {
    DWORD first = m_position;
    bool reading = m_stream->GetMode() == FM_Read;
    DWORD last = m_length + first - 1;
    if (distance == 0 && method == FILE_CURRENT) {
        return position;
    }
    switch (method) {
    case FILE_BEGIN:
        if (distance <= 0) {
            return first;
        }
        if (reading && (DWORD)distance > last) {
            return last;
        }
        return distance;
    case FILE_CURRENT:
        if (distance > 0) {
            if (reading && distance + position > last) {
                return last;
            }
        } else if ((DWORD)-distance > position) {
            return first;
        }
        return distance + position;
    case FILE_END:
        if (distance >= 0) {
            return last;
        }
        if (reading && (DWORD)-distance > last) {
            return first;
        }
        return last + distance;
    }
    return position;
}

void* BufferedStream::AllocateBuffer() {
    if (m_buffer != NULL) {
        delete[] m_buffer;
        m_buffer = NULL;
    }
    if (m_bufferSize != 0) {
        m_buffer = new unsigned char[m_bufferSize];
    }
    return m_buffer;
}

void BufferedStream::FlushBuffer() {
    eFileMode mode = m_stream->GetMode();
    if (mode == FM_ReadWrite) {
        return;
    }
    if (mode == FM_Read) {
        m_filled = 0;
        m_index = 0;
        return;
    }
    DWORD count = m_index;
    if (count > 0) {
        WriteFile(m_stream->GetHandle(), m_buffer, count, &count, NULL);
    }
    m_index = 0;
}

DWORD BufferedStream::Read(void* dest, DWORD count) {
    DWORD done = 0;
    if (count > 0) {
        DWORD available = m_filled < m_index ? 0 : m_filled - m_index;
        if (count > available) {
            if (available > 0) {
                memcpy(dest, m_buffer + m_index, available);
                dest = (unsigned char*)dest + available;
                done = available;
                count -= available;
                FlushBuffer();
            }
            if (m_index != 0 && m_filled >= m_index) {
                FlushBuffer();
            }
            if (count == 0) {
                return done;
            }
            if (m_filled == 0) {
                if (count > (DWORD)m_bufferSize) {
                    DWORD direct = m_stream->ReadUnbuffered(dest, count);
                    dest = (unsigned char*)dest + direct;
                    done += direct;
                    count -= direct;
                }
                if (count == 0) {
                    return done;
                }
                m_filled = m_stream->ReadUnbuffered(m_buffer, m_bufferSize);
                if (m_filled < count) {
                    count = m_filled;
                }
            }
        }
        if (count != 0) {
            memcpy(dest, m_buffer + m_index, count);
            m_index += count;
        }
    }
    return done + count;
}

DWORD BufferedStream::Write(const void* data, DWORD count) {
    DWORD done = 0;
    if (count > 0) {
        DWORD room = m_bufferSize - m_index;
        if (count > room) {
            if (room > 0) {
                memcpy(m_buffer + m_index, data, room);
                data = (const unsigned char*)data + room;
                count -= room;
                done = room;
                m_index = m_bufferSize;
            }
            FlushBuffer();
            if (count >= (DWORD)m_bufferSize) {
                BOOL written = WriteFile(m_stream->GetHandle(), data, count, &count, NULL);
                return (written ? count : 0) + done;
            }
        }
        memcpy(m_buffer + m_index, data, count);
        m_index += count;
    }
    return done + count;
}

DWORD BufferedStream::Seek(LONG distance, DWORD method) {
    FileStream* stream = m_stream;
    DWORD filePosition = SetFilePointer(stream->GetHandle(), 0, NULL, FILE_CURRENT);
    if (filePosition == INVALID_SET_FILE_POINTER) {
        filePosition = stream->GetLength();
    }
    DWORD position = filePosition - m_filled + m_index;
    DWORD target = ClampPosition(distance, method, position);
    if (target != position) {
        int inBuffer = m_filled - filePosition + target;
        if (inBuffer >= 0 && (DWORD)inBuffer < m_filled) {
            m_index = inBuffer;
            return target;
        }
        FlushBuffer();
        stream = m_stream;
        if (SetFilePointer(stream->GetHandle(), target, NULL, FILE_BEGIN) == INVALID_SET_FILE_POINTER) {
            stream->GetLength();
        }
    }
    return target;
}

void FileStream::SetPath(const char* path) {
    m_path = path;
    PathToBackslashes(m_path);
}
