#include "core1/1E2C940.h"

typedef struct {
    OSMesgQueue* queue;
    OSMesg mesg;
} ViEventHandler;

// D_80078F60
s16 sActiveFramebuffer;
// D_80078F62
s16 sSkipNextSwap;
// D_80078F64
s16 sLastFrameRetraces;
// D_80078F68
OSViMode* sViMode;
// D_80078F70
void *sFramebufferHeapBlocks[3]; /* heap blocks behind the framebuffers */
// D_80078F80
u16* gFramebuffers[3]; /* 64-byte aligned framebuffers */
// D_80078F90
ViEventHandler sViEventHandlers[8];
// D_80078FD0
OSMesgQueue sMesgQueue1; // the VI's retrace events
// D_80078FE8
OSMesg sMesgBuffer1[10];
// D_80079010
OSMesgQueue sMesgQueue2; // a frame was drawn
// D_80079028
OSMesg sMesgBuffer2[1];
// D_80079030
OSMesgQueue sMesgQueue3; // one per retrace, for the frame end to count
// D_80079048
OSMesg sMesgBuffer3[60];
// Retraces since the last frame end.
// D_80079138
volatile s32 sRetraceCount;
// D_8007913C
s32 sRetracesPerFrame;
// D_80079140
OSThread sViManagerThread;
ThreadNoOddFpStorage D_800792F0;
// D_80079300
u64 sViManagerThreadStack[0x80];
// Swaps left before the screen is unblanked.
// D_80079700
s32 sSwapsUntilUnblank;

// gFramebuffers[1] and [2] (see undefined_syms.us.txt)
#ifdef NON_MATCHING
#define D_80078F84 (gFramebuffers[1])
#define D_80078F88 (gFramebuffers[2])
#else
extern u16* D_80078F84;
extern u16* D_80078F88;
#endif

s32 getOtherFramebuffer(void);
void func_80015860(s32);
s32 func_80015828(void);
void viMgr_entry(void*);


void viMgr_endFrame(s32 wait_signal);

// D_8003F4E0
OSViMode sViModeNTSC = {0, {0x320E, 0x130, 0x3E52239, 0x20D, 0xC15, 0xC150C15, 0x8002E0, 0x200, 0}, {{0x260,
    0x400, 0x2F01F5, 0xE0204, 2}, {0x260, 0x400, 0x2F01F5, 0xE0204, 2}}};
// The MPAL (type 28) and PAL (type 14) VI modes; only [0] is read, for MPAL TVs.
OSViMode D_8003F530[2] = {
    {
        28, {0x320E, 304, 0x4651E39, 525, 0x40C11, 0xC190C1A, 0x8002E0, 512, 0}, {{608, 0x400,
        0x2F01F5, 0xE0204, 2}, {608, 0x400, 0x2F01F5, 0xE0204, 2}}
    },
    {
        14, {0x320E, 304, 0x4541E3A, 625, 0x170C69, 0xC6F0C6D, 0x9002F0, 512, 0}, {{608, 0x400,
        0x3F0259, 0x9026B, 2}, {608, 0x400, 0x3F0259, 0x9026B, 2}}
    },
};
// Cleared once the hang check has fired.
// D_8003F5D0
s32 sHangCheckArmed = 1;
static u32 D_8003F5D0_rest[3] = {0x0, 0x0, 0x0};
s16 D_8003F5E0 = -1;

// Allocates framebuffer i from the heap, aligned to 64 bytes.
// func_80014E10
u16 *__framebuffer_alloc(s32 i, s32 size) {
    u8 *mem;
    u8 *fb;

    mem = heap_alloc_sided(size + 0x40, 1);
    sFramebufferHeapBlocks[i] = mem;
    fb = mem;
    while ((uintptr_t) fb & 0x3F) {
        fb++;
    }
    return (u16 *) fb;
}


// Allocates the two 304x228 framebuffers and a third of half their size.
// func_80014E6C
void framebuffer_init(void) {
    gFramebuffers[0] = __framebuffer_alloc(0, 0x21D80);
    D_80078F84 = __framebuffer_alloc(1, 0x21D80);
    D_80078F88 = __framebuffer_alloc(2, 0x10EC0);
}


// get_framebuffer_size_bytes
// func_80014EC8
u32 framebuffer_getSizeBytes(void) {
    return FRAMEBUFFER_SIZE_BYTES;
}

// func_80014ED4
u16 *framebuffer_getOther(void) {
    return gFramebuffers[getOtherFramebuffer()];
}

// func_80014F00
u16 *framebuffer_getCurrent(void) {
    return gFramebuffers[getActiveFramebuffer() ^ sSkipNextSwap];
}

// func_80014F38
s32 getOtherFramebuffer(void) {
    return sActiveFramebuffer ^ 1;
}

// func_80014F4C
s16 viMgr_getLastFrameRetraces(void) {
    return sLastFrameRetraces;
}

// func_80014F58
s16 getActiveFramebuffer(void) {
    return sActiveFramebuffer;
}

// func_80014F64
void viMgr_registerSignalMesg(OSMesgQueue* queue, OSMesg mesg) {
    s32 i;
    for (i = 0; i < ARRLEN(sViEventHandlers); i++) {
        if (sViEventHandlers[i].queue == NULL) {
            sViEventHandlers[i].queue = queue;
            sViEventHandlers[i].mesg = mesg;
            return;
        }
    }
}

// Starts the VI manager with the screen blanked until the first swap.
// func_80014FE8
void viMgr_init(void) {
    s32 i;

    osCreateViManager(OS_PRIORITY_VIMGR);
    switch (osTvType) {
        case OS_TV_PAL:
        case OS_TV_NTSC:
            sViMode = &sViModeNTSC;
            break;
        case OS_TV_MPAL:
            sViMode = D_8003F530;
            break;
    }
    osViSetMode(sViMode);
    osViBlack(TRUE);
    sSwapsUntilUnblank = 1;
    osViSetSpecialFeatures(OS_VI_DITHER_FILTER_ON);
    osViSetSpecialFeatures(OS_VI_GAMMA_OFF);
    osViSetSpecialFeatures(OS_VI_DIVOT_OFF);
    osCreateMesgQueue(&sMesgQueue1, sMesgBuffer1, ARRLEN(sMesgBuffer1));
    osCreateMesgQueue(&sMesgQueue2, sMesgBuffer2, ARRLEN(sMesgBuffer2));
    osCreateMesgQueue(&sMesgQueue3, sMesgBuffer3, ARRLEN(sMesgBuffer3));
    osViSetEvent(&sMesgQueue1, NULL, 1);
    sActiveFramebuffer = 0;
    sLastFrameRetraces = 1;
    for (i = 0; i < ARRLEN(sViEventHandlers); i++) {
        sViEventHandlers[i].queue = NULL;
    }
    sRetraceCount = 0;
    viMgr_setRetracesPerFrame(2);
    thread_create(&sViManagerThread, (__OSThreadOddFpStorage *) &D_800792F0, THREAD_ID_VI, viMgr_entry, NULL, &sViManagerThreadStack[0x80], 0x50);
    osStartThread(&sViManagerThread);
}

// func_80015178
void viMgr_setRetracesPerFrame(s32 arg0) {
    sRetracesPerFrame = arg0;
}


// func_80015184
s32 viMgr_getRetracesPerFrame(void)
{
    return sRetracesPerFrame;
}

// Tells the frame end that a frame was drawn: sent at a frame task's DP, and once at start-up.
// func_80015190
void viMgr_signalFrameDrawn(void)
{
    osSendMesg(&sMesgQueue2, NULL, 0);
}

// Ends a frame: waits for the frame before it to be drawn (wait_signal) and for the frame's retraces, then shows the one before.
// func_800151BC
void viMgr_endFrame(s32 wait_signal)
{
    static s32 D_80079704;
    void *fb;
    osSetThreadPri(0, 0x7F);
    defragthread_setPriority(0x23);
    defragthread_resume();
    if (wait_signal != 0) {
        osRecvMesg(&sMesgQueue2, 0, 1);
    }
    while (sRetraceCount < (viMgr_getRetracesPerFrame() - D_80079704)) {
        osRecvMesg(&sMesgQueue3, 0, 1);
    }

    while (sMesgQueue3.validCount != 0) {
        osRecvMesg(&sMesgQueue3, 0, 0);
    }

    if (sSkipNextSwap == 0) {
        if (sSwapsUntilUnblank != 0) {
            sSwapsUntilUnblank--;
            if (sSwapsUntilUnblank == 0) {
                osViBlack(0);
            }
        }
        sActiveFramebuffer = getOtherFramebuffer();
        osViSwapBuffer((void *) (u32 *) gFramebuffers[sActiveFramebuffer]);
        D_80079704 = 0;
        if (!(osDpGetStatus() & 2)) {
            fb = osViGetCurrentFramebuffer();
            if (osViGetNextFramebuffer() != fb) {
                do {
                    osRecvMesg(&sMesgQueue3, 0, 1);
                    D_80079704++;
                    if (osDpGetStatus() & 2) {
                        break;
                    }
                    fb = osViGetCurrentFramebuffer();
                } while (osViGetNextFramebuffer() != fb);
            }
        }
    } else {
        sSkipNextSwap = 0;
    }
    sLastFrameRetraces = sRetraceCount;
    sRetraceCount = 0;
    defragthread_pause();
    osSetThreadPri(0, 0x14);
    if ((func_80013474() == 0) && (func_80081D28() != 0)) {
        do {
            osYieldThread();
        } while ((func_80013474() == 0) && (func_80081D28() != 0));
    }
    defragthread_setPriority(0xA);
}

u8 D_80079708[0x8];
u8 D_80079710[8];
Viewport D_80079718[8];
s16 D_80079778[32]; /* Vp slots: 0 free, 1 in use this frame, -1 claimed */
Vp D_800797B8[32];
s16 widescreen_enabled;

// Ends the frame once the frame before it is drawn, which frees that frame's buffer set for the next frame.
// func_80015410
void viMgr_endFrameWaitingForDrawn(void)
{
    viMgr_endFrame(0x1);
}

// func_80015430
void viMgr_setActiveFramebuffer(s32 fb) {
    sActiveFramebuffer = fb;
    osViSwapBuffer(gFramebuffers[sActiveFramebuffer]);
}

// func_8001546C
void viMgr_entry(void* arg) {
    s32 flag;
    OSMesg msg;
    s32 i;
    s32 atFrame600;
    s32 idle;

    do {
        osRecvMesg(&sMesgQueue1, &msg, OS_MESG_BLOCK);
        thread5_checkAndExecutePreNMI();
        sRetraceCount++;
        // 600 retraces without a swap reports a main thread hang.
        atFrame600 = (sRetraceCount == 600);
        idle = !debugger_isActive();
        flag = sHangCheckArmed;
        if (atFrame600 && idle && flag) {
            debugger_displayError(2);
            sHangCheckArmed = 0;
        }
        osSendMesg(&sMesgQueue3, NULL, OS_MESG_NOBLOCK);
        for (i = 0; i < ARRLEN(sViEventHandlers); i++) {
            if (sViEventHandlers[i].queue != NULL) {
                osSendMesg(sViEventHandlers[i].queue, sViEventHandlers[i].mesg, OS_MESG_NOBLOCK);
            }
        }
    } while (TRUE);
}

// func_8001559C
void viMgr_setScreenBlack(s32 black) {
    osViBlack(black);
}

// func_800155BC
void viMgr_clearFramebuffers(void) {
    if (gFramebuffers[0]) {
        aligned8_memset(gFramebuffers[0], 0x10001, 0x21D80);
        osWritebackDCache(gFramebuffers[0], 0x21D80);
    }
    if (D_80078F84) {
        aligned8_memset(D_80078F84, 0x10001, 0x21D80);
        osWritebackDCache(D_80078F84, 0x21D80);
    }
    if (D_80078F88) {
        aligned8_memset(D_80078F88, 0x10001, 0x10EC0);
        osWritebackDCache(D_80078F88, 0x10EC0);
    }
}

// func_80015670
void viMgr_setScreenOffset(s32 x, s32 y) {
    u32* vStart0;
    u32* vStart1;
    u16* hStart;
    u32 mask;
    u16* vStart;
    u16* vEnd;

    vStart0 = &sViMode->fldRegs[0].vStart;
    vStart1 = &sViMode->fldRegs[1].vStart;
    vStart = (u16*)&sViMode->fldRegs[0].vStart;
    hStart = (u16*)&sViMode->comRegs.hStart;
    vEnd = (u16*)&sViMode->fldRegs[0].vStart + 1;
    if (x < -32) {
        x = -32;
    } else if (x > 32) {
        x = 32;
    }
    if (y < -40) {
        y = -40;
    } else if (y > 24) {
        y = 24;
    }
    mask = osSetIntMask(OS_IM_VI);
    hStart[0] = x + 0x80;
    hStart[1] = x + 0x2E0;
    vStart[0] = y + 0x30;
    vEnd[0] = y + 0x1F4;
    *vStart1 = *vStart0;
    osSetIntMask(mask);
}

u16 *func_8001575C(void)
{
    return D_80078F88;
}

// Makes the next frame end skip its swap; until then the frame draws into the buffer off screen.
// func_80015768
void viMgr_skipNextSwap(void) {
    sSkipNextSwap = 1;
}

void wait_one_frame(void) {
    while (osViGetCurrentLine() < 5) {
    }
    while (osViGetCurrentLine() > 5) { 
    }
}

void set_widescreen(s32 enabled) {
    widescreen_enabled = enabled;
}

void func_800157EC(Viewport* viewport, Gfx** gfx) {
    gSPViewport((*gfx)++, OS_PHYSICAL_TO_K0(&D_800797B8[viewport->vpIndex]));
}

/* with all 32 slots taken this writes past the end, into D_800797B8[0] */
s32 func_80015828(void) {
    s32 i;

    for (i = 0; i < ARRLEN(D_80079778); i++) {
        if (D_80079778[i] == 0) {
            break;
        }
    }
    D_80079778[i] = -1;
    return i;
}

void func_80015860(s32 i) {
    D_80079778[i] = 1;
}

void func_80015878(void) {
    s32 i;

    for (i = 0; i < ARRLEN(D_80079778); i++) {
        if (D_80079778[i] > 0) {
            D_80079778[i] = 0;
        }
    }
    D_8003F5E0 = -1;
}

void func_800158E4(Viewport* viewport) {
    func_80015860(viewport->vpIndex);
    D_80079710[viewport - D_80079718] = 0;
}

Viewport* func_8001592C(s32 x, s32 y, s32 w, s32 h) {
    s32 i;
    Viewport* viewport;
    s32 index;

    for (i = 0; i < ARRLEN(D_80079710); i++) {
        if (D_80079710[i] == 0) {
            break;
        }
    }
    D_80079710[i] = 1;
    viewport = &D_80079718[i];
    viewport->vpIndex = func_80015828();
    index = viewport->vpIndex;
    viewport->x = x;
    viewport->y = y;
    viewport->w = w;
    viewport->h = h;
    D_800797B8[index].vp.vscale[0] = w * 2;
    D_800797B8[index].vp.vscale[1] = h * 2;
    D_800797B8[index].vp.vscale[2] = 0x1FF;
    D_800797B8[index].vp.vscale[3] = 0;
    D_800797B8[index].vp.vtrans[0] = ((f32)x + w * 0.5f) * 4.0f;
    D_800797B8[index].vp.vtrans[1] = ((f32)y + h * 0.5f) * 4.0f;
    D_800797B8[index].vp.vtrans[2] = 0x1FF;
    D_800797B8[index].vp.vtrans[3] = 0;
    osWritebackDCache(&D_800797B8[index], sizeof(D_800797B8));
    return viewport;
}

void func_80015A70(Viewport* viewport, f32 sx, f32 sy, f32 tx, f32 ty) {
    Vp* vp;

    func_80015860(viewport->vpIndex);
    viewport->vpIndex = func_80015828();
    vp = &D_800797B8[viewport->vpIndex];
    vp->vp.vscale[0] = sx * 4.0f;
    vp->vp.vscale[1] = sy * 4.0f;
    vp->vp.vscale[2] = 0x1FF;
    vp->vp.vscale[3] = 0;
    vp->vp.vtrans[0] = tx * 4.0f;
    vp->vp.vtrans[1] = ty * 4.0f;
    vp->vp.vtrans[2] = 0x1FF;
    vp->vp.vtrans[3] = 0;
    osWritebackDCache(vp, sizeof(D_800797B8));
}

void func_80015B34(Viewport* viewport, s32 x, s32 y, s32 w, s32 h) {
    s32 index;
    s32 x2;
    s32 y2;

    func_80015860(viewport->vpIndex);
    viewport->vpIndex = func_80015828();
    index = viewport->vpIndex;
    x2 = x + w;
    y2 = y + h;
    if (x < 0) {
        x = 0;
    } else if (x > 304) {
        x = 304;
    }
    if (y < 0) {
        y = 0;
    } else if (y > 228) {
        y = 228;
    }
    if (x2 < 0) {
        x2 = 0;
    } else if (x2 > 304) {
        x2 = 304;
    }
    if (y2 < 0) {
        y2 = 0;
    } else if (y2 > 228) {
        y2 = 228;
    }
    w = x2 - x;
    h = y2 - y;
    viewport->x = x;
    viewport->y = y;
    viewport->w = w;
    viewport->h = h;
    D_800797B8[index].vp.vscale[0] = w * 2;
    D_800797B8[index].vp.vscale[1] = h * 2;
    D_800797B8[index].vp.vscale[2] = 0x1FF;
    D_800797B8[index].vp.vscale[3] = 0;
    D_800797B8[index].vp.vtrans[0] = ((f32)x + w * 0.5f) * 4.0f;
    D_800797B8[index].vp.vtrans[1] = ((f32)y + h * 0.5f) * 4.0f;
    D_800797B8[index].vp.vtrans[2] = 0x1FF;
    D_800797B8[index].vp.vtrans[3] = 0;
    osWritebackDCache(&D_800797B8[index], sizeof(D_800797B8));
}

void func_80015CC0(Viewport* viewport, s32* x, s32* y, s32* w, s32* h) {
    *x = viewport->x;
    *y = viewport->y;
    *w = viewport->w;
    *h = viewport->h;
}

void func_80015CE8(Viewport* viewport, View *arg1) {
    view_setAspectRatio(arg1, func_80015D14(viewport));
}

f32 func_80015D14(Viewport* viewport) {
    f32 aspect;

    aspect = (f32)viewport->w / (f32)viewport->h;
    if (widescreen_enabled) {
        aspect *= 1.3333334f;
    }
    return aspect;
}
