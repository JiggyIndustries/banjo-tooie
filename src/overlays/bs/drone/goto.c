#include "bs/drone/goto.h"

s32 func_8080009C_bsdronegoto(PlayerState* self);
void func_80800150_bsdronegoto(PlayerState* self);
void func_8080032C_bsdronegoto(PlayerState* self);

void func_80800000_bsdronegoto(PlayerState* self, s32 state) {
    switch (self->unk190.state) {
    case 1:
        func_80800148_bsdronegoto(self);
        break;
    case 2:
        func_8080032C_bsdronegoto(self);
        break;
    }
    self->unk190.state = state;
    switch (state) {
    case 1:
        func_808000C0_bsdronegoto(self);
        break;
    case 2:
        func_80800150_bsdronegoto(self);
        break;
    }
}

s32 func_8080009C_bsdronegoto(PlayerState* self) {
    return player_getTransformation(self) != TRANSFORM_12_T_REX_SMALL;
}

void func_808000C0_bsdronegoto(PlayerState* self)
{
    func_8009B7C0(self);
}

void func_808000E0_bsdronegoto(PlayerState* self) {
    s32 cond;

    func_8009B7C0(self);
    cond = func_8080009C_bsdronegoto(self) && player_inWater(self);
    if (cond || player_isStable(self)) {
        func_80800000_bsdronegoto(self, 2);
    }
}

void func_80800148_bsdronegoto(PlayerState* self) {}

void func_80800150_bsdronegoto(PlayerState* self) {
    f32 duration;
    f32 sp38;
    f32 sp2C[3];
    AssetId anim;

    _badata_entrypoint_1(self, &anim, &duration);
    baanim_playForDuration_loopSmooth(self, anim, duration);
    _badrone_entrypoint_8(self, sp2C, &duration, &sp38);
    _bamovegoto_entrypoint_0(self);
    _bamovegoto_entrypoint_12(self, sp2C);
    if (duration != 0.0f) {
        _bamovegoto_entrypoint_9(self, 1);
        _bamovegoto_entrypoint_7(self, duration);
    } else {
        _bamovegoto_entrypoint_9(self, 2);
        _bamovegoto_entrypoint_8(self, sp38);
    }
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_0_NONE);
    self->unk198 = func_80095898(self);
    if (_badrone_entrypoint_7(self)) {
        func_800961A0(self, 0);
        _bamovegoto_entrypoint_10(self, 1);
    } else {
        func_800961A0(self, 1);
    }
    _bamovegoto_entrypoint_13(self);
}

void func_8080026C_bsdronegoto(PlayerState* self) {
    f32 yaw;
    f32 sp28[3];
    BanjoStateId next;

    baphysics_get_velocity_vec3f(self, sp28);
    if (func_800F1EA4(sp28, &yaw)) {
        yaw_setIdeal(self, yaw);
    }
    func_8009FF00(self);
    if (_bamovegoto_entrypoint_4(self) && self->unk194.count == 0) {
        self->unk194.count++;
        if (_badrone_entrypoint_9(self) == 1) {
            if (bs_isUncontrolled(self)) {
                next = _badata_entrypoint_32(self);
            } else {
                next = _badata_entrypoint_34(self);
            }
            bs_setState(self, next);
        }
        _badrone_entrypoint_6(self);
    }
}

void func_8080032C_bsdronegoto(PlayerState* self) {
    func_800961A0(self, self->unk198);
}

void bsdronegoto_entrypoint_0(PlayerState* self) {
    self->unk190.state = 0;
    self->unk194.count = 0;
    _gcgoto_entrypoint_14(1);
    baenablemask_push(self, 0x3F);
    if (!player_isStable(self) && _badata_entrypoint_14(self)) {
        func_80800000_bsdronegoto(self, 1);
    } else {
        func_80800000_bsdronegoto(self, 2);
    }
}

void bsdronegoto_entrypoint_1(PlayerState* self) {
    switch (self->unk190.state) {
    case 1:
        func_808000E0_bsdronegoto(self);
        break;
    case 2:
        func_8080026C_bsdronegoto(self);
        break;
    }
}

void bsdronegoto_entrypoint_2(PlayerState* self) {
    func_80800000_bsdronegoto(self, 0);
    baenablemask_pop(self);
    _gcgoto_entrypoint_14(0);
}

void bsdronegoto_entrypoint_3(PlayerState* self) {
    if (self->unk194.count) {
        func_80099B94(self);
        return;
    }
    switch (bs_getInterruptType(self)) {
    case 0x56:
    case 0x5D:
    case 0x61:
    case 0x62:
    case 0x63:
    case 0x95:
    case 0x96:
        func_80099B94(self);
        break;
    case 0x8F:
        _bamovegoto_entrypoint_1(self);
        bs_setInterruptResponse(self, 2);
        break;
    default:
        func_80099AA8(self);
        break;
    }
}
