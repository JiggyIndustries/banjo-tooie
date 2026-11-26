#include "core1/1E35DD0.h"

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ OSThread* thread;  /* the thread being reported */
    /* 0x08 */ s32 threadId;
    /* 0x0C */ s32 threadPri;
    /* 0x10 */ s32 callerId;
    /* 0x14 */ s32 pri[10];       /* priorities before the crash */
} CrashState;

s16 D_8007DB80; /* crash thread running */
u64 D_8007DB88[0x180];
OSThread D_8007E788;
ThreadNoOddFpStorage D_8007E938;
CrashState D_8007E948;
extern s32 D_8011A3F0;           /* crash screen enabled */
extern OSThread* __osFaultedThread;
extern OSThread* __osRunningThread;

void func_8001E2A0(void);
void func_8001E380(void);

/* priorities while the crash page is up */
u8 D_80041180[10] = {0, 1, 0, 0, 0, 0, 0, 0, 0, 1};

void func_8001E2A0(void)
{
    func_8001DA60(func_80014F00());
}

void func_8001E2C8(void) {
    func_8001D96C();
    func_8001D37C("\nFault: CPU exception in thread %d!\n", D_8007E948.threadId);
    func_8001E2A0();
}

void func_8001E304(void) {
    func_8001D96C();
    func_8001D37C("\nFault: WATCH GFX!\n");
    func_8001D9CC(0, 10);
    _gzreg_entrypoint_1();
    func_8001E2A0();
}

void func_8001E34C(void) {
    func_8001D96C();
    func_8001D37C("\nWe seem to be stuck in an infinite loop!\n");
    func_8001E2A0();
}

void func_8001E380(void)
{
    func_8001E2A0();
}

void func_8001E3A0(void) {
    func_8001D37C("\n[%d] Crash of unknown origin! (type = %d)\n", func_8001211C(), D_8007E948.type);
    func_8001E2A0();
}

void func_8001E3E0(void) {
    func_8001D37C("\n[%d] Out of Memory!\n", func_8001211C());
    func_8001E2A0();
}

void func_8001E418(void) {
    func_8001D96C();
    func_8001D37C("\nFault: Halt!\n");
    func_8001E2A0();
}

void func_8001E44C(void) {
    func_8001D96C();
    func_8001D3D8(0x11, 0x18, "Error: Software lock in thread %d!\n", D_8007E948.threadId);
    func_8001E2A0();
}

void func_8001E490(void) {
    osDestroyThread(NULL);
}

// Shows the message for the recorded crash reason.
void func_8001E4B0(void) {
    switch (D_8007E948.type) {
        case 0:
            func_8001E2C8();
            break;
        case 1:
            func_8001E304();
            break;
        case 2:
            func_8001E34C();
            break;
        case 3:
            func_8001E380();
            break;
        case 4:
            func_8001E418();
            break;
        case 5:
            func_8001E3E0();
            break;
        case 6:
            func_8001E44C();
            break;
        case 7:
            func_8001E490();
            break;
        default:
            func_8001E3A0();
            break;
    }
}

void func_8001E578(void* arg) {
    func_8001E7B4(1);
    osSetThreadPri(func_8001DDA4(D_8007E948.callerId), 0);
    osSetThreadPri(func_8001DDA4(7), 0x5B);
    func_8001E4B0();
    _gzpublic_entrypoint_0(D_8007E948.thread);
}

/* type: 0 CPU exception, 1 WATCH GFX, 2 infinite loop, 3 CPU exception, 4 halt, 5 out of memory,
   6 software lock, 7 none */
void func_8001E5DC(s32 type) {
    s32 i;
    OSThread* t;

    if (D_8011A3F0) {
        func_8001559C(0);
        D_8007E948.callerId = osGetThreadId(NULL);
        for (i = 0; i != 10; i++) {
            t = func_8001DDA4(i);
            if (t != NULL) {
                D_8007E948.pri[i] = osGetThreadPri(t);
            } else {
                D_8007E948.pri[i] = 0;
            }
        }
        for (i = 0; i < 10; i++) {
            if (i == D_8007E948.callerId) {
                continue;
            }
            t = func_8001DDA4(i);
            if (t != NULL) {
                osSetThreadPri(t, D_80041180[i]);
            }
        }
        osSetThreadPri(NULL, 10);
        switch (type) {
            default:
                D_8007E948.thread = __osRunningThread;
                break;
            case 1:
                D_8007E948.thread = func_8001DDA4(6);
                break;
            case 2:
                D_8007E948.thread = func_80012598();
                break;
            case 0:
                D_8007E948.thread = __osFaultedThread;
                break;
            case 7:
                D_8007E948.thread = __osFaultedThread;
                break;
        }
        D_8007E948.threadId = osGetThreadId(D_8007E948.thread);
        D_8007E948.threadPri = D_8007E948.pri[D_8007E948.threadId];
        D_8007E948.type = type;
        func_8001DCB0(&D_8007E788, (__OSThreadOddFpStorage *) &D_8007E938, 9, func_8001E578, NULL, &D_8007DB88[0x180], 0x5A);
        osStartThread(&D_8007E788);
    }
}

s32 func_8001E7A0(s32 id) {
    return D_8007E948.pri[id];
}

void func_8001E7B4(s32 active) {
    D_8007DB80 = active;
}

s32 func_8001E7C0(void) {
    return D_8007DB80;
}

s32 func_8001E7CC(void) {
    return D_8007E948.type;
}
