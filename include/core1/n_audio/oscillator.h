#ifndef __CORE1_N_AUDIO_OSCILLATOR_H__
#define __CORE1_N_AUDIO_OSCILLATOR_H__

#include "common.h"
#include "core1/n_audio/n_heap.h"
#include "core1/n_audio/n_cents2ratio.h"
#include "core2/mlscalar.h"

f32 func_80021C10(u8);
ALMicroTime func_80021C8C(void**, f32*, u8, u8, u8, u8);
ALMicroTime func_80021E1C(void*, f32*);
void func_80022060(void*);
void func_80022084(ALSeqpConfig*, s32);

#endif
