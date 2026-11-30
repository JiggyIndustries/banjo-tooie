#ifndef __CORE2_ANIM_ANIMATIONFILE_H__
#define __CORE2_ANIM_ANIMATIONFILE_H__

#include "common.h"
#include "core2/anim/keyframe.h"

struct BoneTransformList;

typedef struct {
    /* 0x00 */ u16 unk0_15 : 1;
    /* 0x00 */ u16 unk0_14 : 1;
    /* 0x00 */ u16 unk0_13 : 14;
    /* 0x02 */ s16 unk2;
} AnimationFileElementData;

typedef struct AnimationFileElement {
    /* 0x00 */ u16 bone_id : 12;
    /* 0x00 */ u16 unk0_3 : 4;
    /* 0x02 */ s16 data_count;
    /* 0x04 */ AnimationFileElementData data[];
} AnimationFileElement;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 element_count;
    /* 0x06 */ u16 pad6;
    /* 0x08 */ u8 elements[]; // AnimationFileElements, which vary in size
} AnimationFileBin;

void func_800E0050(AnimationFileBin*, f32, s32, f32[3][3]);
void animationfilebin_getBoneTransformList(AnimationFileBin*, f32, s32, struct BoneTransformList *);
void func_800E02F8(AnimationFileBin*, f32, s32, s32, s32, f32*);
f32 func_800E0414(AnimationFileBin*, f32);
s32 func_800E0440(AnimationFileBin*);
s32 func_800E0448(AnimationFileBin*);
s32 func_800E0450(AnimationFileBin*);
s32 animationfilebin_getElementCount(AnimationFileBin*);
f32 func_800E046C(AnimationFileBin*, s32);

#endif // __CORE2_ANIM_ANIMATIONFILE_H__
