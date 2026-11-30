#ifndef __CORE1_VIMGR_H__
#define __CORE1_VIMGR_H__

#include "common.h"
#include "gfx.h"
#include "memory.h"
#include "overlays.h"
#include "core1/graphics_thread.h"
#include "core1/debugger.h"
#include "core1/tidy.h"
#include "core2/view.h"
#include "core1/vpalloc.h"

u16 *func_8001575C(void);
void wait_one_frame(void);
u16 *__framebuffer_alloc(s32, s32);
void framebuffer_init(void);
u16 *framebuffer_getOther(void);
u16 *framebuffer_getCurrent(void);
s16 viMgr_getLastFrameRetraces(void);
s16 getActiveFramebuffer(void);
void viMgr_registerSignalMesg(OSMesgQueue*, OSMesg);
void viMgr_init(void);
void viMgr_setRetracesPerFrame(s32);
s32 viMgr_getRetracesPerFrame(void);
void viMgr_signalFrameDrawn(void);
void viMgr_endFrameWaitingForDrawn(void);
void viMgr_setActiveFramebuffer(s32);
void viMgr_setScreenBlack(s32);
void viMgr_clearFramebuffers(void);
void viMgr_setScreenOffset(s32 x, s32 y);
void viMgr_skipNextSwap(void);
#endif
