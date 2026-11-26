#ifndef __GS_ATTRACT_H__
#define __GS_ATTRACT_H__

#include "common.h"
#include "gfx.h"
#include "core1/1E2D890.h"
#include "core2/1E80A70.h"
#include "core2/1E831D0.h"
#include "core2/1EA1DA0.h"
#include "core2/1EAD060.h"
#include "core2/1EB2840.h"
#include "core2/1ED68A0.h"
#include "ch/attract.h"

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 unk5;
} GsAttractShot;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 shotCount;
    /* 0x04 */ GsAttractShot* shots;
    /* 0x08 */ u8 unk8;
} GsAttractMode;

typedef struct {
    /* 0x00 */ u8 mode;
    /* 0x01 */ u8 shot;
    /* 0x04 */ f32 timer;
} GsAttractState;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ GsAttractState attract;
} Unk8013546C;

void _gsattract_entrypoint_0(void);
void _gsattract_entrypoint_1(void);
void _gsattract_entrypoint_2(Gfx **);
void _gsattract_entrypoint_3(void);
void gsattract_entrypoint_3(void);
void _gsattract_entrypoint_4(void);
void _gsattract_entrypoint_5(s32);

#endif
