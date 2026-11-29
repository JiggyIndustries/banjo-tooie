#include "fx/airbub.h"

s16 D_80800100_fxairbub[40] = {
    29, ASSET_9D9_SPRITE_BUBBLE, 22, 4100, 27, 150, 150, 7, 1, 21, 0, 204, 43, 768, 768, 44, 0, 0, 0, 0, 0, 0, 32, -1,
    -257, 34, 12, 23, 12, 23, 47, 64, 64, 0, 0, 25, 0, 51, 0, 0
};

void fxairbub_entrypoint_0(Emitter *arg0,f32 *arg1)
{
    _fxripple_entrypoint_0(0, arg1);
}

Emitter *fxairbub_entrypoint_1(f32* arg0, f32 arg1, f32 arg2, f32 arg3)
{
    Emitter *temp_v0;

    temp_v0 = func_800B5BE4(2);
    func_800BA568(temp_v0, arg2);
    func_800BA6B0(temp_v0, -arg1, 0, -arg1, arg1, 0, arg1);
    func_800BA544(temp_v0, &_fxairbub_entrypoint_0);
    return func_800BABB8(temp_v0, arg0, 0, arg3, D_80800100_fxairbub);
}