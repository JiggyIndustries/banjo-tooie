#ifndef __CORE1_N_AUDIO_N_SYNSETPAN_H__
#define __CORE1_N_AUDIO_N_SYNSETPAN_H__

#include "common.h"
#include "core1/seqevent.h"

void n_alSynSetPan(SndHandle*, u8);
void n_alSynSetPitch(SndHandle*, f32);
void n_alSynSetFXMix(SndHandle*, u8);
void n_alSynStopVoice(SndHandle*);
void n_alSynFreeVoice(SndHandle*);

#endif
