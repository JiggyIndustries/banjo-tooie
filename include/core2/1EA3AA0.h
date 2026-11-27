#ifndef __CORE2_1EA3AA0_H__
#define __CORE2_1EA3AA0_H__

#include <ultra64.h>
#include "core1/mlmtx.h"
#include "core1/1E2B200.h"
#include "core1/heap.h"
#include "core1/mlmtx.h"
#include "core2/1EB2C90.h"
#include "core2/1EC8070.h"
#include "core2/1EB2EF0.h"
#include "core2/1ECBCC0.h"

typedef struct View {
    /* 0x000 */ f32 position[3];
    /* 0x00C */ f32 lookVector[3];
    /* 0x018 */ f32 rotation[3];
    /* 0x024 */ f32 frustumPlanes[4][4];
    /* 0x064 */ MtxF matrix;
    /* 0x0A4 */ MtxF unkA4; // World-to-camera rotation matrix.
    /* 0x0E4 */ f32 fovy;
    /* 0x0E8 */ f32 aspect;
    /* 0x0EC */ f32 near;
    /* 0x0F0 */ f32 far;
    /* 0x0F4 */ f32 cot;
    /* 0x0F8 */ f32 unkF8[3]; // Left plane normal in view space; the right plane is its x mirror.
    /* 0x104 */ f32 unk104[3]; // Top plane normal in view space; the bottom plane is its y mirror.
    /* 0x110 */ f32 unk110[3]; // Bottom ray in view space.
    /* 0x11C */ f32 unk11C[3]; // Top-right corner ray in view space, normalized.
    /* 0x128 */ f32 unk128[5][3]; // World-space rays: bottom-left, top-right, bottom, top-left, bottom-right.
    /* 0x164 */ f32 unk164; // World scale?
} View;

// func_800CA1B0
// func_800CA218
// func_800CA2A8
void func_800CA314(View *, View *);
View* view_new(void);
void view_free(View *);
View *view_defrag(View *);
void view_moveAlongZAxis(View*, f32);
void view_adjustPointDistance(View*, f32[3], f32);
void view_reset(View*);
void view_setAspectRatio(View*, f32);
void view_setFOVy(View*, f32);
void view_setPosition_vec3f(View *, f32*);
void view_setPosition_vec3w(View *, s32*);
void view_setPosition_f3(View*, f32, f32, f32);
void view_setPositionAndRotation(View*, f32[3], f32[3]);
void view_setRotation_vec3f(View*, f32[3]);
void view_setRotation_f3(View*, f32, f32, f32);
void view_setNearAndFar(View*, f32, f32);
void view_getNearAndFar(View*, f32*, f32*);
f32 func_800CA6E8(View*);
void func_800CA6F0(View*, f32);
f32 view_getAspectRatio(View*);
f32 func_800CA704(View*, f32[3], f32[3]);
void view_getLookVector(View*, f32[3]);
// view_getDistance
// view_getFOVy
f32 func_800CA79C(View*);
MtxF* view_getMatrix(View*);
MtxF* func_800CA7AC(View*);
f32 view_getNear(View*);
// func_800CA7BC
void view_getPosition_vec3f(View*, f32[3]);
void view_getPosition_vec3w(View*, s32[3]);
void view_getPositionAndRotation(View*, f32[3], f32[3]);
// view_getPositionAndLookVector
void view_getPosition_vec3s(View*, s16[3]);
void view_getRotation_vec3f(View*, f32[3]);
void view_getRotation_f3(View*, f32*, f32*, f32*);
f32 view_getYaw(View*);
s32 view_isBoundingBoxInFrustum(View*, f32[3], f32[3]);
s32 view_isBoundingBoxInFrustum_vec3s(View*, s16[3], s16[3]);
s32 func_800CACEC(View*, f32[3], f32);
s32 view_isPointInFrustum_3f(View*, f32, f32, f32);
s32 view_isPointPlane_3f(View*, f32, f32, f32);
f32 view_adjustAngleToRight(View*, f32);
void view_update(View*);
void func_800CB0E8(View*, f32[3], s32);
u16 view_guPerspectiveF(View*, MtxF*);

#endif // __CORE2_1EA3AA0_H__
