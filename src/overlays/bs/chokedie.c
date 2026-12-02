#include "bs/chokedie.h"

extern void _bschokedie_entrypoint_2(PlayerState *);
extern void _bschokedie_entrypoint_0(PlayerState *);
extern void _bschokedie_entrypoint_1(PlayerState *);

BsScript D_808002B0_bschokedie[4] = {
    _bschokedie_entrypoint_2,
    _bschokedie_entrypoint_0,
    _bschokedie_entrypoint_1,
    _basudie_entrypoint_11
};

void bschokedie_entrypoint_0(PlayerState* self) {
    baanim_playForDuration_onceSmooth(self, ASSET_F0_ANIM_BSCHOKEDIE, 4.2f);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 2, BA_PHYSICS_3_LOCKED_ROTATION);
    func_8009BA9C(self, NULL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    func_800A4DFC(self, 0xA);
    _ncbadie_entrypoint_3(func_800A4CA8(self), 30.0f);
    func_800A0180(self);
    _batimer_set(self, 0, 3.8f);
    func_8008E944(self);
    func_80090A0C(self);
    _basudie_entrypoint_1(self);
}

void bschokedie_entrypoint_1(PlayerState* self) {
    if (baanim_isAt(self, 0.4f) != 0) {
        func_80090A2C(self);
    }
    if (baanim_isAt(self, 0.58f) != 0) {
        func_8009514C(self);
    }
    if (baanim_isAt(self, 0.05f) != 0) {
        func_8009DF18(self, SFX_574_BANJO_CHOKE_DIE_1, 1.0f, 0x7FFF);
    }
    if (baanim_isAt(self, 0.2f) != 0) {
        func_8009DF18(self, SFX_575_BANJO_CHOKE_DIE_2, 1.0f, 0x7FFF);
    }
    if (baanim_isAt(self, 0.4f) != 0) {
        func_8009DF18(self, SFX_576_BANJO_CHOKE_DIE_3, 1.0f, 0x7FFF);
    }
    if (baanim_isAt(self, 0.66f) != 0) {
        func_8009DF18(self, SFX_577_BANJO_CHOKE_DIE_4, 1.0f, 0x7FFF);
    }
    if (baanim_isAt(self, 0.5999f) != 0) {
        func_8009DF94(self, SFX_417_HITTING_AN_ENEMY_3, 1.2f, 0x3E80);
    }
    if (baanim_isAt(self, 0.7891f) != 0) {
        func_8009DF94(self, SFX_417_HITTING_AN_ENEMY_3, 0.9f, 0x4E20);
    }
    if (baanim_isAt(self, 0.9291f) != 0) {
        func_8009DF94(self, SFX_417_HITTING_AN_ENEMY_3, 1.4f, 0x2328);
    }
    if (_batimer_decrement(self, 0) != 0) {
        _basudie_entrypoint_0(self);
    }
}

void bschokedie_entrypoint_2(PlayerState* self) {
    func_800951B4(self);
    bapitch_setIdeal(self, 0.0f);
    baroll_setIdeal(self, 0.0f);
    func_800A4E30(self);
}

BsScript bschokedie_entrypoint_3(s32 arg0) {
    return D_808002B0_bschokedie[arg0];
}
