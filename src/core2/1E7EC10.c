#include "core2/1E7EC10.h"

extern f32 D_801270A0[3];
extern f32 D_801270B0[3];
extern f32 D_801270C0[3];
extern f32 D_801270D0[3];
extern f32 D_801270E0[3];

void func_800A5320(void)
{
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    ml_vec3f_assign_value(sp34, 0.0f, -1.0f, 0.0f);
    func_800EF8BC(sp1C, sp34, 68.0f);
    ml_vec3f_assign_value(sp28, sp1C[1] * 1.3333334f, 0.0f, sp1C[2]);
    D_801270E0[0] = sp1C[0];
    D_801270E0[1] = sp1C[1];
    D_801270E0[2] = sp1C[2];
    D_801270A0[0] = sp28[0] + sp1C[0];
    D_801270A0[1] = sp28[1] + sp1C[1];
    D_801270B0[0] = sp28[0] - sp1C[0];
    D_801270B0[1] = sp28[1] - sp1C[1];
    D_801270C0[0] = -sp28[0] - sp1C[0];
    D_801270C0[1] = -sp28[1] - sp1C[1];
    D_801270D0[0] = -sp28[0] + sp1C[0];
    D_801270D0[1] = -sp28[1] + sp1C[1];
    D_801270A0[2] = sp1C[2];
    D_801270B0[2] = sp1C[2];
    D_801270C0[2] = sp1C[2];
    D_801270D0[2] = sp1C[2];
}

void func_800A5430(f32 arg0[3], f32 arg1[3], f32 arg2, f32 arg3[3])
{
    f32 sp24[3];

    func_800EF4E4(sp24, arg0[0], arg0[1], 0.0f, 0.0f, -arg2);
    ml_vec3f_sum(arg3, sp24, arg1);
}

s32 func_800A5490(void)
{
    return func_8010FFD8(func_8008FFE8());
}
