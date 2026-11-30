#ifndef __CORE1_N_AUDIO_N_VOICEEFFECTS_H__
#define __CORE1_N_AUDIO_N_VOICEEFFECTS_H__

#include "common.h"
#include "core1/n_audio/n_reverb.h"
#include "core1/n_audio/n_adpcm.h"
#include "core1/n_audio/n_resample.h"
#include "core1/seqevent.h"

Acmd* n_alVoiceEffectsPull(SndVoice*, s16*, s32, Acmd*);
s32 n_alVoiceEffectsParam(SndVoice*, s32, void*);

#endif
