#include "fx/dlsmoke.h"

s16 D_80800050_fxdlsmoke[2] = {29, 2524};
s32 D_80800054_fxdlsmoke[19] = {0x2CFF6A, 0x64FF6A, 0x96012C, 0x96001B, 0xFF9CFF6A,
    0x150000, 0x660020, 0xFFFFFE50, 0x220033, 0x660100, 0x166002B, 0x1330166, 0x180000,
    0x130CAA, 0xCAA0016, 0x10000000, 0, 0, 0};

s32 fxdlsmoke_entrypoint_0(f32* arg0)
{
    return func_800BABB8(func_800B5BE4(8), arg0, NULL, 1.0f, D_80800050_fxdlsmoke);
}