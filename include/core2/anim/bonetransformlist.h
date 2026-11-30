#ifndef __CORE2_ANIM_BONETRANSFORMLIST_H__
#define __CORE2_ANIM_BONETRANSFORMLIST_H__

#include "common.h"
#include "memory.h"
#include "core1/handle.h"
#include "core1/heap.h"
#include "core2/quaternion.h"
#include "core2/mlquat.h"
#include "core2/ml.h"

typedef struct {
    /* 0x00 */ f32 rotation[4]; // quaternion x, y, z, w
    /* 0x10 */ f32 scale[3];
    /* 0x1C */ f32 translation[3];
} BoneTransform;

typedef struct BoneTransformList {
    /* 0x00 */ BoneTransform* ptr;
    /* 0x04 */ s32 count;
} BoneTransformList;

void boneTransformList_reset(BoneTransformList*);
void boneTransformList_getBoneRotation(BoneTransformList *, s32, f32[4]);
void func_800DFB7C(BoneTransformList*, s32, f32[4], f32[3], f32[3]);
void boneTransformList_getBoneScale(BoneTransformList *, s32, f32[3]);
void boneTransformList_getBoneTranslation(BoneTransformList*, s32, f32*);
void func_800DFCC0(s16);
BoneTransformList* func_800DFCE8(s16);
s16 func_800DFD10(void);
void boneTransformList_interpolate(BoneTransformList*, BoneTransformList*, BoneTransformList*, f32);
void boneTransformList_setBoneRotation(BoneTransformList*, s32, f32[4]);
void boneTransformList_setBoneScale(BoneTransformList*, s32, f32*);
void boneTransformList_setBoneTranslation(BoneTransformList*, s32, f32*);
void func_800DFFDC(BoneTransformList*, s32, f32*);
void func_800E0040(BoneTransformList*);

#endif // __CORE2_ANIM_BONETRANSFORMLIST_H__
