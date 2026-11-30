#ifndef __CORE2_ACTORMODEL_H__
#define __CORE2_ACTORMODEL_H__

#include "common.h"
#include "core2/anim/anim_defrag.h"
#include "core2/model/modelbin.h"
#include "core2/asset.h"
#include "core2/collision/polydetect.h"
#include "core2/model/modelRender.h"
#include "core2/actor_array.h"
#include "core2/vtxcache.h"
#include "su/baddiecustomhits.h"

struct VertexList;
struct AnimMtxList;
struct ImageStruct;
struct ModelBin;
struct VolumeSet;

s32 func_80103140(Actor*, u16, u16);
s32 func_801032B0(Actor*, u16, u16);
void func_80103328(Actor*);
struct ModelBin *func_8010347C(Unk80132ED0*);
void actor_setupModel(Actor*);
void actor_freeModel(Actor*);
void func_80103930(Actor*);
void func_80103938(Actor*);
struct ModelBin *func_80103964(Unk80132ED0*);
struct ModelBin *func_801039A4(Unk80132ED0*);
struct ModelBin *actor_getModel(Unk80132ED0*);
struct ModelBin *func_80103AA0(Unk80132ED0*);
s32 func_80103AC0(Actor*);
struct ImageStruct *func_80103AE4(Unk80132ED0*);
struct VertexList *func_80103B24(Actor*, s32, struct ModelBin*);
struct VertexList *func_80103BBC(Actor*);
struct VertexList *func_80103BF0(Actor*, s32, struct ModelBin*);
struct VertexList *func_80103C94(Actor*);
struct VertexList* func_80103CB8(Actor*, struct ModelBin *);
struct VertexList *actor_getCurrentVertexList(Actor*, struct ModelBin *);
struct VertexList *func_80103D00(Actor*, struct ModelBin *);
struct VertexList *func_80103D24(Actor*);
void func_80103D48(Actor*);
s32 func_80103D70(Actor*);
struct VolumeSet *func_80103D98(Unk80132ED0*);
void func_80103DFC(Actor*, f32*);
f32 func_80103EAC(Actor*);
f32 func_80103EF4(Actor*);
f32 func_80103F38(Actor*, f32*);
f32 func_80103FB8(Actor*);
s32 func_80104004(Actor*, f32*, f32*);
struct AnimMtxList *func_801040A8(Actor*);
#endif
