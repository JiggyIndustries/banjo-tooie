#ifndef __CORE2_CUBECOLLISION_H__
#define __CORE2_CUBECOLLISION_H__

#include "common.h"
#include "core2/cubeprop.h"
#include "core2/actor_cubepropsystem.h"
#include "core2/ml.h"
#include "core2/actorlist.h"
#include "su/baddiecustomhits.h"

struct CollisionTri;

void func_800CD230(f32);
struct CollisionTri *func_800CD23C(f32*, f32*, f32*, s32);
struct CollisionTri *func_800CD3A8(f32*, f32*, f32, f32 *, s32, s32);
struct CollisionTri *func_800CD544(f32*, f32, f32*, s32);
Unk80132ED0* func_800CD820(Unk80132ED0*, f32[3], f32[3], f32);
s32 func_800CDBA8(Unk80132ED0*, f32[][3], f32*, s32);
Unk80132ED0* func_800CDFA8(s32, s32*);

#endif
