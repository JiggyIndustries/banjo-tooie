// A C version of the hand-written asm segment core2/quaternion.s: quaternions,
// stored (x, y, z, w).

#include "common.h"
#include "core1/trig.h"
#include "core2/quaternion.h"

// The ROM build assembles the asm.
#ifdef NON_MATCHING

// Declared only locally in the decomp (core2/anim/boneoverride.c, overlays/ch/newfreezy.c).
void func_800D9470(f32[4], f32[4], f32[4]);
void func_800D952C(f32[4], f32[3]);

// The half-angle sines and cosines both conversions below start from. ml_cosf_deg leaves
// the sin of the same angle where ml_cachedSinf reads it; the asm takes it from f2, which holds
// the same value. All three halves are read before the first call.
typedef struct {
    f32 cxcy;
    f32 sxcy;
    f32 cxsy;
    f32 sxsy;
    f32 cz;
    f32 sz;
} HalfAngles;

static HalfAngles half_angles(f32 rotation[3]) {
    HalfAngles h;
    f32 hx = rotation[0] * 0.5f;
    f32 hy = rotation[1] * 0.5f;
    f32 hz = rotation[2] * 0.5f;
    f32 cx = ml_cosf_deg(hx);
    f32 sx = ml_cachedSinf();
    f32 cy = ml_cosf_deg(hy);
    f32 sy = ml_cachedSinf();

    h.cz = ml_cosf_deg(hz);
    h.sz = ml_cachedSinf();
    h.cxcy = cx * cy;
    h.sxcy = sx * cy;
    h.cxsy = cx * sy;
    h.sxsy = sx * sy;
    return h;
}

// Euler angles in degrees to a quaternion.
void func_800D93A0(f32 arg0[4], f32 arg1[3]) {
    HalfAngles h = half_angles(arg1);

    arg0[0] = h.sxcy * h.cz + h.cxsy * h.sz;
    arg0[1] = h.cxsy * h.cz - h.sxcy * h.sz;
    arg0[2] = h.cxcy * h.sz - h.sxsy * h.cz;
    arg0[3] = h.cxcy * h.cz + h.sxsy * h.sz;
}

// arg0 = arg1 * arg2. Every input is read before the first store, so arg0 may be either.
void func_800D9470(f32 arg0[4], f32 arg1[4], f32 arg2[4]) {
    f32 a0 = arg1[0];
    f32 a1 = arg1[1];
    f32 a2 = arg1[2];
    f32 a3 = arg1[3];
    f32 b0 = arg2[0];
    f32 b1 = arg2[1];
    f32 b2 = arg2[2];
    f32 b3 = arg2[3];

    arg0[0] = a0 * b3 + a1 * b2 - a2 * b1 + a3 * b0;
    arg0[1] = a1 * b3 - a0 * b2 + a2 * b0 + a3 * b1;
    arg0[2] = a0 * b1 - a1 * b0 + a2 * b3 + a3 * b2;
    arg0[3] = a3 * b3 - (a0 * b0 + a1 * b1 + a2 * b2);
}

// func_800D93A0 with the other rotation order: the signs of the x and y terms flip.
void func_800D952C(f32 arg0[4], f32 arg1[3]) {
    HalfAngles h = half_angles(arg1);

    arg0[0] = h.sxcy * h.cz - h.cxsy * h.sz;
    arg0[1] = h.cxsy * h.cz + h.sxcy * h.sz;
    arg0[2] = h.cxcy * h.sz - h.sxsy * h.cz;
    arg0[3] = h.cxcy * h.cz + h.sxsy * h.sz;
}

#endif
