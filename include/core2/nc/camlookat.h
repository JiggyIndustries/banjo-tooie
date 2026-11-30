#ifndef __CORE2_NC_CAMLOOKAT_H__
#define __CORE2_NC_CAMLOOKAT_H__

#include "common.h"
#include "ba/playerstate.h"
#include "nc/dyncam.h"
#include "core1/trig.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/character.h"
#include "core2/nc/camera_nodemanager.h"
#include "core2/nc/dynamicCamera.h"

typedef struct nc_ba_unknown_30_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ f32 unk4[3];
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18[3];
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28[3];
} NcBaUnknown30;

s32 func_80112160(void);
f32 func_80112168(DynCam*, f32[3]);
void func_801121B8(DynCam* arg0, f32* arg1);
void func_801121D8(DynCam*, f32[3]);
void func_80112204(DynCam*, f32[3]);
void func_80112250(DynCam*, f32[3]);
void func_80112354(DynCam*, f32[3]);
void func_80112398(DynCam*);
void func_801123D4(DynCam*);
void func_801124D0(DynCam* arg0, s32 arg1);
s32 func_80112518(DynCam*);
void func_80112524(DynCam*, f32[3]);
f32 func_80112550(DynCam*, f32[3]);
void func_80112570(DynCam*, f32[3], f32);


#endif // __CORE2_NC_CAMLOOKAT_H__
