#ifndef __CORE1_1E42810_H__
#define __CORE1_1E42810_H__

#include "core1/seqevent.h"
#include "core1/1E3DEF0.h"
#include "core1/1E44B60.h"

// A float in .rodata: IDO keeps a plain const float in .data.
typedef struct {
    f32 x;
} ConstF32;

void func_8002ACE0(void*, s32, u8, u8, u8, u8);
s32 func_8002B684(SndVoice *, s32, void *);
Acmd* func_8002BD40(s32, Acmd*, s32, s32*);

#endif
