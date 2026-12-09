#include "ch/klungo/spiral.h"

s32 func_808002A0_chklungospiral(Actor* arg0, s32 arg1, s32 arg2);
void func_808002FC_chklungospiral(Actor* arg0, s32 arg1, s32 arg2);
void func_808003AC_chklungospiral(Actor* arg0, s32 arg1, s32 arg2);
s32 func_80800430_chklungospiral(Actor* arg0);
void func_80800480_chklungospiral(Actor* arg0);

void func_80800060_chklungospiral(Actor* arg0);
void func_8080000C_chklungospiral(Actor* arg0);
s32 chklungospiral_eventHandler(Actor* arg0, s32 msg, s32 arg2);

f32 D_808005F0_chklungospiral[4] = {1.8e+02f, 2e+02f, 2e+02f, 1.3e+02f};
ActorAnimation D_80800600_chklungospiral[4] = {{0.0f, 0, 0}, {7.67f, ASSET_25C_ANIM_KLUNGO_IDLE, 1}, {7.67f, ASSET_25C_ANIM_KLUNGO_IDLE, 1}, {0.7f, ASSET_264_ANIM_KLUNGO_WALK, 1}};
ActorData D_80800620_chklungospiral = {MARKER_158_GENERIC, PROP_4EC_KLUNGO_SPIRAL, ASSET_707_MODEL_KLUNGO, 1, D_80800600_chklungospiral, func_80102EC0, func_80800060_chklungospiral,
    actor_drawWithPreDrawEvent, 0, 0, 2.0f, FLAG_03C_KLUNGO_INTRO_CUTSCENE, 0, {{16388, 288}}, NULL, NULL, 0, 0, func_8080000C_chklungospiral,
    actor_new, {{-32768, 5142}}, chklungospiral_eventHandler, NULL};
f32 D_80800668_chklungospiral[3] = {0.0f, 0.5f, -1.0f};
s16 D_80800674_chklungospiral[10] = {19, SFX_417_HITTING_AN_ENEMY_3, 13, 243, 268, 1, 800, 7500, 0, 0};
f32 D_80800688_chklungospiral[6] = {0.06f, 0.15f, 0.24f, 0.53f, 0.61f, -1.0f};

ActorData* chklungospiral_entrypoint_0(void)
{
    return &D_80800620_chklungospiral;
}
void func_8080000C_chklungospiral(Actor* arg0)
{
    MarkerRecord record;

    _subaddiemarker_entrypoint_1(arg0, PROP_154_POINT_A_UNKNOWN, 0x33, &record, 1);
    _subaddieDll_entrypoint_2(arg0, record.position);
    func_80105A9C(arg0, 300.0f);
    func_80105BAC(arg0);
}

void func_80800060_chklungospiral(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 1:
            if (func_8010C500(arg0)) {
                func_80102424(arg0, 2);
                func_808003AC_chklungospiral(arg0, 0xF, 0x30);
            }
            break;

        case 2:
            func_80800480_chklungospiral(arg0);
            break;

        case 3:
            func_80105834(arg0);
            func_80105230(arg0, D_80800668_chklungospiral);
            if (func_80105A5C(arg0)) {
                func_80800430_chklungospiral(arg0);
                actor_mark_delete(arg0);
                flag_setValueTrue(FLAG_03C_KLUNGO_INTRO_CUTSCENE);
            }
            break;
    }
    if (actor_getAdditionalMem(arg0, 1)) {
        _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
    }
}

// func_8080015C_chklungospiral
s32 chklungospiral_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg2 == 0xF) {
                func_808002FC_chklungospiral(arg0, 3, 1);
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1638_DIALOG_KLUNGO_INTRO_CUTSCENE, 0xE, NULL, ZOOMBOX_SPRITE_AB_KLUNGO);
                return 4;
            }
            return 3;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_808003AC_chklungospiral(arg0, 0x16, 0x30);
            func_80102424(arg0, 3);
            break;

        case EVENT_57_DIALOG_CAMERA_REQUEST:
            return func_808002A0_chklungospiral(arg0, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 16);

        case EVENT_29_MODEL_LOADED:
            _suexpression_entrypoint_7(arg0, 1, 0xAB);
            break;

        case EVENT_2A_MODEL_UNLOADED:
            _suexpression_entrypoint_8(arg0, 1);
            break;

        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(arg0);
            modelRender_setAppendageVisibility(3, 0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

s32 func_808002A0_chklungospiral(Actor* arg0, s32 arg1, s32 arg2)
{
    if (_gcdialogcamera_entrypoint_0(arg1, arg2)) {
        if (arg0->unk6C_0 != 2) {
            func_808002FC_chklungospiral(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

void func_808002FC_chklungospiral(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg0->unk6C_0) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0xC, 0);
        case 1:
            _capod_entrypoint_8(1);
            arg0->unk6C_0 = 2;
            _gcdialogcamera_entrypoint_3(D_808005F0_chklungospiral, arg0->scale);
            _gcdialogcamera_entrypoint_4(arg0->position);
            _gcdialogcamera_entrypoint_5(arg0->rotation);
            _gcdialogcamera_entrypoint_8();
        case 2:
            _capod_entrypoint_7(arg1, arg2);
            break;
    }
}

void func_808003AC_chklungospiral(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg0->unk6C_0) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0xC, arg2);
        case 2:
            arg0->unk6C_0 = 1;
        case 1:
            _capod_entrypoint_6(arg0->unk0, arg1, arg2);
            break;
    }
}

s32 func_80800430_chklungospiral(Actor* arg0)
{
    if (arg0->unk6C_0 != 0) {
        _capod_entrypoint_3(0);
        arg0->unk6C_0 = 0;
        return TRUE;
    }
    return FALSE;
}

void func_80800480_chklungospiral(Actor* arg0)
{
    if (arg0->unk7C_12) {
        if (func_80101E4C(arg0, D_80800688_chklungospiral)) {
            func_80018820(0, 0.8f, 0.3f);
            func_800E15CC(0, 5.0f, 0.7f);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800674_chklungospiral);
        } else if (func_80101E14(arg0, 0.7f)) {
            func_80018820(0, 1.0f, 0.4f);
            func_800E15CC(0, 10.0f, 0.8f);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800674_chklungospiral);
        }
    }
}
