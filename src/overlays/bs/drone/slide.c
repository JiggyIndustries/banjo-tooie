#include "bs/drone/slide.h"

void func_808001F4_bsdroneslide(PlayerState *player, f32 slope_yaw);

void func_80800000_bsdroneslide(PlayerState *self, s32 anim, f32 duration) {
    baanim_playForDuration_loopSmooth(self, anim, duration);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_3_LOCKED_ROTATION);
    bapitch_setAngularVelocity(self, 800.0f, 8.0f);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    func_8009D658(self);
    _batimer_set(self, 0xA, 1.0f);
}

void func_80800080_bsdroneslide(PlayerState *self, s32 arg1) {
    f32 duration;
    s32 anim;

    switch (arg1) {
        case 1:
            _badata_entrypoint_13(self, &anim, &duration);
            func_80800000_bsdroneslide(self, anim, duration);
            break;
        case 2:
            _badata_entrypoint_12(self, &anim, &duration);
            func_80800000_bsdroneslide(self, anim, duration);
            break;
    }
    self->unk190.bytes[0] = arg1;
}

s32 func_80800110_bsdroneslide(PlayerState *self, f32 *arg1, f32 *arg2) {
    f32 sp1C[3];

    player_getFloorNormal(self, sp1C);
    return func_800F1988(sp1C, arg1, arg2);
}

void bsdroneslide_entrypoint_0(PlayerState *self) {
    f32 angle;
    f32 sp30;
    f32 yaw;
    s32 mode;

    self->unk190.bytes[0] = 0;
    mode = 1;
    if (player_isSliding(self) != 0) {
        func_80800110_bsdroneslide(self, &sp30, &yaw);
        angle = ml_normalizeAngle_f(yaw_get(self) - yaw);
        if ((angle < 90.0f) || (270.0f < angle)) {
            mode = 2;
        }
        baphysics_set_target_yaw(self, yaw);
    }
    func_80800080_bsdroneslide(self, mode);
}

// Steer the slide yaw with the stick (max 60 degrees).
void func_808001F4_bsdroneslide(PlayerState *player, f32 slope_yaw)
{
    f32 stick_angle;
    f32 steer;
    f32 target_yaw;

    if (bastick_distance(player) != 0.0f) {
        stick_angle = bastick_getAngleRelativeToBanjo(player);
        slope_yaw += ml_clamp_abs_f(mlDiffDegF(stick_angle, slope_yaw), 60.0f);
    }
    target_yaw = baphysics_get_target_yaw(player);
    steer = mlDiffDegF(slope_yaw, target_yaw);
    steer *= time_getDelta();
    target_yaw += steer;
    // Matching: the empty if blocks are needed for the match.
    if (1) {
    }
    if (1) {
    }
    baphysics_set_target_yaw(player, target_yaw);
    func_800A4DA4(player, 8);
}

void bsdroneslide_entrypoint_1(PlayerState *self) {
    BanjoStateId next_state;
    f32 yaw;
    f32 sp2C;

    next_state = BS_STATE_0_INVALID;
    func_8009D658(self);
    _batimer_decrement(self, 0xA);
    if (player_isSliding(self) != 0) {
        if (func_80800110_bsdroneslide(self, &sp2C, &yaw) != 0) {
            if (self->unk190.bytes[0] == 1) {
                yaw_setIdeal(self, yaw + 180.0f);
                bapitch_setIdeal(self, -sp2C);
            } else {
                yaw_setIdeal(self, yaw);
                bapitch_setIdeal(self, sp2C);
            }
            baphysics_set_target_horizontal_velocity(self, ml_map_f(sp2C, 20.0f, 60.0f, 550.0f, 700.0f));
            func_808001F4_bsdroneslide(self, yaw);
        } else {
            baphysics_set_target_horizontal_velocity(self, 500.0f);
        }
        _badust_entrypoint_7(self);
    } else {
        next_state = _badata_entrypoint_24(self);
    }
    if (player_inWater(self) != 0) {
        next_state = _badata_entrypoint_24(self);
    }
    if ((_batimer_isZero(self, 0xA) != 0) && (bakey_pressed(self, BUTTON_A) != 0)) {
        next_state = _badata_entrypoint_25(self);
    }
    bs_setState(self, next_state);
}

void bsdroneslide_entrypoint_2(PlayerState *self) {
    bapitch_setIdeal(self, 0.0f);
    func_800A4E30(self);
}
