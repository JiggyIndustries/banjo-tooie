#ifndef __CORE2_1EEBA50_H__
#define __CORE2_1EEBA50_H__

#include "common.h"
#include "ba/playerstate.h"
#include "core1/1E2B200.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECE0B0.h"
#include "core2/1EE92B0.h"
#include "core2/1EE9AB0.h"

typedef struct nc_ba_unknown_30_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ f32 unk4[3];
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18[3];
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28[3];
} NcBaUnknown30;

s32 func_80112160();
f32 func_80112168(PlayerState*, f32[3]);
void func_801121B8(PlayerState* arg0, f32* arg1);
void func_801121D8(PlayerState*, f32[3]);
void func_80112204(PlayerState*, f32[3]);
void func_80112250(PlayerState*, f32[3]);
void func_80112354(PlayerState*, f32[3]);
void func_80112398(PlayerState*);
void func_801123D4(PlayerState*);
void func_801124D0(PlayerState* arg0, s32 arg1);
s32 func_80112518(PlayerState*);
void func_80112524(PlayerState*, f32[3]);
void func_80112550(PlayerState*, f32[3]);
void func_80112570(PlayerState*, f32[3], f32);


#endif // __CORE2_1EEBA50_H__
