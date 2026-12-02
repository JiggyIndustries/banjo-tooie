#include "bs/splitup.h"

extern void _bssplitup_entrypoint_2(PlayerState *);
extern void _bssplitup_entrypoint_0(PlayerState *);
extern void _bssplitup_entrypoint_1(PlayerState *);
extern void _bssplitup_entrypoint_6(PlayerState *);
extern void _bssplitup_entrypoint_4(PlayerState *);
extern void _bssplitup_entrypoint_5(PlayerState *);
extern void _bssplitup_entrypoint_10(PlayerState *);
extern void _bssplitup_entrypoint_8(PlayerState *);
extern void _bssplitup_entrypoint_9(PlayerState *);
extern void _bssplitup_entrypoint_14(PlayerState *);
extern void _bssplitup_entrypoint_12(PlayerState *);
extern void _bssplitup_entrypoint_13(PlayerState *);
extern void _bssplitup_entrypoint_18(PlayerState *);
extern void _bssplitup_entrypoint_16(PlayerState *);
extern void _bssplitup_entrypoint_17(PlayerState *);

BsScript D_80800700_bssplitup[4] = {
    _bssplitup_entrypoint_2,
    _bssplitup_entrypoint_0,
    _bssplitup_entrypoint_1,
    func_80099AA8
};
BsScript D_80800710_bssplitup[4] = {
    _bssplitup_entrypoint_6,
    _bssplitup_entrypoint_4,
    _bssplitup_entrypoint_5,
    func_80099AA8
};
BsScript D_80800720_bssplitup[4] = {
    _bssplitup_entrypoint_10,
    _bssplitup_entrypoint_8,
    _bssplitup_entrypoint_9,
    func_80099AA8
};
BsScript D_80800730_bssplitup[4] = {
    _bssplitup_entrypoint_14,
    _bssplitup_entrypoint_12,
    _bssplitup_entrypoint_13,
    func_80099B94
};
BsScript D_80800740_bssplitup[4] = {
    _bssplitup_entrypoint_18,
    _bssplitup_entrypoint_16,
    _bssplitup_entrypoint_17,
    func_80099B94
};

void bssplitup_entrypoint_0(PlayerState *self) {
    player_setTransformation(self, TRANSFORM_A_BANJO);
    _bapackctrl_entrypoint_5(self, 3);
    baanim_playForDuration_onceSmooth(self, ASSET_A2_ANIM_BSSPLITUP_BANJO, 2.2f);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
    func_8009B94C(self, NULL);
    func_8009BA9C(self, NULL);
}

void bssplitup_entrypoint_1(PlayerState *self) {
    BanjoStateId next_state = BS_STATE_0_INVALID;

    if (baanim_isStopped(self)) {
        next_state = BS_STATE_1_IDLE;
        if (character_getActiveIndex() != self->unk184) {
            func_800F457C(self, 2);
        }
    }
    bs_setState(self, next_state);
}

void bssplitup_entrypoint_2(PlayerState *self) {
    _baduo_entrypoint_7(self, 3);
    if (bs_getNextState(self) != 0x5A) {
        _sudialog_entrypoint_0(FLAG_4F5_DIALOG_SPLIT_UP, 0xC);
    }
}

BsScript bssplitup_entrypoint_3(s32 arg0) {
    return D_80800700_bssplitup[arg0];
}

void func_8080012C_bssplitup(PlayerState *self, s32 arg1) {
    f32 pos[3];
    Actor *actors[2];

    self->unk15C.word = arg1;
    switch (arg1) {
        case 1:
            baanim_playForDuration_onceSmooth(self, ASSET_A3_ANIM_BSSPLITUP_KAZOOIE, 2.2f);
            func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
            func_8009B94C(self, NULL);
            func_8009BA9C(self, NULL);
            func_8009DF18(self, 0x4000 + SFX_592_KAZOOIE_SPLIT_UP, 1.0f, 28000);
            break;
        case 2:
            player_getCoords(self, pos);
            _subaddiefind_entrypoint_5(PROP_156_SPLIT_UP_PAD_KAZOOIE, actors, 2, pos, 800.0f, ml_vec3f_distance_sq);
            ml_vec3f_copy(pos, actors[0]->position);
            _bamovegoto_entrypoint_0(self);
            _bamovegoto_entrypoint_12(self, pos);
            _bamovegoto_entrypoint_7(self, (0.51f - baanim_getTimer(self)) * 2.2f);
            _bamovegoto_entrypoint_13(self);
            bs_setSoloSpawnPos(0xB, pos);
            break;
        case 3:
            baphysics_set_type(self, BA_PHYSICS_2_NORMAL);
            break;
    }
}

void bssplitup_entrypoint_4(PlayerState *self) {
    player_setTransformation(self, TRANSFORM_B_KAZOOIE);
    func_800A38F0(self, 0, 0);
    func_80092778(self);
    bastick_func_8009F258(self);
    self->unk15C.word = 0;
    func_8080012C_bssplitup(self, 1);
}

void bssplitup_entrypoint_5(PlayerState *self) {
    BanjoStateId next_state = BS_STATE_0_INVALID;

    switch (self->unk15C.word) {
        case 1:
            if (baanim_isAt(self, 0.05f)) {
                func_8080012C_bssplitup(self, 2);
            }
            break;
        case 2:
            if (baanim_isAt(self, 0.51f)) {
                func_8080012C_bssplitup(self, 3);
            }
            break;
        case 3:
            break;
    }
    if (baanim_isStopped(self)) {
        next_state = BS_STATE_BB;
        if (character_getActiveIndex() != self->unk184) {
            func_800F457C(self, 2);
        }
    }
    bs_setState(self, next_state);
}

void bssplitup_entrypoint_6(PlayerState *self) {
    _baduo_entrypoint_7(self, 3);
    bs_multiCharCreate(self->unk184);
}

BsScript bssplitup_entrypoint_7(s32 arg0) {
    return D_80800710_bssplitup[arg0];
}

void bssplitup_entrypoint_8(PlayerState *self) {
    baanim_playForDuration_loopSmooth(self, ASSET_6F_ANIM_BSSTAND_IDLE, 5.5f);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
    func_8009B94C(self, NULL);
    func_8009BA9C(self, NULL);
    _batimer_set(self, 0, 0.1f);
}

void bssplitup_entrypoint_9(PlayerState *self) {
    BanjoStateId next_state = BS_STATE_0_INVALID;

    if (_batimer_decrement(self, 0)) {
        _baduo_entrypoint_16(self);
        next_state = 0xB9;
    }
    bs_setState(self, next_state);
}

void bssplitup_entrypoint_10(PlayerState *self) {}

BsScript bssplitup_entrypoint_11(s32 arg0) {
    return D_80800720_bssplitup[arg0];
}

void bssplitup_entrypoint_12(PlayerState *self) {
    baanim_playForDuration_once(self, ASSET_296_ANIM_BSSPLITUP_REJOIN_FRONT, 0.8f);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
    func_8009B94C(self, NULL);
    baphysics_set_horizontal_velocity(self, ml_normalizeAngle_f(yaw_get(self) + 180.0f), 800.0f);
    func_800A0CF4(self, 1);
    func_8009DF18(self, SFX_3EA_BANJO_GUH_HUH, 1.0f, 28000);
}

void bssplitup_entrypoint_13(PlayerState *self) {
    BanjoStateId next_state = BS_STATE_0_INVALID;

    if (baanim_isStopped(self)) {
        next_state = BS_STATE_1_IDLE;
    }
    bs_setState(self, next_state);
}

void bssplitup_entrypoint_14(PlayerState *self)
{
    func_800A0CF4(self,0);
}

BsScript bssplitup_entrypoint_15(s32 arg0) {
    return D_80800730_bssplitup[arg0];
}

void bssplitup_entrypoint_16(PlayerState *self) {
    baanim_playForDuration_once(self, ASSET_292_ANIM_BSSPLITUP_REJOIN_BEHIND, 0.8f);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
    func_8009B94C(self, NULL);
    baphysics_set_horizontal_velocity(self, yaw_get(self), 800.0f);
    func_800A0CF4(self, 1);
    func_8009DF18(self, SFX_3EA_BANJO_GUH_HUH, 1.0f, 28000);
}

void bssplitup_entrypoint_17(PlayerState *self) {
    BanjoStateId next_state = BS_STATE_0_INVALID;

    if (baanim_isStopped(self)) {
        next_state = BS_STATE_1_IDLE;
    }
    bs_setState(self, next_state);
}

void bssplitup_entrypoint_18(PlayerState *self)
{
    func_800A0CF4(self,0);
}

BsScript bssplitup_entrypoint_19(s32 arg0) {
    return D_80800740_bssplitup[arg0];
}
