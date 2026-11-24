#include "core2/1EB2EF0.h"
#define LENGTH_SQ_VEC4F(v) (v[0]*v[0] + v[1]*v[1] + v[2]*v[2] + v[3]*v[3])

//vec4f_copy
void func_800D9600(f32 dst[4], f32 src[4]) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

void func_800D9624(f32 dst[4], f32 src[4]) {
    s32 i;

    for (i = 0; i < 3; i++) {
        dst[i] = -src[i];
    }
    dst[3] = src[3];
}

void func_800D965C(f32 arg0[4], f32 arg1[4][4]) {
    f32 s;
    f32 wx;
    f32 wy;
    f32 wz;
    f32 x;
    f32 y;
    f32 z;
    f32 xx;
    f32 xy;
    f32 xz;
    f32 yy;
    f32 yz;
    f32 zz;

    if ((arg0[0] == 0) && (arg0[1] == 0) && (arg0[2] == 0) && (arg0[3] == 0)) {
    }
    s = 2.0f / LENGTH_SQ_VEC4F(arg0);
    x = arg0[0] * s;
    y = arg0[1] * s;
    z = arg0[2] * s;

    wx = x * arg0[3];
    wy = y * arg0[3];
    wz = z * arg0[3];
    xx = x * arg0[0];
    xy = y * arg0[0];
    xz = z * arg0[0];
    yy = y * arg0[1];
    yz = z * arg0[1];
    zz = z * arg0[2];

    arg1[0][0] = 1.0f - (yy + zz);
    arg1[0][1] = xy + wz;
    arg1[0][2] = xz - wy;

    arg1[1][0] = xy - wz;
    arg1[1][1] = 1.0f - (xx + zz);
    arg1[1][2] = yz + wx;

    arg1[2][0] = xz + wy;
    arg1[2][1] = yz - wx;
    arg1[2][2] = 1.0f - (xx + yy);

    arg1[0][3] = 0.0f;
    arg1[1][3] = 0.0f;
    arg1[2][3] = 0.0f;
    arg1[3][0] = 0.0f;
    arg1[3][1] = 0.0f;
    arg1[3][2] = 0.0f;
    arg1[3][3] = 1.0f;
}

int func_800D97E8(f32 arg0[4], f32 arg1[4]) {
    return (arg0[0] == arg1[0])
        && (arg0[1] == arg1[1])
        && (arg0[2] == arg1[2])
        && (arg0[3] == arg1[3]);
}

void func_800D9888(f32 arg0[4], f32 arg1[4], f32 arg2[4], f32 arg3) {
    f32 dot;
    f32 scale0;
    f32 scale1;
    f32 sinAngle;
    f32 angle;

    dot = (arg1[0] * arg2[0]) + (arg1[1] * arg2[1]) + (arg1[2] * arg2[2]) + (arg1[3] * arg2[3]);
    if (0.00001f < (1.0f + dot)) {
        if (0.00001f < (1.0f - dot)) {
            angle = func_80013A7C(dot);
            sinAngle = func_80013970(angle);
            if (sinAngle != 0.0f) {
                scale0 = func_80013970((1.0f - arg3) * angle) / sinAngle;
                scale1 = func_80013970(arg3 * angle) / sinAngle;
            } else {
                scale0 = 1.0f - arg3;
                scale1 = arg3;
            }
        } else {
            scale0 = 1.0f - arg3;
            scale1 = arg3;
        }
        arg0[0] = scale0 * arg1[0] + scale1 * arg2[0];
        arg0[1] = scale0 * arg1[1] + scale1 * arg2[1];
        arg0[2] = scale0 * arg1[2] + scale1 * arg2[2];
        arg0[3] = scale0 * arg1[3] + scale1 * arg2[3];
    } else {
        arg0[0] = -arg1[1];
        arg0[1] = arg1[0];
        arg0[2] = -arg1[3];
        arg0[3] = arg1[2];

        scale0 = func_80013970((1.0f - arg3) * 90.0f);
        scale1 = func_80013970(arg3 * 90.0f);
        arg0[0] = scale0 * arg1[0] + scale1 * arg0[0];
        arg0[1] = scale0 * arg1[1] + scale1 * arg0[1];
        arg0[2] = scale0 * arg1[2] + scale1 * arg0[2];
    }
}

void func_800D9AD4(f32 arg0[4], f32 arg1[4], f32 arg2[4], f32 arg3) {
    f32 var_f0;
    f32 var_f2;
    f32 sp20[4];

    sp20[0] = arg1[0] - arg2[0];
    sp20[1] = arg1[1] - arg2[1];
    sp20[2] = arg1[2] - arg2[2];
    sp20[3] = arg1[3] - arg2[3];
    var_f0 = LENGTH_SQ_VEC4F(sp20);

    sp20[0] = arg1[0] + arg2[0];
    sp20[1] = arg1[1] + arg2[1];
    sp20[2] = arg1[2] + arg2[2];
    sp20[3] = arg1[3] + arg2[3];
    var_f2 = LENGTH_SQ_VEC4F(sp20);

    if (var_f0 <= var_f2) {
        func_800D9888(arg0, arg1, arg2, arg3);
        return;
    }
    sp20[0] = -arg2[0];
    sp20[1] = -arg2[1];
    sp20[2] = -arg2[2];
    sp20[3] = -arg2[3];
    func_800D9888(arg0, arg1, sp20, arg3);
}

void func_800D9C34(s32 arg0[4]) {
    arg0[0] = 0;
    arg0[1] = 0;
    arg0[2] = 0;
    arg0[3] = 0x3F800000;
}

int func_800D9C4C(f32 arg0[4]) {
    return ((arg0[0] == 0.0f)
        && (arg0[1] == 0.0f)
        && (arg0[2] == 0.0f)
        && (arg0[3] == 1.0f));
}

void func_800D9CE8(f32 arg0[4], f32 arg1[3][3]) {
    f32 s;
    f32 wx;
    f32 wy;
    f32 wz;
    f32 x;
    f32 y;
    f32 z;
    f32 xx;
    f32 xy;
    f32 xz;
    f32 yy;
    f32 yz;
    f32 zz;

    if ((arg0[0] == 0) && (arg0[1] == 0) && (arg0[2] == 0) && (arg0[3] == 0)) {
    }
    s = 2.0f / LENGTH_SQ_VEC4F(arg0);
    x = arg0[0] * s;
    y = arg0[1] * s;
    z = arg0[2] * s;

    wx = x * arg0[3];
    wy = y * arg0[3];
    wz = z * arg0[3];
    xx = x * arg0[0];
    xy = y * arg0[0];
    xz = z * arg0[0];
    yy = y * arg0[1];
    yz = z * arg0[1];
    zz = z * arg0[2];

    arg1[0][0] = 1.0f - (yy + zz);
    arg1[0][1] = xy + wz;
    arg1[0][2] = xz - wy;

    arg1[1][0] = xy - wz;
    arg1[1][1] = 1.0f - (xx + zz);
    arg1[1][2] = yz + wx;

    arg1[2][0] = xz + wy;
    arg1[2][1] = yz - wx;
    arg1[2][2] = 1.0f - (xx + yy);
}
