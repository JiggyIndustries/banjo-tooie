#ifndef __CORE2_1EB93C0_H__
#define __CORE2_1EB93C0_H__

#include "common.h"
#include "memory.h"
#include "core1/1E32FE0.h"
#include "core1/heap.h"
#include "core2/1EB2C90.h"
#include "core2/1EB2EF0.h"
#include "core2/1EC8070.h"

typedef struct {
    /* 0x00 */ f32 unk0[4];
    /* 0x10 */ f32 scale[3];
    /* 0x1C */ f32 unk1C[3];
} BoneTransform;

typedef struct BoneTransformList {
    /* 0x00 */ BoneTransform* ptr;
    /* 0x04 */ s32 count;
} BoneTransformList;

void func_800DFAD0(BoneTransformList*);
void func_800DFB40(BoneTransformList *, s32, f32[4]);
void func_800DFB7C(BoneTransformList*, s32, f32[4], f32[3], f32[3]);
void func_800DFBE0(BoneTransformList *, s32, f32[3]);
void func_800DFC20(BoneTransformList*, s32, f32*);
void func_800DFCC0(s16);
BoneTransformList* func_800DFCE8(s16);
s16 func_800DFD10(void);
void func_800DFD64(BoneTransformList*, BoneTransformList*, BoneTransformList*, f32);
void func_800DFF2C(BoneTransformList*, s32, f32[4]);
void func_800DFF64(BoneTransformList*, s32, f32*);
void func_800DFFA0(BoneTransformList*, s32, f32*);
void func_800DFFDC(BoneTransformList*, s32, f32*);
void func_800E0040(BoneTransformList*);

#endif // __CORE2_1EB93C0_H__
