#include "core2/1EEBEA0.h"

s32 character_getPlayerState_noarg();

s32 func_801125B0() 
{
    return 0x10;
}

void func_801125B8(PlayerState* self) {
    self->ncUnk4C->unk0 = 0.0f;
    self->ncUnk4C->unk4 = 0.0f;
    self->ncUnk4C->unk8 = 0.0f;
}

void func_801125D8(PlayerState* self, f32 arg1) {
    self->ncUnk4C->unk8 = arg1;
}

f32 func_801125E8(PlayerState* self) {
    return self->ncUnk4C->unkC;
}

int func_801125F4_impl()
{
    s32 player;
    s32 unk_0;
    s32 unk_1;

    player = character_getPlayerState_noarg();
    unk_0 = func_8009D2E4(player);
    unk_1 = func_8009BAF4(player);
    return unk_0 == 1 && unk_1 == 2;
}

void func_80112648(PlayerState* self) {
    s32 character;
    f32 sp30[3];

    character = func_80110840(self);
    self->ncUnk4C->unk0 = ml_absNormalizeAngle_f(func_800F5CC0(character) + 90.0f);
    if (90.0f < self->ncUnk4C->unk0) {
        self->ncUnk4C->unk0 = 180.0f - self->ncUnk4C->unk0;
    } else if (self->ncUnk4C->unk0 < -90.0f) {
        self->ncUnk4C->unk0 = -180.0f - self->ncUnk4C->unk0;
    }
    self->ncUnk4C->unk4 = func_800F5CEC(character);
    func_800F5D70(character, sp30);
    if (ml_vec2f_magnitude(sp30) < 0.01f || func_800F5B0C(character) || !func_801125F4(character)) {
        self->ncUnk4C->unk4 = 0.0f;
    }
    self->ncUnk4C->unkC = -self->ncUnk4C->unk0 * self->ncUnk4C->unk4 * self->ncUnk4C->unk8;
}

f32 func_80112788(PlayerState* self) {
    return self->ncUnk4C->unk8;
}
