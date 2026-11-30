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

typedef struct viewport_s {
    /* 0x0 */ s32 vpIndex; // slot in D_800797B8 (Vp[32])
    /* 0x4 */ s16 x;
    /* 0x6 */ s16 y;
    /* 0x8 */ s16 w;
    /* 0xA */ s16 h;
} Viewport;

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
void set_widescreen(s32 enabled);
void func_800157EC(Viewport*, Gfx**);
void func_80015878(void);
void func_800158E4(Viewport*);
Viewport* func_8001592C(s32, s32, s32, s32);
void func_80015B34(Viewport*, s32, s32, s32, s32);
void func_80015CC0(Viewport*, s32*, s32*, s32*, s32*);
void func_80015CE8(Viewport*, View *);
f32 func_80015D14(Viewport*);
#endif
