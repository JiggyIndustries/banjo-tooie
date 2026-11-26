#ifndef __CORE2_1EEE680_H__
#define __CORE2_1EEE680_H__

#include "common.h"
#include "ba/playerstate.h"
#include "nc/dyncam.h"
#include "core2/1EEC090.h"

typedef struct nc_ba_unknown_8_s {
    s16 unk0[2];
    s16 unk4[2];
} NcBaUnknown8;

s32 func_80114D90(void);
void func_80114D98(DynCam*, s32);
void func_80114DD8(DynCam*);

#endif
