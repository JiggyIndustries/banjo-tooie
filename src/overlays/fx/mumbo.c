#include "fx/mumbo.h"

s16 D_80800060_fxmumbo[40] = {
    29, ASSET_9E9_SPRITE_DARK_PURPLE_SPARKLE, 21, 51, 102, 34, 12, 12, 25, 25, 39, 0, 400, 0, 440, 22, 4096, 43, 76, 89, 44, -25,
    40, -25, 25, 80, 25, 27, -100, -100, 12, 8, 0, 0, 0, 0, 0, 0, 0, 0
};

void fxmumbo_entrypoint_0(f32* arg0, s32 arg1) {
    Emitter *temp_v0;

    temp_v0 = func_800B5BE4(0xD);
    func_800BABB8(temp_v0, arg0, NULL, 1.0f, D_80800060_fxmumbo);
    func_800BA22C(temp_v0, arg1);
}