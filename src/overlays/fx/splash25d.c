#include "fx/splash25d.h"

s32 func_8080002C_fxsplash25d(f32*);

s32 D_80800110_fxsplash25d[12] = {0x1D0639, 0x20FFFF, 0xFEFF0015, 199, 0x180000, 6582, 0x19B6002B, 0xB300B3, 0x2300CC, 0, 0, 0};

void fxsplash25d_entrypoint_0(f32* arg0)
{
    func_800BA22C(func_8080002C_fxsplash25d(arg0), 1);
}

s32 func_8080002C_fxsplash25d(f32* arg0)
{
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp28;
    s32 temp_v0;
    s32 sp20;

    ml_vec3f_copy(sp2C, arg0);
    func_800FB350(sp2C, &sp20, &sp28);
    sp2C[1] = sp28 + 14.0f;
    func_800E3980(sp38);
    ml_getdiff_vec3f(sp44, sp38, sp2C);
    sp44[1] = 0.0f;
    ml_vec3f_set_length(sp44, 20.0f);
    ml_vec3f_add(sp2C, sp44);
    temp_v0 = func_800B5BE4(4);
    if (sp20 != 0)
    {
        func_800BA660(temp_v0, sp20, sp2C[1]);
    }
    return func_800BABB8(temp_v0, sp2C, NULL, 1.0f, D_80800110_fxsplash25d);
}
