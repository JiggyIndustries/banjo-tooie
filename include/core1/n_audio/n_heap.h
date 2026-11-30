#ifndef __CORE1_N_AUDIO_N_HEAP_H__
#define __CORE1_N_AUDIO_N_HEAP_H__

#include "common.h"

void n_alHeapInit(ALHeap*, u8*, s32);
void* n_alHeapDBAlloc(u8*, s32, ALHeap*, s32, s32);

#endif
