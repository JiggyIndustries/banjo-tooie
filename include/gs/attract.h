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
    /* 0x00 */ s16 map;
    /* 0x02 */ s8 exit; // the demo's exit, or -1 to go to the map without one
    /* 0x03 */ u8 unk3; // bit 0: attract sprite 0 at 1.0 s
    /* 0x04 */ u8 transformation;
    /* 0x05 */ u8 unk5;
} GsAttractShot;

typedef struct {
    /* 0x00 */ s16 returnMap; // the map Start leaves the demos for
    /* 0x02 */ u8 returnExit;
    /* 0x03 */ u8 shotCount;
    /* 0x04 */ GsAttractShot* shots;
    /* 0x08 */ u8 unk8; // bit 0: attract sprite 1 or 3 at 6.0 s, bit 1: sprite 2 at 0.5 s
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
