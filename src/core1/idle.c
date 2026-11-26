#include <ultra64.h>
#include "threads.h"
#include "core1/1E29B60.h"

void func_800131C0(void);

// idle_thread_stack
u64 D_800773F0[IDLE_THREAD_STACK_SIZE64];
// idle_thread
OSThread D_800775F0;
ThreadNoOddFpStorage D_800777A0;

// idle_thread_entry
void func_80013678(void*);

// create_idle_thread
void func_80013620(void) {
    func_8001DCB0(&D_800775F0, (__OSThreadOddFpStorage *) &D_800777A0, THREAD_ID_IDLE, func_80013678, NULL, &D_800773F0[IDLE_THREAD_STACK_SIZE64], IDLE_THREAD_PRIORITY);
    osStartThread(&D_800775F0);
}

// idle_thread_entry
void func_80013678(void* arg) {
    func_800131C0();
    func_80012548();
    osStartThread(func_80012598());
    while (TRUE) {

    }
}
