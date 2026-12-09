#include "ch/flysaucercrate.h"

void func_80800904_chflysaucercrate(Actor* arg0);
void func_80800A2C_chflysaucercrate(Actor* arg0);

void func_80800348_chflysaucercrate(Actor *actor);
void func_80800A88_chflysaucercrate(Actor* arg0);
s32 func_808000E4_chflysaucercrate(Actor* arg0, s32 msg, s32 arg2);

s16 D_80800CF0_chflysaucercrate[8] = {19, SFX_448_LOCKUP_CLOSING, 24, 1, 5000, 10000, 0, 0};
s16 D_80800D00_chflysaucercrate[6] = {19, SFX_448_LOCKUP_CLOSING, 25, 6000, 8000, 0};
s16 D_80800D0C_chflysaucercrate[10] = {19, SFX_447_BEEHIVE_CLONK, 13, 230, 281, 24, 1, 5000, 10000, 0};
ActorAnimation D_80800D20_chflysaucercrate[11] = {
    {0.0f, 0, 0},
    {1.5f, ASSET_96_ANIM_SAUCER_OF_PERIL_CRATE_IDLE, 9},
    {1.5f, ASSET_96_ANIM_SAUCER_OF_PERIL_CRATE_IDLE, 4},
    {1.5f, ASSET_96_ANIM_SAUCER_OF_PERIL_CRATE_IDLE, 4},
    {1.5f, ASSET_96_ANIM_SAUCER_OF_PERIL_CRATE_IDLE, 4},
    {1.5f, ASSET_96_ANIM_SAUCER_OF_PERIL_CRATE_IDLE, 4},
    {1.5f, ASSET_96_ANIM_SAUCER_OF_PERIL_CRATE_IDLE, 4},
    {1.5f, ASSET_96_ANIM_SAUCER_OF_PERIL_CRATE_IDLE, 4},
    {1.5f, ASSET_94_ANIM_SAUCER_OF_PERIL_CRATE_OPEN, 74},
    {1.5f, ASSET_94_ANIM_SAUCER_OF_PERIL_CRATE_OPEN, 132},
    {1.5f, ASSET_94_ANIM_SAUCER_OF_PERIL_CRATE_OPEN, 132},
};
ActorData D_80800D78_chflysaucercrate = {MARKER_203_SAUCER_OF_PERIL_CRATE, PROP_2A3_SAUCER_OF_PERIL_CRATE, ASSET_691_MODEL_SAUCER_OF_PERIL_CRATE, 1, D_80800D20_chflysaucercrate, func_80800348_chflysaucercrate,
    func_80105834, actor_draw, 0x7D0, 0, 3.0f, 0, 0, {{8, 4}}, NULL, NULL, 0,
    0, func_80800A88_chflysaucercrate, actor_new, {{-32768, 2}}, func_808000E4_chflysaucercrate,
    NULL};
f32 D_80800DC0_chflysaucercrate[4] = {1.6e+02f, 1.8e+02f, 1.8e+02f, 0.0f};
s16 D_80800DD0_chflysaucercrate[10] = {518, 19, SFX_4E0_UNKNOWN, 22, 12800, 1, 200, 2000, 0, 0};
f32 D_80800DE4_chflysaucercrate[8] = {0.0f, 0.1f, 0.25f, 0.38f, 0.46f, 0.63f, 0.75f, -1.0f};
f32 D_80800E04_chflysaucercrate[19] = {
    0.25f, 0.3f, 0.35f, 0.4f, 0.44f, 0.475f, 0.51f, 0.56f, 0.58f, 0.62f, 0.66f, 0.71f, 0.76f, 0.82f,
    0.88f, 0.98f, -1.0f, 0.0f, 0.0f
};

ActorData* chflysaucercrate_entrypoint_0(void)
{
    return &D_80800D78_chflysaucercrate;
}
void func_8080000C_chflysaucercrate(Actor* arg0, s32 arg1)
{
    func_80102424(arg0, arg1);
    switch (arg0->unk70_10) {
        case 4:
            _subaddieDll_entrypoint_4(arg0, 0);
            break;

        case 3:
            flag_setValueTrue(FLAG_091_GGM_SAUCER_CRATE_AT_DOOR);
            break;

        case 5:
            flag_setValueTrue(FLAG_093_GGM_SAUCER_CRATE_SENT_TO_WW);
            _capod_entrypoint_13(arg0->unk0, NULL, 4, 0x2810);
            break;

        case 7:
            arg0->unk50 = arg0->unk54 = 0.0f;
            break;

        case 8:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800CF0_chflysaucercrate);
            flag_setValueTrue(FLAG_094_WW_SAUCER_OF_PERIL_CRATE_OPEN);
            actor_queueSpawnCall(arg0, 0);
            break;
    }
}

s32 func_808000E4_chflysaucercrate(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_0B_CAMERA_PATH_ENDED:
            switch (arg2) {
                case 0:
                    break;

                case 6:
                    if (flag_getValue(FLAG_080_GGM_FUEL_DEPOT_EXIT_CLEARED)) {
                        _capod_entrypoint_14();
                        func_8080000C_chflysaucercrate(arg0, 2);
                        _subaddieDll_entrypoint_4(arg0, 1);
                        if (flag_getValue(FLAG_0B3_WW_SAUCER_OF_PERIL_DOOR_OPEN)) {
                            _glcutDll_entrypoint_6(MAP_CA_GGM_FUEL_DEPOT, 0x17);
                            _capod_entrypoint_13(arg0->unk0, NULL, 2, 0x2810);
                        } else {
                            _capod_entrypoint_13(arg0->unk0, NULL, 0, 0x2010);
                        }
                        return 4;
                    }
                    return 3;

                case 0xC:
                    if (_glcutDll_entrypoint_19(0x23)) {
                        _glcutDll_entrypoint_17();
                    }
                    func_8080000C_chflysaucercrate(arg0, 9);
                    break;

                case 4:
                    _glcutDll_entrypoint_17();
                    break;

                case 2:
                    _glcutDll_entrypoint_6(MAP_D6_WW_WITCHYWORLD, 0x23);
                    break;
            }
            return 3;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            arg0->unk74_30 = FALSE;
            break;

        case EVENT_3D_SPAWN_QUEUE_CALL:
            if (arg2 == 1) {
                actor_mark_delete(arg0);
            }
            spawn_child_actor(PROP_2A2_SAUCER_OF_PERIL, &arg0);
            break;

        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_80800DC0_chflysaucercrate, arg0->scale);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_8080028C_chflysaucercrate(Actor* arg0, s32 arg1, s32 arg2)
{
    arg2 |= 4;
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, arg2, arg0->position, ZOOMBOX_SPRITE_41_SAUCER);
    arg0->unk74_30 = TRUE;
}

void func_808002D8_chflysaucercrate(Actor* arg0, f32 arg1)
{
    if (arg0->unk5F == 0) {
        arg0->unk5F = sfxsource_runCommandList(0, arg0->position, D_80800DD0_chflysaucercrate);
    } else {
        sfxsource_setPitch(arg0->unk5F, arg1);
        sfxsource_runCommandList(arg0->unk5F, arg0->position, NULL);
    }
}

// Per-frame update; st: 1 wait for lift, 2 rise, 3 move to door, 4 wait at door, 5 fly on,
// 6 arrive in Witchyworld, 7 descend, 8 open, 9 fade out.
void func_80800348_chflysaucercrate(Actor *actor)
{
    if ((s32) actor->unk70_10 < 8) { // Matching: the (s32) cast is needed for the match.
        func_8008FAC8(actor->position, 115.0f, 175.0f, 115.0f);
        _sudeflect_entrypoint_1(actor->position, 170.0f, 0.0f, 160.0f, 4);
    }
    switch (actor->unk70_10) {
        case 1:
            if (!actor->unk74_30 && func_8010C9B0(actor->position, 0x15E) &&
                func_8008FA60(0x4001, 0) && !flag_getValue(FLAG_080_GGM_FUEL_DEPOT_EXIT_CLEARED)) {
                if (!flag_getAndSetValue(FLAG_090_DIALOG_GGM_SAUCER_CRATE, 1)) {
                    func_8080028C_chflysaucercrate(actor, ASSET_F92_DIALOG_SAUCER_CRATE_FIRST_MEET, 8);
                } else if (controller_getHeldFrames(0, 1)) {
                    func_8080028C_chflysaucercrate(actor, ASSET_FA5_DIALOG_SAUCER_CRATE_REMINDER, 0);
                }
            }
            _subaddieaudioquick_entrypoint_4(actor, actor->position,
                                             D_80800D00_chflysaucercrate,
                                             D_80800DE4_chflysaucercrate);
            return;
        case 2:
            func_80800904_chflysaucercrate(actor);
            if (actor->position[1] < 525.0f) {
                actor->position[1] += 250.0f * time_getDelta();
            } else {
                func_8080000C_chflysaucercrate(actor, 3);
            }
            func_808002D8_chflysaucercrate(
                actor, ml_map_f(actor->position[1], 478.0f, 525.0f, 0.1f, 0.3f));
            return;
        case 3:
            func_80800904_chflysaucercrate(actor);
            if (actor->position[0] < 4750.0f) {
                actor->position[0] += 375.0f * time_getDelta();
            } else if (flag_getValue(FLAG_0B3_WW_SAUCER_OF_PERIL_DOOR_OPEN)) {
                func_8080000C_chflysaucercrate(actor, 5);
            } else {
                func_8080000C_chflysaucercrate(actor, 4);
            }
            func_808002D8_chflysaucercrate(
                actor, ml_map_f(actor->position[1], 478.0f, 525.0f, 0.1f, 0.3f));
            return;
        case 4:
            func_80800904_chflysaucercrate(actor);
            if (!actor->unk74_30 && func_8010C9B0(actor->position, 0x15E) &&
                func_8008FA60(0x4001, 0)) {
                if (!flag_getAndSetValue(FLAG_092_DIALOG_GGM_SAUCER_CRATE_DOOR_SHUT, 1)) {
                    func_8080028C_chflysaucercrate(actor, ASSET_F94_DIALOG_SAUCER_CRATE_DOOR_SHUT, 8);
                } else if (controller_getHeldFrames(0, 1)) {
                    func_8080028C_chflysaucercrate(actor, ASSET_FA6_DIALOG_SAUCER_CRATE_DOOR_SHUT_REMINDER, 0);
                }
            }
            func_808002D8_chflysaucercrate(
                actor, ml_map_f(actor->position[1], 478.0f, 525.0f, 0.1f, 0.3f));
            return;
        case 5:
            func_80800904_chflysaucercrate(actor);
            if (actor->position[0] < 6300.0f) {
                actor->position[0] += 375.0f * time_getDelta();
            }
            func_808002D8_chflysaucercrate(
                actor, ml_map_f(actor->position[1], 478.0f, 525.0f, 0.1f, 0.3f));
            return;
        case 6:
            actor->position[1] =
                ml_map_f(actor->position[2], -4000.0f, -3500.0f, 1600.0f, 1800.0f);
            func_808002D8_chflysaucercrate(actor, 0.3f);
            func_80800904_chflysaucercrate(actor);
            if (actor->position[2] < -2900.0f) {
                actor->position[2] += 375.0f * time_getDelta();
                break;
            }
            func_8080000C_chflysaucercrate(actor, 7);
            return;
        case 7:
            func_80800A2C_chflysaucercrate(actor);
            if (1700.0f < actor->position[1]) {
                actor->position[1] -= 250.0f * time_getDelta();
            } else {
                actor->position[1] = 1700.0f;
                func_8080000C_chflysaucercrate(actor, 8);
            }
            func_808002D8_chflysaucercrate(
                actor, ml_map_f(actor->position[1], 1700.0f, 1800.0f, 0.1f, 0.3f));
            return;
        case 8:
            func_80800A2C_chflysaucercrate(actor);
            _subaddieaudioquick_entrypoint_4(actor, actor->position,
                                             D_80800D0C_chflysaucercrate,
                                             D_80800E04_chflysaucercrate);
            func_80800A2C_chflysaucercrate(actor);
            if (func_80101E14(actor, 0.999f)) {
                func_8080000C_chflysaucercrate(actor, 9);
            }
            return;
        case 9:
            func_80800A2C_chflysaucercrate(actor);
            actor->unk58 += time_getDelta();
            if (1.5f < actor->unk58) {
                _subaddiefade_entrypoint_5(actor);
            }
            return;
        case 10:
            actor_mark_delete(actor);
    }
}

void func_80800904_chflysaucercrate(Actor* arg0)
{
    if (rand_f() < 0.2f) {
        arg0->unk50 = rand_fBounded(-10.0f, 10.0f);
    }
    func_80102B6C(arg0, 1.0f);
    if (rand_f() < 0.2f) {
        arg0->unk54 = rand_fBounded(-10.0f, 10.0f);
    }
    func_80102B2C(arg0, 1.0f);
    if (arg0->rotation[2] < 10.0f) {
        arg0->rotation[2] += rand_fBounded(0.0f, 2.0f);
    }
    if (arg0->rotation[2] > -10.0f) {
        arg0->rotation[2] += rand_fBounded(-2.0f, 0.0f);
    }
}

void func_80800A2C_chflysaucercrate(Actor* arg0)
{
    func_80102B2C(arg0, 4.0f);
    func_80102B6C(arg0, 4.0f);
    if (arg0->rotation[2] != 0.0f) {
        arg0->rotation[2] *= 0.8f;
    }
}

void func_80800A88_chflysaucercrate(Actor* arg0)
{
    arg0->scale = 1.25f;
    switch (map_getCurrent()) {
        case MAP_CA_GGM_FUEL_DEPOT:
            if (flag_getValue(FLAG_093_GGM_SAUCER_CRATE_SENT_TO_WW)) {
                actor_mark_delete(arg0);
            } else if (flag_getValue(FLAG_091_GGM_SAUCER_CRATE_AT_DOOR)) {
                arg0->position[0] = 4750.0f;
                arg0->position[1] = 525.0f;
                if (flag_getValue(FLAG_0B3_WW_SAUCER_OF_PERIL_DOOR_OPEN)) {
                    func_8080000C_chflysaucercrate(arg0, 5);
                } else {
                    func_8080000C_chflysaucercrate(arg0, 4);
                }
            }
            break;

        case MAP_D6_WW_WITCHYWORLD:
            if (flag_getValue(FLAG_094_WW_SAUCER_OF_PERIL_CRATE_OPEN)) {
                actor_mark_delete(arg0);
                arg0->unk64_16 = FALSE;
            } else if (_glcutDll_entrypoint_19(0x23) || flag_getValue(FLAG_093_GGM_SAUCER_CRATE_SENT_TO_WW)) {
                arg0->position[0] = -7800.0f;
                arg0->position[1] = 1600.0f;
                arg0->position[2] = -4500.0f;
                _subaddieDll_entrypoint_4(arg0, 1);
                func_8080000C_chflysaucercrate(arg0, 6);
                if (_glcutDll_entrypoint_19(0x23)) {
                    _capod_entrypoint_13(arg0->unk0, NULL, 0xC, 0x2810);
                } else {
                    _capod_entrypoint_13(arg0->unk0, NULL, 0xC, 0x2010);
                }
            } else {
                actor_mark_delete(arg0);
            }
            break;
    }
}
