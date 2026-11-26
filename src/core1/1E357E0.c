#include "threads.h"

// D_8007D820
OSThread* sThreads[10];

// func_8001DCB0
void thread_create(OSThread* t, __OSThreadOddFpStorage* fp_storage, s32 id, void (*entry)(void*), void* arg, void* sp, OSPri p) {
    osCreateThread(t, id, entry, arg, sp, p);
    t->odd_float_save = fp_storage;
    if (fp_storage != NULL) {
        fp_storage->unk4 = fp_storage->unk8 = fp_storage->unkC = 0;
    }
    sThreads[id] = t;
}

void func_8001DD28(OSThread* t, __OSThreadOddFpStorage* fp_storage, s32 id, void (*entry)(void*), void* arg, void* sp, OSPri p) {
    osCreateThread(t, id, entry, arg, sp, p);
    t->odd_float_save = fp_storage;
    if (fp_storage != NULL) {
        fp_storage->unkC = 1;
        fp_storage->unk4 = fp_storage->unk8 = 0;
    }
    sThreads[id] = t;
}

// func_8001DDA4
OSThread* thread_get(s32 id) {
    return sThreads[id];
}
