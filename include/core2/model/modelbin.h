#ifndef __CORE2_MODEL_MODELBIN_H__
#define __CORE2_MODEL_MODELBIN_H__

#include "common.h"
#include "AssetStructs.h"
#include "ba/playerstate.h"
#include "core2/asset.h"

struct CollisionList;
struct DbAnim;
struct DbId;
struct DbMorph;
struct DbTexList;
struct DbVpl;
struct DbZone;
struct VertexList;
struct VolumeSet;

struct DbAnim *func_800B26F0(ModelBin*);
s16 func_800B270C(ModelBin*);
void* func_800B2714(ModelBin*);
struct CollisionList *func_800B2720(ModelBin*);
struct DbId *func_800B274C(ModelBin*);
struct DbMorph *modelbin_getMorph(ModelBin*);
void* func_800B2784(ModelBin*);
void* func_800B27A0(ModelBin*);
void* func_800B27BC(ModelBin*);
f32 func_800B27D8(ModelBin*);
struct DbTexList *func_800B27FC(ModelBin*);
void* func_800B2808(ModelBin*);
struct VolumeSet *func_800B2824(ModelBin*);
struct VertexList *modelbin_getVtxList(ModelBin *);
struct DbZone *func_800B284C(ModelBin*);
struct DbVpl *func_800B2868(ModelBin*);
void func_800A2540(PlayerState*, s32);
s32 func_800A25D0(PlayerState*);

#endif
