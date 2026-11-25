#include "fx/twinkle.h"

s16 D_808000F0_fxtwinkle[2] = {43, 179};
s32 D_808000F4_fxtwinkle[6] = {0xB30022, 0x660066, 0x70007, 0x270000, 0x10E0000, 0x10E0000};
s16 D_8080010C_fxtwinkle[2] = {43, 179};
static u32 D_8080010C_fxtwinkle_rest[8] = {0xB30016, 0x10040022, 0x660066,  0x70007,
                                           0x270000, 0x10E0000,  0x10E0000, 0x0};

void fxtwinkle_entrypoint_0(s32 arg0)
{
    fxtwinkle_entrypoint_1(arg0, ASSET_9E2_GOLD_SPARKLE);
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