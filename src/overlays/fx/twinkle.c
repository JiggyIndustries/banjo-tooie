#include "fx/twinkle.h"

s16 D_808000F0_fxtwinkle[14] = {43, 179, 179, 34, 102, 102, 7, 7, 39, 0, 270, 0, 270, 0};
s16 D_8080010C_fxtwinkle[18] = {43, 179, 179, 22, 4100, 34, 102, 102, 7, 7, 39, 0, 270, 0, 270, 0, 0, 0};

void fxtwinkle_entrypoint_0(f32 *arg0)
{
    fxtwinkle_entrypoint_1(arg0, ASSET_9E2_SPRITE_GOLD_SPARKLE);
}

void fxtwinkle_entrypoint_1(f32* arg0, AssetId arg1)
{
    Emitter *temp_v0;

    temp_v0 = func_800B53A4(1);
    func_800BABB8(temp_v0, arg0, NULL, 1.0f, D_808000F0_fxtwinkle);
    func_800BA3FC(temp_v0, (s16)arg1);
    func_800BA22C(temp_v0, 1);
}

void fxtwinkle_entrypoint_2(f32* arg0, AssetId arg1)
{
    Emitter *temp_v0;

    temp_v0 = func_800B53A4(1);
    func_800BABB8(temp_v0, arg0, NULL, 1.0f, D_8080010C_fxtwinkle);
    func_800BA3FC(temp_v0, (s16)arg1);
    func_800BA22C(temp_v0, 1);
}