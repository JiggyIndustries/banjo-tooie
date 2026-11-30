#include "core1/display_list.h"



void core1_15B30_requestLockForTaskDataID(void);
void core1_15B30_requestReleaseForTaskDataID(void);

// D_8007BCC0
void* sDepthBufferHeapBlock; /* z-buffer allocation */
// D_8007BCC4
u16 *sDepthBuffer;
u8 D_8007BCC8[0x8];
// D_8007BCD0
Gfx* sGfxStack[2]; /* default display lists, 0x76C0 bytes each */
// D_8007BCD8
Mtx* sMtxStack[2]; /* default matrices, 0x12C00 bytes each */
// D_8007BCE0
Vtx* sVtxStack[2]; /* vertices, 0x1AE0 bytes each */
// D_8007BCE8
Gfx* sMultiplayerGfxStacks[2]; /* used instead of sGfxStack while allocated (graphicsCache_allocMultiplayerStacks), sized by player count? */
// D_8007BCF0
Mtx* sMultiplayerMtxStacks[2]; /* the same for sMtxStack */
// D_8007BCF8
SchedulerTask sUcodeTaskData[20];
// D_8007BED8
s16 sCurrentUcodeTaskDataID; /* the next one handed out */
// D_8007BEDA
s16 sStackSelector; /* buffer set in use */
// D_8007BEE0
OSMesgQueue sTaskDataListLockMesgQueue;
// D_8007BEF8
OSMesg sTaskDataListLockMesg;

void func_8001A010(void) {
}

// func_8001A018
u16* __depthbuffer_alloc(s32 size) {
    u16* zbuf;

    zbuf = sDepthBufferHeapBlock = heap_alloc(size + 0x40);
    while ((intptr_t) zbuf % 64) {
        zbuf++;
    }
    return zbuf;
}

// func_8001A080
void depthbuffer_init(void) {
    sDepthBuffer = __depthbuffer_alloc(304 * 228 * 2);
}

// func_8001A0A8
void* depthbuffer_getDataPtr(void)
{
    return sDepthBuffer;
}

// func_8001A0B4
s32 depthbuffer_getSizeBytes(void) {
    return 304 * 228 * 2;
}

// func_8001A0C0
u16 depthbuffer_getValue(s32 x, s32 y) {
    return sDepthBuffer[y * 304 + x];
}

// func_8001A0F0
void core1_15B30_requestLockForTaskDataID(void) {
    osRecvMesg(&sTaskDataListLockMesgQueue, NULL, OS_MESG_BLOCK);
}

// func_8001A11C
void core1_15B30_requestReleaseForTaskDataID(void) {
    osSendMesg(&sTaskDataListLockMesgQueue, NULL, OS_MESG_BLOCK);
}

// func_8001A148
void core1_15B30_addAudioTaskData(Acmd *start, Acmd *end, OSMesgQueue *done_mq, OSMesg done_msg) {
    SchedulerTask *cmd;

    core1_15B30_requestLockForTaskDataID();
    cmd = &sUcodeTaskData[sCurrentUcodeTaskDataID];
    sCurrentUcodeTaskDataID = (sCurrentUcodeTaskDataID + 1) % 20;
    core1_15B30_requestReleaseForTaskDataID();
    cmd->header.type = TASK_TYPE_AUDIO;
    cmd->audio.unk8 = start;
    cmd->audio.unkC = end;
    cmd->audio.unk10 = done_mq;
    cmd->audio.unk14 = done_msg;
    thread5_sendTaskToQueue(cmd);
}

// func_8001A1E0
void core1_15B30_addF3DEXTaskData(Gfx *start, Gfx *end, s32 flags) {
    SchedulerTask *cmd;

    core1_15B30_requestLockForTaskDataID();
    cmd = &sUcodeTaskData[sCurrentUcodeTaskDataID];
    sCurrentUcodeTaskDataID = (sCurrentUcodeTaskDataID + 1) % 20;
    core1_15B30_requestReleaseForTaskDataID();
    cmd->header.type = TASK_TYPE_GFX_3D;
    cmd->gfx.unk4 = flags;
    cmd->gfx.unk8 = start;
    cmd->gfx.unkC = end;
    thread5_sendTaskToQueue(cmd);
}

// Submits a frame: flag 0x40000000 (bit 30) makes its DP freeze the RDP and signal the frame drawn.
// func_8001A270
void core1_15B30_addF3DEXTaskData_40000000(Gfx *arg0, Gfx *arg1) {
    core1_15B30_addF3DEXTaskData(arg0, arg1, 0x40000000);
}

// Lets the first frame end through, with no frame before it to wait for.
// func_8001A290
void core1_15B30_primeFrameDrawn(void)
{
    viMgr_signalFrameDrawn();
}

// Waits until the scheduler is idle.
// func_8001A2B0
void core1_15B30_sendMesg3ToRenderThread(void)
{
    thread5_sendTaskToQueue((OSMesg) 3);
}

// Creates the task list lock and starts the scheduler.
// func_8001A2D0
void core1_15B30_init(void) {
    sCurrentUcodeTaskDataID = 0;
    osCreateMesgQueue(&sTaskDataListLockMesgQueue, &sTaskDataListLockMesg, 1);
    osSendMesg(&sTaskDataListLockMesgQueue, NULL, OS_MESG_BLOCK);
    thread5_create();
}

// func_8001A324
void graphicsCache_release(void) {
    if (sGfxStack[0] != NULL) {
        heap_free(sGfxStack[0]);
        heap_free(sGfxStack[1]);
        heap_free(sMtxStack[0]);
        heap_free(sMtxStack[1]);
        heap_free(sVtxStack[0]);
        heap_free(sVtxStack[1]);
        sGfxStack[0] = NULL;
    }
    graphicsCache_freeMultiplayerStacks();
}

// func_8001A3A0
void graphicsCache_init(void) {
    if (sGfxStack[0] == NULL) {
        sGfxStack[0] = heap_alloc(3800 * sizeof(Gfx));
        sGfxStack[1] = heap_alloc(3800 * sizeof(Gfx));
        sMtxStack[0] = heap_alloc(0x12C00);
        sMtxStack[1] = heap_alloc(0x12C00);
        sVtxStack[0] = heap_alloc(0x1AE0);
        sVtxStack[1] = heap_alloc(0x1AE0);
        func_8001A570();
    }
    sStackSelector = 0;
    colorImage_resetTarget();
}

// func_8001A440
void core1_15B30_addTask7TaskData(s32 fb) {
    SchedulerTask *cmd;

    core1_15B30_requestLockForTaskDataID();
    viMgr_setActiveFramebuffer(fb);
    cmd = &sUcodeTaskData[sCurrentUcodeTaskDataID];
    sCurrentUcodeTaskDataID = (sCurrentUcodeTaskDataID + 1) % 20;
    core1_15B30_requestReleaseForTaskDataID();
    cmd->header.type = TASK_TYPE_DISABLE_GFX;
    thread5_sendTaskToQueue(cmd);
}

// Hands out the other buffer set: the frame before last used it, and the last frame end waited for it to be drawn.
// func_8001A4B8
void graphicscache_swapAndGetStacks(GraphicsBuffers* out) {
    sStackSelector = 1 - sStackSelector;
    if (sMultiplayerGfxStacks[0] != NULL) {
        out->gfx = sMultiplayerGfxStacks[sStackSelector];
    } else {
        out->gfx = sGfxStack[sStackSelector];
    }
    if (sMultiplayerMtxStacks[0] != NULL) {
        out->mtx = sMultiplayerMtxStacks[sStackSelector];
    } else {
        out->mtx = sMtxStack[sStackSelector];
    }
    out->vtx = sVtxStack[sStackSelector];
}

// Does nothing.
void func_8001A570(void) {
}

// func_8001A578
void graphicsCache_allocMultiplayerStacks(s32 n) {
    Gfx* gfx0;
    Gfx* gfx1;
    Mtx* mtx0;
    Mtx* mtx1;
    s32 gfxCount;
    s32 mtxCount;

    if (game_isMultiplayer()) {
        if (n) {
            gfxCount = n * 3584;
            mtxCount = n * 475;
        } else {
            gfxCount = 5000;
            mtxCount = 0;
        }
        if (gfxCount) {
            gfx0 = heap_alloc(gfxCount * sizeof(Gfx));
            gfx1 = heap_alloc(gfxCount * sizeof(Gfx));
            sMultiplayerGfxStacks[0] = gfx0;
            sMultiplayerGfxStacks[1] = gfx1;
        }
        if (mtxCount) {
            mtx0 = heap_alloc(mtxCount * sizeof(Mtx));
            mtx1 = heap_alloc(mtxCount * sizeof(Mtx));
            sMultiplayerMtxStacks[0] = mtx0;
            sMultiplayerMtxStacks[1] = mtx1;
        }
    }
}

// func_8001A63C
void graphicsCache_freeMultiplayerStacks(void) {
    Gfx* gfx;
    Mtx* mtx;

    gfx = sMultiplayerGfxStacks[0];
    mtx = sMultiplayerMtxStacks[0];
    if (gfx != NULL) {
        heap_free(gfx);
        heap_free(sMultiplayerGfxStacks[1]);
        sMultiplayerGfxStacks[0] = NULL;
    }
    if (mtx != NULL) {
        heap_free(sMultiplayerMtxStacks[0]);
        heap_free(sMultiplayerMtxStacks[1]);
        sMultiplayerMtxStacks[0] = NULL;
    }
}
