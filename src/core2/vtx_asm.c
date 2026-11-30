// A C version of the hand-written asm segment core2/vtx_asm.s and its data:
// transforming normals and vertices, and float matrices to the RSP's fixed point.
// Every loop is a do-while, as in the asm: a count of 0 still does one element (and
// func_80116684, which counts down to exactly 0, then runs on).

#include "common.h"

#include "core2/nc/camaim.h"

// The ROM build assembles the asm.
#ifdef NON_MATCHING

typedef union {
    u32 w;
    f32 f;
} AsmF32;

// .rodata
const AsmF32 D_80126630 = { 0x3C010204 }; // 1/127
const AsmF32 D_80126634 = { 0x3C010204 }; // then 8 bytes of padding

// round.w.s, and cvt.w.s in the mode the game runs in (osInitialize sets the FCSR to
// FPCSR_FS | FPCSR_EV, so RM is round-to-nearest): to nearest, ties to even, whatever
// the host's rounding mode. x - (f32) i is exact.
static s32 asm_round_w_s(f32 x) {
    s32 i = (s32) x;
    f32 d = x - (f32) i;

    if (d > 0.5f || (d == 0.5f && (i & 1))) {
        i++;
    } else if (d < -0.5f || (d == -0.5f && (i & 1))) {
        i--;
    }
    return i;
}

// s8 normals (x, y, z, pad) / 127 through the matrix's 3x3, to floats.
void func_801163B0(s8* arg0, MtxF* arg1, f32* arg2, s32 arg3) {
    f32 m00 = arg1->m[0][0];
    f32 m01 = arg1->m[0][1];
    f32 m02 = arg1->m[0][2];
    f32 m10 = arg1->m[1][0];
    f32 m11 = arg1->m[1][1];
    f32 m12 = arg1->m[1][2];
    f32 m20 = arg1->m[2][0];
    f32 m21 = arg1->m[2][1];
    f32 m22 = arg1->m[2][2];
    f32 k = D_80126630.f;

    do {
        f32 x = (f32) arg0[0] * k;
        f32 y = (f32) arg0[1] * k;
        f32 z = (f32) arg0[2] * k;

        arg2[0] = x * m00 + y * m10 + z * m20;
        arg2[1] = x * m01 + y * m11 + z * m21;
        arg2[2] = x * m02 + y * m12 + z * m22;
        arg0 += 4;
        arg2 += 3;
    } while (--arg3 > 0);
}

// The dot product of each float triple with arg0, written over the triple's first float.
void func_8011649C(f32 arg0[3], f32* arg1, s32 arg2) {
    f32 v0 = arg0[0];
    f32 v1 = arg0[1];
    f32 v2 = arg0[2];

    do {
        arg1[0] = arg1[0] * v0 + arg1[1] * v1 + arg1[2] * v2;
        arg1 += 3;
    } while (--arg2 > 0);
}

// s8 normals / 127 to floats in arg2, and each one's dot product with arg0 in arg3.
void func_801164E0(f32 arg0[3], s8* arg1, f32* arg2, f32* arg3, s32 arg4) {
    f32 v0 = arg0[0];
    f32 v1 = arg0[1];
    f32 v2 = arg0[2];
    f32 k = D_80126634.f;

    do {
        f32 x = (f32) arg1[0] * k;
        f32 y = (f32) arg1[1] * k;
        f32 z = (f32) arg1[2] * k;

        arg2[0] = x;
        arg2[1] = y;
        arg2[2] = z;
        arg3[0] = x * v0 + y * v1 + z * v2;
        arg1 += 4;
        arg2 += 3;
        arg3 += 1;
    } while (--arg4 > 0);
}

// s16 positions through the matrix, rounded back to s16 (sh keeps the low 16 bits).
// Each one is read before it is written, so arg2 may be arg1.
void func_80116568(MtxF* arg0, s16* arg1, s16* arg2, s32 arg3) {
    f32 m00 = arg0->m[0][0];
    f32 m01 = arg0->m[0][1];
    f32 m02 = arg0->m[0][2];
    f32 m10 = arg0->m[1][0];
    f32 m11 = arg0->m[1][1];
    f32 m12 = arg0->m[1][2];
    f32 m20 = arg0->m[2][0];
    f32 m21 = arg0->m[2][1];
    f32 m22 = arg0->m[2][2];
    f32 m30 = arg0->m[3][0];
    f32 m31 = arg0->m[3][1];
    f32 m32 = arg0->m[3][2];

    do {
        f32 x = (f32) arg1[0];
        f32 y = (f32) arg1[1];
        f32 z = (f32) arg1[2];
        f32 tx = x * m00 + m30 + y * m10 + z * m20;
        f32 ty = x * m01 + m31 + y * m11 + z * m21;
        f32 tz = x * m02 + m32 + y * m12 + z * m22;

        arg2[0] = (s16) (u16) asm_round_w_s(tx);
        arg2[1] = (s16) (u16) asm_round_w_s(ty);
        arg2[2] = (s16) (u16) asm_round_w_s(tz);
        arg1 += 3;
        arg2 += 3;
    } while (--arg3 > 0);
}

// guMtxF2L for arg2 matrices, except that column 3 is always written as (0, 0, 0, 1)
// and each value is rounded (cvt.w.s) rather than truncated.
// The N64 Mtx is the integer halves of all 16 entries, then the fraction halves, as
// big-endian halfwords; this writes the same thing as 32-bit words, matching libultra's C
// guMtxF2L.
void func_80116684(MtxF* arg0, Mtx* arg1, s32 arg2) {
    do {
        s32 fix[4][4];
        s32 row;
        s32 col;

        for (row = 0; row < 4; row++) {
            for (col = 0; col < 3; col++) {
                fix[row][col] = asm_round_w_s(65536.0f * arg0->m[row][col]);
            }
            fix[row][3] = (row == 3) ? 0x10000 : 0;
        }
        for (row = 0; row < 4; row++) {
            for (col = 0; col < 4; col += 2) {
                u32 e1 = (u32) fix[row][col];
                u32 e2 = (u32) fix[row][col + 1];
                s32 word = row * 2 + col / 2;

                arg1->m[word / 4][word % 4] = (s32) ((e1 & 0xFFFF0000) | (e2 >> 16));
                arg1->m[2 + word / 4][word % 4] = (s32) ((e1 << 16) | (e2 & 0xFFFF));
            }
        }
        arg0++;
        arg1++;
    } while (--arg2 != 0);
}

#endif
