#include "core/Crc32Table.h"

Crc32Table::Crc32Table(unsigned int polynomial) {
    for (int i = 0; i < 256; i++) {
        unsigned int crc = i;
        for (int bit = 0; bit < 8; bit++) {
            if (crc & 1) {
                crc = (crc >> 1) ^ polynomial;
            } else {
                crc >>= 1;
            }
        }
        table[i] = crc;
    }
    unsigned char zero[4] = {0, 0, 0, 0};
    unsigned int crc = 0xffffffff;
    for (int k = 0; k < 4; k++) {
        crc = (crc >> 8) ^ table[(zero[k] ^ crc) & 0xff];
    }
    emptyCrc = crc;
}
