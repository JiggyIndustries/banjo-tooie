#include "threads.h"
#include "types.h"
#include "buffers.h"
#include "core1/1E2C940.h"
#include "core1/1E35DD0.h"

extern u32 __osGetSR_2(void);

extern long long int n_aspMainTextStart[];
extern long long int n_aspMainDataStart[];

OSMesgQueue* audioManager_getFrameMesgQueue(void);
void joy_getStartReadData(void);
void baMotor_forceStop(void);

#define SCHEDULER_EVENT_DP 4
#define SCHEDULER_EVENT_VI 5
#define SCHEDULER_EVENT_SP 6
#define SCHEDULER_EVENT_AUDIO_TIMER 8
#define SCHEDULER_EVENT_FAULT 10
#define SCHEDULER_EVENT_PRENMI 11
#define SCHEDULER_EVENT_CONT_TIMER 13

/* .data */
// D_8003F3B0
OSTask sAudTask = {
    M_AUDTASK,                /* type */
    0,                        /* flags */
    NULL, 0,                  /* ucode_boot */
    NULL, SP_UCODE_SIZE,      /* ucode */
    NULL, SP_UCODE_DATA_SIZE, /* ucode_data */
    NULL, 0,                  /* dram_stack */
    NULL, NULL,               /* output_buff */
    NULL, 0,                  /* data */
    NULL, 0,                  /* yield_data */
};

// D_8003F3F0
OSTask sGfxTask = {
    M_GFXTASK,                       /* type */
    0,                               /* flags */
    NULL, 0,                         /* ucode_boot */
    NULL, SP_UCODE_SIZE,             /* ucode */
    NULL, SP_UCODE_DATA_SIZE,        /* ucode_data */
    D_80000400, SP_DRAM_STACK_SIZE8, /* dram_stack */
    D_80000800, &D_80000800[GFX_OUTPUT_BUFFER_SIZE64], /* output_buff */
    NULL, 0,                         /* data */
    NULL, OS_YIELD_DATA_SIZE,        /* yield_data */
};

/* .data continued later in file */

/* .bss */
// TODO this only 0x10 bytes, so it's a different struct. Same deal as the joy thread.
// D_800777B0
u64 sYieldData[OS_YIELD_DATA_SIZE / sizeof(u64)];
u8 D_800783B0[0x20];
// D_800783D0
OSMesgQueue sThread5MesgQueue;
// D_800783E8
OSMesg      sThread5MesgBuffer[20];
// D_80078438
OSMesgQueue sThread5SyncMesgQueue;
OSMesg      D_80078450[10];
// D_80078478
AudioTask *sActiveAudioTaskDataPtr;
// D_8007847C
s32 sSyncCounter;
// D_80078480
int sTask7Handled; // disable_graphics
// D_80078484
s32 sDPTaskFlags; // flags | 1 of the graphics task the RDP may run, 2 when none
// D_80078488
s32 sNextDPTaskFlags; // flags | 1 of the graphics task last started, 2 when none
// D_8007848C
s32 sSPTaskState; // 0x10 idle, 4 audio task, flags | 8 graphics task, 0x20 yielding to audio
s32 D_80078490;
// D_80078494
s32 sGfxTaskYielded;
// D_80078498
u64 sThread5Stack[SCHEDULER_THREAD_STACK_SIZE64];
// D_80078C98
OSThread sThread5;
ThreadNoOddFpStorage D_80078E48;
// D_80078E58
GraphicsTask * sGfxTaskDataList[20];
// D_80078EA8
volatile s32 sSelectedGfxTaskDataID;
// D_80078EAC
volatile s32 sActiveGfxTaskDataID;
// D_80078EB0
AudioTask * sAudioTaskDataList[20];
// D_80078F00
volatile s32 sSelectedAudioTaskDataID;
// D_80078F04
volatile s32 sActiveAudioTaskDataID;
// D_80078F08
void* sCurrentFramebuffer;
s32 D_80078F0C;
// D_80078F10
s32 sGfxWatchdog; // retraces left for the RDP to finish a graphics task before the hang check fires
s32 D_80078F14;
// D_80078F18
OSTimer sAudioTimer;
// D_80078F38
OSTimer sControllerTimer;
// D_80078F58
s32 sEnableControllerTimer;
s32 D_80078F5C;

void thread5_startGfxTask(GraphicsTask *arg0);
void thread5_handleSPEvent(void);

// func_80013D10
void thread5_sendTaskToQueue(OSMesg arg0){
    static s32 D_8003F430 = 1;
    osSendMesg(&sThread5MesgQueue, arg0, 1);
    if((s32) arg0 == 3 ){
        D_80078F0C = 0x1e;
        if(D_8003F430){
            osDpSetStatus(DPC_CLR_FREEZE);
            D_8003F430 = 0;
        }
        osRecvMesg(&sThread5SyncMesgQueue, NULL, OS_MESG_BLOCK);
        D_80078F0C = 0;
    }
}

// func_80013D94
void thread5_insertAudioTaskData(AudioTask* arg0){
    s32 tmp = (sSelectedAudioTaskDataID + 1) % ARRLEN(sAudioTaskDataList);
    if(sActiveAudioTaskDataID != tmp){
        sAudioTaskDataList[sSelectedAudioTaskDataID] = arg0;
        sSelectedAudioTaskDataID = tmp;
    }
}

// func_80013DE4
void thread5_insertGfxTaskData(GraphicsTask* arg0){
    s32 tmp = (sSelectedGfxTaskDataID + 1) % ARRLEN(sGfxTaskDataList);
    if(sActiveGfxTaskDataID != tmp){
        sGfxTaskDataList[sSelectedGfxTaskDataID] = arg0;
        sSelectedGfxTaskDataID = tmp;
    }
}

// func_80013E34
void thread5_startAudioTask(AudioTask * arg0) {
    sAudTask.t.ucode_boot = (u64*)rspbootTextStart;
    sAudTask.t.ucode_boot_size = (u8*)rspbootTextEnd - (u8*)rspbootTextStart;
    sAudTask.t.ucode = (u64*)n_aspMainTextStart;
    sAudTask.t.ucode_data = (u64*)n_aspMainDataStart;
    sAudTask.t.data_ptr = (u64*)arg0->unk8;
    sAudTask.t.data_size = (arg0->unkC - arg0->unk8) * sizeof(Acmd);
    osWritebackDCache(sAudTask.t.data_ptr , sAudTask.t.data_size);
    osWritebackDCache(&sAudTask, sizeof(OSTask));
    sActiveAudioTaskDataPtr = arg0;
    osSpTaskStart(&sAudTask);
    sSPTaskState = 4;
}

// func_80013EF0
void thread5_startF3DEXTask(GraphicsTask * arg0) {
    sGfxTask.t.ucode_boot = (u64*)rspbootTextStart;
    sGfxTask.t.ucode_boot_size = (u8*)rspbootTextEnd - (u8*)rspbootTextStart;
    sGfxTask.t.ucode = (u64*)gspF3DEX2_NoN_fifoTextStart;
    sGfxTask.t.ucode_data = (u64*)gspF3DEX2_NoN_fifoDataStart;
    sGfxTask.t.data_ptr = (u64*)arg0->unk8;
    sGfxTask.t.data_size = (arg0->unkC - arg0->unk8) * sizeof(Gfx);
    osWritebackDCache(sGfxTask.t.data_ptr , sGfxTask.t.data_size);
    osWritebackDCache(&sGfxTask, sizeof(OSTask));
    osSpTaskStart(&sGfxTask);
    sSPTaskState = arg0->unk4 | 0x8;
    sNextDPTaskFlags = arg0->unk4 | 0x1;
    if(!(osDpGetStatus() & DPC_STATUS_FREEZE)){
        sDPTaskFlags = sNextDPTaskFlags;
        sGfxWatchdog = 0x1e;
    }
}

// func_80013FE4
void thread5_startL3DEXTask(GraphicsTask * arg0){
    sGfxTask.t.ucode_boot = (u64*)rspbootTextStart;
    sGfxTask.t.ucode_boot_size = (u8*)rspbootTextEnd - (u8*)rspbootTextStart;
    sGfxTask.t.ucode = (u64*)gspL3DEX2_fifoTextStart;
    sGfxTask.t.ucode_data = (u64*)gspL3DEX2_fifoDataStart;
    sGfxTask.t.data_ptr = (u64*) arg0->unk8;
    sGfxTask.t.data_size = (arg0->unkC - arg0->unk8) * sizeof(Gfx);
    osWritebackDCache(sGfxTask.t.data_ptr , sGfxTask.t.data_size);
    osWritebackDCache(&sGfxTask, sizeof(OSTask));
    osSpTaskStart(&sGfxTask);
    sSPTaskState = arg0->unk4 | 0x8;
    sNextDPTaskFlags = arg0->unk4 | 0x1;
    if(!(osDpGetStatus() & DPC_STATUS_FREEZE)){
        sDPTaskFlags = sNextDPTaskFlags;
        sGfxWatchdog = 0x1e;
    }
}

// func_800140D8
void thread5_startGfxTask(GraphicsTask *arg0) {
    switch(arg0->header.type){
        case TASK_TYPE_GFX_3D:
            thread5_startF3DEXTask(arg0);
            break;

        case TASK_TYPE_GFX_LINE:
            thread5_startL3DEXTask(arg0);
            break;
    }
}

// func_80014128
void thread5_handleAudioTaskMesg(AudioTask* msg) {
    thread5_insertAudioTaskData(msg);
}

// func_80014148
void thread5_handleF3DEXTaskMesg(GraphicsTask* msg){
    thread5_insertGfxTaskData(msg);
    if(sSPTaskState == 0x10 && !sTask7Handled){
        thread5_startF3DEXTask(sGfxTaskDataList[sActiveGfxTaskDataID]);
        sActiveGfxTaskDataID = (sActiveGfxTaskDataID + 1) % ARRLEN(sGfxTaskDataList);
    }
}

// func_800141D0
void thread5_handleL3DEXTaskMesg(GraphicsTask* msg){
    thread5_insertGfxTaskData(msg);
    if(sSPTaskState == 0x10 && !sTask7Handled){
        thread5_startL3DEXTask(sGfxTaskDataList[sActiveGfxTaskDataID]);
        sActiveGfxTaskDataID = (sActiveGfxTaskDataID + 1) % ARRLEN(sGfxTaskDataList);
    }
}

// func_80014258
void thread5_handleSyncEvent(void) {
    if( sSPTaskState == 0x10 
        && sDPTaskFlags == 2 
        && sActiveGfxTaskDataID == sSelectedGfxTaskDataID
        && !(osDpGetStatus() & DPC_STATUS_FREEZE)
    ){
        osSendMesg(&sThread5SyncMesgQueue, NULL, OS_MESG_NOBLOCK);
    }
    else{
        sSyncCounter++;
    }
}

// After a frame's task (flag bit 30), freezes the RDP until that frame is on screen and signals the frame drawn.
// func_800142F0
void thread5_handleDPEvent(void) {
    if((sDPTaskFlags << 1) < 0){
        osDpSetStatus(DPC_SET_FREEZE);
        sCurrentFramebuffer = osViGetCurrentFramebuffer();
        viMgr_signalFrameDrawn();
    }
    sDPTaskFlags = sNextDPTaskFlags = 2;
    sGfxWatchdog = 0;
    if(sSPTaskState == 0x10 && sActiveGfxTaskDataID != sSelectedGfxTaskDataID && !sTask7Handled){
        thread5_startGfxTask(sGfxTaskDataList[sActiveGfxTaskDataID]);
        sActiveGfxTaskDataID = (sActiveGfxTaskDataID + 1) % ARRLEN(sGfxTaskDataList);
    }
    else{
        if(sSyncCounter && sActiveGfxTaskDataID == sSelectedGfxTaskDataID && !(osDpGetStatus() & DPC_STATUS_FREEZE)){
            osSendMesg(&sThread5SyncMesgQueue, NULL, 0);
            sSyncCounter--;
        }
    }
}

// Releases the RDP frozen by thread5_handleDPEvent once its frame is on screen.
// func_8001443C
void thread5_handleVIRetraceEvent(void){
    s32 sp2C = (sSyncCounter != 0) && (sActiveGfxTaskDataID == sSelectedGfxTaskDataID) && (sNextDPTaskFlags == 2) && (sSPTaskState == 0x10);
    s32 sp30;
    static s32 D_8003F434 = 0;

    sp30 = FALSE;
    if( osViGetCurrentFramebuffer() != sCurrentFramebuffer || sp2C){
        if(osDpGetStatus() & DPC_STATUS_FREEZE){
            osDpSetStatus(DPC_CLR_FREEZE);

            sDPTaskFlags = sNextDPTaskFlags;
            // dummy_func_8025AFB8();

            if(sDPTaskFlags & 1){
                sGfxWatchdog = 0x1E;
            }
        }

        if(sp2C){
            osSendMesg(&sThread5SyncMesgQueue, NULL, OS_MESG_NOBLOCK);
            sSyncCounter--;
        }
    }

    if(D_80078F0C != 0){
        D_80078F0C--;
        if (D_80078F0C == 0) {
            sp30 = TRUE;
        }
    }

    if(D_80078F14 != 0){
        D_80078F14--;
        if (D_80078F14 == 0) {
            sp30 = TRUE;
        }
    }

    if(sGfxWatchdog != 0){
        sGfxWatchdog--;
        if(sGfxWatchdog == 0){
            sp30 = TRUE;
        }
    }
    if (sp30) {
        debugger_displayError(1);
    }
    sTask7Handled = 0;
    D_8003F434++;
    if(!(D_8003F434 & 1)){
        osStopTimer(&sAudioTimer);
        // Set up the timer for approximately 6 milliseconds.
        osSetTimer(&sAudioTimer, OS_NSEC_TO_CYCLES(5973334), 0, &sThread5MesgQueue, (OSMesg)SCHEDULER_EVENT_AUDIO_TIMER);
    }

    if(sEnableControllerTimer){
        osStopTimer(&sControllerTimer);
        // Set up the timer for 2/3 of a VI refresh (11.1 milliseconds on NTSC).
        osSetTimer(&sControllerTimer, ((osClockRate / 60)* 2) / 3, 0, &sThread5MesgQueue, (OSMesg)SCHEDULER_EVENT_CONT_TIMER);
    }
}

// func_800146D8
void thread5_handleSPEvent(void) {
    AudioTask *sp1C;
    s32 temp_v1;

    temp_v1 = sSPTaskState;
    if (sSPTaskState == 0x20) {
        sp1C = sAudioTaskDataList[sActiveAudioTaskDataID];
        sActiveAudioTaskDataID = (sActiveAudioTaskDataID + 1) % ARRLEN(sAudioTaskDataList);
        sGfxTaskYielded = (osSpTaskYielded(&sGfxTask) == 1);
        thread5_startAudioTask(sp1C);
        D_80078F14 = 0;
        return;
    }

    if (sSPTaskState == 4) {
        osSendMesg(sActiveAudioTaskDataPtr->unk10, sActiveAudioTaskDataPtr->unk14, 0);
    }

    if ((sSPTaskState == 4) && (sGfxTaskYielded != 0)) {
        osSpTaskLoad(&sGfxTask);
        osSpTaskStartGo(&sGfxTask);
        sSPTaskState = D_80078490;
        sGfxTaskYielded = 0;
        return;
    }

    sSPTaskState = 0x10;
    if ((sActiveGfxTaskDataID != sSelectedGfxTaskDataID) && (sTask7Handled == 0)) {
        thread5_startGfxTask(sGfxTaskDataList[sActiveGfxTaskDataID]);
        sActiveGfxTaskDataID = (sActiveGfxTaskDataID + 1) % ARRLEN(sGfxTaskDataList);
        return;
    }
    
    if ((sSyncCounter != 0) && (sDPTaskFlags == 2) && !(osDpGetStatus() & 2)) {
        osSendMesg(&sThread5SyncMesgQueue, NULL, 0);
        sSyncCounter -= 1;
    }
}

// func_800148B0
void thread5_handleTask7Mesg(OSMesg msg){
    sTask7Handled = TRUE;
}

// func_800148C4
void thread5_handleAudioTimerEvent(void) {
    AudioTask *ptr;
    osSendMesg(audioManager_getFrameMesgQueue(), NULL, OS_MESG_NOBLOCK);
    if((sSPTaskState == 0x10) && (sActiveAudioTaskDataID != sSelectedAudioTaskDataID)){
        ptr = sAudioTaskDataList[sActiveAudioTaskDataID];
        sActiveAudioTaskDataID = (sActiveAudioTaskDataID + 1) % ARRLEN(sAudioTaskDataList);
        thread5_startAudioTask(ptr);
    } else if((sSPTaskState & 0x8) && (sActiveAudioTaskDataID != sSelectedAudioTaskDataID)){
        osSpTaskYield();
        D_80078490 = sSPTaskState;
        sSPTaskState = 0x20;
        D_80078F14 = 0x1E;
    }
}

// .data (continued, needs to be declared after thread5_handleVIRetraceEvent)
OSViMode D_8003F438 = {
    OS_VI_MPAL_LPN1, /* type */
    { 
        VI_CTRL_TYPE_16 | VI_CTRL_GAMMA_DITHER_ON | VI_CTRL_GAMMA_ON | 0x3200,       /*ctrl*/
        320,          /*width*/
        0x4651E39,    /*burst*/
        0x20D,        /*vSync*/
        0x40C11,      /* hSync*/
        0xC190C1A,    /* leap*/
        0x6C02EC,     /* hStart*/
        0, /* xScale*/
        0, /* vCurrent*/
    },
    {
        {640, 1024, 0x2501FF, 0xE0204, 2},
        {640, 1024, 0x2501FF, 0xE0204, 2}
    }
};

OSViMode D_8003F488 = {
    OS_VI_NTSC_LPN1, /* type */
    { 
        VI_CTRL_TYPE_16 | VI_CTRL_GAMMA_DITHER_ON | VI_CTRL_GAMMA_ON | 0x3200,       /*ctrl*/
        320,          /*width*/
        0x3E52239,    /*burst*/
        0x20D,        /*vSync*/
        0xC15,        /* hSync*/
        0xC150C15,    /* leap*/
        0x6C02EC,     /* hStart*/
        0, /* xScale*/
        0, /* vCurrent*/
    },
    {
        {0x280, 1024, 0x2501FF, 0xE0204, 2},
        {640, 1024, 0x2501FF, 0xE0204, 2}
    }
};

// func_800149BC
void thread5_handlePreNMIEvent(void){
    // This can also be matched as a function-local static instead of using a local pointer variable.
    s32* D_80078F5C_ptr = &D_80078F5C;

    if(!*D_80078F5C_ptr){
        *D_80078F5C_ptr = TRUE;
        viMgr_clearFramebuffers();
        switch (osTvType) {
            case OS_TV_PAL:
            case OS_TV_NTSC:
                osViSetMode(&D_8003F488);
                break;
            case OS_TV_MPAL:
                osViSetMode(&D_8003F438);
                break;
        }
        viMgr_setActiveFramebuffer(0);
        baMotor_forceStop();
        while (TRUE) { 
            osDpSetStatus(DPC_STATUS_FLUSH);
        }
    }
}

// func_80014A54
void thread5_checkAndExecutePreNMI(void) {
    if (!(__osGetSR_2() & SR_IBIT5)) {
        thread5_handlePreNMIEvent();
    }
}

// The RCP scheduler: runs the audio and graphics tasks.
// func_80014A88
void thread5_entry(void *arg0){
    OSMesg msg = NULL;
    while (TRUE) {
        osRecvMesg(&sThread5MesgQueue, &msg, OS_MESG_BLOCK);
        thread5_checkAndExecutePreNMI();
        if((s32)msg == 3){ thread5_handleSyncEvent(); }
        else if((u32)msg == SCHEDULER_EVENT_VI)          { thread5_handleVIRetraceEvent(); }
        else if((u32)msg == SCHEDULER_EVENT_DP)          { thread5_handleDPEvent(); }
        else if((u32)msg == SCHEDULER_EVENT_SP)          { thread5_handleSPEvent(); }
        else if((u32)msg == SCHEDULER_EVENT_AUDIO_TIMER) { thread5_handleAudioTimerEvent(); }
        else if((u32)msg == SCHEDULER_EVENT_FAULT)       { debugger_displayError(0); }
        else if((u32)msg == SCHEDULER_EVENT_PRENMI)      { thread5_handlePreNMIEvent(); }
        else if((u32)msg == 12) { }
        else if((u32)msg == SCHEDULER_EVENT_CONT_TIMER)  { joy_getStartReadData(); }
        else if((u32)msg >= 100) {
            if      (((TaskHeader*)msg)->type == TASK_TYPE_AUDIO)       { thread5_handleAudioTaskMesg((AudioTask*)msg); }
            else if (((TaskHeader*)msg)->type == TASK_TYPE_GFX_3D)      { thread5_handleF3DEXTaskMesg((GraphicsTask*)msg); }
            else if (((TaskHeader*)msg)->type == TASK_TYPE_GFX_LINE)    { thread5_handleL3DEXTaskMesg((GraphicsTask*)msg); }
            else if (((TaskHeader*)msg)->type == TASK_TYPE_DISABLE_GFX) { thread5_handleTask7Mesg(msg); }
        }
    }
}

// func_80014C40
void thread5_create(void) {
    u8 *tmp_v0;
    osCreateMesgQueue(&sThread5MesgQueue, sThread5MesgBuffer, ARRLEN(sThread5MesgBuffer));
    osCreateMesgQueue(&sThread5SyncMesgQueue, D_80078450, ARRLEN(D_80078450));
    osSetEventMesg(OS_EVENT_DP, &sThread5MesgQueue, (OSMesg)SCHEDULER_EVENT_DP);
    osSetEventMesg(OS_EVENT_SP, &sThread5MesgQueue, (OSMesg)SCHEDULER_EVENT_SP);
    osSetEventMesg(OS_EVENT_FAULT, &sThread5MesgQueue, (OSMesg)SCHEDULER_EVENT_FAULT);
    osSetEventMesg(OS_EVENT_PRENMI, &sThread5MesgQueue, (OSMesg)SCHEDULER_EVENT_PRENMI);
    viMgr_registerSignalMesg(&sThread5MesgQueue, (OSMesg)SCHEDULER_EVENT_VI);
    sSyncCounter = 0;
    sTask7Handled = 0;
    sDPTaskFlags = sNextDPTaskFlags = 2;
    sSPTaskState = D_80078490 = 0x10;
    sGfxTaskYielded = 0;
    sActiveGfxTaskDataID = 0;
    sSelectedGfxTaskDataID = 0;
    sActiveAudioTaskDataID = 0;
    sSelectedAudioTaskDataID = 0;
    tmp_v0 = (u8*)sYieldData;
    while((uintptr_t)tmp_v0 % 0x10){tmp_v0++;}
    sGfxTask.t.yield_data_ptr = (u64*)tmp_v0;
    thread_create(&sThread5, (__OSThreadOddFpStorage *) &D_80078E48, THREAD_ID_SCHEDULER, thread5_entry, NULL, &sThread5Stack[SCHEDULER_THREAD_STACK_SIZE64], SCHEDULER_THREAD_PRIORITY);
    osStartThread(&sThread5);
}

// func_80014DC4
void thread5_enableControllerTimer(void) {
    sEnableControllerTimer = 1;
}

// func_80014DD4
void thread5_finishDList(Gfx **gfx){
    gDPPipeSync((*gfx)++);
    gSPEndDisplayList((*gfx)++);
}
