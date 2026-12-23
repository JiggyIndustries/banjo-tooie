#include "ch/gobi/hailfire.h"

s32 func_80800538_chgobihailfire(Actor* arg0, s32 arg1);

void func_808000C8_chgobihailfire(Actor* arg0);
void func_80800018_chgobihailfire(Actor* arg0);
s32 func_8080032C_chgobihailfire(Actor* arg0, s32 msg, s32 arg2);

ActorAnimation D_80800730_chgobihailfire[9] = {
    {0.0f, 0, 0},
    {0.53f, ASSET_223_ANIM_GOBI_WALK, 1},
    {0.53f, ASSET_223_ANIM_GOBI_WALK, 1},
    {4.5f, ASSET_222_ANIM_GOBI_CRY, 1},
    {4.5f, ASSET_222_ANIM_GOBI_CRY, 1},
    {5.12f, ASSET_49A_ANIM_HFP_GOBI_IDLE, 1},
    {0.6f, ASSET_49C_ANIM_GOBI_STOOD_ON, 2},
    {3.37f, ASSET_49D_ANIM_GOBI_COOL_ENGINE, 2},
    {0.6f, ASSET_49C_ANIM_GOBI_STOOD_ON, 2},
};
ActorAnimation D_80800778_chgobihailfire[2] = {{0.0f, 0, 0}, {3.37f, ASSET_4A0_ANIM_GOBI_HFP_WATER_SPRAY, 2}};
ActorData D_80800788_chgobihailfire = {MARKER_188_GOBI, PROP_3E3_HFP_GOBI, ASSET_788_MODEL_GOBI, 1, D_80800730_chgobihailfire, func_80102EC0, func_808000C8_chgobihailfire,
    actor_draw, 0, 0, 9.6f, 0, 0, {{16388, 2348}}, NULL, func_80108ED0, 0, 0,
    func_80800018_chgobihailfire, actor_new, {{-32768, 1040}}, func_8080032C_chgobihailfire,
    NULL};
ActorData D_808007D0_chgobihailfire = {MARKER_158_GENERIC, PROP_500_GOBI_HFP_WATER_SPRAY, ASSET_912_MODEL_GOBI_HFP_WATER_SPRAY, 1, D_80800778_chgobihailfire, func_80102EC0, func_80102EC0, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 12}}, NULL, func_80108ED0, 0, 0, NULL, actor_new,
    {{-32768, 2050}}, NULL, NULL};
s16 D_80800818_chgobihailfire[12] = {19, SFX_4CA_GOBI_CRYING, 13, 217, 243, 0, 0, 0, 0, 0, 0, 0};

ActorData* chgobihailfire_entrypoint_0(void)
{
    return &D_80800788_chgobihailfire;
}
ActorData* chgobihailfire_entrypoint_1(void)
{
    return &D_808007D0_chgobihailfire;
}
void func_80800018_chgobihailfire(Actor* arg0)
{
    if (_glcutDll_entrypoint_20()) {
        if (map_getCurrent() != MAP_129_HFP_LAVA_TRAIN_STATION) {
            actor_mark_delete(arg0);
        }
        func_80102424(arg0, 4);
        func_8010573C(arg0, 1.0f);
    } else if (!flag_getValue(FLAG_097_WW_GOBI_FREED)) {
        actor_mark_delete(arg0);
        return;
    }
    func_80105A9C(arg0, 500.0f);
    func_80102FDC(arg0, 0.25f);
    arg0->unk94_16 = TRUE;
}

void func_808000C8_chgobihailfire(Actor* arg0)
{
    _chgobicommon_entrypoint_0(arg0);
    switch (arg0->unk70_10) {
        case 1:
            if (timer_reachedZero(&arg0->unk58)) {
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_126E_DIALOG_GOBI_HFP_ARRIVED, 4, NULL, ZOOMBOX_SPRITE_38_GOBI);
            }
            if (arg0->unk58 == 0.0f) {
                func_80105834(arg0);
                if (func_80105A5C(arg0)) {
                    actor_mark_delete(arg0);
                    if (arg0->unk64_20) {
                        _glcutDll_entrypoint_24(MAP_129_HFP_LAVA_TRAIN_STATION, 0xEA, 0x47);
                    } else {
                        _glcutDll_entrypoint_6(MAP_129_HFP_LAVA_TRAIN_STATION, 0x47);
                    }
                }
            }
            break;

        case 2:
            func_80105834(arg0);
            if (func_80105A5C(arg0)) {
                flag_setValueTrue(FLAG_1C6_HFP_GOBI_AT_LAVA_TRAIN_STATION);
                func_80102424(arg0, 3);
            }
            break;

        case 5:
            if (_marker_getCharacterOnTop(arg0->unk0) != -1 && arg0->unk64_19) {
                if (!arg0->unk74_30) {
                    arg0->unk74_30 = TRUE;
                    _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_12C3_DIALOG_GOBI_HFP_STOOD_ON, 4, arg0->position, ZOOMBOX_SPRITE_38_GOBI);
                }
                func_80102424(arg0, 6);
                arg0->unk58 = 0.6f;
            }
            break;

        case 6:
            if (_marker_getCharacterOnTop(arg0->unk0) == -1 || !arg0->unk64_19) {
                if (timer_reachedZero(&arg0->unk58)) {
                    func_80102424(arg0, 5);
                }
            } else {
                arg0->unk58 = 0.6f;
            }
            break;

        case 7:
            if (func_80101DDC(arg0)) {
                actorMarker_mark_delete(arg0->unk3C);
                arg0->unk3C = NULL;
                func_80102424(arg0, 5);
            }
            break;

        case 8:
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 5);
            }
            break;
    }
    _chbadshad_entrypoint_2(arg0, 1, arg0->scale * 2.4f, NULL);
    arg0->unk64_19 = FALSE;
}

s32 func_8080032C_chgobihailfire(Actor* arg0, s32 msg, s32 arg2)
{
    Actor* child;

    switch (msg) {
        case EVENT_49_MAP_LOADED:
            return func_80800538_chgobihailfire(arg0, arg2);

        case EVENT_3E_ACTOR_TOUCHED:
            arg0->unk64_19 = TRUE;
            if (func_8008FCC8(arg0->unk0) == 1) {
                if (!flag_getValue(FLAG_171_HFP_CHUFFYS_ENGINE_COOLED) && flag_getValue(FLAG_4F2_TRAIN_PARKED_IN_HFP_LAVA)) {
                    if (arg0->unk70_10 != 7) {
                        func_80090658(1);
                        _capod_entrypoint_13(arg0->unk0, NULL, 0x11, 0);
                        if (gcdialog_getCurrentTextId() == ASSET_12C3_DIALOG_GOBI_HFP_STOOD_ON) {
                            func_800C067C(ASSET_12C3_DIALOG_GOBI_HFP_STOOD_ON);
                        }
                        _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_12C4_DIALOG_GOBI_HFP_WATER_TAKEN, 4, arg0->position, ZOOMBOX_SPRITE_38_GOBI);
                        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800818_chgobihailfire);
                        func_80102424(arg0, 7);
                        actor_queueSpawnCall(arg0, 0);
                        actor_disableCollision(arg0);
                        flag_setValueTrue(FLAG_171_HFP_CHUFFYS_ENGINE_COOLED);
                    }
                } else if (arg0->unk70_10 != 8) {
                    func_80102424(arg0, 8);
                    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800818_chgobihailfire);
                }
            }
            break;

        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg2 == 0x11) {
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_12C6_DIALOG_OLD_KING_COAL_HFP_BOILER_COOLED, 0x44, arg0->position, ZOOMBOX_SPRITE_42_OLD_KING_COAL);
                func_80090658(0);
                actor_enableCollision(arg0);
            }
            return 3;

        case EVENT_3D_SPAWN_QUEUE_CALL:
            child = spawn_child_actor(PROP_500_GOBI_HFP_WATER_SPRAY, &arg0);
            func_80102FDC(child, arg0->scale);
            arg0->unk3C = child->unk0;
            func_80101EE4(arg0, 0.0f);
            break;
    }
    return 0;
}

s32 func_80800538_chgobihailfire(Actor* arg0, s32 arg1)
{
    s32 cutscene;
    s32 flag1C6;
    s32 freed;
    s32 mode;

    flag1C6 = flag_getValue(FLAG_1C6_HFP_GOBI_AT_LAVA_TRAIN_STATION);
    cutscene = _glcutDll_entrypoint_19(0x47);
    switch (map_getCurrent()) {
        case MAP_127_HFP_LAVA_SIDE:
            freed = flag_getValue(FLAG_097_WW_GOBI_FREED) && !flag1C6 && !func_800DB9B0();
            if (_glcutDll_entrypoint_20()) {
                actor_mark_delete(arg0);
                return FALSE;
            }
            func_80102424(arg0, 1);
            if (cutscene) {
                arg0->unk64_20 = TRUE;
            } else {
                arg0->unk64_20 = FALSE;
            }
            if (cutscene || freed) {
                mode = 0x830;
                if (cutscene) {
                    mode = 0x2830;
                }
                arg0->unk58 = 5.0f;
                _capod_entrypoint_13(arg0->unk0, NULL, 0, mode);
                return TRUE;
            }
            actor_mark_delete(arg0);
            return FALSE;

        case MAP_129_HFP_LAVA_TRAIN_STATION:
            if (_glcutDll_entrypoint_20()) {
                return FALSE;
            }
            if (cutscene) {
                func_80102424(arg0, 2);
                func_801056EC(arg0, 0.0f);
                _capod_entrypoint_13(arg0->unk0, NULL, 1, 0x2900);
                return TRUE;
            }
            if (flag1C6) {
                func_80102424(arg0, 5);
                func_801056EC(arg0, 1.0f);
                func_80104E78(arg0);
                return FALSE;
            }
            actor_mark_delete(arg0);
            break;
    }
    return FALSE;
}
