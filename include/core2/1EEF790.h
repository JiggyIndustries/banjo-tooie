#ifndef __CORE2_1EEF790_H__
#define __CORE2_1EEF790_H__

#include <ultra64.h>
#include "ba/playerstate.h"
#include "core1/1E2B200.h"
#include "core2/1EB2840.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECB9F0.h"
#include "core2/1ECBB80.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED68A0.h"
#include "core2/1EE9AB0.h"

typedef struct nc_ba_unknown_4_s {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ u8 unk10;
    /* 0x14 */ f32 unk14[3];
    /* 0x20 */ f32 unk20;
    /* 0x24 */ u8 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ u8 unk2C;
    /* 0x2E */ s16 unk2E;
    /* 0x30 */ u8 pad30[4];
    /* 0x34 */ f32 unk34;
    /* 0x38 */ u8 pad38[4];
    /* 0x3C */ f32 unk3C;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ u8 unk48;
    /* 0x4C */ f32 unk4C;
    /* 0x50 */ f32 unk50[2];
    /* 0x58 */ f32 unk58;
} NcBaUnknown4;

void func_80116024(PlayerState *, f32 *);
void func_8011607C(PlayerState*, s32);
void func_80116088(PlayerState*, f32*);
void func_801160DC(PlayerState *self, f32);
void func_80116120(f32*, f32*, f32*, f32, f32, f32);
void func_80116218(PlayerState*, f32*);
void func_801163A0(PlayerState*, f32);
void func_801163B0(s8*, void*, f32*, s32);
void func_8011649C(f32[3], f32*, s32);
void func_801164E0(f32[3], s8*, f32*, f32*, s32);
void func_80116568(void*, s16*, s16*, s32);
void func_80116684(void*, Mtx*, s32);

#endif // __CORE2_1EEF790_H__
