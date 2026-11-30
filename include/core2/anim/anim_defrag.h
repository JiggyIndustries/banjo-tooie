#ifndef __CORE2_ANIM_ANIM_DEFRAG_H__
#define __CORE2_ANIM_ANIM_DEFRAG_H__

#include "common.h"
#include "memory.h"
#include "core1/handle.h"
#include "core1/heap.h"
#include "core1/mlmtx.h"
#include "core2/1E88110.h"
#include "core2/mlquat.h"
#include "core2/anim/bonetransformlist.h"
#include "core2/anim/boneoverride.h"
#include "core2/mlmtxf.h"
#include "core2/nc/camaim.h"
#include "db/skeleton.h"

typedef struct AnimMtxList {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 capacity;
    /* 0x08 */ Unkfunc_800E0960_1* unk8;
    /* 0x0C */ s16 unkC;
    /* 0x10 */ MtxF unk10;
    /* 0x50 */ MtxF data[];
} AnimMtxList;

void animMtxList_setBoneless(AnimMtxList**, DbSkeleton*);
void func_800ADD80(s16, DbSkeleton*);
MtxF* animMtxList_get(AnimMtxList*, s32);
MtxF* func_800ADE50(AnimMtxList*, DbSkeleton*, s32);
void func_800ADEC4(AnimMtxList*, DbSkeleton*, s32, MtxF*);
void animMtxList_free(AnimMtxList*);
AnimMtxList* animMtxList_new(void);
void func_800ADFE0(s16);
s32 func_800AE020(void);
AnimMtxList* func_800AE080(s16);
s32 animMtxList_getLength(AnimMtxList*);
s32 func_800AE0D0(AnimMtxList*);
s32 func_800AE0E8(s16);
s32 func_800AE124(s16);
void animMtxList_setBoned(AnimMtxList**, DbSkeleton*, BoneTransformList*);
void func_800AE1E8(s16, DbSkeleton*, BoneTransformList*);
void func_800AE290(s16, DbSkeleton*, BoneTransformList*);
void func_800AE40C(s16, DbSkeleton*, BoneTransformList*);
void func_800AE598(AnimMtxList*, Mtx**);
AnimMtxList* animMtxList_defrag(AnimMtxList*);
s32 func_800AE630(AnimMtxList*, DbSkeleton*, s32, f32[3]);
Unkfunc_800E0960_1* func_800AE6BC(AnimMtxList*);
void func_800AE6FC(AnimMtxList*, s16);
s32 func_800AE708(AnimMtxList*, DbSkeleton*, AnimMtxList**, DbSkeleton*);

#endif
