#include "bs/ride.h"

void func_8080018C_bsride(PlayerState *self);
void func_808001CC_bsride(PlayerState *self);
void func_8080011C_bsride(PlayerState *self);
void func_808004AC_bsride(PlayerState *self);
void func_808004D8_bsride(PlayerState *self);
void func_80800524_bsride(PlayerState *self);
void func_808002A0_bsride(PlayerState *self);
void func_808005D8_bsride(PlayerState *self);
void func_8080060C_bsride(PlayerState *self);
void func_8080066C_bsride(PlayerState *self);
void func_80800878_bsride(PlayerState *self);
void func_80800904_bsride(PlayerState *self);
void func_80800798_bsride(PlayerState *self);

BsScript D_808009C0_bsride[4] = {
    func_8080016C_bsride,
    func_8080018C_bsride,
    func_808001CC_bsride,
    func_8080011C_bsride
};
BsRideAnim D_808009D0_bsride[8] = {{116, ASSET_281_ANIM_BSRIDE_DODGEM_DRIVE, 0.7f, 1, 0, 0, 0.0f, 0.0f}, {117, ASSET_250_ANIM_BSRIDE_DODGEM_TURN_RIGHT, 0.7f, 0, 0, 0, 0.5f, 0.0f}, {118,
    ASSET_251_ANIM_BSRIDE_DODGEM_TURN_LEFT, 0.7f, 0, 0, 0, 0.5f, 0.0f}, {119, ASSET_252_ANIM_BSRIDE_DODGEM_HIT_FRONT, 0.7f, 0, 1, 1, 1.0f, 0.75f}, {120,
    ASSET_253_ANIM_BSRIDE_DODGEM_HIT_BACK, 0.7f, 0, 1, 1, 1.0f, 0.75f}, {121, ASSET_254_ANIM_BSRIDE_DODGEM_HIT_RIGHT, 0.7f, 0, 1, 1, 1.0f, 0.75f}, {122,
    ASSET_255_ANIM_BSRIDE_DODGEM_HIT_LEFT, 0.7f, 0, 1, 1, 1.0f, 0.75f}, {0, 0, 0.0f, 0, 0, 0, 0.0f, 0.0f}};
BsScript D_80800A70_bsride[4] = {
    func_808004AC_bsride,
    func_808004D8_bsride,
    func_80800524_bsride,
    func_808002A0_bsride
};
BsScript D_80800A80_bsride[4] = {
    func_808005B8_bsride,
    func_808005D8_bsride,
    func_8080060C_bsride,
    func_8080066C_bsride
};
BsScript D_80800A90_bsride[4] = {
    func_8080084C_bsride,
    func_80800878_bsride,
    func_80800904_bsride,
    func_80800798_bsride
};

void func_80800000_bsride(PlayerState *self) {
    self->unk15C.object = _subaddiefind_entrypoint_2(func_8009EA64(), 0)->unk0;
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    func_800A34E4(self, 0);
    func_800961AC(self, 8);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_7_FREEZE);
    func_800947EC(self, 1, 1);
}

void func_8080008C_bsride(PlayerState *self) {
    self->unk15C.object = NULL;
    func_800947EC(self, 1, 0);
    func_800A34E4(self, 1);
    func_800961AC(self, 1);
    baroll_setIdeal(self, 0.0f);
    bapitch_setIdeal(self, 0.0f);
}

void func_808000F0_bsride(PlayerState *self) {
    func_8009EAE8(0);
    func_8080008C_bsride(self);
}

void func_8080011C_bsride(PlayerState *self) {
    if (bs_getInterruptType(self) == 0x28) {
        func_808000F0_bsride(self);
        bs_setInterruptResponse(self, 2);
    } else {
        func_80099B94(self);
    }
}

void func_8080016C_bsride(PlayerState *self)
{
    func_8080008C_bsride(self);
}

void func_8080018C_bsride(PlayerState *self) {
    func_80800000_bsride(self);
    baanim_playForDuration_loopSmooth(self, ASSET_256_ANIM_BSRIDE_CLOCKWORK_MOUSE, 0.9f);
    player_getCoords(self, &self->unk16C);
}

void func_808001CC_bsride(PlayerState *self) {
    BanjoStateId next_state = BS_STATE_0_INVALID;
    f32 dist;
    f32 duration;
    f32 diff[3];
    f32 pos[3];

    player_getCoords(self, pos);
    ml_getdiff_vec3f(diff, pos, &self->unk16C);
    ml_vec3f_copy(&self->unk16C, pos);
    dist = ml_vec3f_magnitude(diff);
    duration = ml_map_f(dist / time_getDelta(), 0.0f, 2000.0f, 0.9f, 0.22f);
    anctrl_setDuration(baanim_getAnimCtrlPtr(self), duration);
    if (self->unk15C.object == NULL) {
        next_state = BS_STATE_2F_FALL;
    }
    bs_setState(self, next_state);
}

BsScript bsride_entrypoint_0(s32 arg0) {
    return D_808009C0_bsride[arg0];
}

void func_808002A0_bsride(PlayerState *self) {
    BsRideAnim *entry;
    s32 msg;
    AnimCtrl *anim_ctrl;
    s32 same_anim;
    s32 start;
    s32 next;
    s32 restart;
    s32 timer_passed;

    msg = bs_getInterruptType(self);
    anim_ctrl = baanim_getAnimCtrlPtr(self);
    for (entry = D_808009D0_bsride; entry->msg != 0; entry++) {
        if (msg == entry->msg) {
            same_anim = anctrl_getIndex(anim_ctrl) == entry->anim_id;
            start = entry->unkA == 1 && self->unk160.word == 0;
            next = entry->unkA == 1 && self->unk160.word == 1;
            restart = entry->unkA == 0 && self->unk160.word == 0;
            timer_passed = entry->unk9 == 1 && entry->unk10 < anctrl_getAnimTimer(anim_ctrl);
            if (start || (restart && !same_anim) || (next && timer_passed)) {
                anctrl_reset(anim_ctrl);
                anctrl_setIndex(anim_ctrl, entry->anim_id);
                anctrl_setDuration(anim_ctrl, entry->duration);
                if (entry->unk8 == 1) {
                    anctrl_setPlaybackType(anim_ctrl, 2);
                } else {
                    anctrl_setPlaybackType(anim_ctrl, 1);
                    anctrl_setSubrange(anim_ctrl, 0.0f, entry->unkC);
                }
                anctrl_start(anim_ctrl);
                if (entry->unkA == 1) {
                    func_8009D89C(self, 1.0f);
                }
                self->unk160.word = entry->unkA;
            }
            bs_setInterruptResponse(self, 2);
            return;
        }
    }
    func_8080011C_bsride(self);
}

void func_808004AC_bsride(PlayerState *self) {
    player_setModelScale(self, 1.0f);
    func_8080008C_bsride(self);
}

void func_808004D8_bsride(PlayerState *self) {
    func_80800000_bsride(self);
    baanim_playForDuration_loopSmooth(self, ASSET_281_ANIM_BSRIDE_DODGEM_DRIVE, 0.7f);
    player_setModelScale(self, 1.35f);
    self->unk160.word = 0;
}

void func_80800524_bsride(PlayerState *self) {
    BanjoStateId next_state = BS_STATE_0_INVALID;

    if (self->unk160.word == 1 && baanim_isStopped(self)) {
        baanim_playForDuration_loopSmooth(self, ASSET_281_ANIM_BSRIDE_DODGEM_DRIVE, 0.7f);
        self->unk160.word = 0;
    }
    if (self->unk15C.object == NULL) {
        next_state = BS_STATE_2F_FALL;
    }
    bs_setState(self, next_state);
}

BsScript bsride_entrypoint_1(s32 arg0) {
    return D_80800A70_bsride[arg0];
}

void func_808005B8_bsride(PlayerState *self)
{
    func_8080008C_bsride(self);
}

void func_808005D8_bsride(PlayerState *self) {
    func_80800000_bsride(self);
    baanim_playForDuration_loopSmooth(self, ASSET_83_ANIM_BSRIDE_HANDCART, 1.8f);
}

void func_8080060C_bsride(PlayerState *self) {
    AnimCtrl *anim_ctrl = baanim_getAnimCtrlPtr(self);
    BanjoStateId next_state = BS_STATE_0_INVALID;

    if (self->unk15C.object != NULL) {
        func_8008B10C(anim_ctrl, _chhandcart_entrypoint_1(self->unk15C.object));
    } else {
        next_state = BS_STATE_2F_FALL;
    }
    bs_setState(self, next_state);
}

void func_8080066C_bsride(PlayerState *self) {
    if (bs_getInterruptType(self) == 0x28) {
        func_808000F0_bsride(self);
        bs_setInterruptResponse(self, 2);
    } else {
        func_80099B94(self);
    }
}

BsScript bsride_entrypoint_2(s32 arg0) {
    return D_80800A80_bsride[arg0];
}

void func_808006D0_bsride(PlayerState *self, s32 arg1) {
    self->unk160.word = arg1;
    switch (arg1) {
        case 1:
            _bafpctrl_entrypoint_14(self, 1);
            func_800F817C(self->unk184, 1);
            break;
        case 2:
            _bafpctrl_entrypoint_9(self, 0);
            _bafpctrl_entrypoint_11(self, 0xF, 1);
            _bafpctrl_entrypoint_14(self, 3);
            baflag_set(self, 0x24);
            break;
        case 0:
            _bafpctrl_entrypoint_14(self, 1);
            _bafpctrl_entrypoint_11(self, 0xF, 0);
            baflag_clear(self, 0x2E);
            break;
    }
}

void func_80800798_bsride(PlayerState *self) {
    switch (bs_getInterruptType(self)) {
        case 0x28:
            func_808000F0_bsride(self);
            bs_setInterruptResponse(self, 2);
            break;
        case 0x4B:
            if (self->unk160.word == 2) {
                func_808006D0_bsride(self, 1);
                bs_setInterruptResponse(self, 2);
            } else {
                func_808006D0_bsride(self, 2);
                bs_setInterruptResponse(self, 2);
            }
            break;
        default:
            func_80099B94(self);
            break;
    }
}

void func_8080084C_bsride(PlayerState *self)
{
    func_808006D0_bsride(self,0);
    func_8080008C_bsride(self);
}

void func_80800878_bsride(PlayerState *self) {
    func_80800000_bsride(self);
    baanim_playForDuration_loopSmooth(self, ASSET_481_ANIM_BSRIDE_SAUCER_OF_PERIL, 0.83f);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_7_FREEZE);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    func_800A34E4(self, 0);
    func_800961AC(self, 6);
    self->unk160.word = 0;
    func_808006D0_bsride(self, 1);
}

void func_80800904_bsride(PlayerState *self) {
    AnimCtrl *anim_ctrl;
    BanjoStateId next_state;

    anim_ctrl = baanim_getAnimCtrlPtr(self);
    next_state = BS_STATE_0_INVALID;
    switch (self->unk160.word) {
        case 1:
            break;
        case 2:
            baflag_set(self, 0x2E);
            break;
    }
    if (self->unk15C.object != NULL) {
        _chflysaucer_entrypoint_0(self->unk15C.object, anctrl_getAnimTimer(anim_ctrl));
    } else {
        next_state = BS_STATE_2F_FALL;
    }
    bs_setState(self, next_state);
}

BsScript bsride_entrypoint_3(s32 arg0) {
    return D_80800A90_bsride[arg0];
}
