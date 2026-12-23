#include "common.h"

#include "bs/kaz/wingwhack.h"

void func_808000DC_bskazwingwhack(PlayerState *self);
void func_80800148_bskazwingwhack(PlayerState *self);
void func_80800278_bskazwingwhack(PlayerState *self);
void func_808004A8_bskazwingwhack(PlayerState *self);
void func_808004DC_bskazwingwhack(PlayerState *self);
void func_80800580_bskazwingwhack(PlayerState *self);

Vec2f D_80800920_bskazwingwhack[44] = {
    {0.0333f, 0.0f},
    {0.0556f, 68.96f},
    {0.0778f, 56.19f},
    {0.1f, 99.57f},
    {0.1222f, 136.44f},
    {0.1444f, 158.82f},
    {0.1667f, 127.89f},
    {0.1889f, 74.57f},
    {0.2111f, 72.19f},
    {0.2333f, 64.42f},
    {0.2667f, 44.63f},
    {0.2889f, 109.92f},
    {0.3111f, 66.8f},
    {0.3444f, 51.61f},
    {0.3667f, 122.49f},
    {0.3889f, 86.59f},
    {0.4111f, 97.05f},
    {0.4333f, 94.84f},
    {0.4556f, 95.11f},
    {0.4778f, 84.53f},
    {0.5f, 68.32f},
    {0.5222f, 55.09f},
    {0.5444f, 51.18f},
    {0.5667f, 53.67f},
    {0.5889f, 66.21f},
    {0.6111f, 94.03f},
    {0.6333f, 130.68f},
    {0.6556f, 160.66f},
    {0.6778f, 169.88f},
    {0.7f, 163.71f},
    {0.7222f, 143.14f},
    {0.7444f, 118.57f},
    {0.7667f, 99.95f},
    {0.7889f, 68.35f},
    {0.8111f, 18.87f},
    {0.8333f, 10.83f},
    {0.8556f, 24.89f},
    {0.8778f, 14.64f},
    {0.9f, 6.34f},
    {0.9222f, 6.77f},
    {0.9444f, 6.77f},
    {0.9667f, 8.47f},
    {0.9889f, 9.81f},
    {1.0f, 6.85f},
};
s16 D_80800A80_bskazwingwhack[28] = {
    30722, 44, 0, -250, 0, 0, -250, 0, 21, 0, 2, 38, 0, 0, 0, 0, 0, 0, 34, 512, 512, 256, 256, 43,
    38, 38, 282, 0
};
BsScript D_80800AB8_bskazwingwhack[4] = {
    func_808000DC_bskazwingwhack,
    func_80800148_bskazwingwhack,
    func_80800278_bskazwingwhack,
    func_80099B94
};
BsScript D_80800AC8_bskazwingwhack[6] = {
    func_808004A8_bskazwingwhack,
    func_808004DC_bskazwingwhack,
    func_80800580_bskazwingwhack,
    func_80099B94,
    NULL,
    NULL
};

void func_80800000_bskazwingwhack(PlayerState *self, f32 arg1[3], f32 arg2, f32 arg3) {
    Emitter *temp_s0;
    f32 sp30[3];

    temp_s0 = func_800B5BE4(0xA);
    player_getCoords(self, sp30);
    func_800BA77C(temp_s0, 0, ml_normalizeAngle_f(func_800F1DF4(sp30, arg1) + arg2), arg3);
    if (bs_getDragonKazooieState() != 0) {
        func_800BA670(temp_s0, ASSET_619_MODEL_DRAGON_KAZOOIE_WING_WHACK_PARTICLE);
    } else {
        func_800BA670(temp_s0, ASSET_618_MODEL_WING_WHACK_PARTICLE);
    }
    func_800BABB8(temp_s0, arg1, NULL, 1.0f, D_80800A80_bskazwingwhack);
}

void func_808000DC_bskazwingwhack(PlayerState *self) {
    func_8009E474(self);
    baflag_clear(self, BA_FLAG_36);
    baphysics_reset_gravity(self);
    baphysics_reset_terminal_velocity(self);
    yaw_set(self, player_getModelYaw(self));
    func_800931AC(self, 1);
    _bskaz_entrypoint_2(self);
}

void func_80800148_bskazwingwhack(PlayerState *self) {
    _bskaz_entrypoint_1(self);
    baanim_playForDuration_onceSmooth(self, ASSET_138_ANIM_BSKAZWINGWHACK_MOVING, 1.25f);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 1, BA_PHYSICS_3_LOCKED_ROTATION);
    yaw_setVelocityBounded(self, 400.0f, 7.5f);
    baflag_set(self, BA_FLAG_36);
    baflag_set(self, BA_FLAG_5_HAS_PECKED);
    self->unk16C = baphysics_get_horizontal_velocity(self);
    self->unk16C = ml_min_f(self->unk16C, 1200.0f);
    baphysics_set_target_horizontal_velocity(self, self->unk16C);
    func_800931AC(self, 3);
    player_setModelYaw(self, yaw_get(self));
    baphysics_set_vertical_velocity(self, 0.0f);
    baphysics_set_gravity(self, -200.0f);
    baphysics_set_terminal_velocity(self, -60.0f);
    func_8009DEC0(self, 0x4000 + SFX_59E_KAZOOIE_WING_WHACK, 0.95f, 1.05f, 26000, 26000);
    func_8009E4AC(self);
    self->unk170 = func_8009E138(self, 1);
}

void func_80800278_bskazwingwhack(PlayerState *self) {
    BanjoStateId next_state;
    f32 sp38[3];
    f32 temp_f0;
    f32 var_f0;

    next_state = BS_STATE_0_INVALID;
    baphysics_set_target_yaw(self, yaw_get(self));
    temp_f0 = baanim_getTimer(self);
    if (temp_f0 < 0.5f) {
        var_f0 = ml_map_f(temp_f0, 0.0f, 0.15f, self->unk170, 80.0f);
    } else {
        var_f0 = ml_map_f(temp_f0, 0.8f, 0.6f, self->unk170, 80.0f);
    }
    func_8009E55C(self, 1, var_f0);
    if (baanim_isAt(self, 0.05f) != 0) {
        func_8009DF94(self, SFX_3FF_CLAW_SWIPE, 1.1f, 12000);
    }
    if (baanim_isAt(self, 0.24f) != 0) {
        func_8009DF94(self, SFX_3FF_CLAW_SWIPE, 1.0f, 12000);
    }
    if (baanim_isAt(self, 0.48f) != 0) {
        func_8009DF94(self, SFX_3FF_CLAW_SWIPE, 0.9f, 12000);
    }
    if ((temp_f0 > 0.16f) && (temp_f0 < 0.82f)) {
        func_800F3BD0(self, 7, sp38);
        func_80800000_bskazwingwhack(self, sp38, 45.0f, 0.0f);
        func_800F3BD0(self, 9, sp38);
        func_80800000_bskazwingwhack(self, sp38, 70.0f, 0.0f);
    }
    if ((baanim_isAt(self, 0.64f) != 0) && (func_8008DF8C(self, 0xA) == 0)) {
        next_state = BS_STATE_DF;
    }
    if (baanim_isStopped(self) != 0) {
        next_state = BS_STATE_DF;
    }
    if (bainput_should_feathery_flap(self) != 0) {
        next_state = BS_STATE_15C;
    }
    bs_setState(self, next_state);
}

BsScript bskazwingwhack_entrypoint_0(s32 idx) {
    return D_80800AB8_bskazwingwhack[idx];
}

void func_808004A8_bskazwingwhack(PlayerState *self) {
    func_8009E474(self);
    baflag_clear(self, BA_FLAG_36);
    _bskaz_entrypoint_2(self);
}

void func_808004DC_bskazwingwhack(PlayerState *self) {
    _bskaz_entrypoint_1(self);
    baanim_playForDuration_onceSmooth(self, ASSET_137_ANIM_BSKAZWINGWHACK_STILL, 1.5f);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 1, BA_PHYSICS_E_WIDETURN);
    yaw_setVelocityBounded(self, 300.0f, 6.5f);
    func_8009BA9C(self, NULL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    func_8009E4AC(self);
    func_8009E5A4(self, 2, 4);
    func_8009E55C(self, 2, 50.0f);
}

void func_80800580_bskazwingwhack(PlayerState *self) {
    AnimCtrl *animCtrl;
    BanjoStateId next_state;
    f32 animTimer;
    f32 sp28[3];

    animCtrl = baanim_getAnimCtrlPtr(self);
    next_state = BS_STATE_0_INVALID;
    animTimer = anctrl_getAnimTimer(animCtrl);
    if (anctrl_isAt(animCtrl, 0.27f) != 0) {
        func_8009E5A4(self, 2, 5);
    }
    if (anctrl_isAt(animCtrl, 0.442f) != 0) {
        func_8009E5A4(self, 2, 4);
    }
    if (anctrl_isAt(animCtrl, 0.71f) != 0) {
        func_8009E55C(self, 2, 0.0f);
    }
    baflag_clear(self, BA_FLAG_36);
    func_8009B9F0(self, func_800F3780(animTimer, D_80800920_bskazwingwhack, 0x2C));
    if (anctrl_isAt(animCtrl, 0.104f) != 0) {
        func_8009DF18(self, 0x4000 + SFX_59F_KAZOOIE_ATTACK_1, 1.0f, 26000);
    }
    if (anctrl_isAt(animCtrl, 0.154f) != 0) {
        func_8009DF94(self, SFX_3FF_CLAW_SWIPE, 1.0f, 15000);
    }
    if (anctrl_isAt(animCtrl, 0.317f) != 0) {
        func_8009DF18(self, 0x4000 + SFX_5A0_KAZOOIE_ATTACK_2, 1.05f, 26000);
    }
    if (anctrl_isAt(animCtrl, 0.367f) != 0) {
        func_8009DF94(self, SFX_3FF_CLAW_SWIPE, 1.1f, 15000);
    }
    if (anctrl_isAt(animCtrl, 0.58f) != 0) {
        func_8009DF18(self, 0x4000 + SFX_5A1_KAZOOIE_ATTACK_3, 0.95f, 26000);
    }
    if (anctrl_isAt(animCtrl, 0.63f) != 0) {
        func_8009DF94(self, SFX_3FF_CLAW_SWIPE, 0.9f, 15000);
    }
    if ((animTimer > 0.104f) && (animTimer < 0.222f)) {
        func_800F3BD0(self, 7, sp28);
        func_80800000_bskazwingwhack(self, sp28, 45.0f, 0.0f);
        baflag_set(self, BA_FLAG_36);
    } else if ((animTimer > 0.317f) && (animTimer < 0.4f)) {
        func_800F3BD0(self, 9, sp28);
        func_80800000_bskazwingwhack(self, sp28, ml_normalizeAngle_f(295.0f), 180.0f);
        baflag_set(self, BA_FLAG_36);
    } else if ((animTimer > 0.58f) && (animTimer < 0.7f)) {
        func_800F3BD0(self, 7, sp28);
        func_80800000_bskazwingwhack(self, sp28, 90.0f, -30.0f);
        baflag_set(self, BA_FLAG_36);
    }
    if (anctrl_isStopped(animCtrl) != 0) {
        next_state = BS_STATE_BB;
    }
    if (player_isStable(self) == 0) {
        next_state = BS_STATE_DF;
    }
    if (player_inWater(self) != 0) {
        next_state = BS_STATE_160;
    }
    bs_setState(self, next_state);
}

BsScript bskazwingwhack_entrypoint_1(s32 idx) {
    return D_80800AC8_bskazwingwhack[idx];
}
