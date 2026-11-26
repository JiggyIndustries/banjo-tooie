#ifndef __CORE2_1EA4CD0_H__
#define __CORE2_1EA4CD0_H__

#include "common.h"
#include "core2/1EC8070.h"
#include "core2/1ED4E30.h"

typedef struct TaxiCallbacks {
    /* 0x0 */ s32 (*unk0)(s32, f32 *, f32 *);
    /* 0x4 */ void (*unk4)(s32, f32 *, f32, s32);
} TaxiCallbacks;

s32 func_800CB3E0(s32);
f32 func_800CB3FC(s32, f32*, s32*);
f32 func_800CB45C(s32, f32*, s32*, s32*);
s32 func_800CB4D0(s32, TaxiCallbacks *(*)(void), s32);
s32 func_800CB518(s32);
void func_800CB534(s32, f32 *, f32);
void func_800CB598(s32, f32 *, f32);
void func_800CB5D4(s32, f32 *, f32);
void func_800CB610(void);
void func_800CB618(void);
void func_800CB698(s32, s32);
void func_800CB6B4(s32, f32*, f32, s32);
void func_800CB70C(s32);
void func_800CB764(s32, f32*, f32, s32, s32);
s32 func_800CB7C4(s32, f32*, f32*);
#endif
