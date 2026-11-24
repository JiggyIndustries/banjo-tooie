#include "fx/splash.h"

s32 D_80800130_fxsplash[5] = {0x2CFF4C, 0x190FF4C, 0xB402BC, 0xB4141A, 0};
s32 D_80800144_fxsplash[15] = {0x1D09DA, 0x20FFFF, 0xFEB4001B, 0xFAECFAEC, 0x70001, 0x150000, 0xCC0022, 0x5000A,
    0x20002, 0x2B0200, 0x2000016, 0x10000000, 0, 0, 0};

void fxsplash_entrypoint_0(s32 arg0, f32* arg1)
{
    _fxripple_entrypoint_0(0, arg1);
}

void fxsplash_entrypoint_1(f32* arg0)
{
    func_800BABB8(fxsplash_entrypoint_2(arg0, 20.0f), NULL, NULL, 1.0f, D_80800130_fxsplash);
}

s32 fxsplash_entrypoint_2(f32* arg0, f32 arg1)
{
    s32 temp_v0;

    temp_v0 = func_800B5BE4(1);
    func_800BA6B0(temp_v0, -arg1, 0, -arg1, arg1, 0, arg1);
    func_800BA4D0(temp_v0, (s16)arg0[1]);
    func_800BA544(temp_v0, &_fxsplash_entrypoint_0);
    return func_800BABB8(temp_v0, arg0, NULL, 1.0f, D_80800144_fxsplash);
}
