#ifndef __CORE1_1E42810_H__
#define __CORE1_1E42810_H__

#include "core1/seqevent.h"
#include "core1/1E3DEF0.h"
#include "core1/1E44B60.h"

// A float in .rodata: IDO keeps a plain const float in .data.
typedef struct {
    f32 x;
} ConstF32;

void n_alSeqpSendMidi(void*, s32, u8, u8, u8, u8);
s32 n_alEnvmixerParam(SndVoice *, s32, void *);
Acmd* n_alAuxBusPull(s32, Acmd*, s32, s32*);

#endif
