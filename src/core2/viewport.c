#include "core2/viewport.h"

// D_8012D500
View *sViewportView;
// D_8012D504
View *sViewportBackupView;
s32 D_8012D508;
MtxF D_8012D510;
u16 D_8012D550;
Mtx* D_8012D554;
Mtx* D_8012D558;



s32 func_800E36D0(s32 min[3], s32 max[3], f32 position[3], f32 direction[3]) {
    f32 corner[3];
    f32 dot_product;
    f32 result;
    s32 ix;
    s32 iy;
    s32 iz;

    result = 0.0f;

    for (ix = 0; ix < 2; ix++) {
        for (iy = 0; iy < 2; iy++) {
            for (iz = 0; iz < 2; iz++) {
                corner[0] = (ix ? min[0] : max[0]) - position[0];
                corner[1] = (iy ? min[1] : max[1]) - position[1];
                corner[2] = (iz ? min[2] : max[2]) - position[2];

                dot_product = (direction[0] * corner[0]) + (direction[1] * corner[1]) + (direction[2] * corner[2]);

                if (result < dot_product) {
                    result = dot_product;
                }
            }
        }
    }

    return (s32)result;
}

// func_800E37E8
void coords_scale(s32 min[3], s32 max[3], s32 ratio) {
    int i;

    for (i = 0; i < 3; i++) {
        min[i] = (min[i] >= 0) ? min[i] / ratio : min[i] / ratio - 1;
        max[i] = (max[i] >= 0) ? max[i] / ratio : max[i] / ratio - 1;
    }
}

// func_800E3900
void viewport_moveAlongZAxis(f32 arg0) {
    view_moveAlongZAxis(sViewportView, arg0);
}

// Returns the distance along the current view's look vector.
f32 func_800E3928(void* arg0, f32* arg1) {
    return func_800CA704(sViewportView, arg0, arg1);
}

// func_800E3958
void viewport_getLookVector(f32* arg0) {
    view_getLookVector(sViewportView, arg0);
}

// func_800E3980
void viewport_getPosition_vec3f(f32* arg0) {
    view_getPosition_vec3f(sViewportView, arg0);
}

// func_800E39A8
void viewport_getPositionAndRotation(f32 arg0[3], f32 arg1[3]) {
    view_getPositionAndRotation(sViewportView, arg0, arg1);
}

// func_800E39D8
void viewport_setPositionAndRotation(f32 arg0[3], f32 arg1[3]) {
    view_setPositionAndRotation(sViewportView, arg0, arg1);
}

// func_800E3A08
void viewport_getPosition_vec3w(s32* arg0)
{
    view_getPosition_vec3w(sViewportView, arg0);
}

// func_800E3A30
void viewport_getPosition_vec3s(s16* arg0) {
    view_getPosition_vec3s(sViewportView, arg0);
}

// func_800E3A58
void viewport_getRotation_vec3f(f32 *arg0) {
    view_getRotation_vec3f(sViewportView, arg0);
}

// func_800E3A80
f32 viewport_getYaw(void) {
    return view_getYaw(sViewportView);
}

// func_800E3AA4
s32 ml_getViewportYawWithOffset(f32 x) {
    f32 val = (s32)(viewport_getYaw() - x);

    while (val < 0)
        val += 360;

    while (val >= 360)
        val -= 360;

    return val;
}

// func_800E3B50
void viewport_getRotation_f3(f32* arg0, f32* arg1, f32* arg2) {
    view_getRotation_f3(sViewportView, arg0, arg1, arg2);
}

// func_800E3B88
void viewport_reset(void) {
    view_reset(sViewportView);
}

// func_800E3BAC
void viewport_setPosition_vec3f(f32 arg0[3]) {
    view_setPosition_vec3f(sViewportView, arg0);
}

// func_800E3BD4
void viewport_setPosition_vec3w(s32* arg0) {
    view_setPosition_vec3w(sViewportView, arg0);
}

// func_800E3BFC
void viewport_setPosition_f3(f32 arg0, f32 arg1, f32 arg2) {
    view_setPosition_f3(sViewportView, arg0, arg1, arg2);
}

// func_800E3C30
void viewport_setRotation_vec3f(f32 arg0[3]) {
    view_setRotation_vec3f(sViewportView, arg0);
}

// func_800E3C58
void viewport_setRotation_f3(f32 arg0, f32 arg1, f32 arg2) {
    view_setRotation_f3(sViewportView, arg0, arg1, arg2);
}

// func_800E3C8C
void viewport_setNearAndFar(f32 arg0, f32 arg1) {
    view_setNearAndFar(sViewportView, arg0, arg1);
}

// func_800E3CB8
void viewport_getNearAndFar(f32* arg0, f32* arg1) {
    view_getNearAndFar(sViewportView, arg0, arg1);
}

// func_800E3CE8
void viewport_update(void) {
    view_update(sViewportView);
}

// func_800E3D0C
s32 viewport_isBoundingBoxInFrustum(f32 arg0[3], f32 arg1[3]) {
    s32 ret;
    s32 i;
    f32 min[3];
    f32 max[3];
    f32 tmp;

    ret = view_isBoundingBoxInFrustum(sViewportView, arg0, arg1);
    if (func_800BCC58() && !ret) {
        func_800BCC28(min, arg0);
        func_800BCC28(max, arg1);
        for (i = 0; i < 3; i++) {
            if (max[i] < min[i]) {
                tmp = min[i];
                min[i] = max[i];
                max[i] = tmp;
            }
        }
        ret = view_isBoundingBoxInFrustum(sViewportView, min, max);
    }
    return ret;
}

// func_800E3DC0
s32 viewport_isBoundingBoxInFrustum_vec3s(s16 arg0[3], s16 arg1[3]) {
    s32 ret;
    s32 i;
    f32 min[3];
    f32 max[3];
    f32 tmp;

    ret = view_isBoundingBoxInFrustum_vec3s(sViewportView, arg0, arg1);
    if (func_800BCC58() && !ret) {
        ml_vec3s_to_vec3f(min, arg0);
        ml_vec3s_to_vec3f(max, arg1);
        func_800BCC28(min, min);
        func_800BCC28(max, max);
        for (i = 0; i < 3; i++) {
            if (max[i] < min[i]) {
                tmp = min[i];
                min[i] = max[i];
                max[i] = tmp;
            }
        }
        ret = view_isBoundingBoxInFrustum(sViewportView, min, max);
    }
    return ret;
}

// Returns TRUE unless the sphere lies wholly outside a side plane; retries mirrored when a reflection is active.
s32 func_800E3E8C(f32 arg0[3], f32 arg1) {
    s32 ret;
    f32 dst[3];

    ret = func_800CACEC(sViewportView, arg0, arg1);
    if (func_800BCC58() && !ret) {
        func_800BCC28(dst, arg0);
        ret = func_800CACEC(sViewportView, dst, arg1);
    }
    return ret;
}

// BK: viewport_isPointOutsideFrustum_3f
// func_800E3EFC
s32 viewport_isPointInFrustum_3f(f32 x, f32 y, f32 z) {
    s32 ret;
    f32 dst[3];
    f32 src[3];

    ret = view_isPointInFrustum_3f(sViewportView, x, y, z);
    if (func_800BCC58() && !ret) {
        ml_vec3f_assign_value(src, x, y, z);
        func_800BCC28(dst, src);
        ret = view_isPointInFrustum_3f(sViewportView, dst[0], dst[1], dst[2]);
    }
    return ret;
}

// Returns TRUE below the top plane.
// func_800E3F8C
s32 viewport_isPointPlane_3f(f32 x, f32 y, f32 z) {
    s32 ret;
    f32 dst[3];
    f32 src[3];

    ret = view_isPointPlane_3f(sViewportView, x, y, z);
    if (func_800BCC58() && !ret) {
        ml_vec3f_assign_value(src, x, y, z);
        func_800BCC28(dst, src);
        ret = view_isPointPlane_3f(sViewportView, dst[0], dst[1], dst[2]);
    }
    return ret;
}

// func_800E401C
MtxF* viewport_getMatrix(void) {
    return view_getMatrix(sViewportView);
}

// Returns the current view's world-to-camera rotation matrix.
MtxF* func_800E4040(void) {
    return func_800CA7AC(sViewportView);
}

// func_800E4064
f32 viewport_getAspectRatio(void) {
    return view_getAspectRatio(sViewportView);
}

// func_800E4088
f32 viewport_getNear(void) {
    return view_getNear(sViewportView);
}

// func_800E40AC
f32 viewport_adjustAngleToRight(s32 arg0, f32 arg1) {
    return view_adjustAngleToRight(sViewportView, arg1);
}

// func_800E40DC
f32 viewport_transformCoordinate(f32 arg0, f32 arg1, f32* arg2, f32* arg3) {
    f32 sp1C[3];

    view_getRotation_vec3f(sViewportView, arg3);
    ml_vec3f_assign_value(sp1C, arg0, arg1, 200.0f);
    func_800C4E58(func_800A89F8(), sp1C, arg2);
    return 1.0f;
}

// Projects a world point to screen x, y; FALSE when it is behind the camera or off screen.
int func_800E4140(f32 *arg0, f32 *arg1) {
    int temp_t6;
    s32 sp20;

    temp_t6 = func_800C4C34(func_800A89F8(), arg0, arg1, &sp20);
    return temp_t6 && sp20;
}

// Projects a world point to screen x, y and reports whether it is in front of the camera.
void func_800E4190(f32 *arg0, f32 *arg1, s32* arg2) {
    func_800C4C34(func_800A89F8(), arg0, arg1, arg2);
}

// func_800E41CC
void viewport_backupState(void) {
    sViewportBackupView = view_new();
    func_800CA314(sViewportBackupView, sViewportView);
}

// func_800E4208
void viewport_restoreState(void) {
    func_800CA314(sViewportView, sViewportBackupView);
    view_free(sViewportBackupView);
    sViewportBackupView = NULL;
}

// func_800E4244
void viewport_adjustPointDistance(f32* arg0, f32 arg1) {
    view_adjustPointDistance(sViewportView, arg0, arg1);
}

// func_800E4278
void viewport_init(void) {
    sViewportView = sViewportBackupView = NULL;
}

// func_800E4290
void viewport_free(void) {
    sViewportView = sViewportBackupView = NULL;
}

// func_800E42A8
View *viewport_getView(void) {
    return sViewportView;
}

// func_800E42B4
void viewport_setView(View *arg0) {
    sViewportView = arg0;
}

// Returns the current view's world scale?
f32 func_800E42C0(void) {
    return func_800CA6E8(sViewportView);
}

void func_800E42E4(s32 arg0) {
    D_8012D508 = arg0;
}

/**
 * @brief Builds an orthographic projection matrix and an identity model matrix and loads them.
 * 
 * @param arg0 The graphics context to apply the matrices to.
 * @param use_widescreen Determines whether to adjust the resulting matrix for anamorphic widescreen if widescreen is enabled.
 */
// func_800E42F0
void viewport_setRenderOrthoMatrix(GraphicsBuffers* arg0, s32 use_widescreen) {
    Gfx* cur_gfx;
    Mtx* cur_mtx;
    cur_gfx = arg0->gfx;
    cur_mtx = arg0->mtx;

    // Build the orthographic matrix.
    // Determine the matrix's left and right coordinates based on whether widescreen should be used and is enabled.
    if (use_widescreen && widescreen_enabled) {
        // Approximately 16:9 aspect ratio (truncated to an integer).
        guOrtho(cur_mtx,
            -(s32)(SCREEN_WIDTH * 2 * WIDESCREEN_ADJUSTMENT), (s32)(SCREEN_WIDTH * 2 * WIDESCREEN_ADJUSTMENT),
            -SCREEN_HEIGHT * 2, SCREEN_HEIGHT * 2,
            -50.0f, 50.0f,
            1.0f);
    } else {
        // 4:3 aspect ratio.
        guOrtho(cur_mtx,
            -SCREEN_WIDTH * 2, SCREEN_WIDTH * 2,
            -SCREEN_HEIGHT * 2, SCREEN_HEIGHT * 2,
            -50.0f, 50.0f,
            1.0f);
    }

    // Load the created ortho matrix.
    gSPMatrix(cur_gfx++, OS_K0_TO_PHYSICAL(cur_mtx++), G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);

    // Record the ortho matrix that was created.
    D_8012D554 = cur_mtx - 1;

    // Create an identity matrix and load it into the model stack.
    guMtxIdent(cur_mtx);
    gSPMatrix(cur_gfx++, OS_K0_TO_PHYSICAL(cur_mtx++), G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);

    // Update the graphics context with the final displaylist and matrix pointers.
    arg0->gfx = cur_gfx;
    arg0->mtx = cur_mtx;
}

/**
 * @brief Applies an inverse translation and scale to the provided matrix and loads the result into the matrix stack.
 * 
 * @param base_matrix The matrix to apply the inverse translation and scale to.
 * @param translation The translation that will be inverted and applied.
 * @param scale The scale that will be inveterd and applied.
 */
void func_800E443C(MtxF* base_matrix, f32* translation, f32 scale) {
    f32 inv_scale;
    MtxF mat;

    // Load the provided matrix into the matrix stack.
    mlMtxSet(base_matrix);

    // sViewportView is the current view; func_800CA7AC returns its world-to-camera rotation.
    // Multiplies that matrix into the stack.
    func_80018C50(func_800CA7AC(sViewportView));
    
    // Build a translate and scale matrix with the inverse of the provided translation and scale values.
    inv_scale = 1.0f / scale;
    
    // Fill in matrix diagonals (scale).
    mat.m[0][0] = mat.m[1][1] = mat.m[2][2] = inv_scale;
    // Fill in zeroes for the rest of the matrix.
    mat.m[0][1] = mat.m[0][2] = mat.m[0][3] = mat.m[1][0] = mat.m[1][2] = mat.m[1][3] = mat.m[2][0] = mat.m[2][1] = mat.m[2][3] = 0.0f;
    // Fill out bottom row (translation) with the inverse scale applied.
    mat.m[3][0] = -translation[0] * inv_scale;
    mat.m[3][1] = -translation[1] * inv_scale;
    mat.m[3][2] = -translation[2] * inv_scale;
    mat.m[3][3] = 1.0f;
    
    // Multiply the scale and translation matrix into the matrix stack.
    func_80018C50(&mat);
}

/**
 * @brief Builds a perspective view-projection (viewproj) matrix and an identity model matrix and loads them.
 * 
 * @param arg0 The graphics context to apply the matrices to.
 */
// func_800E44FC
void viewport_setRenderPerspectiveMatrix(GraphicsBuffers* arg0) {
    u16 persp_norm;
    MtxF proj;
    f32 translation[3];

    // The terms "model" and "viewproj" are used to refer to the G_MTX_MODELVIEW and G_MTX_PROJECTION matrices respectively,
    // since that corresponds to how they're actually used here.
    // While the names don't match the gbi.h names, the original naming used by SGI was a mistake.
    // Placing the view matrix in the G_MTX_MODELVIEW stack results in lighting being dependent on the camera (as seen in Super Mario 64).
    // This game (and most others) place the view matrix as part of the G_MTX_PROJECTION matrix, which results in proper world-space lighting.

    // Get the translation to use for the view matrix.
    view_getPosition_vec3f(sViewportView, translation);

    // Build the projection matrix and load its perspnorm value.
    persp_norm = view_guPerspectiveF(sViewportView, &proj);
    gSPPerspNormalize(arg0->gfx++, persp_norm);

    // Build the viewproj matrix from the projection matrix, translation, and world scale.
    func_800E443C(&proj, translation, func_800CA6E8(sViewportView));

    // Check if the current matrix is out of the range that can fit in a fixed-point matrix.
    if (func_80018BC4()) {
        // If so, recreate the matrix but with half the scale.
        func_800E443C(&proj, translation, 2.0f * func_800CA6E8(sViewportView));
    }

    // Convert the matrix stack into fixed point and load it as the viewproj matrix.
    mlMtxApply(arg0->mtx);
    gSPMatrix(arg0->gfx++, OS_K0_TO_PHYSICAL(arg0->mtx++), G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);

    // Record the viewproj matrix that was created.
    D_8012D558 = arg0->mtx - 1;

    // Create an identity matrix and load it into the model stack.
    guMtxIdent(arg0->mtx);
    gSPMatrix(arg0->gfx++, OS_K0_TO_PHYSICAL(arg0->mtx++), G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
}

void func_800E4628(void) {
    D_8012D558 = D_8012D554 = NULL;
}

void func_800E4640(Gfx** gfx) {
    if (D_8012D508 != 0) {
        gSPDisplayList((*gfx)++, 0x08000000);
        return;
    }
    gSPMatrix((*gfx)++, OS_K0_TO_PHYSICAL(D_8012D558), G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
}

void func_800E46A4(f32 out[4], f32 in[4]) {
    func_800F2D34(&D_8012D510, out, in);
}

u16 func_800E46D4(void) {
    return D_8012D550;
}

void func_800E46E0(Gfx** gfx, Gfx *addr) {
    // TODO figure out what segment 8 is.
    gSPSegment((*gfx)++, 0x08, osVirtualToPhysical(addr));
}
