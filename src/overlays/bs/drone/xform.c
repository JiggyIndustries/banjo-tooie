#include "bs/drone/xform.h"

s32 D_808011F0_bsdronexform[1] = {0x29001B};
static u32 D_808011F0_bsdronexform_rest[10] = {0xFFCEFFCE, 0x150066,  0xCC0025, 0x70007,  0x270000,
                                               0x12C0000,  0x12C002B, 0xA600A6, 0x161000, 0x0};
s32 D_8080121C_bsdronexform[11] = {0x110001D, 0x9BA0015, 0xB300CC, 0x180000, 3072, 0xC000022, 0x3330333, 0x3330333,
    0x2B00CC, 0xCC011A, 0};
s32 D_80801248_bsdronexform[11] = {0x110001D, 0x9B80015, 0x1900CC, 0x180000, 3840, 0xF000022, 0x3000300, 0x3000300,
    0x2B00A6, 0xA6011A, 0};
s32 D_80801274_bsdronexform[17] = {0x1110001D, 0x9E2002C, 0xFF6A000A, 0xFF6A0096, 0x320096, 0x1BFFCE, 0xFFCE0015, 153,
    0x220047, 0x510007, 0x70027, 300, 300, 0x2B0200, 0x2000016, 0x1000081A, 0};
s32 D_808012B8_bsdronexform[6] = {0x2CFED4, 0x96FED4, 0x12C00C8, 0x12C001B, 0xFF6AFF6A, 0x51A0000};
s32 D_808012D0_bsdronexform[8] = {0x2CFF9C, 0xAFF9C, 0x64000F, 0x64001B, 0xFD44FD44, 0x40066, 0x70003, 0x41A0000};
s32 D_808012F0_bsdronexform[17] = {0x1110001D, 0x9E5002C, 0xFFCE003C, 0xFFCE0032, 0x960032, 0x1BFFCE, 0xFFCE0015, 153,
    0x220047, 0x510007, 0x70027, 300, 300, 0x2B0200, 0x2000016, 0x1000081A, 0};
s32 D_80801334_bsdronexform[6] = {0x2CFE70, 0x96FE70, 0x19000C8, 0x190001B, 0xFF38FF38, 0x51A0000};
s32 D_8080134C_bsdronexform[9] = {0x2CFF38, 0xAFF38, 0xC80014, 0xC8001B, 0xFCAEFCAE, 0x40066, 0x70003, 0x41A0000, 0};
// TU-NOTE: the .bss is defined here ahead of its first use; IDO places .bss objects used before their definition first.
u8 D_80801370[64];

void func_80800000_bsdronexform(PlayerState* self, s32 emitter, AssetId sprite)
{
    func_800BABB8(emitter, NULL, NULL, 1.0f, D_808011F0_bsdronexform);
    func_800BA3FC(emitter, sprite);
}

void func_80800050_bsdronexform(PlayerState* self, s32 emitter, f32 arg2, f32 arg3)
{
    func_800BA930(emitter, arg2 * 30.0f, 10, arg3 * 30.0f, arg2 * 30.0f, 10, arg3 * 30.0f);
    func_800BA7C4(emitter, self->dronexform->unk14, self->dronexform->unk14);
}

void func_808000E4_bsdronexform(PlayerState* self)
{
    f32 angle;
    f32 sp48;
    f32 cosval;
    f32 sinval;
    f32 sp3C;
    f32 position[3];

    activePlayer_getCoords(position);
    sp3C = self->dronexform->unk8;
    sp48 = func_800F0F9C(sp3C, 0.38f);
    sinval = ml_sin2f(360.0f * sp48);
    cosval = ml_cos2f();
    position[0] += sinval * self->dronexform->unk18;
    position[1] += ml_mapNormal_f(func_800F0F9C(sp3C, 1.14f), 0.0f, 130.0f);
    position[2] += cosval * self->dronexform->unk18;
    func_80800050_bsdronexform(self, self->dronexform->unk4, sinval, cosval);
    func_800BA75C(self->dronexform->unk4, position);
    func_800BA22C(self->dronexform->unk4, 1);

    activePlayer_getCoords(position);
    angle = (1.0f - ml_remainder_f(sp48 + 0.5f, 1.0f)) * 360.0f;
    position[0] -= func_80013970(angle) * self->dronexform->unk18;
    position[1] += ml_mapNormal_f(func_800F0F9C(sp3C, 1.14f), 130.0f, 0.0f);
    position[2] -= func_800138D0(angle) * self->dronexform->unk18;
    func_80800050_bsdronexform(self, self->dronexform->unk0, sinval, cosval);
    func_800BA75C(self->dronexform->unk0, position);
    func_800BA22C(self->dronexform->unk0, 1);
}

void func_808002CC_bsdronexform(PlayerState* self)
{
    func_800B5450(self->dronexform->unk4);
    func_800B5450(self->dronexform->unk0);
}

void func_80800304_bsdronexform(PlayerState* self)
{
    self->dronexform->unk0 = func_800B53A4(0x32);
    func_80800000_bsdronexform(self, self->dronexform->unk0, 0x6F7);
    self->dronexform->unk4 = func_800B53A4(0x32);
    func_80800000_bsdronexform(self, self->dronexform->unk4, 0x6F8);
    self->dronexform->unk10 = 0.0f;
    self->dronexform->unk8 = 0.0f;
    self->dronexform->unkC = 1.0f;
    self->dronexform->unk18 = 55.0f;
    self->dronexform->unk14 = 0.35f;
    self->dronexform->unk1C = 0;
}

void func_808003BC_bsdronexform(PlayerState* self, f32 arg1)
{
    self->dronexform->unkC = arg1;
}

void func_808003CC_bsdronexform(PlayerState* self, f32 arg1)
{
    self->dronexform->unk18 = arg1;
}

void func_808003DC_bsdronexform(PlayerState* self, f32 arg1)
{
    self->dronexform->unk14 = arg1;
}

void func_808003EC_bsdronexform(PlayerState* self, f32 position[3])
{
    s32 emitter;

    func_800BABB8(0, position, NULL, 1.0f, D_8080121C_bsdronexform);
    func_800BABB8(0, position, NULL, 1.0f, D_80801248_bsdronexform);
    emitter = func_800BABB8(0, position, NULL, 1.0f, D_80801274_bsdronexform);
    emitter = func_800BABB8(emitter, position, NULL, 1.0f, D_808012B8_bsdronexform);
    func_800BABB8(emitter, position, NULL, 1.0f, D_808012D0_bsdronexform);
    emitter = func_800BABB8(0, position, NULL, 1.0f, D_808012F0_bsdronexform);
    emitter = func_800BABB8(emitter, position, NULL, 1.0f, D_80801334_bsdronexform);
    func_800BABB8(emitter, position, NULL, 1.0f, D_8080134C_bsdronexform);
}

void func_8080051C_bsdronexform(PlayerState* self)
{
    self->dronexform->unk10 -= time_getDelta();
    while (self->dronexform->unk10 < 0.0f) {
        func_808000E4_bsdronexform(self);
        self->dronexform->unk8 += 0.017f * self->dronexform->unkC;
        self->dronexform->unk10 += 0.017f;
    }
}

void bsdronexform_entrypoint_0(s32 arg0, s32 arg1)
{
    f32 scale[3];
    PlayerState* self = character_getPlayerState(arg1);
    s32 i;

    for (i = 0; i < 3; i++) {
        scale[i] = func_800F1074(self->dronexform->unk20 + ((f32)i / 3.0f) * 0.5f, 0.5f) * (self->dronexform->unk24 * self->dronexform->unk28) + self->dronexform->unk24;
    }
    func_800DFF64(arg0, 3, scale);
}

void func_8080069C_bsdronexform(PlayerState* self)
{
    func_8008C9D8(self, NULL);
}

void func_808006BC_bsdronexform(PlayerState* self)
{
    self->dronexform->unk20 = 0.0f;
    self->dronexform->unk24 = 1.0f;
    self->dronexform->unk28 = 0.0f;
    func_8008C9D8(self, _bsdronexform_entrypoint_0);
}

void func_80800704_bsdronexform(PlayerState* self, f32 arg1)
{
    self->dronexform->unk28 = arg1;
}

void func_80800714_bsdronexform(PlayerState* self, f32 arg1)
{
    self->dronexform->unk24 = arg1;
}

void func_80800724_bsdronexform(PlayerState* self)
{
    self->dronexform->unk20 += time_getDelta();
}

void func_80800758_bsdronexform(PlayerState* self, s32 next_state)
{
    AssetId anim;
    f32 duration;
    f32 position[3];
    s32 pad;

    self->dronexform->state = next_state;
    switch (next_state) {
    case 1:
        self->dronexform->unk1C = 1;
        self->dronexform->unk2C = player_getCoordVertical(self);
        func_808003BC_bsdronexform(self, 0.28f);
        func_808003CC_bsdronexform(self, 180.0f);
        func_808003DC_bsdronexform(self, 0.04f);
        func_80800704_bsdronexform(self, 0.05f);
        baphysics_set_type(self, BA_PHYSICS_7_FREEZE);
        _batimer_set(self, 0, 2.8f);
        func_8009DF18(self, 0x5D2, 1.0f, 20000);
        break;
    case 2:
        _batimer_set(self, 0, 0.5f);
        baphysics_set_type(self, BA_PHYSICS_B_TRANSFORM);
        break;
    case 3:
        _batimer_set(self, 0, 0.05f);
        break;
    case 4:
        _batimer_set(self, 0, 0.8f);
        break;
    case 5:
        player_getCoords(self, position);
        position[1] += 30.0f;
        func_800CA3F4(func_800A4C48(self), position, 80.0f);
        func_808003EC_bsdronexform(self, position);
        _batimer_set(self, 0, 0.1f);
        break;
    case 6:
        player_getCoords(self, position);
        func_800E1610(2, 80.0f, 0.85f, position);
        func_8009DE38(self, 0x490, 1.0f);
        func_800D5034(player_getTransformation(self), func_800A33F8(self));
        player_setTransformation(self, func_800A33F8(self));
        func_80092778(self);
        _badata_entrypoint_5(self, &anim, &duration);
        baanim_playForDuration_loopSmooth(self, anim, duration);
        _batimer_set(self, 0, 0.1f);
        break;
    case 7:
        _batimer_set(self, 0, 0.8f);
        break;
    case 8:
        _batimer_set(self, 0, 1.0f);
        break;
    case 9:
        self->dronexform->unk1C = 0;
        _batimer_set(self, 0, 0.7f);
        baphysics_set_type(self, BA_PHYSICS_7_FREEZE);
        break;
    }
}

void bsdronexform_entrypoint_1(PlayerState* self)
{
    func_800961AC(self, 1);
    func_800C59F0(0xFF, 0xFF, 0xFF);
    func_808002CC_bsdronexform(self);
    func_8080069C_bsdronexform(self);
    func_8009CEE8(self);
    baflag_clear(self, BA_FLAG_1B_TRANSFORMING);
    _badronemem_entrypoint_1(self);
}

void bsdronexform_entrypoint_2(PlayerState* self)
{
    f32 duration;
    AssetId anim;

    _badronemem_entrypoint_0(self, sizeof(BsDroneXform));
    _badata_entrypoint_2(self, &anim, &duration);
    baanim_playForDuration_loopSmooth(self, anim, duration);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_7_FREEZE);
    func_8009BA9C(self, NULL);
    func_8009B94C(self, NULL);
    func_8009BF5C(self, 0.0f);
    baroll_setIdeal(self, 0.0f);
    func_800961AC(self, 6);
    func_80800304_bsdronexform(self);
    func_808006BC_bsdronexform(self);
    self->dronexform->unk31 = player_getTransformation(self);
    self->dronexform->unk30 = func_800A33F8(self);
    baflag_set(self, BA_FLAG_1B_TRANSFORMING);
    self->dronexform->state = 0;
    func_80800758_bsdronexform(self, 1);
}

f32 func_80800B5C_bsdronexform(PlayerState* self, s32 id, f32 duration, f32 start, f32 end)
{
    return ml_map_f(_batimer_get(self, id), duration, 0.0f, start, end);
}

void bsdronexform_entrypoint_3(PlayerState* self)
{
    s32 done;

    if (self->dronexform->unk1C) {
        func_8080051C_bsdronexform(self);
    }
    func_80800724_bsdronexform(self);
    switch (self->dronexform->state) {
    case 1:
        done = _batimer_decrement(self, 0);
        player_setCoordVertical(self, func_80800B5C_bsdronexform(self, 0, 2.8f, 0.0f, 90.0f) + self->dronexform->unk2C);
        func_808003BC_bsdronexform(self, func_80800B5C_bsdronexform(self, 0, 2.8f, 0.28f, 1.0f));
        func_808003CC_bsdronexform(self, func_80800B5C_bsdronexform(self, 0, 2.8f, 180.0f, 55.0f));
        func_808003DC_bsdronexform(self, func_80800B5C_bsdronexform(self, 0, 2.8f, 0.04f, 0.35f));
        func_80800714_bsdronexform(self, func_80800B5C_bsdronexform(self, 0, 2.8f, 1.0f, 0.8f));
        func_80800704_bsdronexform(self, func_80800B5C_bsdronexform(self, 0, 2.8f, 0.05f, 0.4f));
        func_800C59F0(
            func_80800B5C_bsdronexform(self, 0, 2.8f, 255.0f, 200.0f),
            func_80800B5C_bsdronexform(self, 0, 2.8f, 255.0f, 80.0f),
            func_80800B5C_bsdronexform(self, 0, 2.8f, 255.0f, 80.0f)
        );
        if (done) {
            func_80800758_bsdronexform(self, 2);
        }
        break;
    case 2:
        done = _batimer_decrement(self, 0);
        func_80800704_bsdronexform(self, func_80800B5C_bsdronexform(self, 0, 0.5f, 0.4f, 0.6f));
        if (done) {
            func_80800758_bsdronexform(self, 3);
        }
        break;
    case 3:
        done = _batimer_decrement(self, 0);
        func_80800714_bsdronexform(self, func_80800B5C_bsdronexform(self, 0, 0.05f, 0.8f, 1.2f));
        if (done) {
            func_80800758_bsdronexform(self, 4);
        }
        break;
    case 4:
        done = _batimer_decrement(self, 0);
        func_80800714_bsdronexform(self, func_80800B5C_bsdronexform(self, 0, 0.8f, 1.2f, 0.09f));
        if (done) {
            func_80800758_bsdronexform(self, 5);
        }
        break;
    case 5:
        if (_batimer_decrement(self, 0)) {
            func_80800758_bsdronexform(self, 6);
        }
        break;
    case 6:
        if (_batimer_decrement(self, 0)) {
            func_80800758_bsdronexform(self, 7);
        }
        break;
    case 7:
        done = _batimer_decrement(self, 0);
        func_80800714_bsdronexform(self, func_80800B5C_bsdronexform(self, 0, 0.8f, 0.09f, 1.0f));
        if (done) {
            func_80800758_bsdronexform(self, 8);
        }
        break;
    case 8:
        func_808003DC_bsdronexform(self, func_80800B5C_bsdronexform(self, 0, 1.0f, 0.35f, 0.03f));
        func_80800704_bsdronexform(self, func_80800B5C_bsdronexform(self, 0, 1.0f, 0.6f, 0.05f));
        func_800C59F0(
            func_80800B5C_bsdronexform(self, 0, 1.0f, 200.0f, 255.0f),
            func_80800B5C_bsdronexform(self, 0, 1.0f, 80.0f, 255.0f),
            func_80800B5C_bsdronexform(self, 0, 1.0f, 80.0f, 255.0f)
        );
        if (_batimer_decrement(self, 0)) {
            func_80800758_bsdronexform(self, 9);
        }
        break;
    case 9:
        done = _batimer_decrement(self, 0);
        player_setCoordVertical(self, func_80800B5C_bsdronexform(self, 0, 0.7f, 90.0f, 0.0f) + self->dronexform->unk2C);
        if (done) {
            bs_setState(self, _badata_entrypoint_34(self));
        }
        break;
    }
}
