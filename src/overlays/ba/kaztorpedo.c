#include "ba/kaztorpedo.h"

typedef struct {
    f32 tail_bend;
    f32 tail_bend_target;
    f32 unk_8;
    u8 mode;
    u8 pad_D[3];
    f32 time_left;
    f32 spin_angle;
    f32 spin_rate;
    u8 sfx_handle;
} KazTorpedoUpdateState;
typedef struct {
    u8 pad_0[0xB0];
    KazTorpedoUpdateState *state;
    u8 pad_B4[0xD0];
    s32 unk_184;
} KazTorpedoUpdatePlayer;

s32 D_80800420_bakaztorpedo[8] = {0x2060013, 0x631001B, 0x1655F0, 0xA0100, 0x110000, 0, 0, 0};

s32 bakaztorpedo_entrypoint_0() 
{
    return 0x20;
}

f32 bakaztorpedo_entrypoint_1(PlayerState* self)
{
    return self->kaztorpedo->unk10;
}

void bakaztorpedo_entrypoint_2(PlayerState* self)
{
    func_8009EA08(self->kaztorpedo->unk10);
    func_800C2FDC(self->kaztorpedo->unk1C);
}

void bakaztorpedo_entrypoint_3(PlayerState* self)
{
    self->kaztorpedo->unk10 = 20.0f;
}

void bakaztorpedo_entrypoint_4(PlayerState* self)
{
    self->kaztorpedo->unk8 = 0.0f;
    self->kaztorpedo->unk0 = self->kaztorpedo->unk4 = self->kaztorpedo->unk8;
    self->kaztorpedo->unk10 = func_8009EA88();
    self->kaztorpedo->unkC = 1;
    self->kaztorpedo->unk18 = 0.0f;
    self->kaztorpedo->unk14 = self->kaztorpedo->unk18;
    self->kaztorpedo->unk1C = func_8009D454(self, 0, D_80800420_bakaztorpedo);
}

void bakaztorpedo_entrypoint_5(PlayerState* self, f32 arg1, f32 arg2)
{
    self->kaztorpedo->unk4 = arg1;
    self->kaztorpedo->unk8 = arg2;
}

void bakaztorpedo_entrypoint_6(PlayerState* self, s32 arg1)
{
    self->kaztorpedo->unkC = arg1;
}

void bakaztorpedo_entrypoint_7(PlayerState* self, f32 arg1)
{
    self->kaztorpedo->unk18 = arg1;
}

// Per frame: drain the torpedo time, update the HUD counter, spin the body bone and motor sfx
void bakaztorpedo_entrypoint_8(KazTorpedoUpdatePlayer *player)
{
    f32 drain_rate;
    f32 dt;
    f32 prev_time;
    Unkfunc_800E0960_1 *bones;
    s32 unk_0;
    s32 unk_1;
    s32 unk_2;
    s32 drain;
    s32 counter;
    f32 pitch;
    Vec3f pos;

    dt = time_getDelta();
    switch (player->state->mode) {
        case 2:
            drain_rate = 1.0f;
            break;
        case 3:
            drain_rate = 1.0f;
            break;
        case 4:
            drain_rate = 3.0f;
            break;
        default:
            drain_rate = 0.0f;
            break;
    }
    prev_time = player->state->time_left;
    unk_1 = func_8008E124(player);
    unk_2 = func_800C954C();
    unk_0 = func_800F8004(player->unk_184);
    drain = !unk_1 && !unk_2 && !unk_0;
    if (drain) {
        ml_timer_update(&player->state->time_left, dt * drain_rate);
    }
    if (prev_time > 0.1f && player->state->time_left <= 0.1f) {
        func_800FC660(0x19);
    }
    counter = player->state->time_left > 0.0f
                  ? (s32) ml_map_f(player->state->time_left, 0, 20.0f, 1.0f, 20.99f)
                  : 0;
    func_800D2498(0xCB, counter, 0);
    player->state->spin_angle =
        ml_normalizeAngle_f(player->state->spin_angle + player->state->spin_rate * dt);
    bones = func_80092AD8(player);
    func_800E0AF0(bones, 1.0f);
    func_800E0AFC(bones, 0x5D, 1.0f, 0, 0, player->state->spin_angle);
    if (player_inWater(player)) {
        player_getCoords(player, pos.f);
        pitch = ml_map_f(player->state->spin_rate, 300.0f, 1200.0f, 0.7f, 1.5f);
        func_800C35E8(player->state->sfx_handle, pos.f);
        func_800C31DC(player->state->sfx_handle, pitch);
        func_800C3BDC(player->state->sfx_handle);
    }
    player->state->tail_bend =
        func_800F15F8(player->state->tail_bend, player->state->tail_bend_target, dt * 100.0f);
    func_800E0AFC(bones, 0x6C, 1.0f, player->state->tail_bend, 0, 0);
    func_800E0AFC(bones, 0x6C, 1.0f, 0, player->state->unk_8, 0);
}
