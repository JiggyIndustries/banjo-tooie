#include "ba/flameline.h"

void func_80800184_baflameline(PlayerState* self, f32 arg1[3]);

s32 D_808006F0_baflameline[18] = {0x1D09DC, 0x2CFFEC, 0x1EFFEC, 0x140050, 0x14000E, 0x50005, 0x150002, 0x660020, 0x28412832,
    0x22004C, 0x4C0133, 0x1660016, 0x10000018, 3, 0, 0x2B0233, 0x3E6011A, 0};
s32 D_80800738_baflameline[19] = {0x1D09CE, 0x150002, 0xAE0016, 0x1000000E, 0x50005, 0x260000, 65436, 0, 0x640032,
    0x20018, 0, 0x17551755, 0x220040, 0x400099, 0x99002B, 0x4C004C, 0x1B015E, 0x15E011A,
    0};
s16 D_80800784_baflameline[10] = {518, 19, 1155, 27, 22, 22000, 10, 256, 0, 0};
u32 D_80800798_baflameline[2][3] = {{0xFF, 0xFF, 0x40}, {0xFF, 0x40, 0x20}};

s32 baflameline_entrypoint_0() 
{
    return 0x28;
}

void baflameline_entrypoint_1(PlayerState* self)
{
    s32 emitter;
    f32 sp90[3];
    f32 sp84[3];
    s32 pad;
    s32 i;

    emitter = func_800B53A4(0xE);
    ml_getScaledVec3f(sp90, self->flameline->unkC, self->flameline->unk18);
    ml_vec3f_add(sp90, self->flameline->unk0);
    for (i = 0; i < 7; i++)
    {
        func_800EFE50(sp84, self->flameline->unk0, sp90, ml_map_f((i + 0.5f) / 7.0f, 0.0f, 1.0f, 0.2f, 1.0f));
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
    func_800BA930((unkStruct800BA198*)self->flameline->unk1C, sp34[0], sp34[1], sp34[2], sp34[0], sp34[1], sp34[2]);
    func_800BABB8(self->flameline->unk1C, arg1, NULL, 1.0f, D_80800738_baflameline);
}

void baflameline_entrypoint_2(PlayerState* self)
{
    func_800C2FDC(self->flameline->unk20);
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
        self->flameline->unk24 = func_800C8A98();
        func_800C8F64(self->flameline->unk24, 0xB);
        func_800C8FE0(self->flameline->unk24, 0);
    }
    else
    {
        self->flameline->unk24 = 0;
    }
    self->flameline->unk20 = func_800C4350(0, NULL, D_80800784_baflameline);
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
    func_800C3058(self->flameline->unk20, ml_map_f(self->flameline->unk18, 0.0f, 300.0f, 5000.0f, 32000.0f));
    func_800C35E8(self->flameline->unk20, sp74);
    func_800C3BDC(self->flameline->unk20);
    if (self->flameline->unk24 != 0)
    {
        scale = self->flameline->unk18 * 0.5f;
        func_800EFE50(sp68, self->flameline->unk0, sp74, 0.5);
        func_800C8FE0(self->flameline->unk24, 1);
        func_800C8CB8(self->flameline->unk24, sp68);
        func_800C8E54(self->flameline->unk24, scale, self->flameline->unk18);
        func_800C8E84(self->flameline->unk24, D_80800798_baflameline[func_8001210C(1)]);
    }
    for (i = 0; i < 2; i++)
    {
        func_800EFE50(sp68, self->flameline->unk0, sp74, rand_fBounded(0.0f, 0.1f));
        func_80800184_baflameline(self, sp68);
        func_800EFE50(sp68, self->flameline->unk0, sp74, rand_fBounded(0.0f, 0.1f));
        func_80800184_baflameline(self, sp68);
    }
    for (i = 0; i < 3; i++)
    {
        func_800EFE50(sp68, self->flameline->unk0, sp74, (i + 0.5f) / 3.0f);
        func_8008EEC4(self, sp68, 45.0f, 0x26D);
    }
}
