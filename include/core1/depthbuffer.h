#ifndef __CORE1_DEPTHBUFFER_H__
#define __CORE1_DEPTHBUFFER_H__

#include "common.h"
#include "core2/gamestate.h"
#include "core1/graphics_thread.h"
#include "core1/vimgr.h"
#include "core1/heap.h"
#include "core2/1E82660.h"

void depthbuffer_init(void);
void* depthbuffer_getDataPtr(void);
u16 depthbuffer_getValue(s32, s32);

#endif
