#ifndef __SU_FLAMEFX_H__
#define __SU_FLAMEFX_H__

#include "common.h"
#include "core2/sprite/sprite.h"
#include "core2/asset.h"
#include "core2/time.h"
#include "core2/rand.h"
#include "core2/sprite/render.h"
#include "core2/viewport.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/actor_array.h"

typedef struct {
    /* 0x00 */ f32 pos[3];
    /* 0x0C */ f32 vel[3];
    /* 0x18 */ f32 drawPos[3];
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 scale;
    /* 0x2C */ u8 frame;
} FlameFxParticle;

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ s16 assetId;
    /* 0x1A */ u8 unk1A;
    /* 0x1B */ u8 count;
    /* 0x1C */ u8 unk1C;
    /* 0x1D */ u8 lastFrame;
    /* 0x20 */ FlameFxParticle particles[];
} FlameFx;

void _suflamefx_entrypoint_0(Actor*, s32, s32, s16);
void _suflamefx_entrypoint_1(Actor*, s32);
void _suflamefx_entrypoint_2(FlameFx *, f32*);
void _suflamefx_entrypoint_3(FlameFx *, GraphicsBuffers *);
void _suflamefx_entrypoint_7(FlameFx *, f32*, f32, f32, f32, u8, f32);

#endif
