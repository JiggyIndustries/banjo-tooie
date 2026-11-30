#ifndef __CORE1_N_AUDIO_N_RESAMPLE_H__
#define __CORE1_N_AUDIO_N_RESAMPLE_H__

#include "common.h"
#include "core1/n_audio/n_adpcm.h"
#include "core1/seqevent.h"

Acmd* n_alResamplePull(SndVoice*, s16*, Acmd*);
s32 func_8002D694(SndVoice *, s32, SndWaveTable *);

#endif
