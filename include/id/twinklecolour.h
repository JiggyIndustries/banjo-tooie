#ifndef __ID_TWINKLECOLOUR_H__
#define __ID_TWINKLECOLOUR_H__

#include "common.h"
#include "core1/heap.h"
#include "core2/1EB2840.h"
#include "core2/rand.h"
#include "core2/1EBCFC0.h"
#include "gl/id.h"
#include "gl/idmake.h"

typedef struct {
    /* 0x00 */ f32 t;
    /* 0x04 */ s16 pos[3];
    /* 0x0A */ u8 unkA;
    /* 0x0B */ s8 speed;
    /* 0x0C */ u8 color;
    /* 0x0D */ u8 respawn;
    /* 0x0E */ u8 padE[0x6];
} IdTwinkleColorSparkle;

typedef struct {
    /* 0x00 */ s16 lo[3];
    /* 0x06 */ s16 hi[3];
    /* 0x0C */ s16 vtxCount;
    /* 0x0E */ s16 pos[3];
    /* 0x14 */ s32 radiusSq;
    /* 0x18 */ s16 minRadius;
    /* 0x1A */ s16 maxRadius;
    /* 0x1C */ s16 vtxIndex;
    /* 0x1E */ s16 targetVtx;
    /* 0x20 */ s16 current;
    /* 0x22 */ s16 count;
    /* 0x24 */ IdTwinkleColorSparkle* sparkles;
} IdTwinkleColor;

void _idtwinklecolour_entrypoint_0(s32, Vtx*, Vtx*, IdTwinkleColor*);
void _idtwinklecolour_entrypoint_1(s32, Vtx*, Vtx*, IdTwinkleColor*);
void _idtwinklecolour_entrypoint_2(s32, Vtx*, Vtx*, s32, IdTwinkleColor*);
void _idtwinklecolour_entrypoint_3(IdTwinkleColor *);
void _idtwinklecolour_entrypoint_4(IdTwinkleColor *, s32, GlIdMake *, s32);
void _idtwinklecolour_entrypoint_5(IdTwinkleColor *, GlIdMake *, s32);

#endif
