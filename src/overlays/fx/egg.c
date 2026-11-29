#include "fx/egg.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} FxEggEntry;

FxEggEntry* func_80800000_fxegg(s32);
Emitter *func_8080009C_fxegg(s32, s32, f32*, f32);
void func_808000F8_fxegg(Emitter *, f32*, AssetId, f32);
void func_808001CC_fxegg(Emitter *, f32*, f32);
void func_80800410_fxegg(Emitter *, f32*, f32*, AssetId, f32);

FxEggEntry D_80800550_fxegg[6] = {{1, ASSET_611_MODEL_NORMAL_EGG_SHARD, 5}, {2, ASSET_71B_MODEL_FIRE_EGG_SHARD, 38}, {3, ASSET_71E_MODEL_ICE_EGG_SHARD, 40}, {5, ASSET_71A_MODEL_CLOCKWORK_EGG_SHARD, 37}, {7, ASSET_71C_MODEL_GOLDEN_EGG_SHARD, 39}, {0, 0, 0}};
s16 D_80800574_fxegg[30] = {
    22, 1024, 34, 819, 1024, 51, 51, 39, 400, 400, 800, 800, 42, 0, 2, 384, 384, 44, -200, 200,
    -200, 200, 400, 200, 12, 40, 27, -800, -800, 0
};
s16 D_808005B0_fxegg[20] = {
    12, 32, 21, 25, 51, 34, 256, 256, 102, 102, 39, 400, 400, 800, 800, 43, 40, 40, 282, 0
};
s16 D_808005D8_fxegg[30] = {
    29, ASSET_9CE_SPRITE_FIRE, 22, 4608, 50, 2, 21, 0, 153, 34, 409, 512, 307, 409, 43, 166, 166, 27, 300, 300, 24,
    0, 0, 6400, 6400, 23, 128, 282, 0, 0
};
s16 D_80800614_fxegg[14] = {21, 0, 51, 34, 409, 512, 716, 921, 43, 153, 179, 282, 0, 0};
s16 D_80800630_fxegg[20] = {
    12, 12, 21, 25, 51, 34, 256, 256, 102, 102, 39, 400, 400, 800, 800, 43, 76, 76, 282, 0
};
s16 D_80800658_fxegg[20] = {
    12, 1, 21, 25, 51, 34, 256, 256, 102, 102, 39, 400, 400, 800, 800, 43, 40, 40, 282, 0
};

FxEggEntry* func_80800000_fxegg(s32 arg0)
{
    s32 i;

    while (TRUE)
    {
        for (i = 0; D_80800550_fxegg[i].unk0 != 0; i++)
        {
            if (arg0 == D_80800550_fxegg[i].unk0)
            {
                return &D_80800550_fxegg[i];
            }
        }
        arg0 = 1;
    }
}

void fxegg_entrypoint_0(s32 arg0, f32* arg1, f32 arg2)
{
    FxEggEntry* entry;
    Emitter *temp_v0;

    entry = func_80800000_fxegg(arg0);
    temp_v0 = func_8080009C_fxegg(entry->unk2, entry->unk4, arg1, arg2);
    func_800BA75C(temp_v0, arg1);
    func_800BA22C(temp_v0, 5);
}

Emitter *func_8080009C_fxegg(s32 arg0, s32 arg1, f32* arg2, f32 arg3)
{
    Emitter *temp_v0;
    temp_v0 = func_800B5BE4(arg1);
    func_800BA670(temp_v0, arg0);
    return func_800BABB8(temp_v0, arg2, arg2, arg3, D_80800574_fxegg);
}

void func_808000F8_fxegg(Emitter *arg0, f32* arg1, AssetId arg2, f32 arg3)
{
    func_800BA3FC(arg0, arg2);
    func_800BABB8(arg0, arg1, NULL, arg3, D_808005B0_fxegg);
}

Emitter *fxegg_entrypoint_1(f32* arg0, f32 arg1)
{
    Emitter *temp_v0;
    temp_v0 = func_800B5BE4(0xC);
    func_808000F8_fxegg(temp_v0, arg0, ASSET_9E5_SPRITE_LIGHT_BLUE_SPARKLE, arg1);
    return temp_v0;
}

Emitter *fxegg_entrypoint_2(f32* arg0, f32 arg1)
{
    Emitter *temp_v0;

    temp_v0 = func_800B5BE4(0xB);
    func_808000F8_fxegg(temp_v0, arg0, ASSET_9E0_SPRITE_BLUE_SPARKLE, arg1);
    return temp_v0;
}

void func_808001CC_fxegg(Emitter *arg0, f32* arg1, f32 arg2)
{
    func_800BABB8(arg0, arg1, NULL, arg2, D_808005D8_fxegg);
}

Emitter *fxegg_entrypoint_3(f32* arg0, f32 arg1)
{
    Emitter *temp_v0;

    temp_v0 = func_800B5BE4(0x13);
    func_808001CC_fxegg(temp_v0, arg0, arg1);
    return temp_v0;
}

Emitter *fxegg_entrypoint_4(f32* arg0, f32 arg1)
{
    Emitter *temp_v0;
    temp_v0 = func_800B5BE4(0x21);
    func_808000F8_fxegg(temp_v0, arg0, ASSET_9E4_SPRITE_RED_SPARKLE, arg1);
    return temp_v0;
}

Emitter *fxegg_entrypoint_5(f32* arg0, f32* arg1, f32 arg2)
{
    Emitter *sp34;
    f32 sp28[3];

    sp34 = _fxdlsmoke_entrypoint_0(arg0);
    if (arg1 != NULL)
    {
        ml_getScaledVec3f(sp28, arg1, 0.15f);
        func_800BA930(sp34, sp28[0], (sp28[1] + 60.0f),sp28[2], sp28[0], (sp28[1] + 100.0f), sp28[2]);
    }
    func_800BABB8(sp34, arg0, arg0, arg2, D_80800614_fxegg);
    return sp34;
}

Emitter *fxegg_entrypoint_6(f32* arg0, f32 arg1, f32* arg2)
{
    Emitter *temp_v0;

    temp_v0 = func_800B5BE4(0x17);
    func_800BA930(temp_v0, arg2[0], arg2[1], arg2[2], arg2[0], arg2[1], arg2[2]);
    func_800BA3FC(temp_v0, ASSET_9E2_SPRITE_GOLD_SPARKLE);
    func_800BABB8(temp_v0, arg0, NULL, arg1, D_80800630_fxegg);
    return temp_v0;
}

void func_80800410_fxegg(Emitter *arg0, f32* arg1, f32* arg2, AssetId arg3, f32 arg4)
{
    func_800BA930(arg0, arg2[0], arg2[1], arg2[2], arg2[0], arg2[1], arg2[2]);
    func_800BA3FC(arg0, arg3);
    func_800BABB8(arg0, arg1, NULL, arg4, D_80800658_fxegg);
}

void fxegg_entrypoint_7(f32* arg0, f32* arg1, f32 arg2)
{
    func_80800410_fxegg(func_800B5BE4(0xB), arg0, arg1, ASSET_9E0_SPRITE_BLUE_SPARKLE, arg2);
}

void fxegg_entrypoint_8(f32* arg0, f32* arg1, f32 arg2)
{
    func_80800410_fxegg(func_800B5BE4(0xC), arg0, arg1, ASSET_9E5_SPRITE_LIGHT_BLUE_SPARKLE, arg2);
}
