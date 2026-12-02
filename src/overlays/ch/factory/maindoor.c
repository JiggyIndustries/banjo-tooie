#include "ch/factory/maindoor.h"
#include "ch/switch.h"

typedef struct {
    u8 pad0[0x1C];
    f32 baseY;
} MainDoorData;

#define MAINDOOR_DATA(a) ((MainDoorData*)(a)->actorData)

void func_80800078_chfactorymaindoor(Actor* arg0);
void func_80800000_chfactorymaindoor(Actor* arg0);
s32 func_808001F0_chfactorymaindoor(Actor* arg0, s32 msg, s32 arg2);
void func_80800344_chfactorymaindoor(Actor* arg0);
s32 func_808003A8_chfactorymaindoor(Actor* arg0, s32 msg, s32 arg2);
void func_8080041C_chfactorymaindoor(Actor* arg0);
s32 func_8080043C_chfactorymaindoor(Actor* arg0, s32 msg, s32 arg2);

s16 D_808004C0_chfactorymaindoor[6] = {19, SFX_5B0_DOOR_MOVE_LOOP, 24, 10, 307, 0};
s16 D_808004CC_chfactorymaindoor[4] = {19, SFX_4C7_HEAVYDOOR_SLAM, 24, 0};
ActorData D_808004D4_chfactorymaindoor = {MARKER_11D_GI_MAIN_DOOR, PROP_3F8_GI_MAIN_DOOR, ASSET_87C_MODEL_GI_ENTRANCE_DOOR, 1, NULL, func_80800078_chfactorymaindoor, func_80105834, actor_draw,
    0x1388, 0, 0.0f, 0, 0, {{0, 3072}}, NULL, NULL, 0, 0, func_80800000_chfactorymaindoor,
    actor_new, {{-32760, 9218}}, func_808001F0_chfactorymaindoor, NULL};
ActorData D_8080051C_chfactorymaindoor = {MARKER_11B_GI_MAIN_DOOR_KAZOOIE_SWITCH, PROP_3F9_GI_MAIN_DOOR_KAZOOIE_SWITCH, ASSET_7B9_MODEL_KAZOOIE_SWITCH, 1, D_8011A220, _chswitch_update, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{16384, 2056}}, NULL, NULL, 0, 0, func_80800344_chfactorymaindoor,
    actor_new, {{-32760, 11282}}, func_808003A8_chfactorymaindoor, NULL};
ActorData D_80800564_chfactorymaindoor = {MARKER_343_SWITCH, PROP_4DA_GI_MAIN_DOOR_SWITCH, ASSET_889_MODEL_GI_DOOR_SWITCH, 1, D_8011A220, _chswitch_entrypoint_4, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{16384, 2056}}, NULL, NULL, 0, 0, func_8080041C_chfactorymaindoor,
    actor_new, {{-32760, 11282}}, func_8080043C_chfactorymaindoor, NULL};

void func_80800000_chfactorymaindoor(Actor* arg0)
{
    if (flag_getValue(FLAG_1AB_GI_MAIN_ENTRANCE_OPEN)) {
        func_80101FDC(arg0, 3);
        arg0->position[1] += func_80103EF4(arg0) * 0.8f;
    } else {
        arg0->unk58 = 8.0f;
    }
    MAINDOOR_DATA(arg0)->baseY = arg0->position[1];
}

void func_80800078_chfactorymaindoor(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 1:
            if (flag_getValue(FLAG3_A00_GI_MAIN_DOOR_KAZOOIE_SWITCH_PRESSED) && flag_getValue(FLAG3_A01_GI_MAIN_DOOR_BANJO_SWITCH_PRESSED)) {
                func_8009EC88(MAP_102_GI_TRAIN_STATION, 2, MAP_100_GI_OUTSIDE, 9);
                func_80101FDC(arg0, 2);
                _capod_entrypoint_13(arg0->unk0, arg0->unk0, 4, 0x830);
            }
            break;

        case 2:
            if (timer_reachedZero_dupe(&arg0->unk58)) {
                func_80101FDC(arg0, 3);
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808004CC_chfactorymaindoor);
                _subaddieaudioloop_entrypoint_2(arg0);
                arg0->position[1] = func_80103EF4(arg0) * 0.8f + MAINDOOR_DATA(arg0)->baseY;
            } else {
                _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808004C0_chfactorymaindoor);
                arg0->position[1] = func_80103EF4(arg0) * ml_map_f(arg0->unk58, 8.0f, 0.0f, 0.0f, 0.8f) + MAINDOOR_DATA(arg0)->baseY;
            }
            break;

        case 3:
            flag_setValueTrue(FLAG_1AB_GI_MAIN_ENTRANCE_OPEN);
            func_80103110(arg0, 0);
            break;
    }
}

s32 func_808001F0_chfactorymaindoor(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_49_MAP_LOADED:
            if (arg2 == 0x43) {
                func_80101FDC(arg0, 2);
                arg0->unk58 = ml_map_f(0.4f, 0.0f, 1.0f, 8.0f, 0.0f);
                _capod_entrypoint_13(arg0->unk0, arg0->unk0, 3, 0x2910);
                return TRUE;
            }
            return FALSE;

        case EVENT_95_ACTOR_SPAWNED:
            if (map_getCurrent() == MAP_101_GI_FLOOR_1 && arg0->unk70_10 == 2) {
                func_80101FDC(arg0, 2);
                arg0->unk58 = ml_map_f(0.66f, 0.0f, 1.0f, 8.0f, 0.0f);
                _capod_entrypoint_13(arg0->unk0, arg0->unk0, 0x1D, 0x2810);
            }
            return TRUE;

        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg2 == 4 && map_getCurrent() == MAP_101_GI_FLOOR_1) {
                _glcutDll_entrypoint_6(MAP_100_GI_OUTSIDE, 0x43);
                return 3;
            }
            return 3;
    }
    return FALSE;
}

ActorData* chfactorymaindoor_entrypoint_0(void)
{
    return &D_808004D4_chfactorymaindoor;
}

void func_80800344_chfactorymaindoor(Actor* arg0)
{
    s32 flag;

    flag = FLAG3_A00_GI_MAIN_DOOR_KAZOOIE_SWITCH_PRESSED;
    if (arg0->unk74_7 == 0x32) {
        flag = FLAG3_A01_GI_MAIN_DOOR_BANJO_SWITCH_PRESSED;
        _chswitch_entrypoint_7(arg0, flag);
        _chswitch_entrypoint_8(arg0, 0x200);
    } else {
        _chswitch_entrypoint_7(arg0, flag);
        _chswitch_entrypoint_8(arg0, 0x400);
    }
}

s32 func_808003A8_chfactorymaindoor(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_95_ACTOR_SPAWNED && arg0->unk74_7 == 0x32) {
        func_80103140(arg0, ASSET_7B8_MODEL_BANJO_SWITCH, arg0->unk0->unk16);
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}

ActorData* chfactorymaindoor_entrypoint_1(void)
{
    return &D_8080051C_chfactorymaindoor;
}
void func_8080041C_chfactorymaindoor(Actor* arg0)
{
    _chswitch_entrypoint_3(arg0,FLAG_188_GI_FLOOR_1_OUTSIDE_DOOR_SWITCH_PRESSED);
}

s32 func_8080043C_chfactorymaindoor(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_07_ACTIVATE) {
        _glcutDll_entrypoint_6(MAP_100_GI_OUTSIDE, 0x86);
    }
    return _chswitch_entrypoint_5(arg0, msg, arg2);
}

ActorData* chfactorymaindoor_entrypoint_2(void)
{
    return &D_80800564_chfactorymaindoor;
}
