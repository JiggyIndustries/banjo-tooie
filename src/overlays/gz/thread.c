#include "gz/thread.h"

char* D_80800380_gzthread[10] = {"VI", "IDLE", "TIDY", "CIC-6105", "AUDIO", "SCHEDULER", "MAIN", "JOY", "MOTOR", "CRASH"};
u32 D_808003A8_gzthread[2] = {0xFF2020FF, 0x00000000};

void gzthread_entrypoint_0(s32 index, char* dst)
{
    char* src;

    src = D_80800380_gzthread[index];
    while ((*dst++ = *src++) != '\0')
    {
    }
}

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
            func_8001DB90(func_80014ED4(), j, row, D_808003A8_gzthread);
        }
    }
    func_8001D3D8(0, 5, "Thread");
    func_8001D3D8(0xB, -1, "State");
    func_8001D3D8(0x15, -1, "Pri");
    func_8001D3D8(0x1D, -1, "PC");
    func_8001D3D8(0x26, -1, "SP");
    func_8001D3D8(0x2F, -1, "Queue\n\n");
    for (i = 0; i < 10; i++)
    {
        thread = func_8001DDA4(i);
        func_8001D3D8(0, -1, "%s", D_80800380_gzthread[i]);
        func_8001D98C(0xB);
        if (thread != NULL)
        {
            pri = func_8001E7A0(i);
            pc = thread->context.pc;
            sp = thread->context.sp;
            switch (thread->state)
            {
            case OS_STATE_STOPPED:
                func_8001D37C("Stopped");
                break;
            case OS_STATE_RUNNABLE:
                func_8001D37C("Runnable");
                break;
            case OS_STATE_RUNNING:
                func_8001D37C("Running");
                break;
            case OS_STATE_WAITING:
                func_8001D37C("Waiting");
                break;
            }
            func_8001D3D8(0x15, -1, "%3d/%2d", pri, thread->priority);
            func_8001D3D8(0x1D, -1, "%08X", pc);
            func_8001D3D8(0x26, -1, "%08X", sp);
            if (thread->state == OS_STATE_WAITING)
            {
                func_8001D3D8(0x2F, -1, "%08X\n", thread->queue);
            }
            else
            {
                func_8001D37C("\n");
            }
        }
        else
        {
            func_8001D37C("(n/a)\n");
        }
    }
}
