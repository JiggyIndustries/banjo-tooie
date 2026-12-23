#include "ba/egg/setup.h"

s16 D_80800860_baeggsetup[8] = {33, 29, 30, 20, 0, 0, 0, 0};

s32 baeggsetup_entrypoint_0(void) 
{
    return 0x28;
}

s32 func_80800008_baeggsetup(PlayerState* self)
{
    return bs_currentStateHasFlag(self, 2) == 0;
}

void baeggsetup_entrypoint_1(s32 arg0)
{
    f32 sp54[3];
    f32 sp48[3];
    f32 sp3C[3];
    PlayerState* player;

    player = character_getPlayerState(arg0);
    ml_vec3f_copy(sp54, player->eggsetup->unk0);
    ml_vec3f_copy(sp3C, player->eggsetup->unkC);
    ml_vec3f_copy(sp48, player->eggsetup->unk18);
    switch (player->eggsetup->unk24)
    {
    case 1:
        _cheggnormal_entrypoint_1(sp54, sp3C, sp48, arg0);
        break;
    case 2:
        _cheggfire_entrypoint_1(sp54, sp3C, sp48, arg0);
        break;
    case 3:
        _cheggice_entrypoint_1(sp54, sp3C, sp48, arg0);
        break;
    case 4:
        _chegggrenade_entrypoint_2(sp54, sp3C, sp48, arg0);
        break;
    case 5:
        _bababykaz_entrypoint_13(player);
        _cheggclockwork_entrypoint_1(sp54, sp3C, sp48, arg0, func_80800008_baeggsetup(player));
        break;
    case 7:
        _chegggolden_entrypoint_1(sp54, sp3C, sp48, arg0);
        break;
    }
}

void baeggsetup_entrypoint_2(PlayerState* self, s32 arg1, f32 arg2, f32 arg3)
{
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp28[3];

    func_80094C0C(self, arg1);
    player_getCoords(self, sp28);
    sp28[1] += arg2;
    ml_vec3f_copy(sp4C, sp28);
    player_getRotation(self, sp40);
    sp40[1] = ml_normalizeAngle_f(sp40[1] + 180.0f);
    ml_vec3f_getVecFromYaw(sp34, sp40[1], arg3);
    ml_vec3f_add(sp28, sp34);
    sp40[1] += rand_f() * 6.0f - 3.0f;
    ml_vec3f_getVecFromYaw(sp34, sp40[1], 200.0f);
    sp34[1] = rand_f() * 20.0f + 700.0f;
    ml_vec3f_copy(self->eggsetup->unk0, sp4C);
    ml_vec3f_copy(self->eggsetup->unkC, sp28);
    ml_vec3f_copy(self->eggsetup->unk18, sp34);
    self->eggsetup->unk24 = arg1;
    _chbaddiesetup_entrypoint_1(&_baeggsetup_entrypoint_1, self->unk184);
}

void baeggsetup_entrypoint_3(s32 arg0, s32 arg1, f32 arg2[3], f32 arg3[3], f32 arg4[3])
{
    PlayerState* player;

    player = character_getPlayerState(arg0);
    switch (arg1)
    {
    case 1:
        _cheggnormal_entrypoint_2(arg2, arg3, arg4, arg0);
        break;
    case 2:
        _cheggfire_entrypoint_2(arg2, arg3, arg4, arg0);
        break;
    case 3:
        _cheggice_entrypoint_2(arg2, arg3, arg4, arg0);
        break;
    case 4:
        _chegggrenade_entrypoint_3(arg2, arg3, arg4, arg0);
        break;
    case 5:
        _bababykaz_entrypoint_13(player);
        _cheggclockwork_entrypoint_1(arg2, arg3, arg4, arg0, func_80800008_baeggsetup(player));
        break;
    case 7:
        _chegggolden_entrypoint_2(arg2, arg3, arg4, arg0);
        break;
    case 6:
        _cheggproximity_entrypoint_1(arg2, arg3, arg4, arg0);
        break;
    }
}

void baeggsetup_entrypoint_4(s32 arg0)
{
    PlayerState* player;

    player = character_getPlayerState(arg0);
    baeggsetup_entrypoint_3(arg0, player->eggsetup->unk24, player->eggsetup->unk0, player->eggsetup->unkC, player->eggsetup->unk18);
}

void baeggsetup_entrypoint_5(PlayerState* self, s32 arg1, f32 arg2, f32 arg3)
{
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp20[3];

    func_80094C0C(self, arg1);
    player_getCoords(self, sp20);
    sp20[1] += arg2;
    ml_vec3f_copy(sp44, sp20);
    player_getRotation(self, sp38);
    ml_vec3f_getVecFromYaw(sp2C, sp38[1], arg3);
    ml_vec3f_add(sp20, sp2C);
    sp38[1] += 0.0f;
    ml_vec3f_getVecFromYaw(sp2C, sp38[1], 800.0f);
    sp2C[1] = 0.0f;
    ml_vec3f_copy(self->eggsetup->unk0, sp44);
    ml_vec3f_copy(self->eggsetup->unkC, sp20);
    ml_vec3f_copy(self->eggsetup->unk18, sp2C);
    self->eggsetup->unk24 = arg1;
    _chbaddiesetup_entrypoint_1(&_baeggsetup_entrypoint_4, self->unk184);
}

void baeggsetup_entrypoint_6(PlayerState* self, s32 arg1, f32 arg2[3], f32 arg3[3], f32 arg4[3])
{
    func_80094C0C(self, arg1);
    ml_vec3f_copy(self->eggsetup->unk0, arg2);
    ml_vec3f_copy(self->eggsetup->unkC, arg3);
    ml_vec3f_copy(self->eggsetup->unk18, arg4);
    self->eggsetup->unk24 = arg1;
    _chbaddiesetup_entrypoint_1(&_baeggsetup_entrypoint_4, self->unk184);
}

void baeggsetup_entrypoint_7(PlayerState* self, void (*arg1)(s32))
{
    _chbaddiesetup_entrypoint_1(arg1, self->unk184);
}

void baeggsetup_entrypoint_8(PlayerState* self, s32 arg1)
{
    s32 sfx;
    f32 volume;
    s32 pad;
    f32 pos[3];

    volume = 1.0f;
    sfx = 0;
    switch (arg1)
    {
    case 1:
        sfx = 0x4000 + SFX_43E_KAZOOIE_HEGH;
        break;
    case 2:
        sfx = 0x4000 + SFX_590_FIRE_EGG_SHOOT;
        break;
    case 3:
        sfx = 0x4000 + SFX_597_ICE_EGG_SHOOT;
        break;
    case 4:
        sfx = 0x4000 + SFX_591_GRENADE_EGG_SHOOT;
        break;
    case 5:
        sfx = 0x4000 + SFX_58F_CLOCKWORK_EGG_SHOOT;
        break;
    case 6:
        sfx = 0x4000 + SFX_58F_CLOCKWORK_EGG_SHOOT;
        break;
    case 7:
        sfx = 0x4000 + SFX_43E_KAZOOIE_HEGH;
        break;
    }
    if (sfx != 0)
    {
        player_getCoords(self, pos);
        func_8009DAAC(&sfx, &volume);
        func_800C4B64(volume);
        func_800C4B70(0x7FFF);
        func_800C4B7C(sfx);
        func_8010D930(0xB, -1, pos, D_80800860_baeggsetup);
    }
}

void baeggsetup_entrypoint_9(PlayerState* self)
{
    s32 sfx;
    f32 volume;
    s32 pad;
    f32 pos[3];

    sfx = 0;
    volume = 1.4f;
    switch (player_getCurrentEggType(self))
    {
    case 1:
        sfx = SFX_42B_POOP_NOISE;
        break;
    case 2:
        sfx = SFX_42B_POOP_NOISE;
        break;
    case 3:
        sfx = SFX_42B_POOP_NOISE;
        break;
    case 4:
        sfx = SFX_42B_POOP_NOISE;
        break;
    case 5:
        sfx = SFX_42B_POOP_NOISE;
        break;
    case 6:
        sfx = SFX_42B_POOP_NOISE;
        break;
    case 7:
        sfx = SFX_42B_POOP_NOISE;
        break;
    }
    if (sfx != 0)
    {
        player_getCoords(self, pos);
        func_8009DAAC(&sfx, &volume);
        func_800C4B64(volume);
        func_800C4B70(0x6D60);
        func_800C4B7C(sfx);
        func_8010D930(0xB, -1, pos, D_80800860_baeggsetup);
    }
}

void baeggsetup_entrypoint_10(PlayerState* self)
{
    f32 pos[3];

    player_getCoords(self, pos);
    func_800C4B64(1.0f);
    func_800C4B70(0x7FFF);
    func_800C4B7C(SFX_4A5_KAZOOIE_CHOKING_UP);
    func_8010D930(0xA, -1, pos, D_80800860_baeggsetup);
}
