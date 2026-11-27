#include "gl/crc.h"

void func_80800000_glcrc(void* start, void* end, u32 checksum[2])
{
    u8* p;
    u32 shift = 0;
    u64 seed = 0x8F809F473108B3C1;
    u32 crc1 = 0;
    u32 crc2 = 0;
    s32 tmp;

    for (p = start; (void*)p < end; p++) {
        seed += *p << (shift & 15);
        tmp = rand64_next(&seed);
        shift += 7;
        crc1 ^= tmp;
    }

    for (p = (u8*)end - 1; (void*)p >= start; p--) {
        seed += *p << (shift & 15);
        tmp = rand64_next(&seed);
        shift += 3;
        crc2 ^= tmp;
    }

    checksum[0] = crc1;
    checksum[1] = crc2;
}

// Computes a save block's checksum into its last 8 bytes and returns the first word.
u32 glcrc_entrypoint_0(u8* data, s32 size)
{
    u32* stored = (u32*)(data + size - 8);

    func_80800000_glcrc(data, stored, stored);
    return stored[0];
}

s32 glcrc_entrypoint_1(u8* data, s32 size)
{
    u32 crc[2];
    u32* stored;

    stored = (u32*)(data + size - 8);
    func_80800000_glcrc(data, stored, crc);
    return (stored[0] != crc[0] || stored[1] != crc[1]) ? 0x6E382 : 0;
}
