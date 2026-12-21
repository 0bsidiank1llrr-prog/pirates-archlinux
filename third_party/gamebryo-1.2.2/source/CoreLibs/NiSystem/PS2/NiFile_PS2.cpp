// NUMERICAL DESIGN LIMITED PROPRIETARY INFORMATION
//
// This software is supplied under the terms of a license agreement or
// nondisclosure agreement with Numerical Design Limited and may not 
// be copied or disclosed except in accordance with the terms of that 
// agreement.
//
//      Copyright (c) 1996-2005 Numerical Design Limited.
//      All Rights Reserved.
//
// Numerical Design Limited, Chapel Hill, North Carolina 27514
// http://www.ndl.com

#include "NiFile.h"

const int NiFile::ms_iSeekSet = SCE_SEEK_SET;
const int NiFile::ms_iSeekCur = SCE_SEEK_CUR;
const int NiFile::ms_iSeekEnd = SCE_SEEK_END;

// ms_pkActive stores a pointer to the NiFile that is currently reading from
// the CD/DVD so that if the read is still happening when the NiFile is
// destroyed, we can cancel it.

NiFile* NiFile::ms_pkActive = NULL;
NiCriticalSection NiFile::ms_kCDDVDCriticalSection;
char NiFile::ms_acFilePrefix[NiFile::MAX_PREFIX_LEN] = "host:";
char NiFile::ms_acFileSuffix[NiFile::MAX_SUFFIX_LEN] = "";

// CD/DVD File system cache

NiFile::FileEntry* ms_pkFileEntry;
unsigned int NiFile::ms_uiFiles;

struct NiFile::FileEntry
{
    unsigned int m_uiHash;
    unsigned int m_uiSector;
    unsigned int m_uiSize;
};

//---------------------------------------------------------------------------
// Static non-member functions

//---------------------------------------------------------------------------
// Load 4 bytes from possibly unaligned address into an unsigned int.

static inline unsigned int Unaligned(void* pvMem)
{
    unsigned int uiVal;

    asm __volatile__("
        LWR %0, 0(%1)
        LWL %0, 3(%1)
    ": "=&r" (uiVal)
     : "r" (pvMem)
    );

    return uiVal;
}

//---------------------------------------------------------------------------
// This function must have the property that strings can be split up, using
// the return value from one call as the seed for the next call, without
// effecting the final return value. For example,
// Hash("string", 0) = Hash("ing", Hash("str", 0))

static unsigned int Hash(const char* pcName, unsigned int uiSeed)
{
    // This hash function is described in the Dragon book (Aho, Sethi, Ullman).

    unsigned int uiSum = uiSeed;

    // All file names should end with ";1". Ignore that component if present,
    // but also check for 0-termination in case we get passed a bogus name
    // that is not terminated with ";1".

    while (*pcName != ';' && *pcName != 0)
    {
        uiSum = uiSum * 65599 + *pcName++;
    }

    return uiSum;
}

//---------------------------------------------------------------------------
// NiFile member functions

//---------------------------------------------------------------------------
NiFile::NiFile(const char* pcName, OpenMode eMode, unsigned int uiBufferSize)
{
    assert(eMode == READ_ONLY || eMode == WRITE_ONLY || eMode == APPEND_ONLY);

    m_eMode = eMode;

    enum 
    { 
        MAX_LEN = 256 
    };
    char acName[MAX_LEN];
    assert(strlen(ms_acFilePrefix) + strlen(pcName) +
        strlen(ms_acFileSuffix) < MAX_LEN);
    strcpy(acName, ms_acFilePrefix);
    strcat(acName, pcName);
    strcat(acName, ms_acFileSuffix);

    int iMode;
    switch (eMode)
    {
        case READ_ONLY:
            iMode = SCE_RDONLY;
            break;
        case WRITE_ONLY:
            iMode = SCE_WRONLY | SCE_CREAT | SCE_TRUNC;
            break;
        case APPEND_ONLY:
            iMode = SCE_WRONLY | SCE_CREAT;
            break;
    }

    m_uiReadSkip = 0;
    m_apcBuffer[0] = NULL;
    bool bCDDVD = false;

    if (iMode == SCE_RDONLY)
    {
        if (strchr(acName, ':') == NULL)
        {
            // If there is no colon-delimited prefix, assume name refers to
            // CD/DVD file.

            bCDDVD = true;
        }
    }

    if (bCDDVD)
    {        
        unsigned int uiSector;

        // If file system has been cached by call to CacheTOC, do fast lookup.
        // Otherwise do slow call to sceCdSearchFile.

        if (ms_pkFileEntry != NULL)
        {
            FileEntry kEntry;

            kEntry.m_uiHash = Hash(acName, 0);
            FileEntry* pkEntry = (FileEntry*) bsearch(&kEntry, ms_pkFileEntry,
                ms_uiFiles, sizeof(kEntry), CompareFileEntry);

            m_bGood = (pkEntry != NULL);
            uiSector = pkEntry->m_uiSector;
        }
        else
        {
            sceCdlFILE fp;

            ms_kCDDVDCriticalSection.Lock();
            sceCdSync(0);            
            m_bGood = (sceCdSearchFile(&fp, acName) != 0);
            ms_kCDDVDCriticalSection.Unlock();
            uiSector = fp.lsn;
        }

        if (m_bGood)
        {
            Open(uiSector, uiBufferSize / 2048);
        }
        
    }
    else
    {
        m_iFile = sceOpen(acName, iMode);
        m_bGood = (m_iFile >= 0);
        
        m_uiBufferAllocSize = uiBufferSize;
        m_uiPos = m_uiBufferReadSize = m_uiFullBuffer = 0;
        
        if (m_bGood && uiBufferSize > 0)
        {
            m_apcBuffer[0] = (char*) NiPS2Allocator::GetAllocator()->MemAlign(
                64, m_uiBufferAllocSize);
            assert(m_apcBuffer[0] != NULL);
            if (m_eMode == APPEND_ONLY)
            {
                sceLseek(m_iFile, 0, SCE_SEEK_END);
            }
        }
    }
}

//---------------------------------------------------------------------------
void NiFile::Open(unsigned int uiSector, unsigned int uiBufferSectors,
    sceCdRMode* pkMode)
{
    m_eMode = READ_ONLY;
    m_bGood = true;
    m_uiStartSector = m_uiReadingSector = uiSector;
    m_iFile = -1;
    m_uiFullSector = 0;
    m_uiAbsolutePos = 0;
    m_uiFullBuffer = 1;

    if (pkMode != NULL)
    {
        m_kMode = *pkMode;
    }
    else
    {
        m_kMode.trycount = 0;    
        m_kMode.spindlctrl = SCECdSpinNom;
        m_kMode.datapattern = SCECdSecS2048;
    }

    m_uiBufferAllocSize = 2048 * uiBufferSectors;
    m_uiPos = m_uiBufferReadSize = 0;

    if (uiBufferSectors > 0)
    {
        m_apcBuffer[0] = (char*) NiPS2Allocator::GetAllocator()->MemAlign(64,
            2 * m_uiBufferAllocSize);
        m_apcBuffer[1] = &m_apcBuffer[0][m_uiBufferAllocSize];

        ms_kCDDVDCriticalSection.Lock();
        sceCdSync(0);
        
        int iRet = sceCdRead(m_uiStartSector, uiBufferSectors,
            m_apcBuffer[0], &m_kMode);
        if (iRet == 0)
        {
            m_bGood = false;
        }
        ms_pkActive = this;
        ms_kCDDVDCriticalSection.Unlock();
    }
    else
    {
        m_apcBuffer[0] = m_apcBuffer[1] = NULL;
    }    
}

//---------------------------------------------------------------------------
NiFile::~NiFile()
{
    if (m_iFile >= 0)
    {
        if (m_bGood)
        {
            Flush();
            sceClose(m_iFile);
        }
    }
    else
    {
        ms_kCDDVDCriticalSection.Lock();

        if (ms_pkActive == this)
        {
            sceCdBreak();
        }

        ms_kCDDVDCriticalSection.Unlock();
    }

    NiPS2Allocator::GetAllocator()->Free(m_apcBuffer[0]);
}

//---------------------------------------------------------------------------
void NiFile::Seek(int iOffset, int iWhence)
{
    assert(iWhence == SCE_SEEK_SET || iWhence == SCE_SEEK_CUR || 
        iWhence == SCE_SEEK_END);
    assert(m_eMode != APPEND_ONLY);

    if (!m_bGood)
        return;

    if (m_iFile >= 0)
    {
        if (iWhence == ms_iSeekCur)
        {
            // If we can accomplish the Seek by adjusting m_uiPos, do so.
            
            int iNewPos = (int) m_uiPos + iOffset;
            if (iNewPos >= 0 && iNewPos < (int) m_uiBufferReadSize)
            {
                m_uiPos = iNewPos;
                return;
            }
            
            // User's notion of current file position is different from
            // actual file position because of bufferring implemented by
            // this class. Make appropriate adjustment to offset.
            
            iOffset -= (m_uiBufferReadSize - m_uiPos);
        }
        
        Flush();
        
        m_bGood = (sceLseek(m_iFile, iOffset, iWhence) != -1);
    }
    else
    {
        assert(m_apcBuffer[0] != NULL);

        // Implementing seeks from the end of the file will require
        // storing the file size.
        assert(iWhence != SCE_SEEK_END);
        
        if (iWhence == SCE_SEEK_CUR)
        {
            assert((int) m_uiAbsolutePos + iOffset >= 0);
            m_uiAbsolutePos += iOffset;
        }
        else
        {
            // SCE_SEEK_SET
            assert(iOffset >= 0);
            m_uiAbsolutePos = iOffset;
        }
        
        // Calculate the sector containing the seek destination.
        unsigned int uiSeekSector = m_uiStartSector + m_uiAbsolutePos / 2048;
        unsigned int uiFullBufferSectors = m_uiBufferReadSize / 2048;
        
        if (uiSeekSector >= m_uiFullSector &&
            uiSeekSector < m_uiFullSector + uiFullBufferSectors)
        {
            // The current full buffer contains seek destination. So just
            // adjust read position in the buffer.
            
            m_uiPos = m_uiAbsolutePos - 2048 *
                (m_uiFullSector - m_uiStartSector);
        }
        else
        {
            // Mark the full buffer as empty:
            m_uiBufferReadSize = m_uiPos = 0;
            
            unsigned int uiBufferSectors = m_uiBufferAllocSize / 2048;
            
            if (uiSeekSector < m_uiReadingSector ||
                uiSeekSector >= m_uiReadingSector + uiBufferSectors)
            {
                ms_kCDDVDCriticalSection.Lock();

                // Buffer being filled by background read does not
                // contain seek destination.
                
                // If the background read is still in progress, cancel it:
                if (ms_pkActive == this)
                {
                    sceCdBreak();
                }
                
                sceCdSync(0);
                
                // Start a new read:
                m_uiReadingSector = m_uiStartSector + m_uiAbsolutePos / 2048;
                m_uiFullBuffer = 1;
                
                int iRet = sceCdRead(m_uiReadingSector, uiBufferSectors,
                    m_apcBuffer[0], &m_kMode);
                ms_pkActive = this;
                
                ms_kCDDVDCriticalSection.Unlock();
                
                if (iRet == 0)
                {
                    m_bGood = false;
                }
            }
            
            // Set m_uiReadSkip to the correct offset into the buffer being
            // filled:
            m_uiReadSkip = m_uiAbsolutePos - 2048 *
                (m_uiReadingSector - m_uiStartSector);
        }
    }
}

//---------------------------------------------------------------------------
unsigned int NiFile::Read(void* pvBuffer, unsigned int uiBytes)
{
    assert(m_eMode == READ_ONLY);

    if (!m_bGood)
        return 0;

    if (m_uiBufferAllocSize > 0)
    {
        unsigned int uiRead = 0;
        unsigned int uiAvailBufferBytes = m_uiBufferReadSize - m_uiPos;

        do
        {
            unsigned int uiCopy;
            
            // uiCopy = min(uiBytes, uiAvailBufferBytes)

            asm("pminw %0, %1, %2" : "=r" (uiCopy) : "r" (uiBytes), 
                "r" (uiAvailBufferBytes));
            
            memcpy(&((char*) pvBuffer)[uiRead],
                &m_apcBuffer[m_uiFullBuffer][m_uiPos], uiCopy);
            uiBytes -= uiCopy;
            uiRead += uiCopy;
            
            if (uiBytes == 0)
            {
                m_uiPos += uiCopy;
                break;
            }
            
            m_uiBufferReadSize = uiAvailBufferBytes = FillReadBuffer();
        } while (m_uiBufferReadSize > 0);
        
        m_uiAbsolutePos += uiRead;
        return uiRead;
    }
    else
    {
        assert(m_iFile >= 0);
        return sceRead(m_iFile, pvBuffer, uiBytes);
    }
}

//---------------------------------------------------------------------------
unsigned int NiFile::Write(const void *pvBuffer, unsigned int uiBytes)
{
    assert(uiBytes != 0);
    assert(m_eMode != READ_ONLY);

    if (m_bGood)
    {
        unsigned int uiAvailBufferBytes, uiWrite;

        uiWrite = 0;
        uiAvailBufferBytes = m_uiBufferAllocSize - m_uiPos;
        if (uiBytes > uiAvailBufferBytes)
        {
            if (uiAvailBufferBytes > 0)
            {
                memcpy(&m_apcBuffer[0][m_uiPos], pvBuffer, uiAvailBufferBytes);
                pvBuffer = &(((char *) pvBuffer)[uiAvailBufferBytes]);
                uiBytes -= uiAvailBufferBytes;
                uiWrite = uiAvailBufferBytes;
                m_uiPos = m_uiBufferAllocSize;
            }

            if (!Flush())
                return 0;

            if (uiBytes >= m_uiBufferAllocSize)
            {
                return uiWrite + DiskWrite(pvBuffer, uiBytes);
            }
        }

        memcpy(&m_apcBuffer[0][m_uiPos], pvBuffer, uiBytes);
        m_uiPos += uiBytes;
        return uiWrite + uiBytes;
    }
    else
    {
        return 0;
    }
}

//---------------------------------------------------------------------------
unsigned int NiFile::DiskWrite(const void* pBuffer, unsigned int uiBytes)
{
    assert(m_iFile >= 0);
    return sceWrite(m_iFile, (void *) pBuffer, uiBytes);
}

//---------------------------------------------------------------------------
unsigned int NiFile::FillReadBuffer()
{
    if (m_iFile >= 0)
    {
        int iBytes = sceRead(m_iFile, m_apcBuffer[0], m_uiBufferAllocSize);
        if (iBytes < 0)
        {
            m_bGood = false;
            return 0;
        }
        m_uiPos = 0;
        return iBytes;
    }
    else
    {
        unsigned int uiSectors = m_uiBufferAllocSize / 2048;
        assert(uiSectors > 0);

        m_uiFullSector = m_uiReadingSector;
        m_uiReadingSector += uiSectors;
        m_uiPos = m_uiReadSkip;
        m_uiReadSkip = 0;

        ms_kCDDVDCriticalSection.Lock();
        sceCdSync(0);
        
        int iRet = sceCdRead(m_uiReadingSector, uiSectors,
            m_apcBuffer[m_uiFullBuffer], &m_kMode);
        
        ms_pkActive = this;
        ms_kCDDVDCriticalSection.Unlock();

        m_uiFullBuffer ^= 1;
        
        if (iRet == 0)
        {
            m_bGood = false;
            return 0;
        }            
        
        return m_uiBufferAllocSize;
    }
}

//---------------------------------------------------------------------------
bool NiFile::Flush()
{
    assert(m_bGood);

    if (m_eMode == READ_ONLY)
    {
        m_uiBufferReadSize = 0;
    }
    else
    {
        if (m_uiPos > 0)
        {
            if (DiskWrite(m_apcBuffer[0], m_uiPos) != m_uiPos)
            {
                m_bGood = false;
                return false;
            }
        }
    }

    m_uiPos = 0;
    return true;
}

//---------------------------------------------------------------------------
// Functions to cache the entire CD/DVD file system and eliminate the need
// for calls to sceCdSearchFile.

//---------------------------------------------------------------------------
int NiFile::CompareFileEntry(const void* v0, const void* v1)
{
    unsigned int uiHash0 = ((const FileEntry*) v0)->m_uiHash;
    unsigned int uiHash1 = ((const FileEntry*) v1)->m_uiHash;

    if (uiHash0 < uiHash1)
        return -1;
    if (uiHash0 > uiHash1)
        return 1;
    return 0;
}

//---------------------------------------------------------------------------
bool NiFile::CacheTOC()
{
    // First call counts files:

    if (!BuildFileTable())
        return false;

    assert(ms_uiFiles > 0);
    assert(ms_pkFileEntry == NULL);

    ms_pkFileEntry = new FileEntry[ms_uiFiles];

    // Second call fills in ms_pkFileEntry:

    BuildFileTable();
    assert(ms_uiFiles > 0);

    // Sort the file table by hash value to facilitate fast binary lookup:

    qsort(ms_pkFileEntry, ms_uiFiles, sizeof(ms_pkFileEntry[0]),
        CompareFileEntry);

    // The table is not usable if there were any hashing collisions:

    for (unsigned int i = 1; i < ms_uiFiles; i++)
    {
        if (ms_pkFileEntry[i - 1].m_uiHash == ms_pkFileEntry[i].m_uiHash)
        {
            delete[] ms_pkFileEntry;
            ms_pkFileEntry = NULL;
            return false;
        }
    }

    return true;
}

//---------------------------------------------------------------------------
bool NiFile::BuildFileTable()
{
    // Based on Mike Kavallierou's lowcd sample code.

    // To build the file table, two passes are necessary. This first counts
    // files. Then a table is allocated and the second pass fills in the
    // table. To facilitate, code sharing, we use the same code for both
    // passes, and do the file table filling conditionally.

    // There is no critical section protection of the CD operations in this
    // function because it is up to the app to ensure that this function is 
    // called before doing any multithreaded I/O.

    enum
    {
        PVD_SECTOR = 16
    };

    ms_uiFiles = 0;

    sceCdRMode kMode;
    kMode.trycount = 0;  
    kMode.spindlctrl = SCECdSpinNom;
    kMode.datapattern = SCECdSecS2048;

    char* pcBuf = (char*) NiPS2Allocator::GetAllocator()->MemAlign(64, 2048);

    sceCdSync(0);
    sceCdRead(PVD_SECTOR, 1, pcBuf, &kMode);
    sceCdSync(0);

    if (strncmp(&pcBuf[1], "CD001", 5) != 0)
    {
        // Failed to detect an ISO disk.
        return false;
    }

    FileEntry akDir[256];
    unsigned char ucCurrentDir = 0;
    unsigned char ucStopDir = 1;
    akDir[0].m_uiSector = Unaligned(&pcBuf[158]);
    akDir[0].m_uiSize = Unaligned(&pcBuf[166]);
    akDir[0].m_uiHash = 0;

    do
    {
        FileEntry* pkDir = &akDir[ucCurrentDir];
        unsigned int uiSectors = (pkDir->m_uiSize + 2047) / 2048;
        for (unsigned int s = 0; s < uiSectors; s++)
        {
            sceCdRead(pkDir->m_uiSector + s, 1, pcBuf, &kMode);
            sceCdSync(0);

            for (char* pcFile = pcBuf; pcFile[0] != 0; pcFile += pcFile[0])
            {
                enum
                {
                    // "\\" + 8.3 + ";1" + 0-terminator = 1 + 12 + 2 + 1 = 16
                    MAX_NAME_LEN = 16 
                };
                
                unsigned int uiNameLen = pcFile[32];

                // Make sure there is room to prepend '\\' and append 0.
                assert(uiNameLen < MAX_NAME_LEN - 1);

                // skip "." and ".."
                if (uiNameLen != 1 || (pcFile[33] != 0 && pcFile[33] != 1))
                {
                    char acName[MAX_NAME_LEN];
                    acName[0] = '\\';
                    memcpy(&acName[1], &pcFile[33], uiNameLen);
                    acName[uiNameLen + 1] = 0;

                    unsigned int uiSector = Unaligned(&pcFile[2]);
                    unsigned int uiFileLen = Unaligned(&pcFile[10]);
                    unsigned int uiHash = Hash(acName, pkDir->m_uiHash);

                    // Check if file is directory
                    if (pcFile[25] & 2)
                    {
                        akDir[ucStopDir].m_uiSector = uiSector;
                        akDir[ucStopDir].m_uiSize = uiFileLen;
                        akDir[ucStopDir].m_uiHash = uiHash;
                        ucStopDir++;
                    }
                    else
                    {
                        if (ms_pkFileEntry != NULL)
                        {
                            ms_pkFileEntry[ms_uiFiles].m_uiHash = uiHash;
                            ms_pkFileEntry[ms_uiFiles].m_uiSector = uiSector;
                            ms_pkFileEntry[ms_uiFiles].m_uiSize = uiFileLen;
                        }

                        ms_uiFiles++;
                    }
                }
            }
        }
        
        ucCurrentDir++;

    } while (ucCurrentDir != ucStopDir);

    NiPS2Allocator::GetAllocator()->Free(pcBuf);

    return true;
}

//---------------------------------------------------------------------------
void NiFile::_SDMInit()
{
    ms_pkFileEntry = NULL;
}

//---------------------------------------------------------------------------
void NiFile::_SDMShutdown()
{
    delete[] ms_pkFileEntry;
}
