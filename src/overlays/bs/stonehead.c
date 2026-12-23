#include "bs/stonehead.h"

extern void _bsstonehead_entrypoint_0(PlayerState *);
extern void _bsstonehead_entrypoint_1(PlayerState *);
extern void _bsstonehead_entrypoint_2(PlayerState *);
extern void _bsstonehead_entrypoint_6(PlayerState *);
extern void _bsstonehead_entrypoint_4(PlayerState *);
extern void _bsstonehead_entrypoint_5(PlayerState *);
extern void _bsstonehead_entrypoint_10(PlayerState *);
extern void _bsstonehead_entrypoint_8(PlayerState *);
extern void _bsstonehead_entrypoint_9(PlayerState *);
extern void _bsstonehead_entrypoint_12(PlayerState *);
extern void _bsstonehead_entrypoint_13(PlayerState *);
extern void _bsstonehead_entrypoint_14(PlayerState *);
extern void _bsstonehead_entrypoint_16(PlayerState *);
extern void _bsstonehead_entrypoint_17(PlayerState *);
extern void _bsstonehead_entrypoint_18(PlayerState *);
extern void _bsstonehead_entrypoint_22(PlayerState *);
extern void _bsstonehead_entrypoint_20(PlayerState *);
extern void _bsstonehead_entrypoint_21(PlayerState *);
extern void _bsstonehead_entrypoint_24(PlayerState *);
extern void _bsstonehead_entrypoint_25(PlayerState *);
extern void _bsstonehead_entrypoint_26(PlayerState *);
extern void _bsstonehead_entrypoint_28(PlayerState *);
extern void _bsstonehead_entrypoint_29(PlayerState *);
extern void _bsstonehead_entrypoint_30(PlayerState *);
extern void _bsstonehead_entrypoint_32(PlayerState *);
extern void _bsstonehead_entrypoint_33(PlayerState *);
extern void _bsstonehead_entrypoint_34(PlayerState *);
extern void _bsstonehead_entrypoint_36(PlayerState *);
extern void _bsstonehead_entrypoint_37(PlayerState *);
extern void _bsstonehead_entrypoint_38(PlayerState *);
extern void _bsstonehead_entrypoint_40(PlayerState *);
extern void _bsstonehead_entrypoint_41(PlayerState *);
extern void _bsstonehead_entrypoint_42(PlayerState *);

BsScript D_80801630_bsstonehead[4] = {
    _bsstonehead_entrypoint_0,
    _bsstonehead_entrypoint_1,
    _bsstonehead_entrypoint_2,
    func_80099B94
};
BsScript D_80801640_bsstonehead[4] = {
    _bsstonehead_entrypoint_6,
    _bsstonehead_entrypoint_4,
    _bsstonehead_entrypoint_5,
    _basudie_entrypoint_11
};
BsScript D_80801650_bsstonehead[4] = {
    _bsstonehead_entrypoint_10,
    _bsstonehead_entrypoint_8,
    _bsstonehead_entrypoint_9,
    _bsdrone_entrypoint_3
};
BsScript D_80801660_bsstonehead[4] = {
    _bsstonehead_entrypoint_12,
    _bsstonehead_entrypoint_13,
    _bsstonehead_entrypoint_14,
    func_80099B94
};
BsScript D_80801670_bsstonehead[4] = {
    _bsstonehead_entrypoint_16,
    _bsstonehead_entrypoint_17,
    _bsstonehead_entrypoint_18,
    func_80099B94
};
BsScript D_80801680_bsstonehead[4] = {
    _bsstonehead_entrypoint_22,
    _bsstonehead_entrypoint_20,
    _bsstonehead_entrypoint_21,
    func_80099B94
};
BsScript D_80801690_bsstonehead[4] = {
    _bsstonehead_entrypoint_24,
    _bsstonehead_entrypoint_25,
    _bsstonehead_entrypoint_26,
    func_80099AA8
};
BsScript D_808016A0_bsstonehead[4] = {
    _bsstonehead_entrypoint_28,
    _bsstonehead_entrypoint_29,
    _bsstonehead_entrypoint_30,
    func_80099B94
};
BsScript D_808016B0_bsstonehead[4] = {
    _bsstonehead_entrypoint_32,
    _bsstonehead_entrypoint_33,
    _bsstonehead_entrypoint_34,
    func_80099B94
};
BsScript D_808016C0_bsstonehead[4] = {
    _bsstonehead_entrypoint_36,
    _bsstonehead_entrypoint_37,
    _bsstonehead_entrypoint_38,
    func_80099B94
};
BsScript D_808016D0_bsstonehead[4] = {
    _bsstonehead_entrypoint_40,
    _bsstonehead_entrypoint_41,
    _bsstonehead_entrypoint_42,
    func_80099B94
};

void func_80800000_bsstonehead(PlayerState* self)
{
    if (bs_matchesNextStateType(self, BS_STATETYPE_3_STONY) == 0) {
        func_800947EC(self, 1, 0);
        func_80095A40(self);
        func_80092864(self, 1.0f);
        func_80095A74(self, 0);
    }
}

void func_80800060_bsstonehead(PlayerState* self)
{
    if (bs_matchesPreviousStateType(self, BS_STATETYPE_3_STONY) == 0) {
        func_800959C8(self, 65.0f, 35.0f);
        func_80092864(self, 0.8999939f);
        func_800947EC(self, 1, 1);
        func_80095A74(self, 1);
    }
}

void func_808000CC_bsstonehead(PlayerState* self)
{
    f32 zone_position;
    f32 max_velocity;

    zone_position = bastick_getZonePosition(self);
    if (_baattach_entrypoint_1(self) != 0) {
        max_velocity = 250.0f;
    } else if ((player_should_wade(self) != 0) && (player_isStable(self) != 0)) {
        max_velocity = 80.0f;
    } else {
        max_velocity = 400.0f;
    }
    if (bastick_getZone(self) == BS_STICK_ZONE_ID_0) {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
    } else {
        baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(zone_position, 30.0f, max_velocity));
    }
}

void func_80800194_bsstonehead(PlayerState* self, s32 arg1)
{
    AnimCtrl* anim_ctrl;

    anim_ctrl = baanim_getAnimCtrlPtr(self);
    if (self->unk15C.word == 0) {
        func_80800060_bsstonehead(self);
    }
    self->unk15C.word = arg1;
    switch (arg1) {
        case 1:
            if ((player_should_wade(self) != 0) && (player_isStable(self) != 0)) {
                self->unk16C = 150.0f;
            } else {
                self->unk16C = 600.0f;
            }
            func_8009DF94(self, SFX_5A7_PLAYER_ATTACK, 1.4f, 0x55F0);
            baflag_set(self, 0x20);
            _batimer_set(self, 0, 0.01f);
            func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_3_LOCKED_ROTATION);
            _badust_entrypoint_12(self, 2);
            baphysics_set_target_yaw(self, yaw_getIdeal(self));
            baphysics_set_target_horizontal_velocity(self, self->unk16C);
            baphysics_set_horizontal_velocity(self, yaw_getIdeal(self), baphysics_get_target_horizontal_velocity(self));
            anctrl_reset(anim_ctrl);
            anctrl_setIndex(anim_ctrl, ASSET_64_ANIM_BSSTONEHEAD_ATTACK);
            anctrl_setDuration(anim_ctrl, 1.0f);
            anctrl_setSubrange(anim_ctrl, 0.0f, 0.26f);
            anctrl_setPlaybackType(anim_ctrl, 1);
            anctrl_start(anim_ctrl);
            break;
        case 2:
            anctrl_setDuration(anim_ctrl, 5.0f);
            baanim_setEnd(self, 0.3078f);
            break;
        case 3:
            _badust_entrypoint_12(self, 1);
            baflag_clear(self, 0x20);
            anctrl_setDuration(anim_ctrl, 1.0f);
            baanim_setEnd(self, 1.0f);
            break;
        case 0:
            _badust_entrypoint_12(self, 1);
            baflag_clear(self, 0x20);
            func_80800000_bsstonehead(self);
            break;
    }
}

int func_808003B8_bsstonehead(PlayerState* self)
{
    return bakey_pressed(self, BUTTON_A) && !flag_getValue(FLAG2_65A_KICKBALL_ACTIVE);
}

BanjoStateId func_808003F4_bsstonehead(PlayerState* self, BanjoStateId next_state)
{
    if (bainput_should_enter_first_person(self) != 0) {
        next_state = _badrone_entrypoint_24(self);
    }
    if (bastick_getZone(self) > 0) {
        next_state = BS_STATE_B2_STONY_WALK;
    }
    if (func_808003B8_bsstonehead(self) != 0) {
        next_state = BS_STATE_AE_STONY_JUMP;
    }
    return next_state;
}

void bsstonehead_entrypoint_0(PlayerState* self)
{
    func_80800194_bsstonehead(self,0);
}

void bsstonehead_entrypoint_1(PlayerState* self)
{
    self->unk15C.word = 0;
    func_80800194_bsstonehead(self, 1);
}

void bsstonehead_entrypoint_2(PlayerState* self)
{
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    switch (self->unk15C.word) {
        case 1:
            if (baanim_isStopped(self) != 0) {
                func_80800194_bsstonehead(self, 2);
            }
            break;
        case 2:
            _batimer_decrement(self, 0);
            if (_batimer_isZero(self, 0) != 0) {
                self->unk16C -= 80.0f;
                baphysics_set_target_horizontal_velocity(self, self->unk16C);
                if (self->unk16C < 200.0f) {
                    func_80800194_bsstonehead(self, 3);
                }
            }
            break;
        case 3:
            ml_timer_update(&self->unk16C, 0.8f);
            if (baanim_isStopped(self) != 0) {
                next_state = BS_STATE_B3_STONY_IDLE;
            }
            if (baanim_getTimer(self) > 0.8f) {
                next_state = func_808003F4_bsstonehead(self, next_state);
            }
            break;
    }
    bs_setState(self, next_state);
}

BsScript bsstonehead_entrypoint_3(s32 idx)
{
    return D_80801630_bsstonehead[idx];
}

void func_808005F0_bsstonehead(PlayerState* self, s32 arg1)
{
    AnimCtrl* anim_ctrl;

    switch (arg1) {
        case 1:
            anim_ctrl = baanim_getAnimCtrlPtr(self);
            self->unk16C = 250.0f;
            _basudie_entrypoint_2(self, 250.0f, 420.0f, -1200.0f);
            anctrl_reset(anim_ctrl);
            anctrl_setSmoothTransition(anim_ctrl, 0);
            anctrl_setIndex(anim_ctrl, ASSET_33_ANIM_BSSTONEHEAD_DIE);
            anctrl_setSubrange(anim_ctrl, 0.0f, 0.46f);
            anctrl_setDuration(anim_ctrl, 2.5f);
            anctrl_setPlaybackType(anim_ctrl, 1);
            anctrl_start(anim_ctrl);
            func_8009D820(self, 1.8f);
            break;
        case 2:
            baanim_setEnd(self, 1.0f);
            func_8009DF94(self, SFX_417_HITTING_AN_ENEMY_3, 0.8f, 0x4650);
            func_8009DF18(self, SFX_428_BANJO_AYE_2, 1.8f, 0x4650);
            break;
        case 3:
            break;
    }
    self->unk15C.word = arg1;
}

void bsstonehead_entrypoint_4(PlayerState* self)
{
    func_80800060_bsstonehead(self);
    self->unk15C.word = 0;
    func_808005F0_bsstonehead(self, 1);
}

void bsstonehead_entrypoint_5(PlayerState* self)
{
    _basudie_entrypoint_5(self);
    baphysics_set_target_horizontal_velocity(self, self->unk16C);
    switch (self->unk15C.word) {
        case 1:
            if (player_isStable(self) != 0) {
                func_808005F0_bsstonehead(self, 2);
            }
            break;
        case 2:
            func_808005F0_bsstonehead(self, 3);
            break;
        case 3:
            if (self->unk16C > 0.0f) {
                self->unk16C = ml_max_f(0.0f, self->unk16C - 10.0f);
            }
            break;
    }
    bs_setState(self, BS_STATE_0_INVALID);
}

void bsstonehead_entrypoint_6(PlayerState* self)
{
    _basudie_entrypoint_6(self);
}

BsScript bsstonehead_entrypoint_7(s32 idx)
{
    return D_80801640_bsstonehead[idx];
}

void bsstonehead_entrypoint_8(PlayerState* self)
{
    func_80800060_bsstonehead(self);
    _bsdrone_entrypoint_0(self);
}
void bsstonehead_entrypoint_9(PlayerState* self)
{
    _bsdrone_entrypoint_1(self);
}
void bsstonehead_entrypoint_10(PlayerState* self)
{
    func_80800000_bsstonehead(self);
    _bsdrone_entrypoint_2(self);
}
BsScript bsstonehead_entrypoint_11(s32 idx)
{
    return D_80801650_bsstonehead[idx];
}

void func_808008CC_bsstonehead(PlayerState* self, s32 arg1)
{
    AnimCtrl* anim_ctrl;

    switch (arg1) {
        case 0:
            break;
        case 1:
            anim_ctrl = baanim_getAnimCtrlPtr(self);
            anctrl_reset(anim_ctrl);
            anctrl_setIndex(anim_ctrl, ASSET_122_ANIM_BSSTONEHEAD_JUMP);
            anctrl_setStart(anim_ctrl, 0.6364f);
            anctrl_setSubrange(anim_ctrl, 0.6364f, 0.7576f);
            anctrl_setDuration(anim_ctrl, 4.0f);
            anctrl_setPlaybackType(anim_ctrl, 1);
            anctrl_start(anim_ctrl);
            func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
            break;
        case 2:
            baanim_setEndAndDuration(self, 1.0f, 0.8f);
            break;
        case 3:
            func_800A2E18(self);
            baphysics_set_target_horizontal_velocity(self, 0.0f);
            break;
    }
    self->unk15C.word = arg1;
}

void bsstonehead_entrypoint_12(PlayerState* self)
{
    func_808008CC_bsstonehead(self,0);
    func_80800000_bsstonehead(self);
}

void bsstonehead_entrypoint_13(PlayerState* self)
{
    func_80800060_bsstonehead(self);
    self->unk15C.word = 1;
    func_808008CC_bsstonehead(self, 1);
}

void bsstonehead_entrypoint_14(PlayerState* self)
{
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    func_808000CC_bsstonehead(self);
    func_8009D3A8(self, 0);
    switch (self->unk15C.word) {
        case 1:
            if (func_8008DF8C(self, 0x82) != 0) {
                func_808008CC_bsstonehead(self, 2);
            }
            break;
        case 2:
            if (player_isStable(self) != 0) {
                func_808008CC_bsstonehead(self, 3);
            }
            break;
        case 3:
            if (baanim_isStopped(self) != 0) {
                next_state = BS_STATE_B3_STONY_IDLE;
            }
            break;
    }
    if (player_isStable(self) != 0) {
        next_state = func_808003F4_bsstonehead(self, next_state);
    }
    bs_setState(self, next_state);
}

BsScript bsstonehead_entrypoint_15(s32 idx)
{
    return D_80801660_bsstonehead[idx];
}

void func_80800B38_bsstonehead(PlayerState* self, s32 arg1)
{
    AnimCtrl* anim_ctrl;

    switch (arg1) {
        case 0:
            baphysics_set_target_horizontal_velocity(self, 0.0f);
            baphysics_reset_gravity(self);
            break;
        case 1:
            anim_ctrl = baanim_getAnimCtrlPtr(self);
            _baattach_entrypoint_6(self, 3, 0, 0);
            anctrl_reset(anim_ctrl);
            anctrl_setIndex(anim_ctrl, ASSET_122_ANIM_BSSTONEHEAD_JUMP);
            anctrl_setDuration(anim_ctrl, 0.8f);
            anctrl_setSubrange(anim_ctrl, 0.0f, 0.6364f);
            anctrl_setPlaybackType(anim_ctrl, 1);
            anctrl_start(anim_ctrl);
            func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
            if (bastick_distance(self) != 0.0f) {
                yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
            }
            baphysics_set_target_yaw(self, yaw_getIdeal(self));
            func_808000CC_bsstonehead(self);
            baphysics_set_horizontal_velocity(self, yaw_getIdeal(self), baphysics_get_target_horizontal_velocity(self));
            baphysics_set_vertical_velocity(self, 576.0f);
            baphysics_set_gravity(self, -1200.0f);
            func_8009D7A4(self, 1.35f, 1.45f);
            break;
        case 2:
            baanim_setEndAndDuration(self, 0.7576f, 4.0f);
            break;
        case 3:
            baanim_setEndAndDuration(self, 1.0f, 0.8f);
            break;
        case 4:
            func_800A2E18(self);
            break;
    }
    self->unk15C.word = arg1;
}

void bsstonehead_entrypoint_16(PlayerState* self)
{
    func_80800B38_bsstonehead(self,0);
    func_80800000_bsstonehead(self);
}

void bsstonehead_entrypoint_17(PlayerState* self)
{
    func_80800060_bsstonehead(self);
    self->unk15C.word = 0;
    func_80800B38_bsstonehead(self, 1);
}

void bsstonehead_entrypoint_18(PlayerState* self)
{
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    func_808000CC_bsstonehead(self);
    if ((bakey_released(self, BUTTON_A) != 0) && (baphysics_get_vertical_velocity(self) > 0.0f)) {
        baphysics_reset_gravity(self);
    }
    switch (self->unk15C.word) {
        case 1:
            if (func_8008DF8C(self, 0x82) != 0) {
                func_80800B38_bsstonehead(self, 3);
            } else if (baanim_isStopped(self) != 0) {
                func_80800B38_bsstonehead(self, 2);
            }
            break;
        case 2:
            if (func_8008DF8C(self, 0x82) != 0) {
                func_80800B38_bsstonehead(self, 3);
            }
            break;
        case 3:
            func_8009D3A8(self, 0);
            if (player_isStable(self) != 0) {
                func_80800B38_bsstonehead(self, 4);
            }
            break;
        case 4:
            func_8009D3A8(self, 0);
            if (baanim_isStopped(self) != 0) {
                next_state = BS_STATE_B3_STONY_IDLE;
            }
            break;
    }
    if (player_isStable(self) != 0) {
        next_state = func_808003F4_bsstonehead(self, next_state);
    }
    bs_setState(self, next_state);
}

BsScript bsstonehead_entrypoint_19(s32 idx)
{
    return D_80801670_bsstonehead[idx];
}

void bsstonehead_entrypoint_20(PlayerState* self)
{
    func_80800060_bsstonehead(self);
    baanim_playForDuration_loopStartingAt(self, ASSET_62_ANIM_BSSTONEHEAD_WALK, 0.8f, 0.4f);
    func_8009FFD8(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    func_8008C9F0(self, 30.0f, 400.0f, 1.0f, 0.45f);
    func_800909CC(self);
}

void bsstonehead_entrypoint_21(PlayerState* self)
{
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    func_8009D3A8(self, 0);
    func_808000CC_bsstonehead(self);
    func_800A2CE8(self, 0.1f, 4);
    func_800A2CE8(self, 0.6f, 3);
    if ((bastick_getZone(self) == BS_STICK_ZONE_ID_0) && (func_8009BCD4(self, 1.0f) != 0)) {
        next_state = BS_STATE_B3_STONY_IDLE;
    }
    if (player_isSliding(self) != 0) {
        next_state = _badrone_entrypoint_25(self);
    }
    if (func_8008DD04(self) != 0) {
        next_state = 0xAD;
    }
    if (func_808003B8_bsstonehead(self) != 0) {
        next_state = BS_STATE_AE_STONY_JUMP;
    }
    if (bakey_pressed(self, BUTTON_B) != 0) {
        next_state = BS_STATE_B4_STONY_ATTACK;
    }
    if (bakey_newlyReleased(self, BUTTON_Z) != 0) {
        _baattach_entrypoint_6(self, 1, bakey_func_80091940(self, BUTTON_Z, 1), 0);
    }
    bs_setState(self, next_state);
}

void bsstonehead_entrypoint_22(PlayerState* self)
{
    func_80800000_bsstonehead(self);
    func_80090A2C(self);
}
BsScript bsstonehead_entrypoint_23(s32 idx)
{
    return D_80801680_bsstonehead[idx];
}

void bsstonehead_entrypoint_24(PlayerState* self)
{
    _baspin_entrypoint_1(self);
    func_80800000_bsstonehead(self);
}
void bsstonehead_entrypoint_25(PlayerState* self)
{
    func_80800060_bsstonehead(self);
    _baattach_entrypoint_6(self, 3, 0, 0);
    _baspin_entrypoint_2(self, ASSET_63_ANIM_BSSTONEHEAD_IDLE, 1.8f, 2, 0);
}

void bsstonehead_entrypoint_26(PlayerState* self)
{
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (_baspin_entrypoint_3(self) == 2) {
        next_state = BS_STATE_B3_STONY_IDLE;
    }
    bs_setState(self, next_state);
}

BsScript bsstonehead_entrypoint_27(s32 idx)
{
    return D_80801690_bsstonehead[idx];
}

void bsstonehead_entrypoint_28(PlayerState* self)
{
    _babounce_entrypoint_3(self);
    func_80800000_bsstonehead(self);
}
void bsstonehead_entrypoint_29(PlayerState* self)
{
    func_80800060_bsstonehead(self);
    _baattach_entrypoint_6(self, 3, 0, 0);
    _babounce_entrypoint_4(self, 2);
    _babounce_entrypoint_5(self, ASSET_122_ANIM_BSSTONEHEAD_JUMP, 0.7518f);
}

void bsstonehead_entrypoint_30(PlayerState* self)
{
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (_babounce_entrypoint_2(self) != 0) {
        func_808000CC_bsstonehead(self);
    }
    if (_babounce_entrypoint_9(self) != 0) {
        next_state = BS_STATE_B3_STONY_IDLE;
    }
    bs_setState(self, next_state);
}

BsScript bsstonehead_entrypoint_31(s32 idx)
{
    return D_808016A0_bsstonehead[idx];
}

void bsstonehead_entrypoint_32(PlayerState* self)
{
    _bsrest_entrypoint_14(self);
    func_80800000_bsstonehead(self);
}
void bsstonehead_entrypoint_33(PlayerState* self)
{
    func_80800060_bsstonehead(self);
    _bsrest_entrypoint_16(self);
}
void bsstonehead_entrypoint_34(PlayerState* self)
{
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (_bsrest_entrypoint_20(self) != 0) {
        next_state = _bsrest_entrypoint_13(self);
    }
    bs_setState(self, next_state);
}

BsScript bsstonehead_entrypoint_35(s32 idx)
{
    return D_808016B0_bsstonehead[idx];
}

void bsstonehead_entrypoint_36(PlayerState* self)
{
    func_80800000_bsstonehead(self);
}

void bsstonehead_entrypoint_37(PlayerState* self)
{
    func_80800060_bsstonehead(self);
    baanim_playForDuration_loopSmooth(self, ASSET_63_ANIM_BSSTONEHEAD_IDLE, 6.1f);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_3_LOCKED_ROTATION);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    _batimer_set(self, 1, 3.0f);
}

void bsstonehead_entrypoint_38(PlayerState* self)
{
    BanjoStateId next_state;
    f32 step;
    f32 speed;

    next_state = BS_STATE_0_INVALID;
    speed = ml_map_f(_batimer_get(self, 1), 0.0f, 3.0f, 30.0f, 800.0f);
    step = time_getDelta() * speed;
    yaw_setIdeal(self, yaw_getIdeal(self) + step);
    yaw_applyIdeal(self);
    if (_batimer_decrement(self, 1) != 0) {
        next_state = BS_STATE_B3_STONY_IDLE;
    }
    bs_setState(self, next_state);
}

BsScript bsstonehead_entrypoint_39(s32 idx)
{
    return D_808016C0_bsstonehead[idx];
}

void bsstonehead_entrypoint_40(PlayerState* self)
{
    func_80800000_bsstonehead(self);
    func_80090A2C(self);
}
void bsstonehead_entrypoint_41(PlayerState* self)
{
    func_80800060_bsstonehead(self);
    baanim_playForDuration_loopSmooth(self, ASSET_63_ANIM_BSSTONEHEAD_IDLE, 6.1f);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    func_800909CC(self);
}

void bsstonehead_entrypoint_42(PlayerState* self)
{
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (func_8008DD04(self) != 0) {
        next_state = 0xAD;
    }
    next_state = func_808003F4_bsstonehead(self, next_state);
    if (player_isSliding(self) != 0) {
        next_state = _badrone_entrypoint_25(self);
    }
    if (bakey_pressed(self, BUTTON_B) != 0) {
        next_state = BS_STATE_B4_STONY_ATTACK;
    }
    if (bakey_newlyReleased(self, BUTTON_Z) != 0) {
        _baattach_entrypoint_6(self, 1, bakey_func_80091940(self, BUTTON_Z, 1), 0);
    }
    if (bainput_should_enter_first_person(self) != 0) {
        next_state = _badrone_entrypoint_24(self);
    }
    next_state = func_800A02DC(self, next_state);
    bs_setState(self, next_state);
}

BsScript bsstonehead_entrypoint_43(s32 idx)
{
    return D_808016D0_bsstonehead[idx];
}
