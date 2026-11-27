#ifndef __CORE1_1E38AA0_H__
#define __CORE1_1E38AA0_H__

#include "common.h"
#include "core1/seqevent.h"
#include "core1/1E38970.h"
#include "core1/1E389F0.h"
#include "core1/1E3ED50.h"
#include "core1/1E3EDE0.h"
#include "core1/1E41100.h"

void n_alSynNew(AudioSynthConfig*);
SndEvent* __n_allocParam(void);
void __n_freeParam(SndEvent*);
void _n_freePVoice(SndVoice*);
s32 _n_timeToSamples(s32);
void n_alSetSpeakerMode(u8);
void n_alSetFxBusMode(s32, s32);

#endif


