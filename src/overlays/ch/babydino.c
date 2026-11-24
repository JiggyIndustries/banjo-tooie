#include "ch/babydino.h"

void func_808003BC_chbabydino(Actor* arg0, s32 arg1, s32 arg2);
void func_80800448_chbabydino(Actor* arg0);
s32 func_808005A0_chbabydino(Actor* arg0, s32 arg1);
s32 func_808005F0_chbabydino(Actor* arg0, s32 arg1);

void func_8080011C_chbabydino(Actor* arg0);
void func_8080028C_chbabydino(Actor* arg0);
void func_8080000C_chbabydino(Actor* arg0);
s32 func_808002AC_chbabydino(Actor* arg0, s32 msg, s32 arg2);

s32 D_80800700_chbabydino[10] = {1, 0x107C0100, 1537, 0xFFFF0200, 512, 0x11140100, 1024, 0x11150100, 0xFFFEDFFF, 0x120B0300};
u32 D_80800728_chbabydino[18] = {0x0,        0x0,        0x40D00000, 0x14D0000,  0x40D00000,
                                 0x14D0000,  0x3EE66666, 0x14C0000,  0x3EE66666, 0x14C0000,
                                 0x40D00000, 0x14D0000,  0x3EE66666, 0x14C0000,  0x3EE66666,
                                 0x14C0000,  0x40D00000, 0x14D0000};
ActorData D_80800770_chbabydino = {393, 312, 0x6CC, 1, D_80800728_chbabydino, func_8080011C_chbabydino, func_8080011C_chbabydino,
    func_801018A4, 0, 0, 2.5f, 0, 0, {{16388, 288}}, func_8080028C_chbabydino, NULL,
    0, 0, func_8080000C_chbabydino, func_80107C2C, {{-32768, 1106}}, func_808002AC_chbabydino,
    0, 0};
s32 D_808007B8_chbabydino[7] = {700, 4225, 1537, 0x120B0000, 0x390000, 0xC0000, 0x1000000};
s32 D_808007D4_chbabydino[7] = {0x890000, 0x2BC0039, 12, 256, 0, 0, 0};

ActorData* chbabydino_entrypoint_0()
{
    return &D_80800770_chbabydino;
}

void func_8080000C_chbabydino(Actor* arg0)
{
    s32 map;

    map = map_getCurrent();
    if (func_80105494(arg0)) {
        func_80105A9C(arg0, 500.0f);
    }
    switch (map) {
        case MAP_EA_WW_CAVE_OF_HORRORS:
            if (flag_getValue(FLAG_098_UNK)) {
                arg0->unk64_20 = 1;
            }
            if (flag_getValue(FLAG_08A_UNK) || flag_getValue(FLAG_588_UNK)) {
                actor_mark_delete(arg0);
            } else {
                func_80102424(arg0, 2);
            }
            break;

        case MAP_EC_WW_TRAIN_STATION:
            if (!_glcutDll_entrypoint_19(0x1F)) {
                actor_mark_delete(arg0);
            }
            break;

        case MAP_121_INSIDE_CHUFFY_WAGON:
            if (flag_getValue(FLAG_588_UNK)) {
                func_80102424(arg0, 5);
            } else {
                actor_mark_delete(arg0);
            }
            break;
    }
}

void func_8080011C_chbabydino(Actor* arg0)
{
    _sudeflect_entrypoint_0(arg0->position, arg0->scale * 100.0f, arg0->scale * 150.0f, 0xA);
    _suexpression_entrypoint_10((u32*)_suexpression_entrypoint_20(arg0), arg0->unk0, 0);
    switch (arg0->unk70_10) {
        case 1:
            break;

        case 2:
            func_80800448_chbabydino(arg0);
            break;

        case 3:
            if (!func_808005A0_chbabydino(arg0, 1)) {
                _capod_entrypoint_14();
                if (_glcutDll_entrypoint_19(0x1F)) {
                    _glcutDll_entrypoint_24(MAP_EC_WW_TRAIN_STATION, -1, 0x1F);
                } else {
                    _glcutDll_entrypoint_6(MAP_EC_WW_TRAIN_STATION, 0x1F);
                }
            }
            break;

        case 4:
            if (!func_808005A0_chbabydino(arg0, 0)) {
                flag_setValueTrue(FLAG_588_UNK);
                func_80102424(arg0, 5);
                actor_mark_delete(arg0);
                _glcutDll_entrypoint_15(1);
                _glcutDll_entrypoint_17();
                _capod_entrypoint_14();
            }
            break;

        case 5:
            _subaddiedialog_entrypoint_7(arg0, (s32)arg0->position, D_808007B8_chbabydino);
            break;
    }
    _chdinofamilyfx_entrypoint_0(arg0);
}

void func_8080028C_chbabydino(Actor* arg0)
{
    _suexpression_entrypoint_8(arg0, 1);
}

s32 func_808002AC_chbabydino(Actor* arg0, s32 msg, s32 arg2)
{
    s32 expression;
    s32 id;

    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_808003BC_chbabydino(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            break;

        case 0x49:
            return func_808005F0_chbabydino(arg0, arg2);

        case EVENT_95_ACTOR_SPAWNED:
            _suexpression_entrypoint_7(arg0, 1, 0x39);
            expression = _suexpression_entrypoint_20(arg0);
            _suexpression_entrypoint_12((void*)expression, 50.0f, 20.0f);
            _suexpression_entrypoint_17(expression, 1000);
            break;

        case EVENT_1F_ACTOR_ONSCREEN:
            func_801015D0(arg0);
            func_800DF744(3, 1);
            break;

        case 0xB8:
            id = arg2;
            if ((u16)id == 1) {
                return flag_getValue(FLAG_098_UNK) ? 0x107F : 0x107D;
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808003BC_chbabydino(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg0->unk64_19) {
        _capod_entrypoint_22();
        arg0->unk64_19 = 0;
    }
    if (arg1 != 0x107E && arg1 != 0x1080) {
        func_80102424(arg0, flag_getValue(FLAG_588_UNK) ? 5 : 2);
    }
}

void func_80800448_chbabydino(Actor* arg0)
{
    s32 talk;

    talk = FALSE;
    if (flag_getValue(FLAG_098_UNK) && !arg0->unk64_20) {
        if (!func_800DB9B0()) {
            flag_setValueTrue(FLAG_089_UNK);
            arg0->unk64_20 = 1;
            func_800F82D4(character_getActiveIndex(), 0);
            if (flag_getValue(FLAG_4EE_STATION_TRAIN_PARKED_IN_WW)) {
                func_80102424(arg0, 3);
                _subaddieDll_entrypoint_4(arg0, 1);
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x107E, 0xC, NULL, 0x39);
                _capod_entrypoint_13(arg0->unk0, NULL, 3, 0x31);
            } else {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x107F, 0xE, NULL, 0x39);
                func_80102424(arg0, 1);
                talk = TRUE;
            }
        }
    } else {
        talk = _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)D_808007D4_chbabydino, (s32)D_80800700_chbabydino, 5);
    }
    if (talk) {
        _capod_entrypoint_21(arg0->unk0, 0, 0xB, 0);
        arg0->unk64_19 = 1;
    }
}

s32 func_808005A0_chbabydino(Actor* arg0, s32 arg1)
{
    func_80105834(arg0);
    if (func_80105A5C(arg0)) {
        if (arg1) {
            actor_mark_delete(arg0);
        }
        return FALSE;
    }
    return TRUE;
}

s32 func_808005F0_chbabydino(Actor* arg0, s32 arg1)
{
    switch (map_getCurrent()) {
        case MAP_EA_WW_CAVE_OF_HORRORS:
            if (_glcutDll_entrypoint_19(0x1F)) {
                func_80102424(arg0, 3);
                _subaddieDll_entrypoint_4(arg0, 1);
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x1080, 0xC, NULL, 0x39);
                _capod_entrypoint_13(arg0->unk0, NULL, 3, 0x2821);
                return TRUE;
            }
            break;

        case MAP_EC_WW_TRAIN_STATION:
            if (_glcutDll_entrypoint_19(0x1F)) {
                func_80102424(arg0, 4);
                _subaddieDll_entrypoint_4(arg0, 1);
                _capod_entrypoint_13(arg0->unk0, NULL, 7, 0x2821);
                return TRUE;
            }
            break;
    }
    return FALSE;
}
