#include "fx/splash.h"

s16 D_80800130_fxsplash[10] = {44, -180, 400, -180, 180, 700, 180, 5146, 0, 0};
s16 D_80800144_fxsplash[30] = {
    29, ASSET_9DA_SPRITE_WATER_DROP, 32, -1, -332, 27, -1300, -1300, 7, 1, 21, 0, 204, 34, 5, 10, 2, 2, 43, 512, 512, 22,
    4096, 0, 0, 0, 0, 0, 0, 0
};

void fxsplash_entrypoint_0(Emitter *arg0, f32* arg1)
{
    _fxripple_entrypoint_0(0, arg1);
}

void fxsplash_entrypoint_1(f32* arg0)
{
    func_800BABB8(fxsplash_entrypoint_2(arg0, 20.0f), NULL, NULL, 1.0f, D_80800130_fxsplash);
}

Emitter *fxsplash_entrypoint_2(f32* arg0, f32 arg1)
{
    Emitter *temp_v0;

    temp_v0 = func_800B5BE4(1);
    func_800BA6B0(temp_v0, -arg1, 0, -arg1, arg1, 0, arg1);
    func_800BA4D0(temp_v0, (s16)arg0[1]);
    func_800BA544(temp_v0, &_fxsplash_entrypoint_0);
    return func_800BABB8(temp_v0, arg0, NULL, 1.0f, D_80800144_fxsplash);
}
