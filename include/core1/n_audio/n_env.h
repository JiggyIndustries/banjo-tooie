#ifndef __CORE1_N_AUDIO_N_ENV_H__
#define __CORE1_N_AUDIO_N_ENV_H__

#include "core1/seqevent.h"
#include "core1/n_audio/n_event.h"
#include "core1/n_audio/n_voiceeffects.h"

// A float in .rodata: IDO keeps a plain const float in .data.
typedef struct {
    f32 x;
} ConstF32;

void n_alSeqpSendMidi(void*, s32, u8, u8, u8, u8);
s32 n_alEnvmixerParam(SndVoice *, s32, void *);
Acmd* n_alAuxBusPull(s32, Acmd*, s32, s32*);

#endif
