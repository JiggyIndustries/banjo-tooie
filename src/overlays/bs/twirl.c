#include "bs/twirl.h"

void func_80800000_bstwirl(PlayerState *);
void bstwirl_init(PlayerState *);
void bstwirl_update(PlayerState *);

/* .data */
BsScript D_808002C0_bstwirl[4] = {func_80800000_bstwirl, bstwirl_init, bstwirl_update, func_8009AB78};

/* .text */
void func_80800000_bstwirl(PlayerState *self) {
    func_800A0CF4(self, 0);
    ability_setUsedWithJingle(ABILITY_USED_48_ROLL);
    baflag_clear(self, 0x29);
    _badust_entrypoint_12(self, 1);
}

void bstwirl_init(PlayerState *self){
    baanim_playForDuration_once(self, ASSET_4F_ANIM_BSTWIRL, 1.3f);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 1, BA_PHYSICS_E_WIDETURN);
    yaw_setVelocityBounded(self, 300.0f, 6.5f);
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    baphysics_set_horizontal_velocity(self, yaw_getIdeal(self), baphysics_get_target_horizontal_velocity(self));
    baphysics_set_target_horizontal_velocity(self, 600.0f);
    func_800A0CF4(self, 1);
    baflag_set(self, 0x29);
    if (rand_f() < 0.5f) {
        func_8009DE38(self, SFX_57C_BANJO_JUMP_1, 1.0f);
    } else {
        func_8009DE38(self, SFX_57E_BANJO_JUMP_3, 1.0f);
    }
}

void bstwirl_update(PlayerState *self) {
    BanjoStateId next_state = BS_STATE_0_INVALID;
    AnimCtrl *aCtrl = baanim_getAnimCtrlPtr(self);
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    if (anctrl_isAt(aCtrl, 0.18f)) {
        func_8009DF18(self, SFX_5A7_PLAYER_ATTACK, 1.0f, 26000);
    }
    if (anctrl_isAt(aCtrl, 0.3f)) {
        _badust_entrypoint_12(self, 2);
    }
    if (anctrl_isAt(aCtrl, 0.75f)) {
        _badust_entrypoint_12(self, 1);
    }

    if (anctrl_isAt(aCtrl, 0.8011f)) {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        next_state = BS_STATE_20_LANDING;
    }

    if (bakey_pressed(self, BUTTON_A)) {
        next_state = bs_getTypeOfJump(self);
    }

    if ( 0.6f < anctrl_getAnimTimer(aCtrl) && !player_isStable(self)) {
        next_state = BS_STATE_2F_FALL;
    }

    if (player_inWater(self)) {
        next_state = BS_STATE_4C_LANDING_IN_WATER;
    }

    next_state = func_800A02DC(self, next_state);
    bs_setState(self, next_state);
}

BsScript bstwirl_entrypoint_0(BsScriptType type) {
    return D_808002C0_bstwirl[type];
}
