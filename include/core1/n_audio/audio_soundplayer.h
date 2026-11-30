#ifndef __CORE1_N_AUDIO_AUDIO_SOUNDPLAYER_H__
#define __CORE1_N_AUDIO_AUDIO_SOUNDPLAYER_H__

#include "common.h"
#include "core1/n_audio/n_link.h"
#include "core1/n_audio/n_heap.h"
#include "core1/n_audio/n_synthesizer.h"
#include "core1/n_audio/n_event.h"
#include "core1/n_audio/n_synsetpan.h"
#include "core1/n_audio/n_cents2ratio.h"
#include "core1/seqevent.h"
#include "core2/1EC2350.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ ALHeap* unkC;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u8 pad12[0xE];
} unkStructD_8012C800;

typedef struct SndState {
    /* 0x00 */ struct SndState* next;
    /* 0x04 */ struct SndState* prev;
    /* 0x08 */ SndSoundRecord* sound;
    /* 0x0C */ SndHandle voice;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ struct SndState** unk30;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ s16 volume;
    /* 0x3A */ s16 envVolume; // the sound definition's attack level, then its sustain level
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ u8 unk40;
    /* 0x41 */ u8 pan;
    /* 0x42 */ u8 fxMix;
    /* 0x43 */ u8 fxBus;
    /* 0x44 */ u8 unk44;
    /* 0x45 */ u8 unk45;
} SndState;

void n_alSndpNew(unkStructD_8012C800*);
u8 func_80020760(SndState*);
SndState* n_alSndpPlaySound(s16, u16, u8, f32, u8, u8, SndState**);
void func_80020A60(SndState*);
void n_alSndpPostEvent(SndState*, s16, s32);
void n_alInit(AudioSynth *, ALSynConfig*);

#endif
