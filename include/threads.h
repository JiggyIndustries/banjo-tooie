#ifndef __THREADS_H__
#define __THREADS_H__

#include <ultra64.h>

enum {
    THREAD_ID_VI,
    THREAD_ID_IDLE,
    THREAD_ID_TIDY,
    THREAD_ID_CIC6105,
    THREAD_ID_AUDIO,
    THREAD_ID_SCHEDULER,
    THREAD_ID_MAIN,
    THREAD_ID_JOY,
    THREAD_ID_MOTOR,
    THREAD_ID_CRASH
};

// The part of __OSThreadOddFpStorage a thread uses when it never saves the odd float registers.
typedef struct {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 unk4;
    /* 0x8 */ s32 unk8;
    /* 0xC */ u32 unkC;
} ThreadNoOddFpStorage;

// create_thread
void thread_create(OSThread* t, __OSThreadOddFpStorage* fp_storage, s32 id, void (*entry)(void*), void* arg, void* sp, OSPri p);
// create_thread_with_odd_floats
void func_8001DD28(OSThread* t, __OSThreadOddFpStorage* fp_storage, s32 id, void (*entry)(void*), void* arg, void* sp, OSPri p);

#define IDLE_THREAD_STACK_SIZE 0x200
#define IDLE_THREAD_STACK_SIZE64 ((IDLE_THREAD_STACK_SIZE) / sizeof(u64))
#define IDLE_THREAD_PRIORITY OS_PRIORITY_IDLE

#define TIDY_THREAD_STACK_SIZE 0x800
#define TIDY_THREAD_STACK_SIZE64 ((TIDY_THREAD_STACK_SIZE) / sizeof(u64))
#define TIDY_THREAD_PRIORITY 10

#define SCHEDULER_THREAD_STACK_SIZE 0x800
#define SCHEDULER_THREAD_STACK_SIZE64 ((SCHEDULER_THREAD_STACK_SIZE) / sizeof(u64))
#define SCHEDULER_THREAD_PRIORITY 60

#define JOY_THREAD_STACK_SIZE 0x200
#define JOY_THREAD_STACK_SIZE64 ((JOY_THREAD_STACK_SIZE) / sizeof(u64))
#define JOY_THREAD_PRI 40

#endif
