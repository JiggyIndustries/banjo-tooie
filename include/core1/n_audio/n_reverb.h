#ifndef __CORE1_N_AUDIO_N_REVERB_H__
#define __CORE1_N_AUDIO_N_REVERB_H__

#include "common.h"
#include "core1/seqevent.h"
#include "core1/trig.h"
#include "core1/n_audio/n_heap.h"
#include "core1/n_audio/n_env.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ RESAMPLE_STATE* state[2];
    /* 0x1C */ u8 pad1C[0x24 - 0x1C];
    /* 0x24 */ f32 delta;
    /* 0x28 */ s32 first;
    /* 0x2C */ u8 pad2C[0x38 - 0x2C];
} ReverbResampler;

typedef struct {
    /* 0x00 */ u32 input;
    /* 0x04 */ u32 output;
    /* 0x08 */ s16 ffcoef;
    /* 0x0A */ s16 fbcoef;
    /* 0x0C */ s16 gain;
    /* 0x10 */ f32 rsinc;
    /* 0x14 */ f32 rsval;
    /* 0x18 */ s32 rsdelta;
    /* 0x1C */ f32 rsgain;
    /* 0x20 */ PoleFilter* lp;
    /* 0x24 */ ReverbResampler* rs;
} ReverbDelay;

typedef struct ReverbFx {
    /* 0x00 */ u32 length;
    /* 0x04 */ ReverbDelay* delay;
    /* 0x08 */ u8 section_count;
    /* 0x09 */ u8 pad9[0x20 - 0x9];
    /* 0x20 */ s16* base[2];
    /* 0x28 */ s16* input[2];
} ReverbFx;

Acmd* n_alFxPull(s32, Acmd*, s32);
s32 n_alFxParamHdl(ReverbFx *, s32, void*);
f32 alSemitones2Ratio(s32);
void _init_resonantLpfilter(PoleFilter*, f32);
void n_alFxNew(ReverbFx**, AudioSynthConfig*, s16, ALHeap*);
void func_800293B4(SndVoice*, ALDMANew, ALHeap*);

#endif
