#ifndef __CORE2_NC_CAMDISTANCE_H__
#define __CORE2_NC_CAMDISTANCE_H__

#include "common.h"
#include "nc/dyncam.h"
#include "player.h"
#include "core2/ml.h"
#include "core2/nc/dynamicCamera.h"
#include "core2/nc/camlookat.h"

typedef struct nc_ba_unknown_14_s {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
} NcBaUnknown14;

s32 func_80115350(void);
f32 func_80115358(DynCam*, f32);
void func_8011539C(DynCam*, f32, f32, f32);
void func_80115428(DynCam*, f32, f32);
void func_80115444(DynCam*, f32*, f32*);
f32 func_80115460(DynCam*);
f32 func_8011546C(DynCam*);
f32 func_80115478(DynCam*);
void func_80115484(DynCam*, f32*);
void func_801154A4(DynCam*);
void func_80115564(DynCam*);
s32 func_80115580(DynCam*, f32[3]);
f32 func_801155E8(DynCam*);

#endif
