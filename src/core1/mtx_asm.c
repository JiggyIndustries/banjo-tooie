// A C version of the hand-written asm segment core1/mtx_asm.s.
// The asm sets Status.FR around func_80019AA0 and func_80019BB8 so it can hold the
// matrices in all 32 float registers as singles; C has nothing to do for that.

#include "common.h"
#include "core1/1E2B200.h"
#include "core1/mlmtx.h"

// The ROM build assembles the asm.
#ifdef NON_MATCHING

// Defined in core1/mlmtx.c, which has no header entry for them.
extern MtxF D_8007B4F0[0x1F];
extern MtxF* s_mtx_stack;

// Pushes arg1 * arg0 (row vectors, translation in row 3) onto the matrix stack.
void func_80019AA0(MtxF* arg0, MtxF* arg1) {
    MtxF* dst;
    f32 a[4][3];
    s32 row;
    s32 col;

    dst = ++s_mtx_stack;
    for (row = 0; row < 4; row++) {
        for (col = 0; col < 3; col++) {
            a[row][col] = arg1->m[row][col];
        }
    }
    for (col = 0; col < 3; col++) {
        f32 b0 = arg0->m[0][col];
        f32 b1 = arg0->m[1][col];
        f32 b2 = arg0->m[2][col];
        f32 b3 = arg0->m[3][col];

        dst->m[0][col] = a[0][0] * b0 + a[0][1] * b1 + a[0][2] * b2;
        dst->m[1][col] = a[1][0] * b0 + a[1][1] * b1 + a[1][2] * b2;
        dst->m[2][col] = a[2][0] * b0 + a[2][1] * b1 + a[2][2] * b2;
        dst->m[3][col] = a[3][0] * b0 + a[3][1] * b1 + a[3][2] * b2 + b3;
    }
    dst->m[0][3] = 0.0f;
    dst->m[1][3] = 0.0f;
    dst->m[2][3] = 0.0f;
    dst->m[3][3] = 1.0f;
}

// Replaces the upper 3x3 of the stack's top with arg0 times it; row 3 is left alone.
void func_80019BB8(f32 arg0[3][3]) {
    MtxF* top = s_mtx_stack;
    f32 a[3][3];
    s32 row;
    s32 col;

    for (row = 0; row < 3; row++) {
        for (col = 0; col < 3; col++) {
            a[row][col] = arg0[row][col];
        }
    }
    for (col = 0; col < 3; col++) {
        f32 b0 = top->m[0][col];
        f32 b1 = top->m[1][col];
        f32 b2 = top->m[2][col];

        top->m[0][col] = a[0][0] * b0 + a[0][1] * b1 + a[0][2] * b2;
        top->m[1][col] = a[1][0] * b0 + a[1][1] * b1 + a[1][2] * b2;
        top->m[2][col] = a[2][0] * b0 + a[2][1] * b1 + a[2][2] * b2;
    }
}

void mlMtxTranslate(f32 x, f32 y, f32 z) {
    MtxF* top = s_mtx_stack;
    s32 col;

    for (col = 0; col < 3; col++) {
        top->m[3][col] = top->m[3][col] + top->m[0][col] * x + top->m[1][col] * y + top->m[2][col] * z;
    }
}

// Resets the stack to D_8007B4F0 and makes it the identity.
// func_80019CD4
void mlMtxIdent(void) {
    MtxF* m = D_8007B4F0;
    s32 row;
    s32 col;

    s_mtx_stack = m;
    for (row = 0; row < 4; row++) {
        for (col = 0; col < 4; col++) {
            m->m[row][col] = (row == col) ? 1.0f : 0.0f;
        }
    }
}

void mlMtxScale_xyz(f32 x, f32 y, f32 z) {
    MtxF* top = s_mtx_stack;
    s32 col;

    for (col = 0; col < 3; col++) {
        top->m[0][col] *= x;
        top->m[1][col] *= y;
        top->m[2][col] *= z;
    }
}

// Unreferenced, and declared nowhere in the decomp; the parameters are the asm's (a0,
// then three floats in a1-a3). It writes a rotation matrix from three angles in degrees,
// with column 3 and row 3 zeroed except m[3][3], which it never writes: the asm loads
// 1.0 for it and then returns without storing it.
void func_80019D78(MtxF* arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 c1;
    f32 s1;
    f32 c2;
    f32 s2;
    f32 c3;
    f32 s3;
    f32 c1s3;
    f32 c1c3;
    f32 s1c3;
    f32 s1s3;

    // ml_cosf_deg leaves the sin of the same angle where ml_cachedSinf reads it; the asm takes it
    // from f2 instead, which holds the same value.
    c1 = ml_cosf_deg(arg1);
    s1 = ml_cachedSinf();
    c2 = ml_cosf_deg(arg2);
    s2 = ml_cachedSinf();
    c3 = ml_cosf_deg(arg3);
    s3 = ml_cachedSinf();

    c1s3 = c1 * s3;
    c1c3 = c1 * c3;
    s1c3 = s1 * c3;
    s1s3 = s1 * s3;

    arg0->m[0][0] = c2 * c3;
    arg0->m[0][2] = -s2;
    arg0->m[0][1] = c2 * s3;
    arg0->m[1][0] = s1c3 * s2 - c1s3;
    arg0->m[1][1] = s1s3 * s2 + c1c3;
    arg0->m[1][2] = s1 * c2;
    arg0->m[2][0] = c1c3 * s2 + s1s3;
    arg0->m[2][1] = c1s3 * s2 - s1c3;
    arg0->m[2][2] = c1 * c2;
    arg0->m[0][3] = 0.0f;
    arg0->m[1][3] = 0.0f;
    arg0->m[2][3] = 0.0f;
    arg0->m[3][0] = 0.0f;
    arg0->m[3][1] = 0.0f;
    arg0->m[3][2] = 0.0f;
}

#endif
