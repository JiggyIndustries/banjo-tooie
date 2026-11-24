#include "core2/1E76CC0.h"

s16 D_80119200[4] = {1400, 1401, 1402, 1403};
s16 D_80119208[4] = {1404, 1405, 1406, 1407};
s16 D_80119210[8] = {262, 7, 0, 0, 0, 0, 0, 0};

s32 func_8009D3D0() 
{
    return 0x20;
}

s32 func_8009D3D8(PlayerState* self)
{
    return func_8009E674(self, 0x2);
}

void func_8009D3F8(u8 id, s32 arg1)
{
    PlayerState* self = character_getPlayerState(arg1);

    func_8009DB04(self, 0x411, self->unk104->unk14, 0x55F0);
    func_800C2FDC(self->unk104->unk1);
    self->unk104->unk1 = 0;
}

s32 func_8009D454(PlayerState* self, u8 arg1, s32* arg2)
{
    f32 pos[3];

    player_getCoords(self, pos);
    if (arg1 == 0) {
        arg1 = func_800C4350(arg1, pos, D_80119210);
    }
    return func_800C4350(arg1, pos, arg2);
}

void func_8009D4A8(PlayerState* self, void* arg1)
{
    f32 pos[3];

    player_getCoords(self, pos);
    func_800C4AF0(pos, arg1);
}

void func_8009D4D8(PlayerState* self)
{
    self->unk104->unk18 = 0;
    self->unk104->unk1C = 1;
    self->unk104->unk8 = 0;
    self->unk104->unkC = 0;
    self->unk104->unk10 = 0;
    self->unk104->unk0 = func_800C2E04();
    func_800C330C(self->unk104->unk0, 3);
    func_800C3418(self->unk104->unk0, 0);
    func_800C431C(self->unk104->unk0, 0);
    self->unk104->unk14 = 1.0f;
    self->unk104->unk1 = 0;
    self->unk104->unk2 = func_800C2E04();
    func_800C3418(self->unk104->unk2, 0);
    func_800C431C(self->unk104->unk2, 0);
    self->unk104->unk3 = func_800C2E04();
    func_800C3418(self->unk104->unk3, 0);
    func_800C431C(self->unk104->unk3, 0);
    self->unk104->unk4 = 0;
}

void func_8009D5E0(PlayerState* self)
{
    if (self->unk104->unk1 != 0) {
        func_800C2FDC(self->unk104->unk1);
    }
    func_800C2FDC(self->unk104->unk0);
    func_800C2FDC(self->unk104->unk3);
    func_800C2FDC(self->unk104->unk2);
    if (self->unk104->unk4 != 0) {
        func_800C2FDC(self->unk104->unk4);
    }
}

void func_8009D658(PlayerState* self)
{
    f32 pos[3];

    if (self->unk104->unk1 == 0) {
        self->unk104->unk1 = func_800C2E04();
        func_800C301C(self->unk104->unk1, 0x410);
        func_800C3394(self->unk104->unk1, func_8009D3F8, self->unk184);
        func_800C3058(self->unk104->unk1, 0x6D60);
        func_800C330C(self->unk104->unk1, 2);
        func_800C3418(self->unk104->unk1, 0);
        func_800C431C(self->unk104->unk1, 0);
    }
    player_getCoords(self, pos);
    self->unk104->unk14 += rand_f() * 0.1f - 0.05f;
    self->unk104->unk14 = ml_max_f(self->unk104->unk14, 0.9f);
    self->unk104->unk14 = ml_min_f(self->unk104->unk14, 1.5f);
    func_800C35E8(self->unk104->unk1, pos);
    func_800C31DC(self->unk104->unk1, self->unk104->unk14);
    func_800C3BDC(self->unk104->unk1);
}

void func_8009D7A4(PlayerState* self, f32 min, f32 max)
{
    func_8009DF18(self, D_80119208[self->unk104->unk18], rand_fBounded(min, max), 0x61A8);
    self->unk104->unk18++;
    if (self->unk104->unk18 >= 3) {
        self->unk104->unk18 = 0;
    }
}

void func_8009D820(PlayerState* self, f32 volume)
{
    s32 sfx;

    if (rand_f() < 0.5f) {
        sfx = 0x585;
    } else {
        sfx = 0x586;
    }
    func_8009DE38(self, sfx, volume);
}

void func_8009D874(PlayerState* self)
{
    func_8009DE38(self, 0x442E, 1.117f);
}

void func_8009D89C(PlayerState* self, f32 volume)
{
    f32 pos[3];

    player_getCoords(self, pos);
    func_800C35E8(self->unk104->unk0, pos);
    func_800C301C(self->unk104->unk0, D_80119200[self->unk104->unk8]);
    func_800C31DC(self->unk104->unk0, volume);
    func_800C3BDC(self->unk104->unk0);
    self->unk104->unk8++;
    if (self->unk104->unk8 >= 4) {
        self->unk104->unk8 = 0;
    }
}

void func_8009D940(PlayerState* self, s32 sfx, f32 volume, s32 sampleRate)
{
    f32 pos[3];

    func_8009DAAC(&sfx, &volume);
    player_getCoords(self, pos);
    func_800C35E8(self->unk104->unk0, pos);
    func_800C301C(self->unk104->unk0, sfx);
    func_800C31DC(self->unk104->unk0, volume);
    func_800C3058(self->unk104->unk0, sampleRate);
    func_800C3BDC(self->unk104->unk0);
}

void func_8009D9D4(PlayerState* self)
{
    f32 volume;
    s32 sfx;
    s32 sampleRate;

    if (!_badata_entrypoint_17(self, self->unk104->unkC, &sfx, &volume, &sampleRate)) {
        self->unk104->unkC = 0;
    } else {
        self->unk104->unkC++;
    }
    func_8009D940(self, sfx, volume, sampleRate);
}

void func_8009DA40(PlayerState* self)
{
    f32 volume;
    s32 sfx;
    s32 sampleRate;

    if (!_badata_entrypoint_19(self, self->unk104->unkC, &sfx, &volume, &sampleRate)) {
        self->unk104->unkC = 0;
    } else {
        self->unk104->unkC++;
    }
    func_8009D940(self, sfx, volume, sampleRate);
}

void func_8009DAAC(s32* sfx, f32* volume)
{
    s32 flags = *sfx & ~0xFFF;

    *sfx &= 0xFFF;
    if (flags == 0x4000 && bs_getDragonKazooieState()) {
        *volume -= 0.2f;
    }
}

void func_8009DB04(PlayerState* self, s32 sfx, f32 volume, s32 sampleRate)
{
    f32 pos[3];

    func_8009DAAC(&sfx, &volume);
    player_getCoords(self, pos);
    if (func_8009D3D8(self)) {
        func_800C4208(sfx, volume, sampleRate, pos, 250.0f, 5.4e+03f);
    } else {
        func_800C4244((Unk80132ED0*)sfx, volume, sampleRate, pos, 250.0f, 5.4e+03f);
    }
}

void func_8009DBB0(PlayerState* self, s32 sfx, f32 min, f32 max, s32 sampleRate)
{
    func_8009DB04(self, sfx, rand_fBounded(min, max), sampleRate);
}

void func_8009DBF0(PlayerState* self, s32 sfx, f32 volume)
{
    f32 pos[3];

    func_8009DAAC(&sfx, &volume);
    player_getCoords(self, pos);
    if (func_8009D3D8(self)) {
        func_800C4208(sfx, volume, 0x55F0, pos, 250.0f, 5.4e+03f);
    } else {
        func_800C4244((Unk80132ED0*)sfx, volume, 0x55F0, pos, 250.0f, 5.4e+03f);
    }
}

void func_8009DC98(PlayerState* self, s32 sfx, f32 min, f32 max)
{
    func_8009DBB0(self, sfx, min, max, 0x55F0);
}

void func_8009DCCC(PlayerState* self, u8 id, s32 sfx, f32 volume, s32 sampleRate)
{
    f32 pos[3];

    func_8009DAAC(&sfx, &volume);
    player_getCoords(self, pos);
    func_800C2E40(id);
    func_800C431C(id, 0);
    if (func_8009D3D8(self)) {
        func_800C3418(id, 1);
    } else {
        func_800C3418(id, 0);
    }
    if (self->unk104->unk1C) {
        func_800C35E8(id, pos);
    } else {
        func_800C368C(id, 0);
    }
    func_800C33DC(id, 0);
    func_800C330C(id, 3);
    func_800C301C(id, sfx);
    func_800C31DC(id, volume);
    func_800C3058(id, sampleRate);
    func_800C3BDC(id);
}

u8 func_8009DDD0(PlayerState* self)
{
    return self->unk104->unk2;
}

void func_8009DDDC(PlayerState* self)
{
    f32 pos[3];

    player_getCoords(self, pos);
    func_800C35E8(self->unk104->unk3, pos);
}

void func_8009DE14(PlayerState* self)
{
    func_800C3D78(self->unk104->unk2);
}

void func_8009DE38(PlayerState* self, s32 sfx, f32 volume)
{
    func_8009DCCC(self, self->unk104->unk2, sfx, volume, 0x55F0);
}

void func_8009DE74(PlayerState* self, s32 sfx, f32 min, f32 max)
{
    func_8009DCCC(self, self->unk104->unk2, sfx, rand_fBounded(min, max), 0x55F0);
}

void func_8009DEC0(PlayerState* self, s32 sfx, f32 min, f32 max, s32 minRate, s32 maxRate)
{
    func_8009DCCC(self, self->unk104->unk2, sfx, rand_fBounded(min, max), rand_iBounded(minRate, maxRate));
}

void func_8009DF18(PlayerState* self, s32 sfx, f32 volume, s32 sampleRate)
{
    func_8009DCCC(self, self->unk104->unk2, sfx, volume, sampleRate);
}

void func_8009DF58(PlayerState* self, s32 sfx, f32 volume)
{
    func_8009DCCC(self, self->unk104->unk3, sfx, volume, 0x55F0);
}

void func_8009DF94(PlayerState* self, s32 sfx, f32 volume, s32 sampleRate)
{
    func_8009DCCC(self, self->unk104->unk3, sfx, volume, sampleRate);
}

void func_8009DFD4(PlayerState* self, s32 sfx, f32 min, f32 max, s32 minRate, s32 maxRate)
{
    func_8009DCCC(self, self->unk104->unk3, sfx, rand_fBounded(min, max), rand_iBounded(minRate, maxRate));
}

void func_8009E02C(PlayerState* self)
{
    func_8009DF18(self, 0x417, 0.8f, 0x7FFF);
}

void func_8009E058(PlayerState* self)
{
    func_8009DF18(self, 0x417, 0.8f, 0x4650);
}

void func_8009E084(PlayerState* self)
{
    func_8009DF18(self, 0x417, 1.0f, 0x36B0);
}

void func_8009E0AC(PlayerState* self, s32 arg1)
{
    self->unk104->unk1C = arg1;
}

void func_8009E0B8(PlayerState* self)
{
    func_800C3CE8(self->unk104->unk0);
}

void func_8009E0DC(PlayerState* self)
{
    func_800C3CE8(self->unk104->unk2);
}

void func_8009E100(PlayerState* self)
{
    func_800C3CE8(self->unk104->unk3);
}
