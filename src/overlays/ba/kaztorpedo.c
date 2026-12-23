#include "ba/kaztorpedo.h"

s16 D_80800420_bakaztorpedo[16] = {518, 19, SFX_631_KAZOOIE_TALON_TORPEDO_LOOP, 27, 22, 22000, 10, 256, 17, 0, 0, 0, 0, 0, 0, 0};

s32 bakaztorpedo_entrypoint_0(void) 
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
    sfxsource_freeSfxsourceByIndex(self->kaztorpedo->unk1C);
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
void bakaztorpedo_entrypoint_8(PlayerState *player)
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
    f32 pos[3];

    dt = time_getDelta();
    switch (player->kaztorpedo->unkC) {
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
    prev_time = player->kaztorpedo->unk10;
    unk_1 = bs_isUncontrolled(player);
    unk_2 = func_800C954C();
    unk_0 = func_800F8004(player->unk184);
    drain = !unk_1 && !unk_2 && !unk_0;
    if (drain) {
        ml_timer_update(&player->kaztorpedo->unk10, dt * drain_rate);
    }
    if (prev_time > 0.1f && player->kaztorpedo->unk10 <= 0.1f) {
        func_800FC660(0x19);
    }
    counter = player->kaztorpedo->unk10 > 0.0f
                  ? (s32) ml_map_f(player->kaztorpedo->unk10, 0, 20.0f, 1.0f, 20.99f)
                  : 0;
    func_800D2498(0xCB, counter, 0);
    player->kaztorpedo->unk14 =
        ml_normalizeAngle_f(player->kaztorpedo->unk14 + player->kaztorpedo->unk18 * dt);
    bones = func_80092AD8(player);
    func_800E0AF0(bones, 1.0f);
    func_800E0AFC(bones, 0x5D, 1.0f, 0, 0, player->kaztorpedo->unk14);
    if (player_inWater(player)) {
        player_getCoords(player, pos);
        pitch = ml_map_f(player->kaztorpedo->unk18, 300.0f, 1200.0f, 0.7f, 1.5f);
        sfxsource_set_position(player->kaztorpedo->unk1C, pos);
        sfxsource_setPitch(player->kaztorpedo->unk1C, pitch);
        func_800C3BDC(player->kaztorpedo->unk1C);
    }
    player->kaztorpedo->unk0 =
        func_800F15F8(player->kaztorpedo->unk0, player->kaztorpedo->unk4, dt * 100.0f);
    func_800E0AFC(bones, 0x6C, 1.0f, player->kaztorpedo->unk0, 0, 0);
    func_800E0AFC(bones, 0x6C, 1.0f, 0, player->kaztorpedo->unk8, 0);
}
