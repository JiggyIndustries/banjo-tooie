#include "bs/babykaz.h"

extern u8 D_8012762C;

void func_808003D0_bsbabykaz(PlayerState* self);
void func_808003F0_bsbabykaz(PlayerState* self);
void func_80800438_bsbabykaz(PlayerState* self);
void bsbabykaz_entrypoint_1(PlayerState *player);
void func_8080072C_bsbabykaz(PlayerState* self);
void func_80800754_bsbabykaz(PlayerState* self);
void func_8080077C_bsbabykaz(PlayerState* self);
void func_808007EC_bsbabykaz(PlayerState* self);
void func_8080080C_bsbabykaz(PlayerState* self);
void func_80800864_bsbabykaz(PlayerState* self);
void func_808009C4_bsbabykaz(PlayerState* self);
void func_808009EC_bsbabykaz(PlayerState* self);
void func_80800B54_bsbabykaz(PlayerState* self);
void func_80800D18_bsbabykaz(PlayerState* self);
void func_80800D40_bsbabykaz(PlayerState* self);
void func_80800D68_bsbabykaz(PlayerState* self);
void func_80800DD4_bsbabykaz(PlayerState* self);
void func_80800E0C_bsbabykaz(PlayerState* self);
void func_80800EC8_bsbabykaz(PlayerState* self);
void func_80801014_bsbabykaz(PlayerState* self);
void func_80801044_bsbabykaz(PlayerState* self);
void func_808010AC_bsbabykaz(PlayerState* self);
void func_808012C4_bsbabykaz(PlayerState* self);
void func_808012EC_bsbabykaz(PlayerState* self);
void func_80801384_bsbabykaz(PlayerState* self);
void func_808011EC_bsbabykaz(PlayerState* self);

// TU-NOTE: seven of the state tables referenced the overlay's own bsbabykaz_entrypoint_1, but Rare's post-link tool redirected those
// words to the core2 trampoline _bsbabykaz_entrypoint_1 (0x800827C0) and left them out of the reloc list. The local
// reference matters for codegen: taking the function's address in data makes as1 schedule the switch dispatch in
// bsbabykaz_entrypoint_1 as in the ROM. The addend reproduces the redirect with a standard linker, as in
// bs/btrot.c.
#ifdef NON_MATCHING
#define BABYKAZ_ENTRYPOINT_1 bsbabykaz_entrypoint_1
#else
#define BABYKAZ_ENTRYPOINT_1 (BsScript) ((u32) bsbabykaz_entrypoint_1 + (0x800827C0 - 0x80800270))
#endif
BsScript D_80801730_bsbabykaz[4] = {func_808003D0_bsbabykaz, func_808003F0_bsbabykaz, func_80800438_bsbabykaz,
                                BABYKAZ_ENTRYPOINT_1};
BsScript D_80801740_bsbabykaz[4] = {func_8080072C_bsbabykaz, func_80800754_bsbabykaz, func_8080077C_bsbabykaz,
                                BABYKAZ_ENTRYPOINT_1};
BsScript D_80801750_bsbabykaz[4] = {func_808007EC_bsbabykaz, func_8080080C_bsbabykaz, func_80800864_bsbabykaz,
                                BABYKAZ_ENTRYPOINT_1};
BsScript D_80801760_bsbabykaz[4] = {func_808009C4_bsbabykaz, func_808009EC_bsbabykaz, func_80800B54_bsbabykaz,
                                BABYKAZ_ENTRYPOINT_1};
BsScript D_80801770_bsbabykaz[4] = {func_80800D18_bsbabykaz, func_80800D40_bsbabykaz, func_80800D68_bsbabykaz,
                                BABYKAZ_ENTRYPOINT_1};
BsScript D_80801780_bsbabykaz[4] = {func_80800DD4_bsbabykaz, func_80800E0C_bsbabykaz, func_80800EC8_bsbabykaz,
                                BABYKAZ_ENTRYPOINT_1};
BsScript D_80801790_bsbabykaz[4] = {func_80801014_bsbabykaz, func_80801044_bsbabykaz, func_808010AC_bsbabykaz,
                                BABYKAZ_ENTRYPOINT_1};
BsScript D_808017A0_bsbabykaz[4] = {
    func_808012C4_bsbabykaz,
    func_808012EC_bsbabykaz,
    func_80801384_bsbabykaz,
    func_808011EC_bsbabykaz
};

void bsbabykaz_entrypoint_0(PlayerState* self)
{
    f32 position[3];
    s32 pad;
    f32 yaw;

    player_getCoords(self, position);
    yaw = yaw_get(self);
    _cheggclockwork_entrypoint_3(position, yaw, _bababykaz_entrypoint_4(self), self->unk160.word);
}

void func_80800050_bsbabykaz(PlayerState* self)
{
    self->unk170 = 0.0f;
}

void func_8080005C_bsbabykaz(PlayerState* self)
{
    Unkfunc_800E0960_1* model;

    model = func_80092AD8(self);
    func_800E0AF0(model, 1.0f);
    func_800E0AFC(model, 0x5B, 1.0f, -50.0f, 0.0f, 0.0f);
    func_800E0AFC(model, 0x5D, 1.0f, 0.0f, self->unk170, 0.0f);
    self->unk170 += time_getDelta() * 500.0f;
}

s32 func_808000F8_bsbabykaz(PlayerState* self)
{
    if (bakey_pressed(self, BUTTON_B)) {
        _bababykaz_entrypoint_7(self, 1);
    }
    return _bababykaz_entrypoint_3(self);
}

void func_80800134_bsbabykaz(PlayerState* self)
{
    f32 zone_position;

    zone_position = bastick_getZonePosition(self);
    switch (bastick_getZone(self)) {
        case BS_STICK_ZONE_ID_0:
            baphysics_set_target_horizontal_velocity(self, 0.0f);
            break;
        case BS_STICK_ZONE_ID_1:
            baphysics_set_target_horizontal_velocity(self, ml_mapNormal_f(zone_position, 80.0f, 400.0f));
            break;
    }
}

BanjoStateId func_808001A8_bsbabykaz(PlayerState* self, BanjoStateId next_state)
{
    if (bastick_getZone(self) == BS_STICK_ZONE_ID_1) {
        next_state = 0x135;
    }
    if (bakey_pressed(self, BUTTON_A)) {
        next_state = 0x134;
    }
    if (func_808000F8_bsbabykaz(self)) {
        next_state = 0x94;
    }
    return next_state;
}

void func_80800214_bsbabykaz(PlayerState* self)
{
    f32 position[3];

    player_getCoords(self, position);
    event_sendToPropActorsNear(position, EVENT_39_CLOCKWORK_EXPLODED, 0);
    bs_setState(self, 0x5A);
    _bababykaz_entrypoint_9(self);
    func_800F82C0(self->unk184);
    func_800F9AFC();
}

void bsbabykaz_entrypoint_1(PlayerState *player)
{
    s32 state = bs_getInterruptType(player);

    switch (state) {
        case 0x1F:
        case 0x20:
        case 0x21:
        case 0x23:
        case 0x24:
        case 0x2D:
        case 0x2E:
        case 0x45:
        case 0x4E:
        case 0x51:
        case 0x52:
        case 0x59:
        case 0x5A:
        case 0x5B:
        case 0x5C:
        case 0x91:
            bs_setState(player, 0x94);
            bs_setInterruptResponse(player, 2);
            break;
        case 0x66:
            bs_setInterruptResponse(player, 1);
            break;
        case 0x87:
            bs_setState(player, 0x94);
            bs_setInterruptResponse(player, 2);
            _batimer_set(player, 0, 0.0f);
            break;
        case 0x86:
            func_80800214_bsbabykaz(player);
            bs_setInterruptResponse(player, 2);
            break;
        case 0x8E:
            player->unk160.word = 0;
            bs_setState(player, 0x94);
            bs_setInterruptResponse(player, 2);
            _batimer_set(player, 0, 0.0f);
            break;
        default:
            func_80099B94(player);
    }
}

void func_808003D0_bsbabykaz(PlayerState* self)
{
    bsbabykaz_entrypoint_3(self);
}

void func_808003F0_bsbabykaz(PlayerState* self)
{
    bsbabykaz_entrypoint_4(self);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
}

void func_80800438_bsbabykaz(PlayerState* self)
{
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    bsbabykaz_entrypoint_5(self);
    if (baanim_isStopped(self)) {
        next_state = 0x136;
    }
    if (func_8008DD04(self)) {
        next_state = 0x133;
    }
    bs_setState(self, func_808001A8_bsbabykaz(self, next_state));
}

void (*bsbabykaz_entrypoint_2(s32 idx))(PlayerState *)
{
    return D_80801730_bsbabykaz[idx];
}

void bsbabykaz_entrypoint_3(PlayerState* self)
{
    if (bs_nextStateHasFlag(self, 0x20) == 0) {
        bastick_popZone(self);
        func_800A4D6C(self, 1.0f, 1.0f);
        func_80095A40(self);
        func_8009590C(self, 0.0f);
        func_800A1040(self);
        func_8009E474(self);
        func_800947EC(self, 1, 0);
        func_80092864(self, 1.0f);
        func_80095A74(self, 0);
    }
}

void bsbabykaz_entrypoint_4(PlayerState* self)
{
    if (bs_previousStateHasFlag(self, 0x20) == 0) {
        _bababykaz_entrypoint_7(self, 0);
        func_800A106C(self, 20.0f, 40.0f);
        bastick_pushZone(self);
        bastick_setZoneMax(self, 0, 0.12f);
        bastick_setZoneMax(self, 1, 1.0f);
        func_800A4D6C(self, 0.32998657f, 0.32998657f);
        func_800959C8(self, 35.0f, 12.0f);
        func_8009590C(self, 35.0f);
        func_8009E4AC(self);
        func_8009E55C(self, 0, 20.0f);
        func_8009E53C(self, 0, 0.0f);
        func_8009E55C(self, 1, 0.0f);
        _bababykaz_entrypoint_10(self, -1);
        _bababykaz_entrypoint_6(self);
        func_800947EC(self, 1, 1);
        func_80800050_bsbabykaz(self);
        self->unk160.word = 1;
        func_80092864(self, 0.2999878f);
        func_80095A74(self, 1);
    }
}

void bsbabykaz_entrypoint_5(PlayerState* self)
{
    s32 character;

    if (player_inFirstPState(self) == 0) {
        character = _bababykaz_entrypoint_5(self);
        if ((character != -1) && (func_800F7180(character) == 0)) {
            _bababykaz_entrypoint_7(self, 1);
        }
        if (player_isStable(self) && (func_80096694(self) == 0x14)) {
            _bababykaz_entrypoint_7(self, 1);
        }
    }
    func_8080005C_bsbabykaz(self);
    _bababykaz_entrypoint_11(self);
}

void func_8080072C_bsbabykaz(PlayerState* self)
{
    bsbabykaz_entrypoint_3(self);
    _bsdrone_entrypoint_2(self);
}
void func_80800754_bsbabykaz(PlayerState* self)
{
    bsbabykaz_entrypoint_4(self);
    _bsdrone_entrypoint_0(self);
}

void func_8080077C_bsbabykaz(PlayerState* self)
{
    _bsdrone_entrypoint_1(self);
    bsbabykaz_entrypoint_5(self);
    if (_bababykaz_entrypoint_3(self) && (_badrone_entrypoint_3(self) != 1)) {
        bs_setState(self, 0x94);
    }
}

void (*bsbabykaz_entrypoint_6(s32 idx))(PlayerState *)
{
    return D_80801740_bsbabykaz[idx];
}

void func_808007EC_bsbabykaz(PlayerState* self)
{
    bsbabykaz_entrypoint_3(self);
}

void func_8080080C_bsbabykaz(PlayerState* self)
{
    bsbabykaz_entrypoint_4(self);
    baanim_playForDuration_loopSmooth(self, ASSET_A9_ANIM_BSKAZJUMP, 0.38f);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
    self->unk15C.word = 0;
}

void func_80800864_bsbabykaz(PlayerState* self)
{
    BanjoStateId next_state;
    AnimCtrl* anim_ctrl;
    f32 velocity[3];

    next_state = BS_STATE_0_INVALID;
    anim_ctrl = baanim_getAnimCtrlPtr(self);
    bsbabykaz_entrypoint_5(self);
    if (baflag_isTrue(self, BA_FLAG_F)) {
        func_8009B7C0(self);
    } else {
        func_80800134_bsbabykaz(self);
    }
    baphysics_get_velocity_vec3f(self, velocity);
    switch (self->unk15C.word) {
        case 0:
            if (func_8008DF8C(self, 0x5A)) {
                anctrl_reset(anim_ctrl);
                anctrl_setIndex(anim_ctrl, ASSET_A9_ANIM_BSKAZJUMP);
                anctrl_setStart(anim_ctrl, 0.6667f);
                anctrl_setDuration(anim_ctrl, 2.0f);
                anctrl_setPlaybackType(anim_ctrl, 1);
                anctrl_start(anim_ctrl);
                self->unk15C.word = 1;
            }
            break;
        case 1:
            break;
    }
    if (player_isStable(self)) {
        func_8009FE58(self);
        if (anctrl_getPlaybackType(anim_ctrl) == 1) {
            next_state = 0x132;
        } else {
            next_state = 0x136;
        }
    }
    if (func_808000F8_bsbabykaz(self)) {
        next_state = 0x94;
    }
    bs_setState(self, next_state);
}

void (*bsbabykaz_entrypoint_7(s32 idx))(PlayerState *)
{
    return D_80801750_bsbabykaz[idx];
}

void func_808009C4_bsbabykaz(PlayerState* self)
{
    baphysics_reset_gravity(self);
    bsbabykaz_entrypoint_3(self);
}

void func_808009EC_bsbabykaz(PlayerState* self)
{
    AnimCtrl* anim_ctrl;

    anim_ctrl = baanim_getAnimCtrlPtr(self);
    bsbabykaz_entrypoint_4(self);
    anctrl_reset(anim_ctrl);
    anctrl_setIndex(anim_ctrl, ASSET_A9_ANIM_BSKAZJUMP);
    anctrl_setDuration(anim_ctrl, 1.9f);
    func_8008B1C8(anim_ctrl, 0.134f);
    anctrl_setStart(anim_ctrl, 0.3f);
    anctrl_setSubrange(anim_ctrl, 0.0f, 0.5042f);
    anctrl_setPlaybackType(anim_ctrl, 1);
    anctrl_start(anim_ctrl);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
    if (bastick_distance(self) != 0.0f) {
        yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
    }
    baphysics_set_target_yaw(self, yaw_getIdeal(self));
    func_80800134_bsbabykaz(self);
    baphysics_set_horizontal_velocity(self, yaw_getIdeal(self), baphysics_get_target_horizontal_velocity(self));
    baphysics_set_vertical_velocity(self, 475.0f);
    baphysics_set_gravity(self, -1200.0f);
    self->unk15C.word = 0;
    func_8009DE38(self, SFX_432_KAZOOIE_RUUH, 1.4f);
}

void func_80800B54_bsbabykaz(PlayerState* self)
{
    BanjoStateId next_state;
    AnimCtrl* anim_ctrl;
    f32 velocity[3];

    next_state = BS_STATE_0_INVALID;
    anim_ctrl = baanim_getAnimCtrlPtr(self);
    bsbabykaz_entrypoint_5(self);
    if (baflag_isTrue(self, BA_FLAG_F)) {
        func_8009B7C0(self);
    } else {
        func_80800134_bsbabykaz(self);
    }
    baphysics_get_velocity_vec3f(self, velocity);
    if ((bakey_released(self, BUTTON_A) && (velocity[1] > 0.0f)) || !player_canFullJump(self)) {
        baphysics_reset_gravity(self);
    }
    switch (self->unk15C.word) {
        case 0:
            if (anctrl_isStopped(anim_ctrl)) {
                baanim_setEndAndDuration(self, 0.6667f, 4.0f);
                self->unk15C.word = 1;
            }
            if (func_8008DF8C(self, 0x82)) {
                baanim_setEndAndDuration(self, 1.0f, 1.4f);
                self->unk15C.word = 2;
            }
            break;
        case 1:
            if (baanim_isStopped(self)) {
                next_state = 0x133;
            }
            if (func_8008DF8C(self, 0x5A)) {
                baanim_setEndAndDuration(self, 1.0f, 2.0f);
                self->unk15C.word = 2;
            }
            break;
        case 2:
            break;
    }
    if (player_isStable(self)) {
        func_8009FE58(self);
        next_state = 0x132;
    }
    if (func_808000F8_bsbabykaz(self)) {
        next_state = 0x94;
    }
    bs_setState(self, next_state);
}

void (*bsbabykaz_entrypoint_8(s32 idx))(PlayerState *)
{
    return D_80801760_bsbabykaz[idx];
}

void func_80800D18_bsbabykaz(PlayerState* self)
{
    _bsrest_entrypoint_14(self);
    bsbabykaz_entrypoint_3(self);
}
void func_80800D40_bsbabykaz(PlayerState* self)
{
    bsbabykaz_entrypoint_4(self);
    _bsrest_entrypoint_16(self);
}

void func_80800D68_bsbabykaz(PlayerState* self)
{
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    if (_bsrest_entrypoint_20(self)) {
        next_state = 0x136;
    }
    bsbabykaz_entrypoint_5(self);
    if (_bababykaz_entrypoint_3(self)) {
        next_state = 0x94;
    }
    bs_setState(self, next_state);
}

void (*bsbabykaz_entrypoint_9(s32 idx))(PlayerState *)
{
    return D_80801770_bsbabykaz[idx];
}

void func_80800DD4_bsbabykaz(PlayerState* self)
{
    bapitch_setIdeal(self, 0.0f);
    baroll_setIdeal(self, 0.0f);
    bsbabykaz_entrypoint_3(self);
}

void func_80800E0C_bsbabykaz(PlayerState* self)
{
    bsbabykaz_entrypoint_4(self);
    baanim_playForDuration_loopSmooth(self, ASSET_A6_ANIM_BSKAZMOVE_RUN, 0.66f);
    func_8009FFD8(self, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baanim_setDurationRange(self, 0.3f, 1.5f);
    func_8008C9F0(self, 80.0f, 400.0f, 0.54f, 0.35f);
    func_8008CA30(self, 1.0f);
    bapitch_setAngularVelocity(self, 1000.0f, 12.0f);
    baroll_setAngularVelocity(self, 1000.0f, 12.0f);
}

void func_80800EC8_bsbabykaz(PlayerState* self)
{
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    bsbabykaz_entrypoint_5(self);
    func_8009D2F0(self, 0, 0.5f);
    if (baanim_isAt(self, 0.47f)) {
        func_8009DBB0(self, SFX_555_CAULDRON_SQUEAK_1, 1.25f, 1.35f, 10000);
    }
    if (baanim_isAt(self, 0.97f)) {
        func_8009DBB0(self, SFX_556_CAULDRON_SQUEAK_2, 1.25f, 1.35f, 10000);
    }
    func_80800134_bsbabykaz(self);
    if ((bastick_getZone(self) == BS_STICK_ZONE_ID_0) && func_8009BCD4(self, 3.0f)) {
        next_state = 0x136;
    }
    if (player_isSliding(self)) {
        next_state = _badrone_entrypoint_25(self);
    }
    if (func_8008DD04(self)) {
        next_state = 0x133;
    }
    if (bakey_pressed(self, BUTTON_A)) {
        next_state = 0x134;
    }
    if (func_808000F8_bsbabykaz(self)) {
        next_state = 0x94;
    }
    bs_setState(self, next_state);
}

void (*bsbabykaz_entrypoint_10(s32 idx))(PlayerState *)
{
    return D_80801780_bsbabykaz[idx];
}

void func_80801014_bsbabykaz(PlayerState* self)
{
    func_80090A2C(self);
    func_800951B4(self);
    bsbabykaz_entrypoint_3(self);
}

void func_80801044_bsbabykaz(PlayerState* self)
{
    bsbabykaz_entrypoint_4(self);
    baanim_playForDuration_loopSmooth(self, ASSET_A4_ANIM_BSKAZSTILL_IDLE, 6.5f);
    func_8009FFD8(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(self, 0.0f);
    func_800909CC(self);
}

void func_808010AC_bsbabykaz(PlayerState* self)
{
    BanjoStateId next_state;

    next_state = BS_STATE_0_INVALID;
    bsbabykaz_entrypoint_5(self);
    if (player_isSliding(self)) {
        next_state = _badrone_entrypoint_25(self);
    }
    if (func_8008DD04(self)) {
        next_state = 0x133;
    }
    bs_setState(self, func_808001A8_bsbabykaz(self, next_state));
}

void (*bsbabykaz_entrypoint_11(s32 idx))(PlayerState *)
{
    return D_80801790_bsbabykaz[idx];
}

void func_80801134_bsbabykaz(PlayerState* self, s32 arg1)
{
    switch (arg1) {
        case 1:
            _batimer_set(self, 0, func_800EA068(0x400) ? 0.3f : 2.0f);
            break;
        case 2:
            _batimer_set(self, 0, func_800EA068(0x400) ? 0.3f : 2.0f);
            break;
    }
    self->unk15C.word = arg1;
}

void func_808011EC_bsbabykaz(PlayerState* self)
{
    switch (bs_getInterruptType(self)) {
        case 0x87:
            _batimer_set(self, 0, 0.0f);
            bs_setInterruptResponse(self, 2);
            break;
        case 0x17:
            if (func_80099A58(self) == 1) {
                func_800F9BA4();
                func_80801134_bsbabykaz(self, 3);
                bs_setInterruptResponse(self, 2);
            }
            break;
        case 0x94:
            if (self->unk15C.word == 2) {
                func_800F9B54();
                func_80801134_bsbabykaz(self, 3);
            }
            break;
        case 0x86:
            break;
    }
}

void func_808012C4_bsbabykaz(PlayerState* self)
{
    baenablemask_pop(self);
    bsbabykaz_entrypoint_3(self);
}

void func_808012EC_bsbabykaz(PlayerState* self)
{
    s32 character;

    bsbabykaz_entrypoint_4(self);
    character = _bababykaz_entrypoint_5(self);
    _bababykaz_entrypoint_10(self, character);
    bsbabykaz_entrypoint_0(self);
    _bababykaz_entrypoint_9(self);
    baenablemask_push(self, 0x20);
    if (character < 0) {
        func_80801134_bsbabykaz(self, 1);
    } else {
        func_800F80D8(character);
        func_800F8EBC(character);
        func_80801134_bsbabykaz(self, 2);
    }
}

void func_80801384_bsbabykaz(PlayerState* self)
{
    s32 done;
    f32 position[3];
    s32 result;
    f32 coords[3];

    if (self->unk15C.word == 3) {
        return;
    }
    _batimer_decrement(self, 0);
    done = _batimer_isZero(self, 0);
    if (bs_getControlState(self)) {
        return;
    }
    if (func_800DB9B0()) {
        return;
    }
    if (func_800F6D24(character_getActiveIndex())) {
        return;
    }
    switch (self->unk15C.word) {
        case 1:
            if (done) {
                player_getCoords_Dupe(self, position);
                if (D_8012762C == LEVEL_18_CLOUD_CUCKOOLAND) {
                    result = event_sendToActorsOfType(PROP_418_CCL_SUPERSTASH_SWITCH, EVENT_39_CLOCKWORK_EXPLODED, 0);
                } else {
                    result = 0;
                }
                if (result != 1) {
                    func_800F9ADC();
                }
                func_80801134_bsbabykaz(self, 3);
            }
            break;
        case 2:
            if (done) {
                player_getCoords_Dupe(self, coords);
                event_sendToPropActorsNear(coords, EVENT_39_CLOCKWORK_EXPLODED, 0);
                func_800F9ADC();
                func_80801134_bsbabykaz(self, 3);
            }
            break;
        case 3:
            break;
    }
}

BsScript bsbabykaz_entrypoint_12(s32 idx)
{
    return D_808017A0_bsbabykaz[idx];
}

void bsbabykaz_entrypoint_13(PlayerState* self)
{
    _bababykaz_entrypoint_7(self,1);
}

s32 bsbabykaz_entrypoint_14(f32* position)
{
    s32 pad;
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp24[3];

    ml_vec3f_copy(sp48, position);
    ml_vec3f_assign_value(sp30, position[0], position[1] + 35.0f, position[2]);
    if (func_800C6A7C(sp30, sp48, sp3C, 0x400005)) {
        return FALSE;
    }
    ml_vec3f_copy(sp48, position);
    ml_vec3f_copy(sp24, sp30);
    if (func_800C6A7C(sp48, sp30, sp3C, 0x400005)) {
        return FALSE;
    }
    ml_vec3f_copy(sp30, sp24);
    if (func_800C6C94(sp30, 12.0f, sp3C, 0x400005)) {
        return FALSE;
    }
    return TRUE;
}
