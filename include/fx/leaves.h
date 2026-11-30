#ifndef __FX_LEAVES_H__
#define __FX_LEAVES_H__

#include "common.h"
#include "vector.h"
#include "core1/heap.h"
#include "ba/activeplayer.h"
#include "core2/sfx/source.h"
#include "core2/asset.h"
#include "core2/time.h"
#include "core2/rand.h"
#include "core2/model/modelRender.h"
#include "core2/viewport.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"

typedef struct FxLeaf {
    /* 0x00 */ s32 assetId;
    /* 0x04 */ f32 position[3];
    /* 0x10 */ f32 velocity[3];
    /* 0x1C */ f32 rotation[3];
    /* 0x28 */ f32 angularVelocity[3];
    /* 0x34 */ u8 unk34;
} FxLeaf;

typedef struct FxLeaves {
    /* 0x00 */ f32 playerPos[3];
    /* 0x0C */ f32 playerDelta[3];
    /* 0x18 */ s32 index;
    /* 0x1C */ Vector* leaves;
    /* 0x20 */ s16 maxCount;
    /* 0x22 */ u8 state;
    /* 0x24 */ s32 assetIds[4];
    /* 0x34 */ u8 assetIndex;
    /* 0x38 */ f32 timer;
} FxLeaves;

void _fxleaves_entrypoint_0(FxLeaves *);
void _fxleaves_entrypoint_1(FxLeaves *);
void _fxleaves_entrypoint_3(FxLeaves *);
FxLeaves* _fxleaves_entrypoint_4(s32);
void _fxleaves_entrypoint_5(FxLeaves *);
void _fxleaves_entrypoint_6(FxLeaves *);
void _fxleaves_entrypoint_7(FxLeaves *);

#endif
