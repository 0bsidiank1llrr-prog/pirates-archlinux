#ifndef CORE_STRINGTABLE_H
#define CORE_STRINGTABLE_H

#include <string>
#include <unordered_map>

#include "core/AssetIndex.h"
#include "core/String.h"
#include "game/GameTypes.h"

// What StringTable::Open and its helpers return.
enum eStringTableError {
    STE_OK = 0,
    STE_NO_PATH = 3,
    STE_OPEN_FAILED = 9,
    STE_NO_MEMORY = 10,
    STE_READ_FAILED = 12,
    STE_BAD_FORMAT = 13,
    STE_BAD_ENCODING = 14,
    STE_BAD_HASH = 15,
    STE_DUPLICATE_HASH = 16,
};

// The UTF-8 translation catalogue, indexed by the game's original 32-bit string hash. Translations are converted
// to the game's CP1251 text representation once when the catalogue is loaded.
class StringTable {
public:
    StringTable();
    ~StringTable();

    virtual void UnusedSlot0(int) {}
    virtual void UnusedSlot1(int) {}
    virtual void UnusedSlot2(int, int) {}

    int Open(const String* path, bool useBlockCache, bool makeCurrent);
    void Close();
    bool Lookup(unsigned int keyHash, String* out);

    AssetStream m_file;
    String m_path;
    std::unordered_map<unsigned int, std::string> m_translations;
};

// Close every string catalogue's file, and reopen it after an asset operation.
void SuspendStringTables();
void ResumeStringTables();

#endif
