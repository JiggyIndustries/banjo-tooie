#include <ultra64.h>
#include "threads.h"
#include "core1/1E29B60.h"

void parallel_init(void);

// D_800773F0
u64 sInitThreadStack[IDLE_THREAD_STACK_SIZE64];
// D_800775F0
OSThread sInitThread;
ThreadNoOddFpStorage D_800777A0;

void initThread_entry(void*);

// func_80013620
void initThread_create(void) {
    thread_create(&sInitThread, (__OSThreadOddFpStorage *) &D_800777A0, THREAD_ID_IDLE, initThread_entry, NULL, &sInitThreadStack[IDLE_THREAD_STACK_SIZE64], IDLE_THREAD_PRIORITY);
    osStartThread(&sInitThread);
}

// func_80013678
void initThread_entry(void* arg) {
    parallel_init();
    mainThread_create();
    osStartThread(mainThread_get());
    while (TRUE) {

    }
}
