#include "bs/taxi.h"

#include "core2/anctrl.h"
#include "ba/anim.h"
#include "ba/flag.h"
#include "ba/input.h"
#include "ba/key.h"
#include "ba/move/hover.h"
#include "ba/roll.h"
#include "ba/stick.h"
#include "ba/timer.h"
#include "ba/yaw.h"
#include "bs/state.h"
#include "core2/pitch.h"
#include "ba/playerposition.h"
#include "core2/collision/dispatch.h"
#include "core2/taxi.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/musicplayer.h"
#include "ba/backpack.h"
#include "ba/packctrl.h"
#include "ba/physics.h"
#include "core1/init.h"
#include "core2/playerutils.h"
#include "ba/eyeblink_data.h"
#include "ba/groundprobe.h"
#include "ba/interrupt.h"
#include "ba/yawmode.h"
#include "ba/sfx.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/player_spawn.h"
#include "ba/modelappendages.h"
#include "ba/stepfx.h"
#include "core2/font/print.h"
#include "core2/particle/particle.h"
#include "core2/huditem.h"
#include "ba/playerapi.h"
#include "core2/actor_array.h"

extern void _bapackctrl_entrypoint_4(PlayerState *, s32);
extern void func_8009DC98(PlayerState *, s32, f32, f32);
extern void _subaddietaxi_entrypoint_8(Unk80132ED0 *, f32 *, f32, f32, s32);
extern void _bstaxi_entrypoint_2(PlayerState *);
extern void _bstaxi_entrypoint_3(PlayerState *);
extern void _bstaxi_entrypoint_4(PlayerState *);
extern void _bstaxi_entrypoint_7(PlayerState *);
extern void _bstaxi_entrypoint_8(PlayerState *);
extern void _bstaxi_entrypoint_9(PlayerState *);
extern void _bstaxi_entrypoint_11(PlayerState *);
extern void _bstaxi_entrypoint_12(PlayerState *);
extern void _bstaxi_entrypoint_13(PlayerState *);
extern void _bstaxi_entrypoint_17(PlayerState *);
extern void _bstaxi_entrypoint_15(PlayerState *);
extern void _bstaxi_entrypoint_16(PlayerState *);
extern void _bstaxi_entrypoint_19(PlayerState *);
extern void _bstaxi_entrypoint_20(PlayerState *);
extern void _bstaxi_entrypoint_21(PlayerState *);
extern void _bstaxi_entrypoint_23(PlayerState *);
extern void _bstaxi_entrypoint_24(PlayerState *);
extern void _bstaxi_entrypoint_25(PlayerState *);
extern void _bstaxi_entrypoint_27(PlayerState *);
extern void _bstaxi_entrypoint_28(PlayerState *);
extern void _bstaxi_entrypoint_30(PlayerState *);
extern void _bstaxi_entrypoint_29(PlayerState *);
extern void _bstaxi_entrypoint_32(PlayerState *);
extern void _bstaxi_entrypoint_33(PlayerState *);
extern void _bstaxi_entrypoint_34(PlayerState *);

void func_808005B8_bstaxi(PlayerState *player);
void func_808005F0_bstaxi(PlayerState *player);
void func_808006F4_bstaxi(PlayerState *player);
void func_808004A8_bstaxi(PlayerState *player);

s16 D_808020D0_bstaxi[16] = {774, 19, SFX_41D_PULLING_NOISE, 21, 0, 64, 25, 22, 21000, 12, 0, 64, 204, 281, 17, 0};
s16 D_808020F0_bstaxi[16] = {774, 19, SFX_41D_PULLING_NOISE, 21, 0, 64, 25, 22, 24000, 12, 0, 64, 204, 307, 17, 0};
s16 D_80802110_bstaxi[16] = {774, 19, SFX_41D_PULLING_NOISE, 21, 0, 64, 25, 22, 27000, 12, 0, 64, 230, 358, 17, 0};
BsScript D_80802130_bstaxi[4] = {
    _bstaxi_entrypoint_2,
    _bstaxi_entrypoint_3,
    _bstaxi_entrypoint_4,
    func_80099B94
};
s16 D_80802140_bstaxi[36] = {
    29, ASSET_9E6_SPRITE_BROWN_SPARKLE, 27, -700, 300, 45, 100, 200, 13, 30, 22, 4098, 39, 0, 100, 0, 200, 34, 0, 0, 76, 153,
    21, 51, 179, 43, 192, 256, 4, 153, 7, 3, 49, -10, -10, 0
};
BsScript D_80802188_bstaxi[4] = {
    func_808005B8_bstaxi,
    func_808005F0_bstaxi,
    func_808006F4_bstaxi,
    func_808004A8_bstaxi
};
BsScript D_80802198_bstaxi[4] = {
    _bstaxi_entrypoint_7,
    _bstaxi_entrypoint_8,
    _bstaxi_entrypoint_9,
    func_80099B94
};
BsScript D_808021A8_bstaxi[4] = {
    _bstaxi_entrypoint_11,
    _bstaxi_entrypoint_12,
    _bstaxi_entrypoint_13,
    func_80099B94
};
BsScript D_808021B8_bstaxi[4] = {
    _bstaxi_entrypoint_17,
    _bstaxi_entrypoint_15,
    _bstaxi_entrypoint_16,
    func_80099B94
};
BsScript D_808021C8_bstaxi[4] = {
    _bstaxi_entrypoint_19,
    _bstaxi_entrypoint_20,
    _bstaxi_entrypoint_21,
    func_80099B94
};
BsScript D_808021D8_bstaxi[4] = {
    _bstaxi_entrypoint_23,
    _bstaxi_entrypoint_24,
    _bstaxi_entrypoint_25,
    func_80099B94
};
BsScript D_808021E8_bstaxi[4] = {
    _bstaxi_entrypoint_27,
    _bstaxi_entrypoint_28,
    _bstaxi_entrypoint_30,
    _bstaxi_entrypoint_29
};
BsScript D_808021F8_bstaxi[6] = {
    _bstaxi_entrypoint_32,
    _bstaxi_entrypoint_33,
    _bstaxi_entrypoint_34,
    func_80099B94,
    NULL,
    NULL
};

void func_80800000_bstaxi(PlayerState *player)
{
    f32 stick_pos;

    stick_pos = bastick_getZonePosition(player);
    if (bastick_getZone(player) == BS_STICK_ZONE_ID_0) {
        baphysics_set_target_horizontal_velocity(player, 0.0f);
    } else {
        baphysics_set_target_horizontal_velocity(player, ml_mapNormal_f(stick_pos, 30.0f, 200.0f));
    }
}

// Maps buttons to Taxi Pack states: Z release -> 0x127, B -> 0x124, A -> 0x126.
int func_80800064_bstaxi(PlayerState *player, s32 next_state)
{
    if (bakey_released(player, BUTTON_Z)) {
        next_state = 0x127;
    }
    if (bakey_pressed(player, BUTTON_B)) {
        next_state = 0x124;
    }
    if (bakey_pressed(player, BUTTON_A)) {
        next_state = 0x126;
    }
    return next_state;
}

void bstaxi_entrypoint_0(PlayerState *player)
{
    if (!bs_matchesNextStateType(player, BS_STATETYPE_E_TAXIPACK)) {
        func_800A0CD0(player, 1);
        _babackpack_set_state(player, 1);
        bapitch_setIdeal(player, 0.0f);
        baroll_setIdeal(player, 0.0f);
        bastick_popZone(player);
        func_8009E474(player);
    }
}

void bstaxi_entrypoint_1(PlayerState *player)
{
    if (!bs_matchesPreviousStateType(player, BS_STATETYPE_E_TAXIPACK)) {
        bastick_pushZone(player);
        bastick_setZoneMax(player, 0, 0.12f);
        bastick_setZoneMax(player, 1, 1.0f);
        func_8009E4AC(player);
    }
}

void bstaxi_entrypoint_2(PlayerState *player)
{
    player->unk160.object = NULL;
    bstaxi_entrypoint_0(player);
}

void bstaxi_entrypoint_3(PlayerState *player)
{
    bstaxi_entrypoint_1(player);
    baanim_playForDuration_onceSmooth(player, ASSET_129_ANIM_BSTAXI_UNLOAD, 5.0f);
    func_8009FFD8(player, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(player, 0.0f);
    bainput_enable(player, BA_INPUT_0_ROTATE_CAMERA_LEFT, 0);
}

void bstaxi_entrypoint_4(PlayerState *player)
{
    s32 next_state;
    f32 pack_pos[3];
    s32 slot;
    next_state = 0;
    bainput_enable(player, BA_INPUT_0_ROTATE_CAMERA_LEFT, 1);
    func_8009D3A8(player, 0);
    if (baanim_isAt(player, 0.0161f)) {
        _babackpack_set_state(player, 3);
        func_800A0CD0(player, 0);
    }
    if (baanim_isAt(player, 0.33f))
        func_8009D454(player, 0, D_808020D0_bstaxi);
    if (baanim_isAt(player, 0.435f))
        func_8009D454(player, 0, D_808020F0_bstaxi);
    if (baanim_isAt(player, 0.545f))
        func_8009D454(player, 0, D_80802110_bstaxi);
    if (baanim_isAt(player, 0.5662f)) {
        _babackpack_entrypoint_6(player, pack_pos, 0);
        slot = _bapackctrl_entrypoint_1(player);
        _bapackctrl_entrypoint_4(player, 0);
        func_8009DB04(player, SFX_5C2_UNKNOWN, 1.8f, 0x7FFF);
        func_800CB598(slot, pack_pos, yaw_get(player));
    }
    if (baanim_isAt(player, 0.8153f)) {
        _babackpack_set_state(player, 1);
        func_800A0CD0(player, 1);
    }
    if (baanim_isStopped(player))
        next_state = 1;
    if (baanim_getTimer(player) > 0.8153f && bastick_getZone(player) > 0)
        next_state = 2;
    bs_setState(player, next_state);
}

BsScript bstaxi_entrypoint_5(s32 player)
{
    return D_80802130_bstaxi[player];
}

void func_80800420_bstaxi(PlayerState *player)
{
    f32 pos[3];
    s32 slot;
    player_getCoords(player, pos);
    pos[1] += 50.0f;
    slot = _bapackctrl_entrypoint_1(player);
    _bapackctrl_entrypoint_4(player, 0);
    func_8009DB04(player, SFX_5C2_UNKNOWN, 1.8f, 0x7FFF);
    func_800CB598(slot, pos, yaw_get(player));
}

void func_808004A8_bstaxi(PlayerState *player)
{
    s32 interrupt;

    interrupt = bs_getInterruptType(player);
    switch (interrupt) {
        case 0x1F:;
        case 0x20:
        case 0x21:;
        case 0x24:
        case 0x2D:;
        case 0x2E:
        case 0x45:;
        case 0x4E:
        case 0x51:;
        case 0x52:
        case 0x59:;
        case 0x5A:
        case 0x5B:;
        case 0x5C:
            func_80800420_bstaxi(player);
            func_80099B94(player);
            return;
        case 0x15:;
        case 0x1C:
        case 0x1D:;
        case 0x1E:
        case 0x25:;
        case 0x43:
            func_80800420_bstaxi(player);
            func_80099B94(player);
            return;
        default:
            func_80099B94(player);
    }
}

void func_80800524_bstaxi(PlayerState *player)
{
    f32 stick_dist;
    f32 speed;
    f32 angle;
    f32 velocity[3];
    stick_dist = bastick_distance(player);
    if (stick_dist == 0.0f)
        _bamovehover_entrypoint_4(player, NULL);
    else {
        angle = bastick_getAngleRelativeToBanjo(player);
        speed = ml_map_f(stick_dist, 0.0f, 1.0f, 0.0f, 400.0f);
        ml_vec3f_getVecFromYaw(velocity, angle, speed);
        _bamovehover_entrypoint_4(player, velocity);
    }
}

void func_808005B8_bstaxi(PlayerState *player)
{
    baroll_setIdeal(player, 0.0f);
    bapitch_setIdeal(player, 0);
    bstaxi_entrypoint_0(player);
}

// Starts the timed hover.
void func_808005F0_bstaxi(PlayerState *player)
{
    AnimCtrl *anim_ctrl;
    f32 pos[3];
    f32 height;

    bstaxi_entrypoint_1(player);
    _batimer_set(player, 0, player->unk16C);
    anim_ctrl = baanim_getAnimCtrlPtr(player);
    anctrl_reset(anim_ctrl);
    anctrl_setIndex(anim_ctrl, ASSET_24A_ANIM_BSTAXI_HOVER);
    anctrl_setDuration(anim_ctrl, 3.0f);
    func_8008B1C8(anim_ctrl, 0.6f);
    anctrl_setPlaybackType(anim_ctrl, 2);
    anctrl_start(anim_ctrl);
    func_8009FFD8(player, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_3_BOUNDED, 1, 0x13);
    yaw_setVelocityBounded(player, 300.0f, 3.5f);
    player_getCoords(player, pos);
    height = player_getGroundHeight(player) + 200.0f;
    if (height < pos[1]) {
        height = pos[1] + 200.0f;
    }
    pos[1] = height;
    _bamovehover_entrypoint_3(player, pos);
}

// Hover update: counts down the timer and unloads the passenger when it ends or on B.
void func_808006F4_bstaxi(PlayerState *player)
{
    s32 next_state = 0;
    s32 done = 0;
    Emitter *unk_0;
    f32 pos[3];
    _batimer_decrement(player, 0);
    func_800D2498(0x100, (s32) _batimer_get(player, 0), 0);
    func_80800524_bstaxi(player);
    if (globalTimer_getTimeMasked(1)) {
        unk_0 = func_800B5BE4(0x1C);
        player_getCoords_Dupe(player, pos);
        func_800BABB8(unk_0, pos, pos, 1.0f, D_80802140_bstaxi);
        func_800BA22C(unk_0, 1);
    }
    if (_batimer_isZero(player, 0)) {
        done = 1;
        next_state = 0x2F;
    } else if (bakey_pressed(player, BUTTON_B)) {
        done = 1;
        next_state = 0x2F;
    }
    if (done)
        func_80800420_bstaxi(player);
    bs_setState(player, next_state);
}

BsScript bstaxi_entrypoint_6(s32 player)
{
    return D_80802188_bstaxi[player];
}

void bstaxi_entrypoint_7(PlayerState* self)
{
    bstaxi_entrypoint_0(self);
}

void bstaxi_entrypoint_8(PlayerState *player)
{
    bstaxi_entrypoint_1(player);
    baanim_playForDuration_onceSmooth(player, ASSET_F3_ANIM_BSTAXI_ENTER, 1.1f);
    func_8009FFD8(player, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(player, 0.0f);
    bainput_enable(player, BA_INPUT_0_ROTATE_CAMERA_LEFT, 0);
}

void bstaxi_entrypoint_9(PlayerState *player)
{
    s32 next_state = 0;
    f32 anim_time;
    bainput_enable(player, BA_INPUT_0_ROTATE_CAMERA_LEFT, 1);
    if (baanim_isAt(player, 0.3f))
        func_8009DEC0(player, SFX_588_BANJO_TAXI_ENTER, 0.95f, 1.05f, 20000, 22000);
    func_8009D3A8(player, 0);
    if (baanim_isAt(player, 0.084f)) {
        _babackpack_set_state(player, 3);
        func_800A0CD0(player, 0);
    }
    if (baanim_isStopped(player))
        next_state = 0x125;
    anim_time = baanim_getTimer(player);
    if (anim_time > 0.6723f) {
        if (bastick_getZone(player) > 0)
            next_state = 0x123;
        if (bakey_released(player, BUTTON_Z))
            next_state = 0x127;
    }
    if (anim_time > 0.2f && bakey_pressed(player, BUTTON_B))
        next_state = 0x124;
    bs_setState(player, next_state);
}

BsScript bstaxi_entrypoint_10(s32 player)
{
    return D_80802198_bstaxi[player];
}

// Switches sub-state; the current one is stored at +0x15C.
void func_80800A18_bstaxi(PlayerState *player, unsigned int sub_state)
{
    switch (sub_state) {
        case 0:
            if (player->unk15C.bytes[0] == 3) {
                _bapackctrl_entrypoint_5(player, 2);
            }
            break;

        case 1:
            player->unk15C.bytes[1] = 0;
            baanim_playForDuration_onceSmooth(player, ASSET_121_ANIM_BSTAXI_DROP_ENTER, 1.1f);
            bainput_enable(player, BA_INPUT_0_ROTATE_CAMERA_LEFT, 0);
            break;

        case 2:
            baanim_playForDuration_loopSmooth(player, ASSET_12B_ANIM_BSTAXI_DROP_HOLD, 4.5f);
            break;

        case 3:
            baanim_playForDuration_onceSmooth(player, ASSET_12D_ANIM_BSTAXI_DROP, 2.8f);
            break;

        case 4:
            baanim_playForDuration_onceSmooth(player, ASSET_12C_ANIM_BSTAXI_DROP_EXIT, 1.4f);
    }

    player->unk15C.bytes[0] = sub_state;
}

void bstaxi_entrypoint_11(PlayerState* self)
{
    func_80800A18_bstaxi(self,0);
    bstaxi_entrypoint_0(self);
}

void bstaxi_entrypoint_12(PlayerState *player)
{
    bstaxi_entrypoint_1(player);
    func_8009FFD8(player, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
    // Matching: the masked zero is needed for the match.
    baphysics_set_target_horizontal_velocity(
        player, ((0 & 0xFFFFFFFFFFFFFFFF) & 0xFFFFFFFFFFFFFFFF) & 0xFFFFFFFFFFFFFFFF);
    func_80800A18_bstaxi(player, 1);
}

void bstaxi_entrypoint_13(PlayerState *player)
{
    s32 next_state = 0;
    f32 anim_time;
    Vec3f pos;
    f32 hit_pos[3];
    f32 pack_pos[3];
    s32 slot;

    anim_time = baanim_getTimer(player);
    func_8009D3A8(player, 0);
    switch (player->unk15C.bytes[0]) {
        case 1:
            bainput_enable(player, BA_INPUT_0_ROTATE_CAMERA_LEFT, 1);
            if (baanim_isAt(player, 0.084f)) {
                _babackpack_set_state(player, 3);
                func_800A0CD0(player, 0);
            }
            if (bakey_pressed(player, BUTTON_B)) {
                player->unk15C.bytes[1] = 1;
            }
            if ((anim_time > 0.3883f && player->unk15C.bytes[1]) || baanim_isStopped(player)) {
                func_80800A18_bstaxi(player, 2);
            }
            break;
        case 2:
            if (bakey_pressed(player, BUTTON_B) || player->unk15C.bytes[1]) {
                player->unk15C.bytes[1] = 0;
                player_getCoords(player, pos.f);
                ml_translateAngleDist(pos.f, yaw_get(player), 45.0f);
                pos.pos.y += 80.0f;
                // Ray probe blocks dropping inside walls.
                if (func_800C6C94(pos.f, 40.0f, hit_pos, 0x420020)) {
                    comusic_playTrack(0xF);
                } else {
                    func_80800A18_bstaxi(player, 3);
                }
            }
            if (bakey_released(player, BUTTON_Z)) {
                func_80800A18_bstaxi(player, 4);
            }
            break;
        case 3:
            if (baanim_isAt(player, 0.16f)) {
                _babackpack_entrypoint_6(player, pack_pos, 0);
                slot = _bapackctrl_entrypoint_1(player);
                _bapackctrl_entrypoint_4(player, 0);
                func_8009DEC0(player, SFX_53C_KICKBALL_KICK, 0.95f, 1.05f, 0x6978, 0x6D60);
                func_800CB5D4(slot, pack_pos, yaw_get(player));
            }
            if (baanim_isAt(player, 0.6511f)) {
                _babackpack_set_state(player, 1);
                func_800A0CD0(player, 1);
            }
            if (anim_time > 0.6511f) {
                next_state = 0x20;
            }
            break;
        case 4:
            if (baanim_isAt(player, 0.48f)) {
                func_8009DEC0(player, SFX_584_BANJO_CLIMB_2, 0.95f, 1.05f, 0x55F0, 0x55F0);
            }
            if (baanim_isAt(player, 0.5053f)) {
                _babackpack_set_state(player, 1);
                func_800A0CD0(player, 1);
            }
            if (anim_time > 0.5053f) {
                next_state = 0x20;
            }
    }
    bs_setState(player, next_state);
}

BsScript bstaxi_entrypoint_14(s32 player)
{
    return D_808021A8_bstaxi[player];
}

void bstaxi_entrypoint_15(PlayerState *player)
{
    AnimCtrl *anim_ctrl;

    bstaxi_entrypoint_1(player);
    anim_ctrl = baanim_getAnimCtrlPtr(player);
    anctrl_reset(anim_ctrl);
    anctrl_setSmoothTransition(anim_ctrl, 0);
    anctrl_setIndex(anim_ctrl, ASSET_125_ANIM_BSTAXI_JUMP);
    anctrl_setStart(anim_ctrl, 0.1522f);
    anctrl_setSubrange(anim_ctrl, 0.0f, 0.3824f);
    anctrl_setDuration(anim_ctrl, 1.0f);
    anctrl_setPlaybackType(anim_ctrl, 1);
    anctrl_start(anim_ctrl);
    func_8009FFD8(player, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_6_AIRBORNE);
    if (bastick_distance(player) != 0.0f)
        yaw_setIdeal(player, bastick_getAngleRelativeToBanjo(player));
    baphysics_set_target_yaw(player, yaw_getIdeal(player));
    func_80800000_bstaxi(player);
    baphysics_set_horizontal_velocity(player, yaw_getIdeal(player),
                                      baphysics_get_target_horizontal_velocity(player));
    baphysics_set_vertical_velocity(player, 500.0f);
    baphysics_set_gravity(player, -1900.0f);
    func_8009D7A4(player, 0.91f, 1.09f);
    player->unk15C.bytes[0] = 0;
}

// Jump while carrying (A).
void bstaxi_entrypoint_16(PlayerState *player)
{
    s32 next_state;
    AnimCtrl *anim_ctrl;
    f32 velocity[3];

    next_state = 0;
    anim_ctrl = baanim_getAnimCtrlPtr(player);
    func_80800000_bstaxi(player);
    baphysics_get_velocity_vec3f(player, velocity);
    if (bakey_released(player, BUTTON_A) && 0.0f < velocity[1]) {
        baphysics_reset_gravity(player);
    }
    switch (player->unk15C.bytes[0]) {
        case 0:
            if (func_8008DF8C(player, 0x82)) {
                baanim_setEndAndDuration(player, 1.0, 0.7f);
                player->unk15C.bytes[0] = 2;
            } else if (anctrl_isStopped(anim_ctrl)) {
                baanim_setEndAndDuration(player, 0.472f, 3.0f);
                player->unk15C.bytes[0] = 1;
            }
            break;
        case 1:
            if (func_8008DF8C(player, 0x82)) {
                baanim_setEndAndDuration(player, 1.0, 1.0f);
                player->unk15C.bytes[0] = 2;
            }
            break;
        case 2:
            func_8009D3A8(player, 0);
            if (player_isStable(player)) {
                func_8009FE58(player);
                baanim_setEndAndDuration(player, 1.0, 1.0f);
                player->unk15C.bytes[0] = 3;
            }
            break;
        case 3:
            baphysics_set_target_horizontal_velocity(player, baphysics_get_horizontal_velocity(player) * 0.25f);
            func_8009D2D8(player, 3);
            func_8009D3A8(player, 0);
            if (0.0f < baphysics_get_horizontal_velocity(player)) {
                next_state = 0x123;
            } else if (anctrl_isStopped(anim_ctrl)) {
                next_state = 0x125;
            }
            if (bakey_pressed(player, BUTTON_B)) {
                next_state = 0x124;
            }
    }
    if (baphysics_get_vertical_velocity(player) < 0.0f && player_inWater(player)) {
        next_state = 0x4C;
    }
    if (player_isStable(player) && bakey_pressed(player, BUTTON_A)) {
        next_state = 0x126;
    }
    if (player_isSliding(player)) {
        next_state = 1;
    }
    if (func_8008E260(player)) {
        next_state = 0x3D;
    }
    bs_setState(player, next_state);
}

void bstaxi_entrypoint_17(PlayerState *player)
{
    baphysics_reset_gravity(player);
    bapitch_setIdeal(player, 0.0f);
    baroll_setIdeal(player, 0.0f);
    bstaxi_entrypoint_0(player);
}

BsScript bstaxi_entrypoint_18(s32 player)
{
    return D_808021B8_bstaxi[player];
}

void bstaxi_entrypoint_19(PlayerState* self)
{
    bstaxi_entrypoint_0(self);
}

void bstaxi_entrypoint_20(PlayerState *player)
{
    bstaxi_entrypoint_1(player);
    baanim_playForDuration_loopSmooth(player, ASSET_F4_ANIM_BSTAXI_WALK, 1.0f);
    func_8009FFD8(player, BAANIM_UPDATE_2_SCALE_HORZ, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baanim_setDurationRange(player, 0.3f, 1.5f);
    func_8008C9F0(player, 30.0f, 200.0f, 1.1f, 0.53f);
    func_8008CA30(player, 1.0f);
}

void bstaxi_entrypoint_21(PlayerState *player)
{
    s32 next_state;

    next_state = 0;
    func_8009D3A8(player, 0);
    func_800A2CE8(player, 0.1f, 4);
    func_800A2CE8(player, 0.6f, 3);
    func_80800000_bstaxi(player);
    if (!bastick_getZone(player))
        next_state = 0x125;
    next_state = func_80800064_bstaxi(player, next_state);
    if (player_isSliding(player))
        next_state = 1;
    if (func_8008E260(player))
        next_state = 0x3D;
    if (player_inWater(player))
        next_state = 0x4C;
    bs_setState(player, func_800A02DC(player, next_state));
}

BsScript bstaxi_entrypoint_22(s32 player)
{
    return D_808021C8_bstaxi[player];
}

void bstaxi_entrypoint_23(PlayerState* self)
{
    bstaxi_entrypoint_0(self);
}

void bstaxi_entrypoint_24(PlayerState *player)
{
    bstaxi_entrypoint_1(player);
    baanim_playForDuration_onceSmooth(player, ASSET_128_ANIM_BSTAXI_EXIT, 1.4f);
    func_8009FFD8(player, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(player, 0.0f);
}

void bstaxi_entrypoint_25(PlayerState *player)
{
    s32 next_state;

    next_state = 0;
    func_8009D3A8(player, 0);
    if (baanim_isAt(player, 0.5053f)) {
        _babackpack_set_state(player, 1);
        func_800A0CD0(player, 1);
    }
    if (baanim_isAt(player, 0.48f))
        func_8009DEC0(player, SFX_584_BANJO_CLIMB_2, 0.95f, 1.05f, 0x55F0, 0x55F0);
    if (baanim_getTimer(player) > 0.5053f)
        next_state = 0x20;
    bs_setState(player, next_state);
}

BsScript bstaxi_entrypoint_26(s32 player)
{
    return D_808021D8_bstaxi[player];
}

// Sets sub-state; +0x160 is the passenger actor, +0x164 its slot, +0x16C the hover time.
void func_80801600_bstaxi(PlayerState *player, u32 sub_state)
{
    f32 pos[3];
    Unk80132ED0 *passenger;

    switch (sub_state) {
        case 0:
            if (func_8008E0C8(player) != 0) {
                _bapackctrl_entrypoint_5(player, 1);
            }
            baflag_clear(player, 0x33);
            func_8009E55C(player, 2, 0.0f);
            passenger = player->unk160.object;
            if (passenger != NULL) {
                actorMarker_mark_delete(passenger);
                player->unk160.object = NULL;
            }
            break;
        case 1:
            player->unk160.object = NULL;
            player->unk16C = 0.0f;
            func_8009E55C(player, 2, 50.0f);
            func_8009E4E0(player, 2, &_babackpack_entrypoint_6);
            break;
        case 2:
            _bapackctrl_entrypoint_4(player, player->unk164.bytes[0]);
            baflag_clear(player, 0x33);
            _batimer_set(player, 0, 0.5f);
            player_getCoords(player, pos);
            _subaddietaxi_entrypoint_7(player->unk160.object);
            break;
        case 3:
            func_8009DBB0(player, SFX_5AD_BANJO_TAXI_PICKUP_MISS, 0.9f, 1.1f, 0x3E80);
            break;
        case 4:
            func_800CB698(player->unk164.bytes[0], 2);
            actorMarker_mark_delete(player->unk160.object);
            player->unk160.object = NULL;
            break;
        case 5:
            baanim_playForDuration_onceSmooth(player, ASSET_126_ANIM_BSTAXI_PICKUP_EXIT, 2.5f);
    }

    player->unk15C.bytes[0] = sub_state;
}

void bstaxi_entrypoint_27(PlayerState* self)
{
    func_80801600_bstaxi(self,0);
    bstaxi_entrypoint_0(self);
}

void bstaxi_entrypoint_28(PlayerState *player)
{
    bstaxi_entrypoint_1(player);
    baanim_playForDuration_onceSmooth(player, ASSET_F5_ANIM_BSTAXI_PICKUP, 0.7f);
    func_8009FFD8(player, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_2_NORMAL);
    player->unk15C.bytes[0] = 0;
    func_80801600_bstaxi(player, 1);

}

void bstaxi_entrypoint_29(PlayerState *player)
{
    switch (bs_getInterruptType(player)) {
        case 0x1F:
        case 0x20:
        case 0x21:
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
            if (player->unk16C > 0.0f) {
                func_808004A8_bstaxi(player);
                return;
            }
            if (player->unk160.word == 0) {
                func_80099B94(player);
            }
            return;
        case 0x15:
        case 0x1C:
        case 0x1D:
        case 0x1E:
        case 0x25:
        case 0x43:
            if (player->unk16C > 0.0f) {
                func_808004A8_bstaxi(player);
            }
            break;
        case 0x48:
            if (player->unk160.word) {
                bs_setInterruptResponse(player, 1);
                return;
            }
            player->unk160.object = func_80099A4C(player);
            player->unk164.bytes[0] = func_80099A58(player);
            func_80801600_bstaxi(player, 2);
            bs_setInterruptResponse(player, 2);
            return;
        case 0x6E:
            player->unk16C = func_80099A34(player);
            bs_setInterruptResponse(player, 2);
            return;
        default:
            func_80099B94(player);
    }

}

void bstaxi_entrypoint_30(PlayerState *player)
{
    s32 next_state = 0;
    f32 pack_pos[3];
    f32 unk_2;
    f32 unk_3;

    func_8009D3A8(player, 0);

    switch (player->unk15C.bytes[0]) {
        case 1:
            func_80800000_bstaxi(player);
            if (baflag_isTrue(player, 0x33)) {
                baflag_clear(player, 0x33);
            }
            if (baanim_isAt(player, 0.2f)) {
                baflag_set(player, 0x33);
            }
            if (baanim_isAt(player, 0.35f)) {
                func_80801600_bstaxi(player, 3);
            }
            break;
        case 2:
            if (baanim_isAt(player, 0.44f)) {
                func_8009DC98(player, SFX_5AC_BANJO_TAXI_PICKUP, 0.95f, 1.05f);
            }
            if (baanim_isAt(player, 0.64f)) {
                baphysics_set_target_horizontal_velocity(player, 0);
            }
            _babackpack_entrypoint_6(player, pack_pos, 0);
            unk_3 = ml_map_f(_batimer_get(player, 0), 0.0f, 0.5f, 0, 1.0f);
            unk_2 = ml_map_f(_batimer_get(player, 0), 0.19999999f, 0.5f, 0.0f, 1.0f);
            _subaddietaxi_entrypoint_8(player->unk160.object, pack_pos, unk_2, unk_3,
                                       _bapackctrl_entrypoint_1(player));
            if (_batimer_decrement(player, 0)) {
                func_80801600_bstaxi(player, 4);
            }
            break;
        case 3:
            if (baanim_isAt(player, 0.64f)) {
                baphysics_set_target_horizontal_velocity(player, 0);
            }
            if (baanim_isStopped(player)) {
                next_state = 0x125;
            }
            break;
        case 4:
            if (baanim_isStopped(player)) {
                func_80801600_bstaxi(player, 5);
            }
            break;
        case 5:
            if (baanim_isAt(player, 0.1f)) {
                func_8009DF18(player, SFX_5AF_UNKNOWN, 1.0f, 0x6D60);
            }
            if (baanim_isAt(player, 0.3f)) {
                func_8009DF18(player, SFX_5AF_UNKNOWN, 0.9f, 0x6D60);
            }
            if (baanim_isAt(player, 0.5f)) {
                func_8009DFD4(player, SFX_5AE_BANJO_TAXI_PICKUP_EXIT, 0.95f, 1.05f, 0x4E20, 0x55F0);
            }
            if (baanim_isAt(player, 0.707f)) {
                _babackpack_set_state(player, 1);
                func_800A0CD0(player, 1);
                _bapackctrl_entrypoint_5(player, 5);
                func_8009E55C(player, 2, 0);
            }
            if (baanim_isStopped(player)) {
                if (player->unk16C != 0.0f) {
                    next_state = 0x6F;
                } else {
                    next_state = 1;
                }
            }
    }

    bs_setState(player, next_state);
}

BsScript bstaxi_entrypoint_31(s32 player)
{
    return D_808021E8_bstaxi[player];
}

void bstaxi_entrypoint_32(PlayerState* self)
{
    func_80090A2C(self);
    bstaxi_entrypoint_0(self);
}

void bstaxi_entrypoint_33(PlayerState *player)
{
    bstaxi_entrypoint_1(player);
    baanim_playForDuration_loopSmooth(player, ASSET_124_ANIM_BSTAXI_IDLE, 6.0f);
    func_8009FFD8(player, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 1, BA_PHYSICS_2_NORMAL);
    baphysics_set_target_horizontal_velocity(player, 0);
    func_800909CC(player);
}

void bstaxi_entrypoint_34(PlayerState *player)
{
    s32 next_state = 0;
    func_8009D3A8(player, 0);

    if (bastick_getZone(player) > 0) {
        next_state = 0x123;
    }

    next_state = func_80800064_bstaxi(player, next_state);

    if (player_isSliding(player)) {
        next_state = 1;
    }

    if (func_8008E260(player)) {
        next_state = 0x3D;
    }

    if (player_inWater(player)) {
        next_state = 0x4C;
    }

    bs_setState(player, func_800A02DC(player, next_state));
}

BsScript bstaxi_entrypoint_35(s32 player)
{
    return D_808021F8_bstaxi[player];
}
