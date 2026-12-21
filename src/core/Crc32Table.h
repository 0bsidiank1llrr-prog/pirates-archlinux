#ifndef CORE_CRC32TABLE_H
#define CORE_CRC32TABLE_H

// The CRC-32 table the asset names are hashed with.
struct Crc32Table {
    unsigned int table[256];
    unsigned int unused400;
    unsigned int emptyCrc;  // the running CRC of four zero bytes

    explicit Crc32Table(unsigned int polynomial);
};

#endif
