#include "bs/tntswim.h"

void func_80800114_bstntswim(PlayerState* self);
void func_80800174_bstntswim(PlayerState* self);

extern void _bstnt_entrypoint_10(PlayerState *);

void func_808001CC_bstntswim(PlayerState* self);
void func_80800200_bstntswim(PlayerState* self);
void func_808002D0_bstntswim(PlayerState* self);
void func_8080042C_bstntswim(PlayerState* self);
void func_8080049C_bstntswim(PlayerState* self);
void func_80800630_bstntswim(PlayerState* self);
void func_808006E4_bstntswim(PlayerState* self);
void func_808008B4_bstntswim(PlayerState* self);

BsScript D_808009B0_bstntswim[4] = {func_808001CC_bstntswim, func_80800200_bstntswim, func_808002D0_bstntswim, _bstnt_entrypoint_10};
BsScript D_808009C0_bstntswim[4] = {func_808005FC_bstntswim, func_8080042C_bstntswim, func_8080049C_bstntswim, _bstnt_entrypoint_10};
BsScript D_808009D0_bstntswim[4] = {func_80800830_bstntswim, func_80800630_bstntswim, func_808006E4_bstntswim, _bstnt_entrypoint_10};
BsScript D_808009E0_bstntswim[4] = {func_80800864_bstntswim, func_8080088C_bstntswim, func_808008B4_bstntswim, _bstnt_entrypoint_10};
BsScript D_808009F0_bstntswim[4] = {func_8080095C_bstntswim, func_8080090C_bstntswim, func_80800934_bstntswim, _bsdrone_entrypoint_3};

void func_80800000_bstntswim(PlayerState* self) {
    f32 position[3];
    Emitter *particle;

    if (func_80096544(self)) {
        if (rand_f() > 0.5f) {
            func_80092C00(self, position);
        } else {
            func_80092C24(self, position);
        }
        particle = func_8009FBB0(self, position, 0.0f);
        func_800BA930(particle, -0x3C, -0x64, -0x3C, 0x3C, 0, 0x3C);
        func_800BA22C(particle, 1);
    }
}

void func_808000B0_bstntswim(PlayerState* self) {
    f32 sp1C;

    sp1C = bastick_getZonePosition(self);
    if (bastick_getZone(self) == BS_STICK_ZONE_ID_0) {
        baphysics_set_target_horizontal_velocity(self, 0.0f);
        return;
    }
    baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(sp1C, 30.0f, 200.0f));
}

void func_80800114_bstntswim(PlayerState* self) {
    _bstnt_entrypoint_3(self);
    if (bs_previousStateHasFlag(self, 1) == 0) {
        baphysics_set_gravity(self, 100.0f);
        baphysics_set_terminal_velocity(self, 133.33f);
        func_800961AC(self, 3);
    }
}

void func_80800174_bstntswim(PlayerState* self) {
    if (bs_nextStateHasFlag(self, 1) == 0) {
        baphysics_reset_terminal_velocity(self);
        baphysics_reset_gravity(self);
        func_800961AC(self, 1);
    }
    _bstnt_entrypoint_2(self);
}

void func_808001CC_bstntswim(PlayerState* self) {
    baphysics_reset_terminal_and_grav(self);
    func_800961AC(self, 1);
    _bstnt_entrypoint_2(self);
}

void func_80800200_bstntswim(PlayerState* self) {
    f32 sp2C;
    f32 velocity;

    _bstnt_entrypoint_3(self);
    baphysics_set_gravity(self, 0.0f);
    baphysics_set_terminal_velocity(self, -399.99f);
    func_800961AC(self, 3);
    func_8009BC5C(self, 2.0f);
    func_800A046C(self);
    sp2C = func_800A3298(self);
    baanim_playForDuration_loopSmooth(self, ASSET_E7_ANIM_BSTNTSWIM_IDLE, 6.5f);
    velocity = ml_map_f(sp2C, 40.0f, 1000.0f, -300.0f, -1200.0f);
    self->unk16C = velocity;
    baphysics_set_vertical_velocity(self, velocity);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 3, BA_PHYSICS_6_AIRBORNE);
}

void func_808002D0_bstntswim(PlayerState* self) {
    BanjoStateId nextState;
    f32 position[3];
    Emitter *particle;

    nextState = BS_STATE_0_INVALID;
    player_getCoords(self, position);
    position[1] += 60.0f;
    particle = func_8009FBB0(self, position, 20.0f);
    func_800BA930(particle, -0x1E, -0x1E, -0x1E, 0x1E, 0x1E, 0x1E);
    func_800BA22C(particle, 1);
    if (self->unk16C < 0.0f) {
        self->unk16C += ml_max_f(mlAbsF(self->unk16C) * 0.1f, 50.0f);
        baphysics_set_vertical_velocity(self, self->unk16C);
    }
    if (player_isStable(self)) {
        nextState = 0x10F;
    }
    if (!player_inWater(self)) {
        nextState = 0x10C;
    }
    if (baphysics_get_vertical_velocity(self) >= 0.0f) {
        nextState = 0x10F;
    }
    _bstnt_entrypoint_4(self);
    bs_setState(self, nextState);
}

BsScript bstntswim_entrypoint_0(BsScriptType type) {
    return D_808009B0_bstntswim[type];
}

void func_8080042C_bstntswim(PlayerState* self) {
    func_80800114_bstntswim(self);
    baanim_playForDuration_loopSmooth(self, ASSET_E7_ANIM_BSTNTSWIM_IDLE, 6.5f);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 3, BA_PHYSICS_2_NORMAL);
    yaw_setVelocityBounded(self, 500.0f, 5.0f);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
}

void func_8080049C_bstntswim(PlayerState* self) {
    BanjoStateId nextState;
    AnimCtrl* anctrl;

    nextState = BS_STATE_0_INVALID;
    anctrl = baanim_getAnimCtrlPtr(self);
    if (globalTimer_getTimeMasked(7) == 0 && rand_f() < 0.5f) {
        func_8009FC34(self, 1);
    }
    if (globalTimer_getTimeMasked(7) == 0 && rand_f() < 0.5f) {
        func_80800000_bstntswim(self);
    }
    if (anctrl_isAt(anctrl, 0.01f)) {
        func_8009DEC0(self, SFX_46F_IDLE_PADDLING, 0.85f, 1.15f, 16000, 16000);
    }
    if (bastick_getZone(self) == BS_STICK_ZONE_ID_1) {
        nextState = 0x110;
    }
    if (!player_inWater(self)) {
        nextState = 0x10C;
    }
    if (_bstnt_entrypoint_8(self)) {
        nextState = 0x10E;
    }
    if (player_atWaterSurface(self) && bakey_pressed(self, BUTTON_A)) {
        nextState = 0x107;
    }
    _bstnt_entrypoint_4(self);
    bs_setState(self, nextState);
}

void func_808005FC_bstntswim(PlayerState* self)
{
    func_80800174_bstntswim(self);
}

BsScript bstntswim_entrypoint_1(BsScriptType type) {
    return D_808009C0_bstntswim[type];
}

void func_80800630_bstntswim(PlayerState* self) {
    func_80800114_bstntswim(self);
    baanim_playForDuration_loopSmooth(self, ASSET_E8_ANIM_BSTNTSWIM_MOVE, 0.8f);
    func_8008CA4C(self, BAANIM_UPDATE_2_SCALE_HORZ);
    baanim_setDurationRange(self, 0.3f, 1.5f);
    func_8008C9F0(self, 30.0f, 200.0f, 0.8f, 0.45f);
    yaw_setUpdateType(self, YAW_TYPE_3_BOUNDED);
    yaw_setVelocityBounded(self, 500.0f, 5.0f);
    func_8009D2D8(self, 1);
    baphysics_set_type(self, BA_PHYSICS_2_NORMAL);
}

void func_808006E4_bstntswim(PlayerState* self) {
    BanjoStateId nextState;
    AnimCtrl* anctrl;

    nextState = BS_STATE_0_INVALID;
    anctrl = baanim_getAnimCtrlPtr(self);
    if (anctrl_isAt(anctrl, 0.38f)) {
        func_8009FD24(self, 1);
    }
    if (anctrl_isAt(anctrl, 0.88f)) {
        func_8009FD24(self, 0);
    }
    if (anctrl_isAt(anctrl, 0.2f)) {
        func_8009DE74(self, SFX_40C_WATER_PADDLING_1, 0.9f, 1.1f);
    }
    if (anctrl_isAt(anctrl, 0.7f)) {
        func_8009DE74(self, SFX_40C_WATER_PADDLING_1, 0.9f, 1.1f);
    }
    func_808000B0_bstntswim(self);
    if (bastick_getZone(self) == BS_STICK_ZONE_ID_0) {
        nextState = 0x10F;
    }
    if (!player_inWater(self)) {
        nextState = 0x10C;
    }
    if (_bstnt_entrypoint_8(self)) {
        nextState = 0x10E;
    }
    if (player_atWaterSurface(self) && bakey_pressed(self, BUTTON_A)) {
        nextState = 0x107;
    }
    _bstnt_entrypoint_4(self);
    bs_setState(self, nextState);
}

void func_80800830_bstntswim(PlayerState* self)
{
    func_80800174_bstntswim(self);
}

BsScript bstntswim_entrypoint_2(BsScriptType type) {
    return D_808009D0_bstntswim[type];
}

void func_80800864_bstntswim(PlayerState* self)
{
    _bsrest_entrypoint_14(self);
    func_80800174_bstntswim(self);
}

void func_8080088C_bstntswim(PlayerState* self)
{
    func_80800114_bstntswim(self);
    _bsrest_entrypoint_16(self);
}

void func_808008B4_bstntswim(PlayerState* self) {
    BanjoStateId nextState;

    nextState = BS_STATE_0_INVALID;
    if (_bsrest_entrypoint_20(self)) {
        nextState = 0x10F;
    }
    _bstnt_entrypoint_4(self);
    bs_setState(self, nextState);
}

BsScript bstntswim_entrypoint_3(BsScriptType type) {
    return D_808009E0_bstntswim[type];
}

void func_8080090C_bstntswim(PlayerState* self)
{
    func_80800114_bstntswim(self);
    _bsdrone_entrypoint_0(self);
}

void func_80800934_bstntswim(PlayerState* self)
{
    _bsdrone_entrypoint_1(self);
    _bstnt_entrypoint_4(self);
}

void func_8080095C_bstntswim(PlayerState* self)
{
    _bsdrone_entrypoint_2(self);
    func_80800174_bstntswim(self);
}

BsScript bstntswim_entrypoint_4(BsScriptType type) {
    return D_808009F0_bstntswim[type];
}
