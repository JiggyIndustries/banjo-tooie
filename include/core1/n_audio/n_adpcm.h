#ifndef __CORE1_N_AUDIO_N_ADPCM_H__
#define __CORE1_N_AUDIO_N_ADPCM_H__

#include "common.h"
#include "core1/seqevent.h"

Acmd* n_alAdpcmPull(SndVoice *, s16*, s32, Acmd*);
s32 n_alLoadParam(SndVoice *, s32, void *);

#endif
