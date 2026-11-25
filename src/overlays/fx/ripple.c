#include "fx/ripple.h"

s32 func_80800000_fxripple(f32*, s32*, s32);
s32 func_80800094_fxripple(s32, f32[3], s32);

// TU-NOTE: the .data of this overlay is defined here in C; values taken from the ROM.
u32 D_80800280_fxripple[8] = {0x2B00B3, 0xE60015, 0x80,       0x220019,
                              0x190066, 0x99001F, 0xFFFFFE00, 0x0};
u32 D_808002A0_fxripple[8] = {0x2B00CC, 0x1330015, 0x80,       0x220019,
                              0x1900E6, 0x1CC001F, 0xFFFFFE00, 0x0};
u32 D_808002C0_fxripple[8] = {0x2B00CC, 0x1000015, 0x80,       0x220019,
                              0x190099, 0x100001F, 0xFFFFFE00, 0x0};
u32 D_808002E0_fxripple[8] = {0x2B00B3, 0xB30015,  0x80,       0x220066,
                              0x6601CC, 0x1E6001F, 0xFFFFFE00, 0x0};
u32 D_80800300_fxripple[8] = {0x2B0180, 0x1800015, 0x80,       0x220019,
                              0x190C00, 0xC00001F, 0xFFFFFE00, 0x0};
s32 D_80800320_fxripple[5] = {(s32)D_80800280_fxripple, (s32)D_808002A0_fxripple, (s32)D_808002C0_fxripple, (s32)D_808002E0_fxripple,
    (s32)D_80800300_fxripple};
s16 D_80800334_fxripple[2] = {29, 2523};
s32 D_80800338_fxripple[2] = {0x161001, 0};

s32 func_80800000_fxripple(f32* arg0, s32* arg1, s32 arg2)
{
    f32 sp1C;

    *arg1 = 0;
    if (arg2 != 0)
    {
        arg0[1] += 1.0f;
    }
    else
    {
        arg2 = func_800FB2AC(arg0, 50.0f);
        if (arg2 == 0)
        {
            return 0;
        }
    }
    if (func_800FB338(arg0, arg2, arg1, &sp1C) != 0)
    {
        arg0[1] = sp1C;
    }
    return 1;
}

s32 func_80800094_fxripple(s32 arg0, f32* arg1, s32 arg2)
{
    s32 sp3C;
    f32 sp30[3];
    s32 temp_v0;

    ml_vec3f_copy(sp30, arg1);
    if (func_80800000_fxripple(sp30, &sp3C, arg2) == 0)
    {
        return 0;
    }
    sp30[1] += 3.0f;
    temp_v0 = func_800B5BE4(3);
    if (sp3C != 0)
    {
        func_800BA660(temp_v0, sp3C, sp30[1]);
    }
    else
    {
        func_800BA660(temp_v0, 0, 0);
    }
    func_800BABB8(temp_v0, sp30, NULL, 1.0f, D_80800334_fxripple);
    func_800BABB8(temp_v0, NULL, NULL, 1.0f, D_80800320_fxripple[arg0]);
    return temp_v0;
}

void fxripple_entrypoint_0(s32 a0, f32* a1)
{
    s32 temp_v0;

    temp_v0 = func_80800094_fxripple(a0, a1, 0);
    if (temp_v0 != 0)
    {
        func_800BA22C(temp_v0, 1);
    }
}

void fxripple_entrypoint_1(s32 arg0, f32* arg1, void *arg2)
{
    s32 temp_v0;
    temp_v0 = func_80800094_fxripple(arg0, arg1, arg2);
    if (temp_v0 != 0)
    {
        func_800BA22C(temp_v0, 1);
    }
}

void fxripple_entrypoint_2(s32 arg0, f32* arg1)
{
    func_80800094_fxripple(arg0, arg1, 0);
}

void fxripple_entrypoint_3(s32 arg0,f32* arg1,s32 arg2)
{
    func_80800094_fxripple(arg0,arg1,arg2);
}

void fxripple_entrypoint_4(f32 arg0)
{
    func_800BA5D0(func_800B5BE4(3), (s16)(s32)arg0);
}