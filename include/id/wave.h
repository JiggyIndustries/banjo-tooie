#ifndef __ID_WAVE_H__
#define __ID_WAVE_H__

#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1EB2840.h"
#include "core2/1ECA640.h"
#include "gl/id.h"
#include "gl/idmake.h"

typedef struct {
    /* 0x00 */ f32 speed;
    /* 0x04 */ f32 phaseX;
    /* 0x08 */ f32 phaseZ;
    /* 0x0C */ f32 centerY;
    /* 0x10 */ f32 originX;
    /* 0x14 */ f32 originZ;
    /* 0x18 */ u8 pad18[0x8];
    /* 0x20 */ f32 amplitude;
    /* 0x24 */ f32 range;
    /* 0x28 */ s16 scrollS;
    /* 0x2A */ s16 scrollT;
    /* 0x2C */ f32 time;
} IdWave;

void _idwave_entrypoint_0(s32, Vtx*, Vtx*, s32, IdWave*);
void _idwave_entrypoint_1(void *);
void _idwave_entrypoint_2(IdWave *, s32, GlIdMake *, s32);
void _idwave_entrypoint_3(IdWave *, GlIdMake *, s32);

#endif
