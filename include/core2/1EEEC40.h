#ifndef __CORE2_1EEEC40_H__
#define __CORE2_1EEEC40_H__

#include "common.h"
#include "player.h"
#include "core2/1EC8070.h"
#include "core2/1EE9AB0.h"
#include "core2/1EEBA50.h"

typedef struct nc_ba_unknown_14_s {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
} NcBaUnknown14;

s32 func_80115350();
f32 func_80115358(PlayerState*, f32);
void func_8011539C(PlayerState*, f32, f32, f32);
void func_80115428(PlayerState*, f32, f32);
void func_80115444(PlayerState*, f32*, f32*);
f32 func_80115460(PlayerState*);
f32 func_8011546C(PlayerState*);
f32 func_80115478(PlayerState*);
void func_80115484(PlayerState*, f32*);
void func_801154A4(PlayerState*);
void func_80115564(PlayerState*);
s32 func_80115580(PlayerState*, f32[3]);
f32 func_801155E8(PlayerState*);

#endif
