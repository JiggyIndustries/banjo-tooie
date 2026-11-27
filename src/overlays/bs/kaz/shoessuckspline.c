#include "common.h"

#include "bs/kaz/shoessuckspline.h"

BsScript D_80800470_bskazshoessuckspline[4] = {
    _bskazshoessuckspline_entrypoint_1,
    _bskazshoessuckspline_entrypoint_2,
    _bskazshoessuckspline_entrypoint_3,
    _bskazshoessuckspline_entrypoint_0
};
BsScript D_80800480_bskazshoessuckspline[4] = {
    _bskazshoessuckspline_entrypoint_7,
    _bskazshoessuckspline_entrypoint_5,
    _bskazshoessuckspline_entrypoint_6,
    _bskazshoessuckspline_entrypoint_0
};

void bskazshoessuckspline_entrypoint_0(PlayerState *self) {
    f32 sp24[3];

    if ((_bashoes_entrypoint_1(self) == SHOETYPE_CLAW_CLAMBER) && (bs_getInterruptType(self) == 0x58)) {
        if (baflag_isTrue(self, BA_FLAG_3D) == 0) {
            func_80099A7C(self, sp24);
            if (_bashoessuck_entrypoint_5(self, sp24) != 0) {
                baflag_set(self, BA_FLAG_3D);
                bs_setState(self, BS_STATE_188);
                bs_setInterruptResponse(self, 2);
            }
        }
    } else {
        func_80099B94(self);
    }
}

void func_808000A4_bskazshoessuckspline(PlayerState *self) {
    if (bs_stateHasFlag(self, bs_getPreviousState(self), 0x800) == 0) {
        _bashoessuck_entrypoint_3(self);
        func_80092880(self, 0);
        func_800A2018(self, 3);
        func_800A4DA4(self, 0x19);
    }
}

void func_80800110_bskazshoessuckspline(PlayerState *self) {
    if (bs_stateHasFlag(self, bs_getNextState(self), 0x800) == 0) {
        _bashoessuck_entrypoint_2(self);
        baflag_clear(self, BA_FLAG_3D);
        func_80092880(self, 1);
        func_800A2018(self, -1);
        func_800A4E30(self);
    }
}

void bskazshoessuckspline_entrypoint_1(PlayerState *self) {
    func_80800110_bskazshoessuckspline(self);
    _bskaz_entrypoint_2(self);
}

void bskazshoessuckspline_entrypoint_2(PlayerState *self) {
    _bskaz_entrypoint_1(self);
    func_808000A4_bskazshoessuckspline(self);
    _bskazmove_entrypoint_5(self, 4);
    func_8009FFD8(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_1_DEFAULT, 9, 0x12);
}

void bskazshoessuckspline_entrypoint_3(PlayerState *self) {
    BanjoStateId next_state;
    f32 sp20[3];

    next_state = BS_STATE_0_INVALID;
    bafalldamage_start(self);
    _bskazmove_entrypoint_6(self);
    _bskazmove_entrypoint_0(self);
    _bashoessuck_entrypoint_4(self);
    if ((bastick_getZone(self) == BS_STICK_ZONE_ID_0) && (func_8009BCD4(self, 1) != 0)) {
        next_state = BS_STATE_187;
    }
    if (bakey_pressed(self, BUTTON_A) != 0) {
        next_state = _bskaz_entrypoint_3(self);
    }
    if ((_bamovespline_entrypoint_1(self, 100) != 0) || (_bashoes_entrypoint_1(self) != SHOETYPE_CLAW_CLAMBER)) {
        next_state = BS_STATE_DF;
    }
    if (_bamovespline_entrypoint_3(self) != 0) {
        next_state = BS_STATE_C7;
    }
    if (_bamovespline_entrypoint_2(self) != 0) {
        if (_bashoes_entrypoint_2(self) == 2) {
            _bashoessuck_entrypoint_1(self, sp20);
            next_state = _badrone_entrypoint_23(self, sp20);
        } else {
            next_state = BS_STATE_C7;
        }
    }
    bs_setState(self, next_state);
}

BsScript bskazshoessuckspline_entrypoint_4(s32 idx) {
    return D_80800470_bskazshoessuckspline[idx];
}

void bskazshoessuckspline_entrypoint_5(PlayerState *self) {
    _bskaz_entrypoint_1(self);
    func_808000A4_bskazshoessuckspline(self);
    baanim_playForDuration_loopSmooth(self, ASSET_A4_ANIM_BSKAZSHOESSUCKSPLINE, 6.5);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 9, 0x12);
    baphysics_set_target_horizontal_velocity(self, 0);
}

void bskazshoessuckspline_entrypoint_6(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if ((baflag_isTrue(self, BA_FLAG_3D) != 0) && (_bashoes_entrypoint_1(self) == SHOETYPE_CLAW_CLAMBER)) {
        _bashoessuck_entrypoint_4(self);
        if (bastick_getZone(self) > BS_STICK_ZONE_ID_0) {
            next_state = BS_STATE_188;
        }
    } else {
        if (func_8008DD04(self) != 0) {
            next_state = BS_STATE_DF;
        } else {
            next_state = BS_STATE_BB;
        }
    }
    bs_setState(self, next_state);
}

void bskazshoessuckspline_entrypoint_7(PlayerState *self) {
    func_80800110_bskazshoessuckspline(self);
    _bskaz_entrypoint_2(self);
}

BsScript bskazshoessuckspline_entrypoint_8(s32 idx) {
    return D_80800480_bskazshoessuckspline[idx];
}
