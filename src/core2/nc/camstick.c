#include "core2/nc/camstick.h"


s32 func_801125B0(void) 
{
    return 0x10;
}

void func_801125B8(DynCam* self) {
    self->ncUnk4C->unk0 = 0.0f;
    self->ncUnk4C->unk4 = 0.0f;
    self->ncUnk4C->unk8 = 0.0f;
}

void func_801125D8(DynCam* self, f32 arg1) {
    self->ncUnk4C->unk8 = arg1;
}

f32 func_801125E8(DynCam* self) {
    return self->ncUnk4C->unkC;
}

int func_801125F4(s32 player_id)
{
    PlayerState *player;
    s32 unk_0;
    s32 unk_1;

    player = character_getPlayerState(player_id);
    unk_0 = func_8009D2E4(player);
    unk_1 = baphysics_get_physics_type(player);
    return unk_0 == 1 && unk_1 == 2;
}

void func_80112648(DynCam* self) {
    s32 character;
    f32 sp30[3];

    character = func_80110840(self);
    self->ncUnk4C->unk0 = ml_absNormalizeAngle_f(character_bastickGetAngle(character) + 90.0f);
    if (90.0f < self->ncUnk4C->unk0) {
        self->ncUnk4C->unk0 = 180.0f - self->ncUnk4C->unk0;
    } else if (self->ncUnk4C->unk0 < -90.0f) {
        self->ncUnk4C->unk0 = -180.0f - self->ncUnk4C->unk0;
    }
    self->ncUnk4C->unk4 = character_bastickGetDistance(character);
    character_get_velocity_vec3f(character, sp30);
    if (ml_vec2f_magnitude(sp30) < 0.01f || func_800F5B0C(character) || !func_801125F4(character)) {
        self->ncUnk4C->unk4 = 0.0f;
    }
    self->ncUnk4C->unkC = -self->ncUnk4C->unk0 * self->ncUnk4C->unk4 * self->ncUnk4C->unk8;
}

f32 func_80112788(DynCam* self) {
    return self->ncUnk4C->unk8;
}
