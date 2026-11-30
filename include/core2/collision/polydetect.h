#ifndef __CORE2_COLLISION_POLYDETECT_H__
#define __CORE2_COLLISION_POLYDETECT_H__

#include "common.h"
#include "freelist.h"
#include "core1/mlmtx.h"
#include "core2/ml.h"
#include "core2/float_asm.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ Vtx vtx[];
} Unk800D89C8VtxList;

f32 func_800D8840(s32);
void func_800D8870(void);
void func_800D8898(void);
s16 func_800D88F8(void);
void func_800D8954(s16);
s32 func_800D89C8(s16, s32, f32[3], f32[3], f32, f32[3], Unk800D89C8VtxList*, f32[3], f32[3]);
void func_800D8B80(s16, s32, f32[3], f32[3], f32, f32[3], u16[3], Unk800D89C8VtxList*, f32[3]);
s16* func_800D8F40(void);

#endif
