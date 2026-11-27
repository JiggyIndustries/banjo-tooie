#ifndef __CORE1_1E2A0E0_H__
#define __CORE1_1E2A0E0_H__

#include "common.h"
#include "core2/1EC2350.h"
#include "core1/1E38AA0.h"
#include "core1/1E2E730.h"
#include "core1/1E31B40.h"
#include "core1/1E36640.h"
#include "core1/1E38970.h"
#include "core1/1E389F0.h"
#include "core2/1EB5C70.h"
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

