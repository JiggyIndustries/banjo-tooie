#ifndef __CORE1_1E31B40_H__
#define __CORE1_1E31B40_H__

#include "common.h"
#include "core2/1EAD060.h"
#include "core1/1E2B840.h"
#include "core1/1E2C940.h"
#include "core1/heap.h"
#include "core2/1E82660.h"

void depthbuffer_init(void);
void* func_8001A0A8(void);
u16 depthbuffer_getValue(s32, s32);
void func_8001A148(Acmd *, Acmd *, OSMesgQueue *, OSMesg);
void func_8001A1E0(Gfx *, Gfx *, s32);
void func_8001A270(Gfx *, Gfx *);
void func_8001A290(void);
void func_8001A2B0(void);
void func_8001A2D0(void);
void graphicsCache_init(void);
void graphicscache_swapAndGetStacks(GraphicsBuffers*);
void func_8001A570(void);
void graphicsCache_allocMultiplayerStacks(s32);
void graphicsCache_freeMultiplayerStacks(void);

#endif
