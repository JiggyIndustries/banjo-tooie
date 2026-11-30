#ifndef __CORE2_NC_CAMPITCH_H__
#define __CORE2_NC_CAMPITCH_H__

#include "common.h"
#include "ba/playerstate.h"
#include "nc/dyncam.h"
#include "core1/trig.h"
#include "core2/time.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/float_asm.h"
#include "core2/nc/camlookat.h"
#include "core2/ml.h"
#include "core2/character.h"
#include "core2/nc/dynamicCamera.h"
#include "core2/nc/camaim.h"

typedef struct nc_ba_unknown_3C_s {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ u8 unk12;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ u8 unk1C;
    /* 0x1D */ u8 unk1D;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ u8 pad34[0x4];
} NcBaUnknown3C;

f32 func_80115750(DynCam*, f32);
void func_80115828(DynCam*, f32, f32);
void func_80115858(DynCam*, s32);
void func_80115864(DynCam *, s32);
void func_80115870(DynCam*, f32);
void func_80115A9C(DynCam *);

#endif
