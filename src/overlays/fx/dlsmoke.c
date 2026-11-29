#include "fx/dlsmoke.h"

s16 D_80800050_fxdlsmoke[40] = {
    29, ASSET_9DC_SPRITE_SMOKE_2, 44, -150, 100, -150, 150, 300, 150, 27, -100, -150, 21, 0, 102, 32, -1, -432, 34, 51,
    102, 256, 358, 43, 307, 358, 24, 0, 19, 3242, 3242, 22, 4096, 0, 0, 0, 0, 0, 0, 0
};

Emitter *fxdlsmoke_entrypoint_0(f32* arg0)
{
    return func_800BABB8(func_800B5BE4(8), arg0, NULL, 1.0f, D_80800050_fxdlsmoke);
}