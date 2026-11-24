#include "ch/flysaucercrate.h"

void func_80800904_chflysaucercrate(Actor* arg0);
void func_80800A2C_chflysaucercrate(Actor* arg0);

typedef struct {
    u8 pad_0[0x72];
    u16 st : 6;
    u16 rest : 10;
} FSCState;

void func_80800348_chflysaucercrate(Actor *actor);
void func_80800A88_chflysaucercrate(Actor* arg0);
s32 func_808000E4_chflysaucercrate(Actor* arg0, s32 msg, s32 arg2);

s32 D_80800CF0_chflysaucercrate[4] = {0x130448, 0x180001, 0x13882710, 0};
u32 D_80800D00_chflysaucercrate[3] = {0x130448, 0x191770, 0x1F400000};
u32 D_80800D0C_chflysaucercrate[5] = {0x130447, 0xD00E6, 0x1190018, 0x11388, 0x27100000};
u32 D_80800D20_chflysaucercrate[22] = {
    0x0,        0x0,      0x3FC00000, 0x960009, 0x3FC00000, 0x960004, 0x3FC00000, 0x960004,
    0x3FC00000, 0x960004, 0x3FC00000, 0x960004, 0x3FC00000, 0x960004, 0x3FC00000, 0x960004,
    0x3FC00000, 0x94004A, 0x3FC00000, 0x940084, 0x3FC00000, 0x940084};
ActorData D_80800D78_chflysaucercrate = {515, 675, 0x691, 1, D_80800D20_chflysaucercrate, func_80800348_chflysaucercrate,
    func_80105834, func_80101870, 0x7D0, 0, 3.0f, 0, 0, {{8, 4}}, NULL, NULL, 0,
    0, func_80800A88_chflysaucercrate, func_80107C2C, {{-32768, 2}}, func_808000E4_chflysaucercrate,
    0, 0};
f32 D_80800DC0_chflysaucercrate[4] = {1.6e+02f, 1.8e+02f, 1.8e+02f, 0.0f};
s16 D_80800DD0_chflysaucercrate[10] = {518, 19, 1248, 22, 12800, 1, 200, 2000, 0, 0};
u32 D_80800DE4_chflysaucercrate[8] = {0, 0x3DCCCCCD, 0x3E800000, 0x3EC28F5C, 0x3EEB851F, 0x3F2147AE, 0x3F400000, 0xBF800000};
u32 D_80800E04_chflysaucercrate[19] = {0x3E800000, 0x3E99999A, 0x3EB33333, 0x3ECCCCCD, 0x3EE147AE, 0x3EF33333, 0x3F028F5C,
    0x3F0F5C29, 0x3F147AE1, 0x3F1EB852, 0x3F28F5C3, 0x3F35C28F, 0x3F428F5C, 0x3F51EB85,
    0x3F6147AE, 0x3F7AE148, 0xBF800000, 0, 0};

ActorData* chflysaucercrate_entrypoint_0()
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
            flag_setValueTrue(FLAG_091_UNK);
            break;

        case 5:
            flag_setValueTrue(FLAG_093_UNK);
            _capod_entrypoint_13(arg0->unk0, NULL, 4, 0x2810);
            break;

        case 7:
            arg0->unk50 = arg0->unk54 = 0.0f;
            break;

        case 8:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800CF0_chflysaucercrate);
            flag_setValueTrue(FLAG_094_UNK);
            func_80108B04(arg0, 0);
            break;
    }
}

s32 func_808000E4_chflysaucercrate(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case 0xB:
            switch (arg2) {
                case 0:
                    break;

                case 6:
                    if (flag_getValue(FLAG_080_UNK)) {
                        _capod_entrypoint_14();
                        func_8080000C_chflysaucercrate(arg0, 2);
                        _subaddieDll_entrypoint_4(arg0, 1);
                        if (flag_getValue(FLAG_0B3_UNK)) {
                            _glcutDll_entrypoint_6(MAP_CA_MT_KICKBALL_3, 0x17);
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

        case 0x3D:
            if (arg2 == 1) {
                actor_mark_delete(arg0);
            }
            func_801084B0(0x2A2, &arg0);
            break;

        case 0x52:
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
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, arg2, arg0->position, 0x41);
    arg0->unk74_30 = TRUE;
}

void func_808002D8_chflysaucercrate(Actor* arg0, f32 arg1)
{
    if (arg0->unk5F == 0) {
        arg0->unk5F = func_800C4350(0, arg0->position, D_80800DD0_chflysaucercrate);
    } else {
        func_800C31DC(arg0->unk5F, arg1);
        func_800C4350(arg0->unk5F, arg0->position, NULL);
    }
}

// Per-frame update; st: 1 wait for lift, 2 rise, 3 move to door, 4 wait at door, 5 fly on,
// 6 arrive in Witchyworld, 7 descend, 8 open, 9 fade out.
void func_80800348_chflysaucercrate(Actor *actor)
{
    if (((FSCState *) actor)->st < 8) {
        func_8008FAC8(actor->position, 115.0f, 175.0f, 115.0f);
        _sudeflect_entrypoint_1(actor->position, 170.0f, 0.0f, 160.0f, 4);
    }
    switch (((FSCState *) actor)->st) {
        case 1:
            if (!actor->unk74_30 && func_8010C9B0(actor->position, 0x15E) &&
                func_8008FA60(0x4001, 0) && !flag_getValue(0x80)) {
                if (!func_800DA9E4(0x90, 1)) {
                    func_8080028C_chflysaucercrate(actor, 0xF92, 8);
                } else if (func_80016B30(0, 1)) {
                    func_8080028C_chflysaucercrate(actor, 0xFA5, 0);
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
            } else if (flag_getValue(0xB3)) {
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
                if (!func_800DA9E4(0x92, 1)) {
                    func_8080028C_chflysaucercrate(actor, 0xF94, 8);
                } else if (func_80016B30(0, 1)) {
                    func_8080028C_chflysaucercrate(actor, 0xFA6, 0);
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
        case MAP_CA_MT_KICKBALL_3:
            if (flag_getValue(FLAG_093_UNK)) {
                actor_mark_delete(arg0);
            } else if (flag_getValue(FLAG_091_UNK)) {
                arg0->position[0] = 4750.0f;
                arg0->position[1] = 525.0f;
                if (flag_getValue(FLAG_0B3_UNK)) {
                    func_8080000C_chflysaucercrate(arg0, 5);
                } else {
                    func_8080000C_chflysaucercrate(arg0, 4);
                }
            }
            break;

        case MAP_D6_WW_WITCHYWORLD:
            if (flag_getValue(FLAG_094_UNK)) {
                actor_mark_delete(arg0);
                arg0->unk64_16 = FALSE;
            } else if (_glcutDll_entrypoint_19(0x23) || flag_getValue(FLAG_093_UNK)) {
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
