// A C version of the hand-written asm segment core2/float_asm.s: float helpers.

#include "common.h"
#include "core2/float_asm.h"

// The ROM build assembles the asm.
#ifdef NON_MATCHING

// Unreferenced, and declared nowhere in the decomp.
s32 func_800F219C(f32);

typedef union {
    u32 w;
    f32 f;
} AsmF32;

// abs.s
f32 mlAbsF(f32 x) {
    AsmF32 v;

    v.f = x;
    v.w &= 0x7FFFFFFF;
    return v.f;
}

// The sign: +0 for either zero, otherwise 1.0 with x's sign bit (NaN and inf included).
f32 func_800F2108(f32 x) {
    AsmF32 v;
    u32 sign;

    v.f = x;
    sign = v.w & 0x80000000;
    v.w = (v.w == sign) ? 0 : (0x3F800000 | sign);
    return v.f;
}

// Whichever of the two is nearer zero; b on a tie.
f32 func_800F212C(f32 a, f32 b) {
    return (mlAbsF(a) < mlAbsF(b)) ? a : b;
}

// x, or 0 when |x| < threshold.
f32 func_800F214C(f32 x, f32 threshold) {
    return (mlAbsF(x) < threshold) ? 0.0f : x;
}

// Zeroes each of the three floats whose magnitude is below threshold.
void func_800F2168(f32* vec, f32 threshold) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (mlAbsF(vec[i]) < threshold) {
            vec[i] = 0.0f;
        }
    }
}

// isnan
s32 func_800F219C(f32 x) {
    AsmF32 v;

    v.f = x;
    if (((v.w << 1) >> 24) != 0xFF) {
        return 0;
    }
    return (v.w << 9) != 0;
}

// fpclassify: 0 quiet NaN, 1 signaling NaN, 2 +inf, 3 -inf, 4 +normal, 5 -normal,
// 6 +denormal, 7 -denormal, 8 +0, 9 -0.
s32 func_800F21C4(f32 x) {
    AsmF32 v;
    u32 exponent;
    u32 mantissa;
    u32 negative;

    v.f = x;
    exponent = (v.w >> 23) & 0xFF;
    mantissa = v.w & 0x7FFFFF;
    negative = (v.w >> 23) & 0x100;
    if (exponent == 0xFF) {
        if (mantissa == 0) {
            return negative ? 3 : 2;
        }
        return (mantissa & 0x400000) ? 0 : 1;
    }
    if (exponent == 0) {
        if (mantissa == 0) {
            return negative ? 9 : 8;
        }
        return negative ? 7 : 6;
    }
    return negative ? 5 : 4;
}

#endif
