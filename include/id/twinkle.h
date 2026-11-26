#ifndef __ID_TWINKLE_H__
#define __ID_TWINKLE_H__

#include "common.h"
#include "core1/heap.h"
#include "core2/1EB2840.h"
#include "core2/rand.h"
#include "gl/id.h"
#include "gl/idmake.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ s16 pos[3];
    /* 0x0E */ u8 unkE;
    /* 0x0F */ s8 unkF;
} IdTwinklePoint;

typedef struct IdTwinkle {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ s16 vtxCount;
    /* 0x0E */ s16 center[3];
    /* 0x14 */ s32 radiusSq;
    /* 0x18 */ s16 radiusMin;
    /* 0x1A */ s16 radiusMax;
    /* 0x1C */ f32 timer;
    /* 0x20 */ f32 timerMax;
    /* 0x24 */ s16 vtxIndex;
    /* 0x26 */ s16 centerIndex;
    /* 0x28 */ s16 pointCount;
    /* 0x2C */ IdTwinklePoint* points;
} IdTwinkle;

void _idtwinkle_entrypoint_0(s32, Vtx*, Vtx*, IdTwinkle*);
void _idtwinkle_entrypoint_1(s32, Vtx*, Vtx*, IdTwinkle*);
void _idtwinkle_entrypoint_2(s32, Vtx*, Vtx*, s32, IdTwinkle*);
void _idtwinkle_entrypoint_3(IdTwinkle *);
void _idtwinkle_entrypoint_4(IdTwinkle *, s32, GlIdMake *, s32);
void _idtwinkle_entrypoint_5(IdTwinkle *, GlIdMake *, s32);
void _idtwinkle_entrypoint_6(IdTwinkle *, IdTwinklePoint**, IdTwinklePoint**);

#endif
