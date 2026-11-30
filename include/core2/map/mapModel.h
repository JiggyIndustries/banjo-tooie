#ifndef __CORE2_MAP_MAPMODEL_H__
#define __CORE2_MAP_MAPMODEL_H__

#include "common.h"
#include "core2/rand.h"

#include "core2/rand.h"
#include "core2/vtx/listutils.h"
#include "core2/model/modelbin.h"
#include "core2/collision/dispatch.h"
#include "core2/vec3farray.h"
#include "core2/model/modelRender.h"
#include "core2/viewport.h"
#include "core2/map/gsworld.h"
#include "core2/worldeffect.h"
#include "core2/ml.h"
#include "core2/vpdefrag.h"
#include "memory.h"
#include "db/vpl.h"
#include "gc/mapDll.h"
#include "gc/mapsects.h"
#include "gl/id.h"
#include "id/worldmake.h"
#include "rt/light.h"
#include "vp/module.h"

struct DbZone;
struct GlIdMake;
struct MapSects;
struct ModelBin;

void func_800BE7F8(GraphicsBuffers*, s32);
void func_800BE9B0(void);
void mapModel_opa_draw(GraphicsBuffers*);
void mapModel_xlu_draw(GraphicsBuffers*);
struct GlIdMake *func_800BEA88(s32);
s32 func_800BEAAC(f32[3], f32*);
void func_800BEAF4(void);
struct ModelBin *mapModel_getModelBin(s32);
UNKfunc_800DBEB0_ARG0 *func_800BEC10(void);
u8 *func_800BEC1C(void);
struct DbZone *func_800BEC28(s32);
void mapModel_getCubeBounds(s32*, s32*, s32);
f32 mapModel_getMinY(void);
void func_800BECE0(s32*, s32*);
void func_800BED18(s32*, s32*);
s32 func_800BED70(f32*, f32*, void*, s32, f32);
s32 func_800BEE40(f32*, f32*, f32*, f32);
CollisionTri *mapModel_intersectLine(f32[3], f32[3], f32[3], s32);
CollisionTri *mapModel_intersectMovingSphere(f32*, f32*, f32, f32 *, s32, s32);
int func_800BF3E4(void);
void func_800BF420(void);
void func_800BF444(void);
void func_800BF48C(s32, s32, s32);
void func_800BF4DC(s32, s32);
void func_800BF544(s32, s32, s32);
void func_800BF58C(void);
void func_800BF68C(void);
s32 func_800BF6B8(void);
struct MapSects *func_800BF704(void);
void func_800BF710(void);
void func_800BF744(s32, s32);
void func_800BF774(void);
void func_800BF7E0(void);
void func_800BF8BC(s32);
s32 func_800BF8E4(void);
void func_800BF99C(s32, s32, s32);
s32 func_800BFA1C(f32[3]);
s32 func_800BFAA4(void);
#endif
