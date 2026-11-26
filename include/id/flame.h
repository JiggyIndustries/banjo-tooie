#ifndef __ID_FLAME_H__
#define __ID_FLAME_H__

#include "common.h"
#include "core1/heap.h"
#include "core2/1EB2840.h"
#include "core2/rand.h"
#include "core2/1ECA640.h"
#include "gl/id.h"
#include "gl/idmake.h"

typedef struct {
    /* 0x00 */ f32 phase;
    /* 0x04 */ f32 speed;
    /* 0x08 */ s16 scroll;
    /* 0x0A */ u8 bandCount;
    /* 0x0C */ s16 bandStart[8];
    /* 0x1C */ f32 wavePhase[8];
    /* 0x3C */ f32 waveFreq[8];
    /* 0x5C */ f32 waveSpeed[8];
    /* 0x7C */ f32 waveAmplitude[8];
} IdFlame;

typedef struct {
    /* 0x00 */ s16* start;
    /* 0x04 */ s16* end;
    /* 0x08 */ s16* cap;
} IdFlameList;

void _idflame_entrypoint_0(s32, Vtx*, Vtx*, s32, IdFlame*);
void _idflame_entrypoint_1(s32, Vtx*, Vtx*, IdFlame*);
void _idflame_entrypoint_2(void *);
void _idflame_entrypoint_3(IdFlame *, s32, GlIdMake *, s32);
void _idflame_entrypoint_4(IdFlame *, GlIdMake *, s32);

#endif
