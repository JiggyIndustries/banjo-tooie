#include "fx/splash25d.h"

Emitter *func_8080002C_fxsplash25d(f32*);

s16 D_80800110_fxsplash25d[24] = {
    29, ASSET_639_SPRITE_SPLASH, 32, -1, -257, 21, 0, 199, 24, 0, 0, 6582, 6582, 43, 179, 179, 35, 204, 0, 0, 0, 0, 0,
    0
};

void fxsplash25d_entrypoint_0(f32* arg0)
{
    func_800BA22C(func_8080002C_fxsplash25d(arg0), 1);
}

Emitter *func_8080002C_fxsplash25d(f32* arg0)
{
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp28;
    Emitter *temp_v0;
    struct IdWater *sp20;

    ml_vec3f_copy(sp2C, arg0);
    func_800FB350(sp2C, &sp20, &sp28);
    sp2C[1] = sp28 + 14.0f;
    viewport_getPosition_vec3f(sp38);
    ml_getdiff_vec3f(sp44, sp38, sp2C);
    sp44[1] = 0.0f;
    ml_vec3f_set_length(sp44, 20.0f);
    ml_vec3f_add(sp2C, sp44);
    temp_v0 = func_800B5BE4(4);
    if (sp20 != NULL)
    {
        func_800BA660(temp_v0, sp20, sp2C[1]);
    }
    return func_800BABB8(temp_v0, sp2C, NULL, 1.0f, D_80800110_fxsplash25d);
}
