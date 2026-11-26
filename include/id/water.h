#ifndef __ID_WATER_H__
#define __ID_WATER_H__

#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1EB2840.h"
#include "core2/rand.h"
#include "core2/1ECA640.h"
#include "gl/id.h"

typedef struct IdWater {
    /* 0x00 */ s16 scroll[2];
    /* 0x04 */ f32 time;
    /* 0x08 */ f32 amplitude;
    /* 0x0C */ s16 startY;
    /* 0x0E */ s16 targetY;
    /* 0x10 */ s16 offsetY;
    /* 0x14 */ f32 timer;
    /* 0x18 */ f32 prevTimer;
    /* 0x1C */ f32 duration;
} IdWater;

void _idwater_entrypoint_0(s32, Vtx*, Vtx*, IdWater*);
s32 _idwater_entrypoint_1(IdWater *);
void _idwater_entrypoint_2(void *);
void _idwater_entrypoint_3(IdWater *, s32, GlIdMake *, s32);
void _idwater_entrypoint_4(IdWater *, GlIdMake *, s32);

#endif
