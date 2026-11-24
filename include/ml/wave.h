#ifndef __ML_WAVE_H__
#define __ML_WAVE_H__

#include "common.h"
#include "core2/1EB2840.h"
#include "core2/rand.h"
#include "core2/1ECA640.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
} MlWave;

void _mlwave_entrypoint_0(MlWave*, f32, f32);
void _mlwave_entrypoint_1(MlWave*);
void _mlwave_entrypoint_2(MlWave*, f32, f32);
void _mlwave_entrypoint_3(MlWave*, f32, f32);
f32 mlwave_entrypoint_4(MlWave*, f32, f32, f32);
f32 _mlwave_entrypoint_4(MlWave*, f32, f32, f32);
f32 _mlwave_entrypoint_5(MlWave*, f32, f32);
f32 mlwave_entrypoint_6(MlWave*);
f32 _mlwave_entrypoint_6(MlWave*);
void _mlwave_entrypoint_7(MlWave*, f32);
s32 mlwave_entrypoint_8(MlWave*, f32);
s32 _mlwave_entrypoint_8(MlWave*, f32);
s32 _mlwave_entrypoint_9(MlWave*, f32*);

#endif
