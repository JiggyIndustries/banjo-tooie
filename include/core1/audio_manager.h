#ifndef __CORE1_AUDIO_MANAGER_H__
#define __CORE1_AUDIO_MANAGER_H__

#include "common.h"
#include "core2/1EC2350.h"
#include "core1/n_audio/n_synthesizer.h"
#include "core1/audio_instruments.h"
#include "core1/display_list.h"
#include "core1/n_audio/audio_soundplayer.h"
#include "core1/n_audio/n_link.h"
#include "core1/n_audio/n_heap.h"
#include "core2/sfx/instruments.h"
#include "threads.h"

void audioManager_init(void);
ALHeap* audioManager_getALHeapInfo(void);
OSMesgQueue *audioManager_getDMANotifyMesgQueue(void);
OSIoMesg *audioManager_getExtraDMAMesg(void);
void audioManager_setSpeakerMode(s32);
void audioManager_setFxBusMode(s32, s32);
OSMesgQueue *func_80012F60(void);
OSIoMesg *func_80012F6C(void);
void rom_dma_read(void* dst, s32 rom_addr, s32 size);
void func_8001311C(void*, u32);

#endif 

