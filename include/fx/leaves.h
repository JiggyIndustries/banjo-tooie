#ifndef __FX_LEAVES_H__
#define __FX_LEAVES_H__

#include "common.h"
#include "vector.h"
#include "core1/heap.h"
#include "core2/1E691A0.h"
#include "core2/1E9A960.h"
#include "core2/1EAF950.h"
#include "core2/1EB2840.h"
#include "core2/rand.h"
#include "core2/1EB5E70.h"
#include "core2/1EBCFC0.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"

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
