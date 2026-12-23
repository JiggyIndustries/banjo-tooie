#include "bs/mum/cast.h"

extern void _bsmumcast_entrypoint_3(PlayerState *);
extern void _bsmumcast_entrypoint_2(PlayerState *);

BsScript D_808004A0_bsmumcast[4] = {
    _bsmumcast_entrypoint_0,
    _bsmumcast_entrypoint_1,
    _bsmumcast_entrypoint_3,
    _bsmumcast_entrypoint_2
};

void func_80800000_bsmumcast(PlayerState *self, s32 arg1) {
    self->unk15C.word = arg1;
    switch (arg1) {
        case 0:
            break;
        case 1:
            baanim_playForDuration_onceSmooth(self, ASSET_FC_ANIM_BSMUMCAST_ENTER, 3.0f);
            func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_3_LOCKED_ROTATION);
            func_8009BA9C(self, NULL);
            baphysics_set_target_horizontal_velocity(self, 0.0f);
            break;
        case 2:
            baanim_playForDuration_loopSmooth(self, ASSET_4A1_ANIM_BSMUMCAST_HOLD, 1.71f);
            func_8009EAA0(1);
            comusic_playTrack(0x60);
            flag_setValueTrue(FLAG3_9DE_MUMBO_SPELL_CAST);
            break;
        case 3:
            flag_setValue(FLAG3_9DF_MUMBO_SPELL_DONE, FALSE);
            baanim_playForDuration_onceSmooth(self, ASSET_FB_ANIM_BSMUMCAST_EXIT, 3.0f);
            func_8009DB04(self, SFX_3FE_MUMBO_UMENAKA, 1.0f, 0x7FFF);
            func_800FCAE0(0x60, 0, 0x708);
            func_800FCA90(0x60);
            func_8009EAA0(0);
            break;
        case 4:
            baanim_playForDuration_onceStartingAt(self, ASSET_FC_ANIM_BSMUMCAST_ENTER, 3.0f, 0.9999f);
            func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 2, BA_PHYSICS_3_LOCKED_ROTATION);
            func_8009BA9C(self, NULL);
            baphysics_set_target_horizontal_velocity(self, 0.0f);
            func_800A0DAC(self, 0);
            func_800A0DA0(self, 1);
            break;
    }
}

void bsmumcast_entrypoint_0(PlayerState *self) {
    func_8008E95C(self);
    func_800A0DA0(self, 0);
    func_800A0DAC(self, 1);
    _bsmum_entrypoint_1(self);
}

void bsmumcast_entrypoint_1(PlayerState *self) {
    f32 sp24[3];

    _bsmum_entrypoint_2(self);
    func_8008E944(self);
    func_80099A7C(self, sp24);
    func_800A00CC(self, sp24);
    self->unk15C.word = 0;
    if (func_8009EA20() != 0) {
        func_80800000_bsmumcast(self, 4);
        return;
    }
    func_80800000_bsmumcast(self, 1);
}

void bsmumcast_entrypoint_2(PlayerState *self) {
    switch (bs_getInterruptType(self)) {
        case 0x15:
        case 0x1C:
        case 0x1D:
        case 0x1E:
        case 0x25:
        case 0x43:
            break;
        default:
            func_80099B94(self);
            break;
    }
}

void bsmumcast_entrypoint_3(PlayerState *self) {
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    switch (self->unk15C.word) {
        case 0:
            break;
        case 1:
            if (baanim_isStopped(self) != 0) {
                func_80800000_bsmumcast(self, 2);
            }
            if (baanim_isAt(self, 0.3608f) != 0) {
                func_800A0DAC(self, 0);
                func_800A0DA0(self, 1);
            }
            if (baanim_isAt(self, 0.5f) != 0) {
                _chjujubagfx_entrypoint_2();
            }
            break;
        case 2:
            if (flag_getValue(FLAG3_9DF_MUMBO_SPELL_DONE) != 0) {
                func_80800000_bsmumcast(self, 3);
            }
            break;
        case 3:
            if (baanim_isAt(self, 0.3608f) != 0) {
                func_800A0DAC(self, 1);
                func_800A0DA0(self, 0);
            }
            if (baanim_isAt(self, 0.2f) != 0) {
                flag_setValueTrue(FLAG3_9F3_MUMBO_CAST_ENDING);
            }
            if (baanim_isStopped(self) != 0) {
                if (bs_isUncontrolled(self) != 0) {
                    next_state = _badata_entrypoint_32(self);
                } else {
                    next_state = BS_STATE_E5;
                }
            }
            break;
        case 4:
            func_80800000_bsmumcast(self, 3);
            break;
    }
    bs_setState(self, next_state);
}

BsScript bsmumcast_entrypoint_4(s32 idx) {
    return D_808004A0_bsmumcast[idx];
}
