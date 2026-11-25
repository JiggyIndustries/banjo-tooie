#ifndef __CORE2_1ED4440_H__
#define __CORE2_1ED4440_H__

#include "common.h"
#include "core2/1E97EF0.h"
#include "core2/1EA0210.h"
#include "core2/1EA1270.h"
#include "core2/1EC8070.h"

typedef struct Unk800FB508Tri {
    /* 0x00 */ u16 unk0[3];
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u32 flags;
} Unk800FB508Tri;

s32* func_800FAB50(f32*, f32*, f32*, s32, f32);
s32 func_800FABF4(f32*, f32*, f32*, s32, f32, f32);
void func_800FACA0(f32*, f32, s32);
void func_800FAD68(f32*, f32, f32, s32, s32);
void func_800FAE44(f32*, f32*, f32, f32, s32, s32);
void func_800FAF78(f32*, f32*, f32*, f32*, f32*);
void func_800FB040(f32*, f32*, f32*, f32*, f32*, s32);
s32 func_800FB1B0(f32*, f32*, s32);
f32 func_800FB1EC(struct Unk800C7A68*, f32, f32[3], s32);
s32 func_800FB2AC(f32*, f32);
s32 func_800FB338(f32*, s32, s32*, f32*);
s32 func_800FB350(f32*, s32*, f32*);
s32 func_800FB3C0(f32*, f32*, f32, f32 *, s32, s32);
s32 func_800FB434(f32*, f32*, f32, f32, f32*, s32, s32);
void func_800FB508(Unk800FB508Tri*, Unk800FB508Tri*);

#endif
