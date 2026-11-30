#ifndef __CORE1_N_AUDIO_N_SYNTHESIZER_H__
#define __CORE1_N_AUDIO_N_SYNTHESIZER_H__

#include "common.h"
#include "core1/seqevent.h"
#include "core1/n_audio/n_link.h"
#include "core1/n_audio/n_heap.h"
#include "core1/n_audio/n_synallocfx.h"
#include "core1/n_audio/n_reverb.h"
#include "core1/n_audio/n_save.h"

void n_alSynNew(AudioSynthConfig*);
SndEvent* __n_allocParam(void);
void __n_freeParam(SndEvent*);
void _n_freePVoice(SndVoice*);
s32 _n_timeToSamples(s32);
void n_alSetSpeakerMode(u8);
void n_alSetFxBusMode(s32, s32);

#endif


