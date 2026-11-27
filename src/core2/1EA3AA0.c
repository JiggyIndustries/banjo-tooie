#include "core2/1EA3AA0.h"
#include "memory.h"

// Rebuilds the left plane normal from the field of view and the aspect ratio.
void func_800CA1B0(View* arg0)
{
    ml_vec3f_assign_value(arg0->unkF8, -1.0f, 0.0f, 0.0f);
    ml_vec3f_yaw_rotate_copy(arg0->unkF8, arg0->unkF8, arg0->fovy * 0.5f * arg0->aspect);
}

// Rebuilds the top and left plane normals for half the field of view.
void func_800CA218(View* arg0, f32 arg1)
{
    ml_vec3f_assign_value(arg0->unk104, 0.0f, 1.0f, 0.0f);
    ml_vec3f_pitch_rotate_copy(arg0->unk104, arg0->unk104, arg1);
    ml_vec3f_assign_value(arg0->unkF8, -1.0f, 0.0f, 0.0f);
    ml_vec3f_yaw_rotate_copy(arg0->unkF8, arg0->unkF8, arg0->aspect * arg1);
}

// Rebuilds the view-space top-right corner ray and bottom ray.
void func_800CA2A8(View* arg0, f32 arg1)
{
    arg0->unk110[0] = 0.0f;
    arg0->unk11C[1] = ml_sin2f_deg(arg1);
    arg0->unk110[1] = -arg0->unk11C[1];
    arg0->unk110[2] = arg0->unk11C[2] = -ml_cachedCos2f();
    arg0->unk11C[0] = arg0->unk11C[1] * arg0->aspect;
    ml_vec3f_normalizeMagnitude(arg0->unk11C);
}

// Copies a whole view.
void func_800CA314(View *arg0, View *arg1)
{
    aligned4_memcpy(arg0, arg1, 0x168);
}

// func_800CA334
View* view_new(void)
{
    View* this;

    this = heap_alloc(sizeof(View));
    view_reset(this);
    return this;
}

// func_800CA364
void view_free(View *arg0) 
{
    heap_free(arg0);
}

// func_800CA384
View *view_defrag(View *arg0) 
{
    return defrag(arg0);
}

// func_800CA3A4
void view_moveAlongZAxis(View* arg0, f32 arg1)
{
    f32 delta[3];

    func_800EF4E4(delta, arg0->rotation[0], arg0->rotation[1], 0.0f, 0.0f, arg1);
    ml_vec3f_add(arg0->position, delta);
}

// func_800CA3F4
void view_adjustPointDistance(View* arg0, f32 arg1[3], f32 arg2)
{
    f32 delta[3];

    ml_getdiff_vec3f(delta, arg0->position, arg1);
    ml_vec3f_set_length(delta, arg2);
    ml_vec3f_add(arg1, delta);
}

// func_800CA440
void view_reset(View* arg0)
{
    f32 half;

    view_setPosition_f3(arg0, 0.0f, 0.0f, 0.0f);
    view_setRotation_f3(arg0, 0.0f, 0.0f, 0.0f);
    view_setNearAndFar(arg0, 1.0f, 10000.0f);
    func_800CA6F0(arg0, 1.0f);
    arg0->fovy = 40.0f;
    half = arg0->fovy * 0.5f;
    arg0->cot = 1.0f / ml_tan_deg(half);
    arg0->aspect = 1.3333334f;
    func_800CA218(arg0, half);
    func_800CA2A8(arg0, half);
    view_update(arg0);
}

// func_800CA510
void view_setAspectRatio(View* arg0, f32 aspect)
{
    arg0->aspect = aspect;
    func_800CA1B0(arg0);
    func_800CA2A8(arg0, arg0->fovy * 0.5f);
}

// func_800CA558
void view_setFOVy(View* arg0, f32 fovy)
{
    f32 half;

    arg0->fovy = fovy;
    half = fovy * 0.5f;
    arg0->cot = 1.0f / ml_tan_deg(half);
    func_800CA218(arg0, half);
    func_800CA2A8(arg0, half);
}

//dupe
// func_800CA5B8
void view_setPosition_vec3f(View *dst, f32* src)
{
    ml_vec3f_copy(dst->position,src);
}

//dupe
// func_800CA5D8
void view_setPosition_vec3w(View *dst, s32* src)
{
    ml_vec3i_to_vec3f(dst->position,src);
}

// func_800CA5F8
void view_setPosition_f3(View* arg0, f32 x, f32 y, f32 z)
{
    ml_vec3f_assign_value(arg0->position, x, y, z);
}

// func_800CA628
void view_setPositionAndRotation(View* arg0, f32 position[3], f32 rotation[3])
{
    s32 i;

    for (i = 0; i < 3; i++) {
        arg0->position[i] = position[i];
        arg0->rotation[i] = rotation[i];
    }
}

// func_800CA668
void view_setRotation_vec3f(View* arg0, f32 rotation[3])
{
    ml_vec3f_copy(arg0->rotation, rotation);
}

// func_800CA688
void view_setRotation_f3(View* arg0, f32 pitch, f32 yaw, f32 roll)
{
    ml_vec3f_assign_value(arg0->rotation, pitch, yaw, roll);
}

// func_800CA6C0
void view_setNearAndFar(View* arg0, f32 near, f32 far)
{
    arg0->near = near;
    arg0->far = far;
}

// func_800CA6D4
void view_getNearAndFar(View* arg0, f32* near, f32* far)
{
    *near = arg0->near;
    *far = arg0->far;
}

// Returns the world scale the view matrix divides by?
f32 func_800CA6E8(View* arg0)
{
    return arg0->unk164;
}

// Sets the world scale?
void func_800CA6F0(View* arg0, f32 arg1)
{
    arg0->unk164 = arg1;
}

// func_800CA6FC
f32 view_getAspectRatio(View* arg0)
{
    return arg0->aspect;
}

// Returns the distance along the look vector and writes the offset from the camera.
f32 func_800CA704(View* arg0, f32 arg1[3], f32 arg2[3])
{
    ml_getdiff_vec3f(arg2, arg1, arg0->position);
    return ml_vec3f_dot_product(arg0->lookVector, arg2);
}

// func_800CA740
void view_getLookVector(View* arg0, f32 dst[3])
{
    ml_vec3f_copy(dst, arg0->lookVector);
}

// func_800CA768
f32 view_getDistance(View* arg0, f32 arg1[3])
{
    return ml_vec3f_distance(arg1, arg0->position);
}

// func_800CA794
f32 view_getFOVy(View* arg0)
{
    return arg0->fovy;
}

// Returns 1/tan(fovy/2).
f32 func_800CA79C(View* arg0)
{
    return arg0->cot;
}

// func_800CA7A4
MtxF* view_getMatrix(View* arg0)
{
    return &arg0->matrix;
}

// Returns the world-to-camera rotation matrix.
MtxF* func_800CA7AC(View* arg0)
{
    return &arg0->unkA4;
}

// func_800CA7B4
f32 view_getNear(View* arg0)
{
    return arg0->near;
}

// Gets the field of view, aspect ratio, near and far.
void func_800CA7BC(View* arg0, f32* fovy, f32* aspect, f32* near, f32* far)
{
    *fovy = arg0->fovy;
    *aspect = arg0->aspect;
    *near = arg0->near;
    *far = arg0->far;
}

// func_800CA7E4
void view_getPosition_vec3f(View* arg0, f32 dst[3])
{
    ml_vec3f_copy(dst, arg0->position);
}

// func_800CA810
void view_getPosition_vec3w(View* arg0, s32 dst[3])
{
    dst[0] = (f32)(s32)(arg0->position[0] * 500.0f) / 500.0f;
    dst[1] = (f32)(s32)(arg0->position[1] * 500.0f) / 500.0f;
    dst[2] = (f32)(s32)(arg0->position[2] * 500.0f) / 500.0f;
}

// func_800CA8B4
void view_getPositionAndRotation(View* arg0, f32 position[3], f32 rotation[3])
{
    s32 i;

    for (i = 0; i < 3; i++) {
        position[i] = arg0->position[i];
        rotation[i] = arg0->rotation[i];
    }
}

// func_800CA8F4
void view_getPositionAndLookVector(View *arg0, f32 position[3], f32 arg2[3])
{
    s32 i;

    for (i = 0; i < 3; i++) {
        position[i] = arg0->position[i];
        arg2[i] = arg0->lookVector[i];
    }
}

// func_800CA934
void view_getPosition_vec3s(View* arg0, s16 dst[3])
{
    dst[0] = (f32)(s32)(arg0->position[0] * 500.0f) / 500.0f;
    dst[1] = (f32)(s32)(arg0->position[1] * 500.0f) / 500.0f;
    dst[2] = (f32)(s32)(arg0->position[2] * 500.0f) / 500.0f;
}

// func_800CA9D8
void view_getRotation_vec3f(View* arg0, f32 dst[3])
{
    ml_vec3f_copy(dst, arg0->rotation);
}

// func_800CAA00
void view_getRotation_f3(View* arg0, f32* pitch, f32* yaw, f32* roll)
{
    *pitch = arg0->rotation[0];
    *yaw = arg0->rotation[1];
    *roll = arg0->rotation[2];
}

// func_800CAA1C
f32 view_getYaw(View* arg0)
{
    return arg0->rotation[1];
}

// func_800CAA24
s32 view_isBoundingBoxInFrustum(View* arg0, f32 arg1[3], f32 arg2[3])
{
    f32* plane;
    f32 x;
    f32 y;
    f32 z;
    s32 i;

    for (i = 0; i < 4; i++) {
        plane = arg0->frustumPlanes[i];
        x = arg0->frustumPlanes[i][0];
        y = arg0->frustumPlanes[i][1];
        z = arg0->frustumPlanes[i][2];
        x *= (x >= 0.0f) ? arg1[0] : arg2[0];
        y *= (y >= 0.0f) ? arg1[1] : arg2[1];
        z *= (z >= 0.0f) ? arg1[2] : arg2[2];
        if (plane[3] + (x + y + z) >= 0.0f) {
            return FALSE;
        }
    }
    return TRUE;
}

// func_800CAB70
s32 view_isBoundingBoxInFrustum_vec3s(View* arg0, s16 arg1[3], s16 arg2[3])
{
    f32* plane;
    f32 x;
    f32 y;
    f32 z;
    s32 i;

    for (i = 0; i < 4; i++) {
        plane = arg0->frustumPlanes[i];
        x = arg0->frustumPlanes[i][0];
        y = arg0->frustumPlanes[i][1];
        z = arg0->frustumPlanes[i][2];
        x *= (x >= 0.0f) ? arg1[0] : arg2[0];
        y *= (y >= 0.0f) ? arg1[1] : arg2[1];
        z *= (z >= 0.0f) ? arg1[2] : arg2[2];
        if (plane[3] + (x + y + z) >= 0.0f) {
            return FALSE;
        }
    }
    return TRUE;
}

// Returns TRUE unless the sphere lies wholly outside one of the four side planes.
s32 func_800CACEC(View* arg0, f32 arg1[3], f32 arg2)
{
    f32 delta[3];
    s32 i;

    delta[0] = arg1[0] - arg0->position[0];
    delta[1] = arg1[1] - arg0->position[1];
    delta[2] = arg1[2] - arg0->position[2];
    for (i = 0; i < 4; i++) {
        if (arg2 <= ml_vec3f_dot_product(delta, arg0->frustumPlanes[i])) {
            return FALSE;
        }
    }
    return TRUE;
}

// BK: viewport_isPointOutsideFrustum_3f
// func_800CAD9C
s32 view_isPointInFrustum_3f(View* arg0, f32 x, f32 y, f32 z)
{
    if ((arg0->frustumPlanes[0][0] * x + arg0->frustumPlanes[0][1] * y + arg0->frustumPlanes[0][2] * z + arg0->frustumPlanes[0][3] <= 0.0f)
        && (arg0->frustumPlanes[1][0] * x + arg0->frustumPlanes[1][1] * y + arg0->frustumPlanes[1][2] * z + arg0->frustumPlanes[1][3] <= 0.0f)
        && (arg0->frustumPlanes[2][0] * x + arg0->frustumPlanes[2][1] * y + arg0->frustumPlanes[2][2] * z + arg0->frustumPlanes[2][3] <= 0.0f)
        && (arg0->frustumPlanes[3][0] * x + arg0->frustumPlanes[3][1] * y + arg0->frustumPlanes[3][2] * z + arg0->frustumPlanes[3][3] <= 0.0f)) {
        return TRUE;
    }
    return FALSE;
}

// Returns TRUE below the top plane.
// func_800CAEA4
s32 view_isPointPlane_3f(View* arg0, f32 x, f32 y, f32 z)
{
    return (arg0->frustumPlanes[2][0] * x + arg0->frustumPlanes[2][1] * y + arg0->frustumPlanes[2][2] * z + arg0->frustumPlanes[2][3]) <= 0.0f;
}

// func_800CAF00
f32 view_adjustAngleToRight(View* arg0, f32 angle)
{
    return ml_normalizeAngle_f(arg0->rotation[1] + angle + 90.0f);
}

// func_800CAF34
void view_update(View* arg0)
{
    f32 sp40[4];
    f32 sp30[4];

    func_800D93A0(sp40, arg0->rotation);
    func_800D965C(sp40, arg0->matrix.m);
    func_800D9624(sp30, sp40);
    func_800D965C(sp30, arg0->unkA4.m);
    mlMtxSet(&arg0->matrix);
    ml_vec3f_assign_value(arg0->lookVector, 0.0f, 0.0f, -1.0f);
    mlMtx_apply_vec3f(arg0->lookVector, arg0->lookVector);
    mlMtx_apply_vec3f(arg0->frustumPlanes[0], arg0->unkF8);
    mlMtx_apply_f3(arg0->frustumPlanes[1], -arg0->unkF8[0], arg0->unkF8[1], arg0->unkF8[2]);
    mlMtx_apply_vec3f(arg0->frustumPlanes[2], arg0->unk104);
    mlMtx_apply_f3(arg0->frustumPlanes[3], arg0->unk104[0], -arg0->unk104[1], arg0->unk104[2]);
    arg0->frustumPlanes[0][3] = -ml_vec3f_dot_product(arg0->position, arg0->frustumPlanes[0]);
    arg0->frustumPlanes[1][3] = -ml_vec3f_dot_product(arg0->position, arg0->frustumPlanes[1]);
    arg0->frustumPlanes[2][3] = -ml_vec3f_dot_product(arg0->position, arg0->frustumPlanes[2]);
    arg0->frustumPlanes[3][3] = -ml_vec3f_dot_product(arg0->position, arg0->frustumPlanes[3]);
    mlMtx_apply_f3(arg0->unk128[0], -arg0->unk11C[0], -arg0->unk11C[1], arg0->unk11C[2]);
    mlMtx_apply_vec3f(arg0->unk128[1], arg0->unk11C);
    mlMtx_apply_vec3f(arg0->unk128[2], arg0->unk110);
    mlMtx_apply_f3(arg0->unk128[3], -arg0->unk11C[0], arg0->unk11C[1], arg0->unk11C[2]);
    mlMtx_apply_f3(arg0->unk128[4], arg0->unk11C[0], -arg0->unk11C[1], arg0->unk11C[2]);
}

// Gets world-space ray index: bottom-left, top-right, bottom, top-left, bottom-right.
void func_800CB0E8(View* arg0, f32 dst[3], s32 index)
{
    ml_vec3f_copy(dst, arg0->unk128[index]);
}

// func_800CB124
u16 view_guPerspectiveF(View* arg0, MtxF* mf)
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
    mf->m[0][0] = arg0->cot / arg0->aspect;
    mf->m[1][1] = arg0->cot;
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
