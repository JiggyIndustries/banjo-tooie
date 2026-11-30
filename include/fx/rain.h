#ifndef __FX_RAIN_H__
#define __FX_RAIN_H__

#include "common.h"
#include "vector.h"
#include "core1/heap.h"
#include "core2/sfx/source.h"
#include "core2/asset.h"
#include "core2/time.h"
#include "core2/rand.h"
#include "core2/model/modelRender.h"
#include "core2/viewport.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"

typedef struct FxRainDrop {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ f32 velocity[3];
    /* 0x18 */ u8 unk18;
} FxRainDrop;

typedef struct FxRain {
    /* 0x00 */ u8 sfxId;
    /* 0x04 */ f32 unk4[3];
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ u8 index;
    /* 0x20 */ Vector* drops;
    /* 0x24 */ s32 maxCount;
    /* 0x28 */ s32 state;
    /* 0x2C */ f32 timer;
    /* 0x30 */ u8 phase;
    /* 0x34 */ f32 phaseTimer;
    /* 0x38 */ f32 unk38[5];
} FxRain;

void _fxrain_entrypoint_0(FxRain *);
void _fxrain_entrypoint_1(FxRain *);
s32 _fxrain_entrypoint_3(FxRain*);
void _fxrain_entrypoint_4(FxRain *);
FxRain* _fxrain_entrypoint_5(s32);
void _fxrain_entrypoint_6(FxRain*, f32, f32, f32, f32);
void _fxrain_entrypoint_7(FxRain *);
void _fxrain_entrypoint_8(FxRain *);
void _fxrain_entrypoint_9(FxRain *);

#endif
