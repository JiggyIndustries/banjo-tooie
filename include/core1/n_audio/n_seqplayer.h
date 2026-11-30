#ifndef __CORE1_N_AUDIO_N_SEQPLAYER_H__
#define __CORE1_N_AUDIO_N_SEQPLAYER_H__

#include "common.h"
#include "core1/seqevent.h"
#include "core1/n_audio/n_link.h"
#include "core1/n_audio/n_synthesizer.h"
#include "core1/n_audio/n_event.h"
#include "core1/n_audio/n_synsetvol.h"
#include "core1/n_audio/n_reverb.h"
#include "core1/n_audio/n_env.h"
#include "core1/n_audio/n_synsetpriority.h"
#include "core2/1EC2350.h"

typedef struct SeqVoiceState {
    /* 0x00 */ struct SeqVoiceState* next;
    /* 0x04 */ SndHandle voice;
    /* 0x20 */ SndSoundRecord* sound;
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ s32 envEndTime;
    /* 0x2C */ f32 pitch;
    /* 0x30 */ f32 vibrato;
    /* 0x34 */ u8 envGain;
    /* 0x35 */ u8 channel;
    /* 0x36 */ u8 key;
    /* 0x37 */ u8 velocity;
    /* 0x38 */ u8 envPhase;
    /* 0x39 */ u8 phase;
    /* 0x3A */ u8 tremelo;
    /* 0x3B */ u8 flags;
    /* 0x3C */ void* unk3C;
    /* 0x40 */ void* unk40;
} SeqVoiceState;

void func_80029670(SeqPlayer*, SndHandle*);
void func_8002976C(SeqPlayer*, SndHandle*, s32);
u8 func_800298E4(SeqPlayer*, SndHandle*, s32);
SeqVoiceState* func_80029A04(SeqPlayer*, u8, u8, u8, SndSoundRecord*);
SeqVoiceState* func_80029B18(SeqPlayer*, u8, u8);
SndSoundRecord* func_80029BA0(SeqPlayer*, u8, u8, u8);
s16 __n_vsVol(SeqVoiceState*, SeqPlayer*);
u8 __n_vsMix(SeqVoiceState*, SeqPlayer*);
s32 __n_vsDelta(SeqVoiceState*, s32);
u8 __n_vsPan(SeqVoiceState*, SeqPlayer*);
void func_8002A024(SeqPlayer*, void*);
void func_8002A0CC(SeqPlayer*);
void func_8002A318(SeqPlayer*, s32, s32);
void func_8002A6A4(SeqPlayer*, SeqVoiceState*);
void n_alSynSetFilterCutoff(SndHandle*, f32);
void n_alSynSetFilterQ(SndHandle*, u8);
ReverbFx *n_alSynGetFXRef(s16);
PoleFilter* n_alSynGetFilterRef(s16);
void n_alSynSetFXParam(ReverbFx *, s16, s32 *);
void n_alSynSetFilterParam(PoleFilter*, s16, s32 *);

#endif
