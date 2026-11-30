#ifndef __CORE1_N_AUDIO_N_SYNALLOCFX_H__
#define __CORE1_N_AUDIO_N_SYNALLOCFX_H__

#include "common.h"
#include "core1/seqevent.h"
#include "core1/n_audio/n_reverb.h"

struct ReverbFx;

struct ReverbFx *func_80027220(s16, AudioSynthConfig*, ALHeap*);

#endif
