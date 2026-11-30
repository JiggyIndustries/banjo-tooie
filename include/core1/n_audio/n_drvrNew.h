#ifndef __CORE1_N_AUDIO_N_DRVRNEW_H__
#define __CORE1_N_AUDIO_N_DRVRNEW_H__

#include "common.h"
#include "core1/seqevent.h"
#include "core1/trig.h"
#include "core1/n_audio/n_heap.h"
#include "core1/n_audio/n_env.h"
#include "core1/n_audio/n_reverb.h"

f32 alSemitones2Ratio(s32);
void _init_resonantLpfilter(PoleFilter*, f32);
void n_alFxNew(ReverbFx**, AudioSynthConfig*, s16, ALHeap*);
void func_800293B4(SndVoice*, ALDMANew, ALHeap*);

#endif
