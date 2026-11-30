#ifndef __CORE2_COLLISION_H__
#define __CORE2_COLLISION_H__

#include "common.h"
#include "core2/map/mapModel.h"
#include "core2/collision/dispatch.h"
#include "core2/spline.h"
#include "core2/ml.h"

struct CollisionTri;
struct IdWater;

struct CollisionTri *func_800FAB50(f32*, f32*, f32*, s32, f32);
struct CollisionTri *func_800FABF4(f32*, f32*, f32*, s32, f32, f32);
void func_800FACA0(f32*, f32, s32);
void func_800FAD68(f32*, f32, f32, s32, s32);
void func_800FAE44(f32*, f32*, f32, f32, s32, s32);
void func_800FAF78(f32*, f32*, f32*, f32*, f32*);
void func_800FB040(f32*, f32*, f32*, f32*, f32*, s32);
struct CollisionTri *func_800FB1B0(f32*, f32*, s32);
f32 func_800FB1EC(struct Unk800C7A68*, f32, f32[3], s32);
struct CollisionTri *func_800FB2AC(f32*, f32);
s32 func_800FB338(f32*, struct CollisionTri *, struct IdWater **, f32*);
s32 func_800FB350(f32*, struct IdWater **, f32*);
struct CollisionTri *func_800FB3C0(f32*, f32*, f32, f32 *, s32, s32);
struct CollisionTri *func_800FB434(f32*, f32*, f32, f32, f32*, s32, s32);
void collisionTri_copy(struct CollisionTri *, struct CollisionTri *);

#endif
