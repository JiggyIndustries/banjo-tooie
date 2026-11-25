#ifndef __CORE2_1EDCA30_H__
#define __CORE2_1EDCA30_H__

#include "common.h"
#include "core2/1E875C0.h"
#include "core2/1E8A670.h"
#include "core2/1E8BFE0.h"
#include "core2/1EAF950.h"
#include "core2/1EB2130.h"
#include "core2/1EB5E70.h"
#include "core2/1ED8C80.h"
#include "core2/1ED9D70.h"
#include "su/baddiecustomhits.h"

typedef struct {
    /* 0x00 */ s16 pad[9];
    /* 0x12 */ u16 unk12;
    /* 0x14 */ u32 unk14 : 16;
    /* 0x14 */ u32 unk31 : 15;
    /* 0x14 */ u32 unk0 : 1;
} unkStruct80103CB8;

s32 func_80103140(Actor*, u16, u16);
s32 func_801032B0(Actor*, u16, u16);
void func_80103328(Actor*);
s32 func_8010347C(Unk80132ED0*);
void func_80103508(Actor*);
void func_8010381C(Actor*);
void func_80103930(Actor*);
void func_80103938(Actor*);
void* func_80103964(Unk80132ED0*);
void* func_801039A4(Unk80132ED0*);
ModelBin *func_801039E4(Unk80132ED0*);
void* func_80103AA0(Unk80132ED0*);
s32 func_80103AC0(Actor*);
void* func_80103AE4(Unk80132ED0*);
s32 func_80103B24(Actor*, s32, ModelBin*);
s32 func_80103BBC(Actor*);
s32 func_80103BF0(Actor*, s32, ModelBin*);
s32 func_80103C94(Actor*);
unkStruct80103CB8* func_80103CB8(Actor*, ModelBin *);
void* func_80103CDC(Actor*, void*);
void* func_80103D00(Actor*, void*);
s32 func_80103D24(Actor*);
void func_80103D48(Actor*);
void func_80103D70(Actor*);
void* func_80103D98(Unk80132ED0*);
void func_80103DFC(Actor*, f32*);
f32 func_80103EAC(Actor*);
f32 func_80103EF4(Actor*);
f32 func_80103F38(Actor*, f32*);
f32 func_80103FB8(Actor*);
s32 func_80104004(Actor*, f32*, f32*);
s32 func_801040A8(Actor*);
#endif
