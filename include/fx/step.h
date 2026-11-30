#ifndef __FX_STEP_H__
#define __FX_STEP_H__

#include "common.h"
#include "core1/heap.h"
#include "core2/sfx/source.h"
#include "core2/vtx/gclights.h"
#include "core2/rand.h"
#include "core2/ml.h"

typedef struct FxStep {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ f32 position[3];
    /* 0x10 */ f32 unk10;
    /* 0x14 */ void (*unk14)(struct FxStep*, s32, s32);
    /* 0x18 */ s32 unk18;
    /* 0x1C */ void (*unk1C)(struct FxStep*, s32, s32);
    /* 0x20 */ s32 unk20;
    /* 0x24 */ u8 unk24;
    /* 0x25 */ u8 unk25;
    /* 0x26 */ u8 unk26;
    /* 0x27 */ u8 unk27;
} FxStep;

typedef struct FxStepPairEntry {
    /* 0x00 */ s16 id;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ s16 unk14;
} FxStepPairEntry;

typedef struct FxStepEntry {
    /* 0x00 */ s16 id;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ s16 unkC;
} FxStepEntry;

void fxstep_entrypoint_4(FxStep*, void (*)(FxStep*, s32, s32), s32);
void fxstep_entrypoint_5(FxStep*, s32, f32);
void fxstep_entrypoint_7(FxStep*, void (*)(FxStep*, s32, s32), s32);
s32 fxstep_entrypoint_15(s32, s32, s32*, s32*, f32*);

void _fxstep_entrypoint_0(FxStep*);
FxStep* _fxstep_entrypoint_1(void);
void _fxstep_entrypoint_2(FxStep*, s32);
void _fxstep_entrypoint_3(FxStep*, s32);
void _fxstep_entrypoint_4(FxStep*, void (*)(FxStep*, s32, s32), s32);
void _fxstep_entrypoint_5(FxStep*, s32, f32);
void _fxstep_entrypoint_6(FxStep*, f32[3]);
void _fxstep_entrypoint_7(FxStep*, void (*)(FxStep*, s32, s32), s32);
void _fxstep_entrypoint_8(FxStep*, f32, f32);
void _fxstep_entrypoint_9(FxStep*);
void _fxstep_entrypoint_11(FxStep*, f32, f32);
void _fxstep_entrypoint_12(FxStep*);
s32 _fxstep_entrypoint_15(s32, s32, s32*, s32*, f32*);

#endif
