#ifndef __CORE1_N_AUDIO_N_ENV_H__
#define __CORE1_N_AUDIO_N_ENV_H__

#include "core1/seqevent.h"
#include "core1/n_audio/n_event.h"
#include "core1/n_audio/n_voiceeffects.h"
#include "core1/n_audio/n_seqpsendmidi.h"
#include "core1/n_audio/n_auxbus.h"

// A float in .rodata: IDO keeps a plain const float in .data.
typedef struct {
    f32 x;
} ConstF32;

s32 n_alEnvmixerParam(SndVoice *, s32, void *);

#endif
