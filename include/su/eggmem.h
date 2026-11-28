#ifndef __SU_EGGMEM_H__
#define __SU_EGGMEM_H__

#include "common.h"
#include "su/missilehome.h"

typedef struct {
    /* 0x00 */ f32 speed;
    /* 0x04 */ f32 time;
    /* 0x08 */ s32 frame_count;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 unkF;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ MissileHome homing;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ s16 unk2E;
    /* 0x30 */ f32 timer;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ u8 mode;
    /* 0x39 */ u32 hit : 1;
    /* 0x39 */ u32 unk39_6 : 1;
    /* 0x39 */ u32 unk39_5 : 1;
    /* 0x39 */ u32 unk39_4 : 1;
    /* 0x39 */ u32 unk39_3 : 1;
    /* 0x39 */ u32 pad39_0 : 3;
    /* 0x3A */ s16 owner;
    /* 0x3C */ s32 light;
    /* 0x40 */ f32 last_pos[3];
} EggMem;

#endif
