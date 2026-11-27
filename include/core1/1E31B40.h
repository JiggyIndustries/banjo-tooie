#ifndef __CORE1_1E31B40_H__
#define __CORE1_1E31B40_H__

#include "common.h"
#include "core2/1EAD060.h"
#include "core1/1E2B840.h"
#include "core1/1E2C940.h"
#include "core1/heap.h"
#include "core2/1E82660.h"

void depthbuffer_init(void);
void* depthbuffer_getDataPtr(void);
u16 depthbuffer_getValue(s32, s32);
void core1_15B30_addAudioTaskData(Acmd *, Acmd *, OSMesgQueue *, OSMesg);
void core1_15B30_addF3DEXTaskData(Gfx *, Gfx *, s32);
void core1_15B30_addF3DEXTaskData_40000000(Gfx *, Gfx *);
void core1_15B30_primeFrameDrawn(void);
void core1_15B30_sendMesg3ToRenderThread(void);
void core1_15B30_init(void);
void graphicsCache_init(void);
void graphicscache_swapAndGetStacks(GraphicsBuffers*);
void func_8001A570(void);
void graphicsCache_allocMultiplayerStacks(s32);
void graphicsCache_freeMultiplayerStacks(void);

#endif
