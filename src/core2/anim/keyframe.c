// A C version of the hand-written asm segment core2/anim/keyframe.s: sampling an
// animation channel, and storing a bone's transform.
// The keyframes are read through the decomp's struct fields (unk0_13 is the asm's
// & 0x3FFF, unk0_14 its & 0x4000, unk0_15 its & 0x8000, unk0_3 its & 0xF, all on
// big-endian halfwords), so they work however a compiler lays those structs out.

#include "common.h"
#include "core1/trig.h"
#include "core2/anim/bonetransformlist.h"
#include "core2/anim/animationfile.h"
#include "core2/anim/keyframe.h"

// The ROM build assembles the asm.
#ifdef NON_MATCHING

typedef union {
    u32 w;
    f32 f;
} AsmF32;

// abs.s
static f32 asm_abs_s(f32 x) {
    AsmF32 v;

    v.f = x;
    v.w &= 0x7FFFFFFF;
    return v.f;
}

// The channel's value at frame, as keyframe value / 64. arg2 is the loop length: 0
// holds the first/last key outside the keyed range, otherwise the range wraps by it.
// Keys are found by (u32) (s32) frame, compared unsigned, so a negative frame lands
// after the last key. Channels 9 and up are angles: their keys are unwrapped to within
// 180 degrees (0x5A00 in 1/128s) of each other, and the result is put back in range.
f32 func_800E04C0(struct AnimationFileElement* arg0, f32 arg1, s32 arg2) {
    AnimationFileElementData* data = arg0->data;
    s32 last = arg0->data_count - 1;
    u32 frame;
    s32 i1; // the asm's s1: the key at or before frame
    s32 i2; // s2: the key after it
    s32 t1; // their times
    s32 t2;
    s32 tan_in;
    s32 tan_out;
    s32 k0; // the values of the keys before i1, i1, i2 and after i2
    s32 k1;
    s32 k2;
    s32 k3;
    s32 is_angle;
    f32 t;
    f32 value;

    if (last == 0) {
        return (f32) data[0].unk2 * 0.015625f;
    }

    frame = (u32) (s32) arg1;
    t2 = data[0].unk0_13;
    if (frame < (u32) t2) {
        i2 = 0;
        if (arg2 != 0) {
            i1 = last;
            t1 = data[last].unk0_13 - arg2;
        } else {
            i1 = 0;
            t1 = t2;
        }
    } else {
        t1 = data[last].unk0_13;
        if (frame < (u32) t1) {
            i1 = 0;
            i2 = last;
            while ((i2 - i1) >> 1 != 0) {
                s32 mid = i1 + ((i2 - i1) >> 1);

                if (frame < (u32) data[mid].unk0_13) {
                    i2 = mid;
                } else {
                    i1 = mid;
                }
            }
            t1 = data[i1].unk0_13;
            t2 = data[i2].unk0_13;
        } else {
            i1 = last;
            if (arg2 != 0) {
                i2 = 0;
                t2 = data[0].unk0_13 + arg2;
            } else {
                i2 = last;
                t2 = t1;
            }
        }
    }

    t = 1.0f;
    if (!((u32) t2 < frame) && (t2 - t1) != 0) {
        t = (arg1 - (f32) t1) / (f32) (t2 - t1);
    }

    k1 = data[i1].unk2;
    k2 = data[i2].unk2;
    tan_in = data[i1].unk0_14;
    tan_out = data[i2].unk0_15;
    if (tan_in) {
        s32 i0 = i1 - 1;

        if (i0 < 0) {
            i0 = (arg2 == 0) ? 0 : last;
        }
        k0 = data[i0].unk2;
    } else {
        k0 = k1;
    }
    if (tan_out) {
        s32 i3 = i2 + 1;

        if (i3 > last) {
            i3 = (arg2 == 0) ? last : 0;
        }
        k3 = data[i3].unk2;
    } else {
        k3 = k2;
    }

    is_angle = arg0->unk0_3 >= 9;
    if (is_angle) {
        s32 d0 = k1 - k0;
        s32 d1 = k2 - k1;
        s32 d2 = k3 - k2;

        if ((u32) (d0 + 0x5A00) > 0xB400) {
            d0 += (d0 < 0) ? 0xB400 : -0xB400;
        }
        if ((u32) (d1 + 0x5A00) > 0xB400) {
            d1 += (d1 < 0) ? 0xB400 : -0xB400;
        }
        if ((u32) (d2 + 0x5A00) > 0xB400) {
            d2 += (d2 < 0) ? 0xB400 : -0xB400;
        }
        k1 = k0 + d0;
        k2 = k1 + d1;
        k3 = k2 + d2;
    }

    if (tan_in || tan_out) {
        // Catmull-Rom on the raw values, halved by the / 128.
        s32 d = k2 - k1;
        f32 a = (f32) ((k3 - k0) + d - d * 4);
        f32 b = (f32) (k0 * 2 + d * 4 - k1 - k3);
        f32 c = (f32) (k2 - k0);

        value = (((a * t + b) * t + c) * t + (f32) (k1 * 2)) * 0.0078125f;
    } else {
        f32 v1 = (f32) k1 * 0.015625f;
        f32 v2 = (f32) k2 * 0.015625f;

        value = v1 + (v2 - v1) * t;
    }

    if (is_angle) {
        AsmF32 inv360;
        // Whether value was non-negative is decided before the whole turns come off, so
        // -360 comes back as 360.
        s32 was_positive = asm_abs_s(value) == value;

        inv360.w = 0x3B360B61;
        value = value - (f32) (s32) (inv360.f * value) * 360.0f;
        if (!was_positive) {
            value += 360.0f;
        }
    }
    return value;
}

// Stores a bone's transform: arg1[0] (Euler angles, through the same conversion as
// func_800D952C, which the asm repeats inline rather than calls), arg1[1] (scale) and
// arg1[2] (translation). The asm finds the transform at a fixed 8 bytes past arg0, the
// N64 size of the list header, where boneTransformList_new/func_800DFCE8 put the array; that is
// arg0 + 1 here.
void func_800E084C(struct BoneTransformList* arg0, f32 arg1[3][3], s32 arg2) {
    BoneTransform* bone = (BoneTransform*) (arg0 + 1) + arg2;
    f32 hx;
    f32 hy;
    f32 hz;
    f32 cx;
    f32 sx;
    f32 cy;
    f32 sy;
    f32 cz;
    f32 sz;
    f32 cxcy;
    f32 sxcy;
    f32 cxsy;
    f32 sxsy;

    bone->scale[0] = arg1[1][0];
    bone->scale[1] = arg1[1][1];
    bone->scale[2] = arg1[1][2];
    bone->translation[0] = arg1[2][0];
    bone->translation[1] = arg1[2][1];
    bone->translation[2] = arg1[2][2];

    // ml_cosf_deg leaves the sin of the same angle where ml_cachedSinf reads it; the asm takes it
    // from f2, which holds the same value.
    hx = arg1[0][0] * 0.5f;
    hy = arg1[0][1] * 0.5f;
    hz = arg1[0][2] * 0.5f;
    cx = ml_cosf_deg(hx);
    sx = ml_cachedSinf();
    cy = ml_cosf_deg(hy);
    sy = ml_cachedSinf();
    cz = ml_cosf_deg(hz);
    sz = ml_cachedSinf();
    cxcy = cx * cy;
    sxcy = sx * cy;
    cxsy = cx * sy;
    sxsy = sx * sy;
    bone->rotation[0] = sxcy * cz - cxsy * sz;
    bone->rotation[1] = cxsy * cz + sxcy * sz;
    bone->rotation[2] = cxcy * sz - sxsy * cz;
    bone->rotation[3] = cxcy * cz + sxsy * sz;
}

#endif
