#ifndef __CORE2_VIEWPORT_H__
#define __CORE2_VIEWPORT_H__

#include "common.h"
#include "core2/view.h"
#include "core2/gameloop.h"
#include "core2/reflection.h"
#include <ultra64.h>
#include <PR/gbi.h>
#include "core1/mlmtx.h"
#include "gfx.h"

void coords_scale(s32[3], s32[3], s32);
void viewport_moveAlongZAxis(f32);
f32 func_800E3928(void*, f32*);
void viewport_getLookVector(f32*);
void viewport_getPosition_vec3f(f32*);
void viewport_getPositionAndRotation(f32[3], f32[3]);
void viewport_setPositionAndRotation(f32[3], f32[3]);
void viewport_getPosition_vec3s(s16*);
f32 viewport_getYaw(void);
s32 ml_getViewportYawWithOffset(f32);
void viewport_getRotation_f3(f32*, f32*, f32*);
void viewport_setPosition_vec3f(f32[3]);
void viewport_setPosition_f3(f32, f32, f32);
void viewport_setRotation_vec3f(f32[3]);
void viewport_setRotation_f3(f32, f32, f32);
void viewport_setNearAndFar(f32, f32);
void viewport_getNearAndFar(f32*, f32*);
void viewport_update(void);
s32 viewport_isBoundingBoxInFrustum(f32[3], f32[3]);
s32 viewport_isBoundingBoxInFrustum_vec3s(s16[3], s16[3]);
s32 func_800E3E8C(f32[3], f32);
s32 viewport_isPointPlane_3f(f32, f32, f32);
MtxF* viewport_getMatrix(void);
f32 viewport_transformCoordinate(f32, f32, f32*, f32*);
int func_800E4140(f32 *, f32 *);
void viewport_backupState(void);
void viewport_restoreState(void);
void viewport_init(void);
void viewport_free(void);
View *viewport_getView(void);
void viewport_setView(View *);
f32 func_800E42C0(void);
void func_800E42E4(s32);
void viewport_setRenderOrthoMatrix(GraphicsBuffers *, s32);
void func_800E443C(MtxF*, f32[3], f32);
void viewport_setRenderPerspectiveMatrix(GraphicsBuffers *);
void func_800E4628(void);
void func_800E4640(Gfx** gfx);
void func_800E46E0(Gfx** gfx, Gfx *addr);

#endif
