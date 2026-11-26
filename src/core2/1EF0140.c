// A C version of the hand-written asm segment core2/1EF0140.s and its data: a
// 33-bit shift-register random number generator.

#include "common.h"
#include "core2/1EF0140.h"

// The ROM build assembles the asm.
#ifdef NON_MATCHING

// Unreferenced, and declared nowhere in the decomp. func_80116898's argument is the asm's
// a0, a 32-bit value sign-extended to 64 bits before the 64-bit add.
s32 func_80116850(void);
void func_80116898(s32 seed);

// .data: the doubleword the asm reads with ld/sd, then 8 bytes of padding.
u64 D_80124A70 = 0xAB8D9F7781280783;

// One step: bits 0-32 rotate right by one, then two xor-shifts. Only bits 0-32 of the
// state are ever read. Returns the low 32 bits of the new state.
static s32 step(u64* state) {
    u64 s = *state;
    u64 next = ((s << 63) >> 31) | ((s << 31) >> 32);

    next ^= (s << 44) >> 32;
    next ^= (next >> 20) & 0xFFF;
    *state = next;
    return (s32) (u32) next;
}

s32 func_80116850(void) {
    return step(&D_80124A70);
}

void func_80116898(s32 seed) {
    D_80124A70 = (u64) (s64) seed + 1;
}

s32 func_801168AC(u64* seed) {
    return step(seed);
}

#endif
