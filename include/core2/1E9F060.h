#ifndef __CORE2_1E9F060_H__
#define __CORE2_1E9F060_H__

#include "common.h"
#include "core1/1E29B60.h"
#include "core1/heap.h"
#include "core2/1E97EF0.h"
#include "core2/1E9F060.h"
#include "core2/1EA0210.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECB9F0.h"
#include "ba/playerstate.h"
#include "core2/1E83B90.h"
#include "core2/1ED4440.h"

struct CollisionTri;

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s16 unk14;
    /* 0x18 */ struct ModelBin *unk18;
} Unk800C5BE4;

void func_800C5770(void);
void func_800C5778(void);
void func_800C57C0(void);
void func_800C57F0(void);
void func_800C5968(s32, s32, s32, f32);
void func_800C59F0(s32, s32, s32);
BAD_RETURN(s32) func_800C5A10(UNKfunc_800C68A0_ARG0*, s32);
UNKfunc_800C68A0_ARG0* func_800C5A38(void);
void func_800C5B84(UNKfunc_800C68A0_ARG0*);
void func_800C5BA4(UNKfunc_800C68A0_ARG0*);
UNKfunc_800C68A0_ARG0 *func_800C5BC4(UNKfunc_800C68A0_ARG0*);
struct CollisionTri * func_800C5BE4(f32*, f32, f32, u32, Unk800C5BE4*);
struct CollisionTri * func_800C5CC0(f32*, f32, f32, u32, Unk800C5BE4*);
s32 func_800C5E14(UNKfunc_800C68A0_ARG0*);
void func_800C5EB8(UNKfunc_800C68A0_ARG0 *, f32, s32, s32, f32 *, struct ModelBin *, struct CollisionTri *);
void func_800C5F40(UNKfunc_800C68A0_ARG0*, Unk800C5BE4*, struct CollisionTri *);
void func_800C5F8C(UNKfunc_800C68A0_ARG0*);
void func_800C5FCC(UNKfunc_800C68A0_ARG0*, f32, struct CollisionTri *);
void func_800C6038(UNKfunc_800C68A0_ARG0*);
void func_800C6060(UNKfunc_800C68A0_ARG0*);
void func_800C6320(UNKfunc_800C68A0_ARG0*);
void func_800C6420(UNKfunc_800C68A0_ARG0*);
void func_800C65E0(UNKfunc_800C68A0_ARG0*);
s32 func_800C670C(UNKfunc_800C68A0_ARG0*);
f32 func_800C673C(UNKfunc_800C68A0_ARG0*);
s32 func_800C6744(UNKfunc_800C68A0_ARG0*);
s32 func_800C674C(UNKfunc_800C68A0_ARG0*);
void func_800C675C(UNKfunc_800C68A0_ARG0*, f32*);
f32 func_800C6784(UNKfunc_800C68A0_ARG0*);
struct ModelBin *func_800C67C8(UNKfunc_800C68A0_ARG0*);
f32 func_800C67D8(UNKfunc_800C68A0_ARG0*);
s32 func_800C67E0(UNKfunc_800C68A0_ARG0*);
struct CollisionTri *func_800C67E8(UNKfunc_800C68A0_ARG0*);
void func_800C67F8(UNKfunc_800C68A0_ARG0*, u8[2][4]);
void func_800C6840(UNKfunc_800C68A0_ARG0*, f32[3][3]);
void func_800C68A0(UNKfunc_800C68A0_ARG0*, f32);
void func_800C68AC(UNKfunc_800C68A0_ARG0*, f32*);
void func_800C68CC(UNKfunc_800C68A0_ARG0*, s32);
void func_800C68D4(UNKfunc_800C68A0_ARG0*, s32);
void func_800C68DC(UNKfunc_800C68A0_ARG0*);

#endif
