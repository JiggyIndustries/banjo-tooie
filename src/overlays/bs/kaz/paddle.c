#include "common.h"

#include "bs/kaz/paddle.h"

void func_80800164_bskazpaddle(PlayerState *self);
void func_80800190_bskazpaddle(PlayerState *self);
void func_808002A0_bskazpaddle(PlayerState *self);
void func_80800448_bskazpaddle(PlayerState *self);
void func_80800468_bskazpaddle(PlayerState *self);
void func_80800518_bskazpaddle(PlayerState *self);
void func_80800664_bskazpaddle(PlayerState *self);
void func_8080068C_bskazpaddle(PlayerState *self);
void func_8080070C_bskazpaddle(PlayerState *self);
void func_80800818_bskazpaddle(PlayerState *self);
void func_80800838_bskazpaddle(PlayerState *self);
void func_80800894_bskazpaddle(PlayerState *self);
void func_808008EC_bskazpaddle(PlayerState *self);
void func_80800914_bskazpaddle(PlayerState *self);
void func_8080093C_bskazpaddle(PlayerState *self);
void func_808009FC_bskazpaddle(PlayerState *self);
void func_80800990_bskazpaddle(PlayerState *self);
void func_808009B8_bskazpaddle(PlayerState *self);

BsScript D_80800A50_bskazpaddle[4] = {
    func_80800164_bskazpaddle,
    func_80800190_bskazpaddle,
    func_808002A0_bskazpaddle,
    func_80099B94
};
BsScript D_80800A60_bskazpaddle[4] = {
    func_80800448_bskazpaddle,
    func_80800468_bskazpaddle,
    func_80800518_bskazpaddle,
    func_80099B94
};
BsScript D_80800A70_bskazpaddle[4] = {
    func_80800664_bskazpaddle,
    func_8080068C_bskazpaddle,
    func_8080070C_bskazpaddle,
    func_80099B94
};
BsScript D_80800A80_bskazpaddle[4] = {
    func_80800818_bskazpaddle,
    func_80800838_bskazpaddle,
    func_80800894_bskazpaddle,
    func_80099B94
};
BsScript D_80800A90_bskazpaddle[4] = {
    func_808008EC_bskazpaddle,
    func_80800914_bskazpaddle,
    func_8080093C_bskazpaddle,
    func_80099B94
};
BsScript D_80800AA0_bskazpaddle[4] = {
    func_808009FC_bskazpaddle,
    func_80800990_bskazpaddle,
    func_808009B8_bskazpaddle,
    _bsdrone_entrypoint_3
};

void func_80800000_bskazpaddle(PlayerState *self) {
    if (bs_nextStateHasFlag(self, 1) == 0) {
        baphysics_reset_terminal_velocity(self);
        baphysics_reset_gravity(self);
        func_800961AC(self, 1);
        bastick_func_8009F258(self);
        func_800A1040(self);
        _bskaz_entrypoint_2(self);
    }
}

void func_80800068_bskazpaddle(PlayerState *self) {
    if (bs_previousStateHasFlag(self, 1) == 0) {
        _bskaz_entrypoint_1(self);
        baphysics_set_gravity(self, 100);
        baphysics_set_terminal_velocity(self, 133.33);
        bastick_setZoneMax(self, 0, 0.03);
        bastick_setZoneMax(self, 1, 1);
        func_800961AC(self, 3);
        func_800A106C(self, 30, 50);
    }
}

void func_80800100_bskazpaddle(PlayerState *self) {
    f32 sp1C;

    sp1C = bastick_getZonePosition(self);
    if (bastick_getZone(self) == BS_STICK_ZONE_ID_0) {
        baphysics_set_target_horizontal_velocity(self, 0);
        return;
    }
    baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp1C, 30, 350));
}

void func_80800164_bskazpaddle(PlayerState *self) {
    baphysics_reset_terminal_and_grav(self);
    func_800961AC(self, 1);
}

void func_80800190_bskazpaddle(PlayerState *self) {
    AnimCtrl *animCtrl;
    f32 sp28;

    animCtrl = baanim_getAnimCtrlPtr(self);
    baphysics_set_gravity(self, 0);
    baphysics_set_terminal_velocity(self, -399.99);
    func_800961AC(self, 3);
    func_8009BC5C(self, 2);
    func_800A046C(self);
    sp28 = func_800A3298(self);
    anctrl_reset(animCtrl);
    anctrl_setIndex(animCtrl, ASSET_139_ANIM_BSKAZPADDLE);
    anctrl_setPlaybackType(animCtrl, 2);
    anctrl_setDuration(animCtrl, 1.2);
    anctrl_setStart(animCtrl, 0.6412);
    anctrl_start(animCtrl);
    self->unk16C = ml_map_f(sp28, 40, 1000, -300, -1200.0f);
    baphysics_set_vertical_velocity(self, self->unk16C);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 3, BA_PHYSICS_6_AIRBORNE);
}

void func_808002A0_bskazpaddle(PlayerState *self) {
    BanjoStateId next_state;
    f32 sp40[3];
    Emitter *sp3C;

    next_state = BS_STATE_0_INVALID;
    player_getCoords(self, sp40);
    sp40[1] = sp40[1] + 60.0f;
    sp3C = func_8009FBB0(self, sp40, 20);
    func_800BA930(sp3C, -30, -30, -30, 30, 30, 30);
    func_800BA22C(sp3C, 1);
    if (self->unk16C < 0.0f) {
        self->unk16C += ml_max_f(mlAbsF(self->unk16C) * 0.1f, 50);
        baphysics_set_vertical_velocity(self, self->unk16C);
    }
    if (player_isStable(self) != 0) {
        next_state = BS_STATE_15D;
    }
    if (player_inWater(self) == 0) {
        next_state = BS_STATE_BB;
    }
    if (baphysics_get_vertical_velocity(self) >= 0.0f) {
        next_state = BS_STATE_15D;
    }
    bs_setState(self, next_state);
}

BsScript bskazpaddle_entrypoint_0(s32 idx) {
    return D_80800A50_bskazpaddle[idx];
}

void func_808003F4_bskazpaddle(PlayerState *self, f32 arg1[3]) {
    Emitter *sp2C;

    sp2C = func_8009FBB0(self, arg1, 40);
    func_800BA930(sp2C, 0, 100, 0, 0, 100, 0);
    func_800BA22C(sp2C, 1);
}

void func_80800448_bskazpaddle(PlayerState *self) {
    func_80800000_bskazpaddle(self);
}

void func_80800468_bskazpaddle(PlayerState *self) {
    func_80800068_bskazpaddle(self);
    baanim_playForDuration_loopSmooth(self, ASSET_139_ANIM_BSKAZPADDLE, 0.7);
    func_8008CA4C(self, BAANIM_UPDATE_2_SCALE_HORZ);
    baanim_setDurationRange(self, 0.3, 1.5);
    func_8008C9F0(self, 30, 350, 1, 0.5f);
    yaw_setUpdateType(self, YAW_TYPE_3_BOUNDED);
    yaw_setVelocityBounded(self, 500, 5);
    func_8009D2D8(self, 1);
    baphysics_set_type(self, BA_PHYSICS_2_NORMAL);
}

void func_80800518_bskazpaddle(PlayerState *self) {
    BanjoStateId next_state;
    AnimCtrl *animCtrl;
    f32 sp24[3];

    next_state = BS_STATE_0_INVALID;
    animCtrl = baanim_getAnimCtrlPtr(self);
    func_80092C24(self, sp24);
    func_808003F4_bskazpaddle(self, sp24);
    func_80092C00(self, sp24);
    func_808003F4_bskazpaddle(self, sp24);
    if (anctrl_isAt(animCtrl, 0.2) != 0) {
        func_8009DE74(self, SFX_40C_WATER_PADDLING_1, 0.9f, 1.1f);
    }
    if (anctrl_isAt(animCtrl, 0.7) != 0) {
        func_8009DE74(self, SFX_40C_WATER_PADDLING_1, 0.9f, 1.1f);
    }
    func_80800100_bskazpaddle(self);
    if (bastick_getZone(self) == BS_STICK_ZONE_ID_0) {
        next_state = BS_STATE_15D;
    }
    if (player_inWater(self) == 0) {
        next_state = BS_STATE_BB;
    }
    if (bakey_pressed(self, BUTTON_B) != 0) {
        next_state = BS_STATE_15F;
    }
    if ((player_atWaterSurface(self) != 0) && (bakey_pressed(self, BUTTON_A) != 0)) {
        next_state = BS_STATE_BD_KAZ_JUMP;
    }
    bs_setState(self, next_state);
}

BsScript bskazpaddle_entrypoint_1(s32 idx) {
    return D_80800A60_bskazpaddle[idx];
}

void func_80800664_bskazpaddle(PlayerState *self) {
    func_80800000_bskazpaddle(self);
    func_800A4E30(self);
}

void func_8080068C_bskazpaddle(PlayerState *self) {
    func_80800068_bskazpaddle(self);
    baanim_playForDuration_loopSmooth(self, ASSET_139_ANIM_BSKAZPADDLE, 2.8);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 3, BA_PHYSICS_2_NORMAL);
    yaw_setVelocityBounded(self, 500, 5);
    baphysics_set_target_horizontal_velocity(self, 0);
    func_800A4DA4(self, 8);
}

void func_8080070C_bskazpaddle(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if ((globalTimer_getTimeMasked(7) == 0) && (rand_f() < 0.5f)) {
        func_8009FC34(self, 1);
    }
    if (bastick_getZone(self) == BS_STICK_ZONE_ID_1) {
        next_state = BS_STATE_15E;
    }
    if (player_inWater(self) == 0) {
        next_state = BS_STATE_BB;
    }
    if (bainput_should_enter_first_person(self) != 0) {
        next_state = _badrone_entrypoint_24(self);
    }
    if (bakey_pressed(self, BUTTON_B) != 0) {
        next_state = BS_STATE_15F;
    }
    if ((player_atWaterSurface(self) != 0) && (bakey_pressed(self, BUTTON_A) != 0)) {
        next_state = BS_STATE_BD_KAZ_JUMP;
    }
    bs_setState(self, next_state);
}

BsScript bskazpaddle_entrypoint_2(s32 idx) {
    return D_80800A70_bskazpaddle[idx];
}

void func_80800818_bskazpaddle(PlayerState *self) {
    func_80800000_bskazpaddle(self);
}

void func_80800838_bskazpaddle(PlayerState *self) {
    func_80800068_bskazpaddle(self);
    baanim_playForDuration_onceSmooth(self, ASSET_13A_ANIM_BSKAZPADDLE_UNKNOWN, 2.4);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 3, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(self, 0);
}

void func_80800894_bskazpaddle(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (baanim_isAt(self, 0.9) != 0) {
        next_state = BS_STATE_15D;
    }
    bs_setState(self, next_state);
}

BsScript bskazpaddle_entrypoint_3(s32 idx) {
    return D_80800A80_bskazpaddle[idx];
}

void func_808008EC_bskazpaddle(PlayerState *self) {
    _bsrest_entrypoint_14(self);
    func_80800000_bskazpaddle(self);
}

void func_80800914_bskazpaddle(PlayerState *self) {
    func_80800068_bskazpaddle(self);
    _bsrest_entrypoint_16(self);
}

void func_8080093C_bskazpaddle(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (_bsrest_entrypoint_20(self) != 0) {
        next_state = _bsrest_entrypoint_13(self);
    }
    bs_setState(self, next_state);
}

BsScript bskazpaddle_entrypoint_4(s32 idx) {
    return D_80800A90_bskazpaddle[idx];
}

void func_80800990_bskazpaddle(PlayerState *self) {
    func_80800068_bskazpaddle(self);
    _bsdrone_entrypoint_0(self);
}

void func_808009B8_bskazpaddle(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (_badrone_entrypoint_30(self) != 0) {
        next_state = BS_STATE_BB;
    }
    _bsdrone_entrypoint_1(self);
    bs_setState(self, next_state);
}

void func_808009FC_bskazpaddle(PlayerState *self) {
    _bsdrone_entrypoint_2(self);
    func_80800000_bskazpaddle(self);
}

BsScript bskazpaddle_entrypoint_5(s32 idx) {
    return D_80800AA0_bskazpaddle[idx];
}
