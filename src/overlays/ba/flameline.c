#include "ba/flameline.h"

void func_80800184_baflameline(PlayerState* self, f32 arg1[3]);

s16 D_808006F0_baflameline[36] = {
    29, ASSET_9DC_SPRITE_SMOKE_2, 44, -20, 30, -20, 20, 80, 20, 14, 5, 5, 21, 2, 102, 32, 10305, 10290, 34, 76, 76, 307,
    358, 22, 4096, 24, 0, 3, 0, 0, 43, 563, 998, 282, 0, 0
};
s16 D_80800738_baflameline[38] = {
    29, ASSET_9CE_SPRITE_FIRE, 21, 2, 174, 22, 4096, 14, 5, 5, 38, 0, 0, -100, 0, 0, 100, 50, 2, 24, 0, 0, 5973,
    5973, 34, 64, 64, 153, 153, 43, 76, 76, 27, 350, 350, 282, 0, 0
};
s16 D_80800784_baflameline[10] = {518, 19, SFX_483_FIRE_CRACKING, 27, 22, 22000, 10, 256, 0, 0};
s32 D_80800798_baflameline[2][3] = {{0xFF, 0xFF, 0x40}, {0xFF, 0x40, 0x20}};

s32 baflameline_entrypoint_0(void) 
{
    return 0x28;
}

void baflameline_entrypoint_1(PlayerState* self)
{
    Emitter *emitter;
    f32 sp90[3];
    f32 sp84[3];
    s32 pad;
    s32 i;

    emitter = func_800B53A4(0xE);
    ml_getScaledVec3f(sp90, self->flameline->unkC, self->flameline->unk18);
    ml_vec3f_add(sp90, self->flameline->unk0);
    for (i = 0; i < 7; i++)
    {
        ml_vec3f_interpolate(sp84, self->flameline->unk0, sp90, ml_map_f((i + 0.5f) / 7.0f, 0.0f, 1.0f, 0.2f, 1.0f));
        func_800BA77C(emitter, 0, 0, rand_fBounded(0.0f, 359.0f));
        func_800BABB8(emitter, sp84, NULL, 1, D_808006F0_baflameline);
    }
}

void func_80800184_baflameline(PlayerState* self, f32 arg1[3])
{
    f32 sp34[3];

    ml_getScaledVec3f(sp34, self->flameline->unkC, self->flameline->unk18 / 0.3f);
    sp34[1] -= (self->flameline->unk18 / 0.3f) * 0.1f;
    func_800BA77C(self->flameline->unk1C, 0, 0, rand_fBounded(0.0f, 359.0f));
    func_800BA930(self->flameline->unk1C, sp34[0], sp34[1], sp34[2], sp34[0], sp34[1], sp34[2]);
    func_800BABB8(self->flameline->unk1C, arg1, NULL, 1.0f, D_80800738_baflameline);
}

void baflameline_entrypoint_2(PlayerState* self)
{
    sfxsource_freeSfxsourceByIndex(self->flameline->unk20);
    if (self->flameline->unk24 != 0)
    {
        func_800C8B84(self->flameline->unk24);
        self->flameline->unk24 = 0;
    }
    func_800B5450(self->flameline->unk1C);
}

void baflameline_entrypoint_3(PlayerState* self)
{
    ml_vec3f_clear(self->flameline->unk0);
    ml_vec3f_clear(self->flameline->unkC);
    self->flameline->unk18 = 1.0f;
    self->flameline->unk1C = func_800B53A4(0x28);
    func_800B5534(self->flameline->unk1C);
    if (func_800BF8E4() > 0)
    {
        self->flameline->unk24 = light_createNew();
        func_800C8F64(self->flameline->unk24, 0xB);
        func_800C8FE0(self->flameline->unk24, 0);
    }
    else
    {
        self->flameline->unk24 = 0;
    }
    self->flameline->unk20 = sfxsource_runCommandList(0, NULL, D_80800784_baflameline);
}

void baflameline_entrypoint_4(PlayerState* self, f32 arg1[3])
{
    ml_vec3f_copy(self->flameline->unk0, arg1);
}

void baflameline_entrypoint_5(PlayerState* self, f32 arg1[3])
{
    ml_vec3f_copy(self->flameline->unkC, arg1);
    ml_vec3f_normalizeMagnitude(self->flameline->unkC);
}

void baflameline_entrypoint_6(PlayerState* self, f32 arg1)
{
    self->flameline->unk18 = arg1;
}

void baflameline_entrypoint_7(PlayerState* self)
{
    f32 sp74[3];
    f32 sp68[3];
    f32 scale;
    s32 i;

    if (self->flameline->unk18 == 0.0f)
    {
        if (self->flameline->unk24 != 0)
        {
            func_800C8FE0(self->flameline->unk24, 0);
        }
        return;
    }
    ml_getScaledVec3f(sp74, self->flameline->unkC, self->flameline->unk18);
    ml_vec3f_add(sp74, self->flameline->unk0);
    sfxsource_setVolume(self->flameline->unk20, ml_map_f(self->flameline->unk18, 0.0f, 300.0f, 5000.0f, 32000.0f));
    sfxsource_set_position(self->flameline->unk20, sp74);
    func_800C3BDC(self->flameline->unk20);
    if (self->flameline->unk24 != 0)
    {
        scale = self->flameline->unk18 * 0.5f;
        ml_vec3f_interpolate(sp68, self->flameline->unk0, sp74, 0.5);
        func_800C8FE0(self->flameline->unk24, 1);
        light_setPosition(self->flameline->unk24, sp68);
        func_800C8E54(self->flameline->unk24, scale, self->flameline->unk18);
        light_setColors(self->flameline->unk24, D_80800798_baflameline[globalTimer_getTimeMasked(1)]);
    }
    for (i = 0; i < 2; i++)
    {
        ml_vec3f_interpolate(sp68, self->flameline->unk0, sp74, rand_fBounded(0.0f, 0.1f));
        func_80800184_baflameline(self, sp68);
        ml_vec3f_interpolate(sp68, self->flameline->unk0, sp74, rand_fBounded(0.0f, 0.1f));
        func_80800184_baflameline(self, sp68);
    }
    for (i = 0; i < 3; i++)
    {
        ml_vec3f_interpolate(sp68, self->flameline->unk0, sp74, (i + 0.5f) / 3.0f);
        func_8008EEC4(self, sp68, 45.0f, MARKER_26D_FIRE_EGG);
    }
}
