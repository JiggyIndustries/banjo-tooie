#include "core2/1EA3AA0.h"
#include "memory.h"

void func_800CA1B0(Unk800CA334* arg0)
{
    ml_vec3f_assign_value(arg0->unkF8, -1.0f, 0.0f, 0.0f);
    ml_vec3f_yaw_rotate_copy(arg0->unkF8, arg0->unkF8, arg0->fovy * 0.5f * arg0->aspect);
}

void func_800CA218(Unk800CA334* arg0, f32 arg1)
{
    ml_vec3f_assign_value(arg0->unk104, 0.0f, 1.0f, 0.0f);
    ml_vec3f_pitch_rotate_copy(arg0->unk104, arg0->unk104, arg1);
    ml_vec3f_assign_value(arg0->unkF8, -1.0f, 0.0f, 0.0f);
    ml_vec3f_yaw_rotate_copy(arg0->unkF8, arg0->unkF8, arg0->aspect * arg1);
}

void func_800CA2A8(Unk800CA334* arg0, f32 arg1)
{
    arg0->unk110[0] = 0.0f;
    arg0->unk11C[1] = ml_sin2f_deg(arg1);
    arg0->unk110[1] = -arg0->unk11C[1];
    arg0->unk110[2] = arg0->unk11C[2] = -ml_cachedCos2f();
    arg0->unk11C[0] = arg0->unk11C[1] * arg0->aspect;
    ml_vec3f_normalizeMagnitude(arg0->unk11C);
}

void func_800CA314(Unk800CA334 *arg0, Unk800CA334 *arg1)
{
    aligned4_memcpy(arg0, arg1, 0x168);
}

Unk800CA334* func_800CA334(void)
{
    Unk800CA334* this;

    this = heap_alloc(sizeof(Unk800CA334));
    func_800CA440(this);
    return this;
}

void func_800CA364(Unk800CA334 *arg0) 
{
    heap_free(arg0);
}

Unk800CA334 *func_800CA384(Unk800CA334 *arg0) 
{
    return defrag(arg0);
}

void func_800CA3A4(Unk800CA334* arg0, f32 arg1)
{
    f32 delta[3];

    func_800EF4E4(delta, arg0->rotation[0], arg0->rotation[1], 0.0f, 0.0f, arg1);
    ml_vec3f_add(arg0->position, delta);
}

void func_800CA3F4(Unk800CA334* arg0, f32 arg1[3], f32 arg2)
{
    f32 delta[3];

    ml_getdiff_vec3f(delta, arg0->position, arg1);
    ml_vec3f_set_length(delta, arg2);
    ml_vec3f_add(arg1, delta);
}

void func_800CA440(Unk800CA334* arg0)
{
    f32 half;

    func_800CA5F8(arg0, 0.0f, 0.0f, 0.0f);
    func_800CA688(arg0, 0.0f, 0.0f, 0.0f);
    func_800CA6C0(arg0, 1.0f, 10000.0f);
    func_800CA6F0(arg0, 1.0f);
    arg0->fovy = 40.0f;
    half = arg0->fovy * 0.5f;
    arg0->unkF4 = 1.0f / ml_tan_deg(half);
    arg0->aspect = 1.3333334f;
    func_800CA218(arg0, half);
    func_800CA2A8(arg0, half);
    func_800CAF34(arg0);
}

void func_800CA510(Unk800CA334* arg0, f32 aspect)
{
    arg0->aspect = aspect;
    func_800CA1B0(arg0);
    func_800CA2A8(arg0, arg0->fovy * 0.5f);
}

void func_800CA558(Unk800CA334* arg0, f32 fovy)
{
    f32 half;

    arg0->fovy = fovy;
    half = fovy * 0.5f;
    arg0->unkF4 = 1.0f / ml_tan_deg(half);
    func_800CA218(arg0, half);
    func_800CA2A8(arg0, half);
}

//dupe
void func_800CA5B8(Unk800CA334 *dst, f32* src)
{
    ml_vec3f_copy(dst->position,src);
}

//dupe
void func_800CA5D8(Unk800CA334 *dst, s32* src)
{
    ml_vec3i_to_vec3f(dst->position,src);
}

void func_800CA5F8(Unk800CA334* arg0, f32 x, f32 y, f32 z)
{
    ml_vec3f_assign_value(arg0->position, x, y, z);
}

void func_800CA628(Unk800CA334* arg0, f32 position[3], f32 rotation[3])
{
    s32 i;

    for (i = 0; i < 3; i++) {
        arg0->position[i] = position[i];
        arg0->rotation[i] = rotation[i];
    }
}

void func_800CA668(Unk800CA334* arg0, f32 rotation[3])
{
    ml_vec3f_copy(arg0->rotation, rotation);
}

void func_800CA688(Unk800CA334* arg0, f32 pitch, f32 yaw, f32 roll)
{
    ml_vec3f_assign_value(arg0->rotation, pitch, yaw, roll);
}

void func_800CA6C0(Unk800CA334* arg0, f32 near, f32 far)
{
    arg0->near = near;
    arg0->far = far;
}

void func_800CA6D4(Unk800CA334* arg0, f32* near, f32* far)
{
    *near = arg0->near;
    *far = arg0->far;
}

f32 func_800CA6E8(Unk800CA334* arg0)
{
    return arg0->unk164;
}

void func_800CA6F0(Unk800CA334* arg0, f32 arg1)
{
    arg0->unk164 = arg1;
}

f32 func_800CA6FC(Unk800CA334* arg0)
{
    return arg0->aspect;
}

f32 func_800CA704(Unk800CA334* arg0, f32 arg1[3], f32 arg2[3])
{
    ml_getdiff_vec3f(arg2, arg1, arg0->position);
    return ml_vec3f_dot_product(arg0->unkC, arg2);
}

void func_800CA740(Unk800CA334* arg0, f32 dst[3])
{
    ml_vec3f_copy(dst, arg0->unkC);
}

f32 func_800CA768(Unk800CA334* arg0, f32 arg1[3])
{
    return ml_vec3f_distance(arg1, arg0->position);
}

f32 func_800CA794(Unk800CA334* arg0)
{
    return arg0->fovy;
}

f32 func_800CA79C(Unk800CA334* arg0)
{
    return arg0->unkF4;
}

MtxF* func_800CA7A4(Unk800CA334* arg0)
{
    return &arg0->unk64;
}

MtxF* func_800CA7AC(Unk800CA334* arg0)
{
    return &arg0->unkA4;
}

f32 func_800CA7B4(Unk800CA334* arg0)
{
    return arg0->near;
}

void func_800CA7BC(Unk800CA334* arg0, f32* fovy, f32* aspect, f32* near, f32* far)
{
    *fovy = arg0->fovy;
    *aspect = arg0->aspect;
    *near = arg0->near;
    *far = arg0->far;
}

void func_800CA7E4(Unk800CA334* arg0, f32 dst[3])
{
    ml_vec3f_copy(dst, arg0->position);
}

void func_800CA810(Unk800CA334* arg0, s32 dst[3])
{
    dst[0] = (f32)(s32)(arg0->position[0] * 500.0f) / 500.0f;
    dst[1] = (f32)(s32)(arg0->position[1] * 500.0f) / 500.0f;
    dst[2] = (f32)(s32)(arg0->position[2] * 500.0f) / 500.0f;
}

void func_800CA8B4(Unk800CA334* arg0, f32 position[3], f32 rotation[3])
{
    s32 i;

    for (i = 0; i < 3; i++) {
        position[i] = arg0->position[i];
        rotation[i] = arg0->rotation[i];
    }
}

void func_800CA8F4(Unk800CA334 *arg0, f32 position[3], f32 arg2[3])
{
    s32 i;

    for (i = 0; i < 3; i++) {
        position[i] = arg0->position[i];
        arg2[i] = arg0->unkC[i];
    }
}

void func_800CA934(Unk800CA334* arg0, s16 dst[3])
{
    dst[0] = (f32)(s32)(arg0->position[0] * 500.0f) / 500.0f;
    dst[1] = (f32)(s32)(arg0->position[1] * 500.0f) / 500.0f;
    dst[2] = (f32)(s32)(arg0->position[2] * 500.0f) / 500.0f;
}

void func_800CA9D8(Unk800CA334* arg0, f32 dst[3])
{
    ml_vec3f_copy(dst, arg0->rotation);
}

void func_800CAA00(Unk800CA334* arg0, f32* pitch, f32* yaw, f32* roll)
{
    *pitch = arg0->rotation[0];
    *yaw = arg0->rotation[1];
    *roll = arg0->rotation[2];
}

f32 func_800CAA1C(Unk800CA334* arg0)
{
    return arg0->rotation[1];
}

s32 func_800CAA24(Unk800CA334* arg0, f32 arg1[3], f32 arg2[3])
{
    f32* plane;
    f32 x;
    f32 y;
    f32 z;
    s32 i;

    for (i = 0; i < 4; i++) {
        plane = arg0->unk24[i];
        x = arg0->unk24[i][0];
        y = arg0->unk24[i][1];
        z = arg0->unk24[i][2];
        x *= (x >= 0.0f) ? arg1[0] : arg2[0];
        y *= (y >= 0.0f) ? arg1[1] : arg2[1];
        z *= (z >= 0.0f) ? arg1[2] : arg2[2];
        if (plane[3] + (x + y + z) >= 0.0f) {
            return FALSE;
        }
    }
    return TRUE;
}

s32 func_800CAB70(Unk800CA334* arg0, s16 arg1[3], s16 arg2[3])
{
    f32* plane;
    f32 x;
    f32 y;
    f32 z;
    s32 i;

    for (i = 0; i < 4; i++) {
        plane = arg0->unk24[i];
        x = arg0->unk24[i][0];
        y = arg0->unk24[i][1];
        z = arg0->unk24[i][2];
        x *= (x >= 0.0f) ? arg1[0] : arg2[0];
        y *= (y >= 0.0f) ? arg1[1] : arg2[1];
        z *= (z >= 0.0f) ? arg1[2] : arg2[2];
        if (plane[3] + (x + y + z) >= 0.0f) {
            return FALSE;
        }
    }
    return TRUE;
}

s32 func_800CACEC(Unk800CA334* arg0, f32 arg1[3], f32 arg2)
{
    f32 delta[3];
    s32 i;

    delta[0] = arg1[0] - arg0->position[0];
    delta[1] = arg1[1] - arg0->position[1];
    delta[2] = arg1[2] - arg0->position[2];
    for (i = 0; i < 4; i++) {
        if (arg2 <= ml_vec3f_dot_product(delta, arg0->unk24[i])) {
            return FALSE;
        }
    }
    return TRUE;
}

s32 func_800CAD9C(Unk800CA334* arg0, f32 x, f32 y, f32 z)
{
    if ((arg0->unk24[0][0] * x + arg0->unk24[0][1] * y + arg0->unk24[0][2] * z + arg0->unk24[0][3] <= 0.0f)
        && (arg0->unk24[1][0] * x + arg0->unk24[1][1] * y + arg0->unk24[1][2] * z + arg0->unk24[1][3] <= 0.0f)
        && (arg0->unk24[2][0] * x + arg0->unk24[2][1] * y + arg0->unk24[2][2] * z + arg0->unk24[2][3] <= 0.0f)
        && (arg0->unk24[3][0] * x + arg0->unk24[3][1] * y + arg0->unk24[3][2] * z + arg0->unk24[3][3] <= 0.0f)) {
        return TRUE;
    }
    return FALSE;
}

s32 func_800CAEA4(Unk800CA334* arg0, f32 x, f32 y, f32 z)
{
    return (arg0->unk24[2][0] * x + arg0->unk24[2][1] * y + arg0->unk24[2][2] * z + arg0->unk24[2][3]) <= 0.0f;
}

f32 func_800CAF00(Unk800CA334* arg0, f32 angle)
{
    return ml_normalizeAngle_f(arg0->rotation[1] + angle + 90.0f);
}

void func_800CAF34(Unk800CA334* arg0)
{
    f32 sp40[4];
    f32 sp30[4];

    func_800D93A0(sp40, arg0->rotation);
    func_800D965C(sp40, arg0->unk64.m);
    func_800D9624(sp30, sp40);
    func_800D965C(sp30, arg0->unkA4.m);
    mlMtxSet(&arg0->unk64);
    ml_vec3f_assign_value(arg0->unkC, 0.0f, 0.0f, -1.0f);
    func_80019224(arg0->unkC, arg0->unkC);
    func_80019224(arg0->unk24[0], arg0->unkF8);
    mlMtx_apply_f3(arg0->unk24[1], -arg0->unkF8[0], arg0->unkF8[1], arg0->unkF8[2]);
    func_80019224(arg0->unk24[2], arg0->unk104);
    mlMtx_apply_f3(arg0->unk24[3], arg0->unk104[0], -arg0->unk104[1], arg0->unk104[2]);
    arg0->unk24[0][3] = -ml_vec3f_dot_product(arg0->position, arg0->unk24[0]);
    arg0->unk24[1][3] = -ml_vec3f_dot_product(arg0->position, arg0->unk24[1]);
    arg0->unk24[2][3] = -ml_vec3f_dot_product(arg0->position, arg0->unk24[2]);
    arg0->unk24[3][3] = -ml_vec3f_dot_product(arg0->position, arg0->unk24[3]);
    mlMtx_apply_f3(arg0->unk128[0], -arg0->unk11C[0], -arg0->unk11C[1], arg0->unk11C[2]);
    func_80019224(arg0->unk128[1], arg0->unk11C);
    func_80019224(arg0->unk128[2], arg0->unk110);
    mlMtx_apply_f3(arg0->unk128[3], -arg0->unk11C[0], arg0->unk11C[1], arg0->unk11C[2]);
    mlMtx_apply_f3(arg0->unk128[4], arg0->unk11C[0], -arg0->unk11C[1], arg0->unk11C[2]);
}

void func_800CB0E8(Unk800CA334* arg0, f32 dst[3], s32 index)
{
    ml_vec3f_copy(dst, arg0->unk128[index]);
}

u16 func_800CB124(Unk800CA334* arg0, MtxF* mf)
{
    f32 tmp;
    u16 perspNorm;
    f32 near;
    f32 far;
    s32 i;
    s32 j;

    near = arg0->near;
    far = arg0->far;
    if (near < 1.0f) {
        near = 1.0f;
    }
    if (far < (near + 100.0f)) {
        far = near + 100.0f;
    }
    tmp = ((2 * near) * far) / (near - far);
    if (((tmp * 0.5f) > 32767) || ((tmp * 0.5f) < -32767)) {
        tmp = ((tmp * 0.5f) > 32767) ? 32767 : -32767;
        near = ((-(tmp / 0.5f)) * far) / ((2 * far) - (tmp / 0.5f));
    }
    func_800F274C(mf);
    mf->m[0][0] = arg0->unkF4 / arg0->aspect;
    mf->m[1][1] = arg0->unkF4;
    mf->m[2][2] = (near + far) / (near - far);
    mf->m[2][3] = -1.0f;
    mf->m[3][2] = ((2.0f * near) * far) / (near - far);
    mf->m[3][3] = 0.0f;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            mf->m[i][j] *= 0.5f;
        }
    }
    if ((near + far) <= 2.0f) {
        perspNorm = 0xFFFF;
    } else {
        perspNorm = (u16)(131072.0f / (near + far));
        if (perspNorm <= 0) {
            perspNorm = 1;
        }
    }
    return perspNorm;
}
