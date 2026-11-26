#include "gz/thread.h"

char* D_80800380_gzthread[10] = {"VI", "IDLE", "TIDY", "CIC-6105", "AUDIO", "SCHEDULER", "MAIN", "JOY", "MOTOR", "CRASH"};
u32 D_808003A8_gzthread[2] = {0xFF2020FF, 0x00000000};

// Copies the name of thread id index into dst.
void gzthread_entrypoint_0(s32 index, char* dst)
{
    char* src;

    src = D_80800380_gzthread[index];
    while ((*dst++ = *src++) != '\0')
    {
    }
}

// The thread page; tints thread id arg0's row when it is 0 or more.
void gzthread_entrypoint_1(s32 arg0)
{
    s32 i;
    s32 j;
    s32 row;
    OSThread* thread;
    s32 pri;
    u32 pc;
    u32 sp;

    if (arg0 >= 0)
    {
        row = arg0 + 7;
        for (j = 0; j < 9; j++)
        {
            console_tintCell(framebuffer_getOther(), j, row, D_808003A8_gzthread);
        }
    }
    console_printfAt(0, 5, "Thread");
    console_printfAt(0xB, -1, "State");
    console_printfAt(0x15, -1, "Pri");
    console_printfAt(0x1D, -1, "PC");
    console_printfAt(0x26, -1, "SP");
    console_printfAt(0x2F, -1, "Queue\n\n");
    for (i = 0; i < 10; i++)
    {
        thread = thread_get(i);
        console_printfAt(0, -1, "%s", D_80800380_gzthread[i]);
        console_setCol(0xB);
        if (thread != NULL)
        {
            pri = debugger_getThreadPri(i);
            pc = thread->context.pc;
            sp = thread->context.sp;
            switch (thread->state)
            {
            case OS_STATE_STOPPED:
                console_printf("Stopped");
                break;
            case OS_STATE_RUNNABLE:
                console_printf("Runnable");
                break;
            case OS_STATE_RUNNING:
                console_printf("Running");
                break;
            case OS_STATE_WAITING:
                console_printf("Waiting");
                break;
            }
            console_printfAt(0x15, -1, "%3d/%2d", pri, thread->priority);
            console_printfAt(0x1D, -1, "%08X", pc);
            console_printfAt(0x26, -1, "%08X", sp);
            if (thread->state == OS_STATE_WAITING)
            {
                console_printfAt(0x2F, -1, "%08X\n", thread->queue);
            }
            else
            {
                console_printf("\n");
            }
        }
        else
        {
            console_printf("(n/a)\n");
        }
    }
}
