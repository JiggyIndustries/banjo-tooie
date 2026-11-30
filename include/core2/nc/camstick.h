#ifndef __CORE2_NC_CAMSTICK_H__
#define __CORE2_NC_CAMSTICK_H__

#include "common.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "nc/dyncam.h"
#include "core1/trig.h"
#include "ba/yawmode.h"
#include "core2/ml.h"
#include "core2/character.h"
#include "core2/nc/dynamicCamera.h"

typedef struct nc_ba_unknown_4C_s {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
} NcBaUnknown4C;

s32 func_801125B0(void);
void func_801125B8(DynCam*);
void func_801125D8(DynCam*, f32);
f32 func_801125E8(DynCam*);
int func_801125F4(s32);
void func_80112648(DynCam*);
f32 func_80112788(DynCam*);

#endif
