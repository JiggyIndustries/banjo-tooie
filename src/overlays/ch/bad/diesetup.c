#include "ch/baddiesetup.h"

s32 func_80800000_chbaddiesetup(BaddieCallQueue* arg0)
{
    if (arg0->calls == 0)
    {
        return 0;
    }
    if (arg0->count == 0x16)
    {
        return 0;
    }
    return 1;
}

void chbaddiesetup_entrypoint_0(void (*arg0)())
{
    BaddieCallQueue* temp_v0;

    temp_v0 = func_800A5D60();
    if (func_80800000_chbaddiesetup(temp_v0) != 0)
    {
        temp_v0->calls[temp_v0->count].func = arg0;
        temp_v0->calls[temp_v0->count].argc = 0;
        temp_v0->count += 1;
    }
}

void chbaddiesetup_entrypoint_1(void (*arg0)(), s32 arg1)
{
    BaddieCallQueue* temp_v0;

    temp_v0 = func_800A5D60();
    if (func_80800000_chbaddiesetup(temp_v0) != 0)
    {
        temp_v0->calls[temp_v0->count].func = arg0;
        temp_v0->calls[temp_v0->count].arg[0] = arg1;
        temp_v0->calls[temp_v0->count].argc = 1;
        temp_v0->count += 1;
    }
}

void chbaddiesetup_entrypoint_2(void (*arg0)(), s32 arg1, s32 arg2)
{
    BaddieCallQueue* temp_v0;

    temp_v0 = func_800A5D60();
    if (func_80800000_chbaddiesetup(temp_v0) != 0)
    {
        temp_v0->calls[temp_v0->count].func = arg0;
        temp_v0->calls[temp_v0->count].arg[0] = arg1;
        temp_v0->calls[temp_v0->count].arg[1] = arg2;
        temp_v0->calls[temp_v0->count].argc = 2;
        temp_v0->count += 1;
    }
}

void chbaddiesetup_entrypoint_3(void (*arg0)(), s32 arg1, s32 arg2, s32 arg3)
{
    BaddieCallQueue* temp_v0;

    temp_v0 = func_800A5D60();
    if (func_80800000_chbaddiesetup(temp_v0) != 0)
    {
        temp_v0->calls[temp_v0->count].func = arg0;
        temp_v0->calls[temp_v0->count].arg[0] = arg1;
        temp_v0->calls[temp_v0->count].arg[1] = arg2;
        temp_v0->calls[temp_v0->count].arg[2] = arg3;
        temp_v0->calls[temp_v0->count].argc = 3;
        temp_v0->count += 1;
    }
}

void chbaddiesetup_entrypoint_4(void (*arg0)(), s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    BaddieCallQueue* temp_v0;

    temp_v0 = func_800A5D60();
    if (func_80800000_chbaddiesetup(temp_v0) != 0)
    {
        temp_v0->calls[temp_v0->count].func = arg0;
        temp_v0->calls[temp_v0->count].arg[0] = arg1;
        temp_v0->calls[temp_v0->count].arg[1] = arg2;
        temp_v0->calls[temp_v0->count].arg[2] = arg3;
        temp_v0->calls[temp_v0->count].arg[3] = arg4;
        temp_v0->calls[temp_v0->count].argc = 4;
        temp_v0->count += 1;
    }
}

void chbaddiesetup_entrypoint_5(void (*arg0)(), s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    BaddieCallQueue* temp_v0;

    temp_v0 = func_800A5D60();
    if (func_80800000_chbaddiesetup(temp_v0) != 0)
    {
        temp_v0->calls[temp_v0->count].func = arg0;
        temp_v0->calls[temp_v0->count].arg[0] = arg1;
        temp_v0->calls[temp_v0->count].arg[1] = arg2;
        temp_v0->calls[temp_v0->count].arg[2] = arg3;
        temp_v0->calls[temp_v0->count].arg[3] = arg4;
        temp_v0->calls[temp_v0->count].arg[4] = arg5;
        temp_v0->calls[temp_v0->count].argc = 5;
        temp_v0->count += 1;
    }
}

void chbaddiesetup_entrypoint_6(void (*callback)(), s32 arg1, s32 x, s32 y, s32 z, s32 arg5, s32 arg6)
{
    BaddieCallQueue* temp_v0;

    temp_v0 = func_800A5D60();
    if (func_80800000_chbaddiesetup(temp_v0) != 0)
    {
        temp_v0->calls[temp_v0->count].func = callback;
        temp_v0->calls[temp_v0->count].arg[0] = arg1;
        temp_v0->calls[temp_v0->count].arg[1] = x;
        temp_v0->calls[temp_v0->count].arg[2] = y;
        temp_v0->calls[temp_v0->count].arg[3] = z;
        temp_v0->calls[temp_v0->count].arg[4] = arg5; 
        temp_v0->calls[temp_v0->count].arg[5] = arg6;
        temp_v0->calls[temp_v0->count].argc = 6;
        temp_v0->count += 1;
    }
}

void chbaddiesetup_entrypoint_7(u32 arg0, Vec3f arg1)
{
    f32 sp1C[3];
    if (&arg0) {}
    sp1C[0] = arg1.pos.x;
    sp1C[1] = arg1.pos.y;
    sp1C[2] = arg1.pos.z;

    actor_spawnWithYaw_f32(arg0, sp1C, 0);
}

Actor* chbaddiesetup_entrypoint_8(PropId arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 sp1C[3];
    if (&arg0) {}
    if (&arg3) {}
    sp1C[0] = arg1;
    sp1C[1] = arg2;
    sp1C[2] = arg3;

    return actor_spawnWithYaw_s32(arg0, sp1C, 0);
}

void chbaddiesetup_entrypoint_9(s32 arg0, Vec3f arg1)
{
    f32 sp1C[3];
    if (&arg0) {}
    sp1C[0] = arg1.pos.x;
    sp1C[1] = arg1.pos.y;
    sp1C[2] = arg1.pos.z;
    _chbounce_entrypoint_6(arg0, sp1C);
}

void chbaddiesetup_entrypoint_10(s32 arg0, Vec3f arg1, f32 arg2)
{
    f32 sp1C[3];

    sp1C[0] = arg1.pos.x;
    sp1C[1] = arg1.pos.y;
    sp1C[2] = arg1.pos.z;
    _chbounce_entrypoint_2(arg2);
    _chbounce_entrypoint_6(arg0, sp1C);
}
