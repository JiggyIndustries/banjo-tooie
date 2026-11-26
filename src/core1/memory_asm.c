// A C version of the hand-written asm segment core1/memory_asm.s.
// Both loops are do-whiles over whole 8-byte blocks of size (an unsigned count): with
// size < 8 the asm never meets its end pointer and runs on through memory. Kept.
// Bytes are moved one at a time so the copies are free of alignment and aliasing rules;
// compilers turn the inner loops into single 8-byte moves.

#include "common.h"
#include "memory.h"

// The ROM build assembles the asm.
#ifdef NON_MATCHING

// ld/sd: each 8-byte block is read whole before it is written.
void aligned8_memcpy(void* dst, void* src, int size) {
    u8* d = dst;
    const u8* s = src;
    u8* end = d + (((u32) size >> 3) << 3);
    u8 block[8];
    s32 i;

    do {
        for (i = 0; i < 8; i++) {
            block[i] = s[i];
        }
        for (i = 0; i < 8; i++) {
            d[i] = block[i];
        }
        d += 8;
        s += 8;
    } while (d != end);
}

// Two sw of value per block, in the host's byte order: reading the memory back as u32,
// or as u16 halves for the symmetric patterns the game uses (0x10001, 0x12211221), gives
// what the N64 reads.
void aligned8_memset(void* dst, u32 value, int size) {
    union {
        u32 w;
        u8 b[4];
    } v;
    u8* d = dst;
    u8* end = d + (((u32) size >> 3) << 3);
    s32 i;

    v.w = value;
    do {
        for (i = 0; i < 8; i++) {
            d[i] = v.b[i & 3];
        }
        d += 8;
    } while (d != end);
}

#endif
