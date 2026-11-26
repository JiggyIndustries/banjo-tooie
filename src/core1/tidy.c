#include <ultra64.h>
#include "threads.h"
#include "core2/1E80A70.h"

// tidy_thread_entry
void defragthread_entry(void*);

// do_tidy

// D_800769E0
OSMesgQueue sDefragThreadResumeSyncQueue;
// D_800769F8
OSMesg sDefragThreadResumeSyncMesg;

// D_80076A00
OSMesgQueue sDefragThreadPauseSyncQueue;
// D_80076A18
OSMesg sDefragThreadPauseSyncMesg;

// tidy_thread
// D_80076A20
OSThread sDefragThread;
ThreadNoOddFpStorage D_80076BD0;
// tidy_thread_stack
// D_80076BE0
u64 sDefragThreadStack[TIDY_THREAD_STACK_SIZE64];
// is_tidying (or maybe the getter should be named that)
// D_800773E0
s32 sDefragRunning;

// create_tidy_thread
// func_800133A0
void defragthread_init(void) {
    osCreateMesgQueue(&sDefragThreadResumeSyncQueue, &sDefragThreadResumeSyncMesg, 1);
    osCreateMesgQueue(&sDefragThreadPauseSyncQueue, &sDefragThreadPauseSyncMesg, 1);
    thread_create(&sDefragThread, (__OSThreadOddFpStorage *) &D_80076BD0, THREAD_ID_TIDY, defragthread_entry, NULL, &sDefragThreadStack[TIDY_THREAD_STACK_SIZE64], TIDY_THREAD_PRIORITY);
    osStartThread(&sDefragThread);
    sDefragRunning = 0;
}

// destroy_tidy_thread
// func_80013430
void defragthread_free(void) {
    osStopThread(&sDefragThread);
    osDestroyThread(&sDefragThread);
}

s32 func_80013460(void) {
    return MQ_GET_COUNT(&sDefragThreadResumeSyncQueue) < 1u;
}

// defragthread_isPaused?
s32 func_80013474(void) {
    return MQ_GET_COUNT(&sDefragThreadPauseSyncQueue) < 1u;
}

// func_80013488
void defragthread_resume(void) {
    if (mainLoop_getState() == 1) {
        osSendMesg(&sDefragThreadResumeSyncQueue, NULL, OS_MESG_BLOCK);
    }
}

// func_800134C4
void defragthread_pause(void) {
    if (mainLoop_getState() == 1) {
        osSendMesg(&sDefragThreadPauseSyncQueue, NULL, OS_MESG_BLOCK);
    }
}

// func_80013500
void defragthread_setPriority(OSPri pri) {
    if (mainLoop_getState() == 1) {
        osSetThreadPri(&sDefragThread, pri);
    }
}

// func_80013538
s32 defragthread_isRunning(void) {
    return sDefragRunning;
}

// tidy_thread_entry
// func_80013544
void defragthread_entry(void *arg) {
    s32 i;
    while (TRUE) {
        osRecvMesg(&sDefragThreadResumeSyncQueue, NULL, OS_MESG_BLOCK);
        sDefragRunning = 1;
        for (i = 0; i < 2 && MQ_GET_COUNT(&sDefragThreadPauseSyncQueue) == 0; i++) {
            func_800A7FD4();
        }
        sDefragRunning = 0;
        osRecvMesg(&sDefragThreadPauseSyncQueue, NULL, OS_MESG_BLOCK);
    }
} 
