#include "core1/debugger.h"

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ OSThread* thread;  /* the thread being reported */
    /* 0x08 */ s32 threadId;
    /* 0x0C */ s32 threadPri;
    /* 0x10 */ s32 callerId;
    /* 0x14 */ s32 pri[10];       /* priorities before the crash */
} CrashState;

// D_8007DB80
s16 sDebuggerActive;
// D_8007DB88
u64 sDebuggerStack[0x180];
// D_8007E788
OSThread sDebuggerThread;
// D_8007E938
ThreadNoOddFpStorage sDebuggerFpStorage;
// D_8007E948
CrashState sCrashState;
extern s32 gCrashScreenEnabled;
extern OSThread* __osFaultedThread;
extern OSThread* __osRunningThread;

void __debugger_draw(void);
void func_8001E380(void);

/* priorities while the crash page is up */
// D_80041180
u8 sCrashThreadPri[10] = {0, 1, 0, 0, 0, 0, 0, 0, 0, 1};

// func_8001E2A0
void __debugger_draw(void)
{
    console_draw(framebuffer_getCurrent());
}

// func_8001E2C8
void __debugger_showCpuException(void) {
    console_clear();
    console_printf("\nFault: CPU exception in thread %d!\n", sCrashState.threadId);
    __debugger_draw();
}

// func_8001E304
void __debugger_showWatchGfx(void) {
    console_clear();
    console_printf("\nFault: WATCH GFX!\n");
    console_setCursor(0, 10);
    _gzreg_entrypoint_1();
    __debugger_draw();
}

// func_8001E34C
void __debugger_showInfiniteLoop(void) {
    console_clear();
    console_printf("\nWe seem to be stuck in an infinite loop!\n");
    __debugger_draw();
}

void func_8001E380(void)
{
    __debugger_draw();
}

// func_8001E3A0
void __debugger_showUnknown(void) {
    console_printf("\n[%d] Crash of unknown origin! (type = %d)\n", globalTimer_getTime(), sCrashState.type);
    __debugger_draw();
}

// func_8001E3E0
void __debugger_showOutOfMemory(void) {
    console_printf("\n[%d] Out of Memory!\n", globalTimer_getTime());
    __debugger_draw();
}

// func_8001E418
void __debugger_showHalt(void) {
    console_clear();
    console_printf("\nFault: Halt!\n");
    __debugger_draw();
}

// func_8001E44C
void __debugger_showSoftwareLock(void) {
    console_clear();
    console_printfAt(0x11, 0x18, "Error: Software lock in thread %d!\n", sCrashState.threadId);
    __debugger_draw();
}

// func_8001E490
void __debugger_exit(void) {
    osDestroyThread(NULL);
}

// func_8001E4B0
void __debugger_showReason(void) {
    switch (sCrashState.type) {
        case 0:
            __debugger_showCpuException();
            break;
        case 1:
            __debugger_showWatchGfx();
            break;
        case 2:
            __debugger_showInfiniteLoop();
            break;
        case 3:
            func_8001E380();
            break;
        case 4:
            __debugger_showHalt();
            break;
        case 5:
            __debugger_showOutOfMemory();
            break;
        case 6:
            __debugger_showSoftwareLock();
            break;
        case 7:
            __debugger_exit();
            break;
        default:
            __debugger_showUnknown();
            break;
    }
}

// func_8001E578
void debugger_entry(void* arg) {
    debugger_setActive(1);
    osSetThreadPri(thread_get(sCrashState.callerId), 0);
    osSetThreadPri(thread_get(THREAD_ID_JOY), 0x5B);
    __debugger_showReason();
    _gzpublic_entrypoint_0(sCrashState.thread);
}

/* type: 0 CPU exception, 1 WATCH GFX, 2 infinite loop, 3 CPU exception, 4 halt, 5 out of memory,
   6 software lock, 7 none */
// func_8001E5DC
void debugger_displayError(s32 type) {
    s32 i;
    OSThread* t;

    if (gCrashScreenEnabled) {
        viMgr_setScreenBlack(0);
        sCrashState.callerId = osGetThreadId(NULL);
        for (i = 0; i != 10; i++) {
            t = thread_get(i);
            if (t != NULL) {
                sCrashState.pri[i] = osGetThreadPri(t);
            } else {
                sCrashState.pri[i] = 0;
            }
        }
        for (i = 0; i < 10; i++) {
            if (i == sCrashState.callerId) {
                continue;
            }
            t = thread_get(i);
            if (t != NULL) {
                osSetThreadPri(t, sCrashThreadPri[i]);
            }
        }
        osSetThreadPri(NULL, 10);
        switch (type) {
            default:
                sCrashState.thread = __osRunningThread;
                break;
            case 1:
                sCrashState.thread = thread_get(THREAD_ID_MAIN);
                break;
            case 2:
                sCrashState.thread = mainThread_get();
                break;
            case 0:
                sCrashState.thread = __osFaultedThread;
                break;
            case 7:
                sCrashState.thread = __osFaultedThread;
                break;
        }
        sCrashState.threadId = osGetThreadId(sCrashState.thread);
        sCrashState.threadPri = sCrashState.pri[sCrashState.threadId];
        sCrashState.type = type;
        thread_create(&sDebuggerThread, (__OSThreadOddFpStorage *) &sDebuggerFpStorage, THREAD_ID_CRASH, debugger_entry, NULL, &sDebuggerStack[0x180], 0x5A);
        osStartThread(&sDebuggerThread);
    }
}

// func_8001E7A0
s32 debugger_getThreadPri(s32 id) {
    return sCrashState.pri[id];
}

// func_8001E7B4
void debugger_setActive(s32 active) {
    sDebuggerActive = active;
}

// func_8001E7C0
s32 debugger_isActive(void) {
    return sDebuggerActive;
}

// func_8001E7CC
s32 debugger_getType(void) {
    return sCrashState.type;
}
