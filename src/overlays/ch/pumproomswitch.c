#include "ch/pumproomswitch.h"
#include "ch/switch.h"

s32 func_8080016C_chpumproomswitch(Actor* arg0);

void func_80800018_chpumproomswitch(Actor* arg0);
s32 chpumproomswitch_inside_eventHandler(Actor* arg0, s32 msg, s32 arg2);
void func_808001E4_chpumproomswitch(Actor* arg0);
void func_80800194_chpumproomswitch(Actor* arg0);
s32 chpumproomswitch_outside_eventHandler(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800380_chpumproomswitch = {MARKER_343_SWITCH, PROP_34B_WW_PUMP_ROOM_SWITCH, ASSET_7B8_MODEL_BANJO_SWITCH, 1, D_8011A220, _chswitch_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{16384, 2060}}, NULL, NULL, 0, 0, func_80800018_chpumproomswitch,
    actor_new, {{-32760, 11282}}, chpumproomswitch_inside_eventHandler, NULL};
ActorData D_808003C8_chpumproomswitch = {MARKER_330_WW_CRAZY_CASTLE_PUMP_CONTROLLER, PROP_3D2_WW_CRAZY_CASTLE_PUMP_CONTROLLER, 0, 1, NULL, func_808001E4_chpumproomswitch, func_80105834, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, func_80800194_chpumproomswitch,
    actor_new, {{-32768, 1538}}, chpumproomswitch_outside_eventHandler, NULL};
s16 D_80800410_chpumproomswitch[10] = {518, 19, SFX_4B4_GENERATOR_RUNNING, 22, 12000, 1, 500, 3500, 0, 0};
s16 D_80800424_chpumproomswitch[14] = {518, 19, SFX_4B4_GENERATOR_RUNNING, 22, 8000, 1, 800, 4500, 0, 0, 0, 0, 0, 0};

ActorData* chpumproomswitch_entrypoint_0(void)
{
    return &D_80800380_chpumproomswitch;
}

ActorData* chpumproomswitch_entrypoint_1(void)
{
    return &D_808003C8_chpumproomswitch;
}

void func_80800018_chpumproomswitch(Actor* arg0)
{
    if (flag_getValue(FLAG_0B2_WW_CRAZY_CASTLE_INFLATED)) {
        flag_setValueTrue(func_8080016C_chpumproomswitch(arg0));
    }
    _chswitch_entrypoint_7(arg0, func_8080016C_chpumproomswitch(arg0));
    _chswitch_entrypoint_8(arg0, (arg0->unk74_7 == 0x32) ? 0x400 : 0x200);
    if (flag_getValue(FLAG_0B2_WW_CRAZY_CASTLE_INFLATED)) {
        _chswitch_entrypoint_9(arg0);
        func_80103110(arg0, 0);
    }
}

s32 chpumproomswitch_inside_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            func_801032B0(arg0, (arg0->unk74_7 == 0x32) ? ASSET_7B9_MODEL_KAZOOIE_SWITCH : ASSET_7B8_MODEL_BANJO_SWITCH, arg0->unk0->unk16);
            if (flag_getValue(FLAG_0B2_WW_CRAZY_CASTLE_INFLATED)) {
                func_80103110(arg0, 0);
            }
            break;

        case EVENT_07_ACTIVATE:
            event_sendToActorsOfType(PROP_3D2_WW_CRAZY_CASTLE_PUMP_CONTROLLER, EVENT_0A_TRIGGER, 0);
            break;
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}

s32 func_8080016C_chpumproomswitch(Actor* arg0)
{
    return (arg0->unk74_7 == 0x32) ? FLAG3_9E6_WW_PUMP_ROOM_KAZOOIE_SWITCH_PRESSED : FLAG3_9E7_WW_PUMP_ROOM_BANJO_SWITCH_PRESSED;
}

void func_80800194_chpumproomswitch(Actor* arg0)
{
    arg0->unk58 = 0.0f;
    if (flag_getValue(FLAG_0B2_WW_CRAZY_CASTLE_INFLATED) || _glcutDll_entrypoint_19(0x20)) {
        func_80101FDC(arg0, 2);
    }
}

void func_808001E4_chpumproomswitch(Actor* arg0)
{
    if (arg0->unk70_10 == 2) {
        if (arg0->unk5F == 0) {
            arg0->unk5F = sfxsource_runCommandList(0, arg0->position, (map_getCurrent() == MAP_E3_WW_CASTLE_PUMP_ROOM) ? D_80800410_chpumproomswitch : D_80800424_chpumproomswitch);
        }
        timer_reachedZero(&arg0->unk58);
        sfxsource_setPitch(arg0->unk5F, func_800F12D4(arg0->unk58, 0.0f, 3.5f, 1.0f, 0.3f));
        sfxsource_runCommandList(arg0->unk5F, NULL, NULL);
    }
}

s32 chpumproomswitch_outside_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_0A_TRIGGER:
            if (arg0->unk70_10 == 1 && flag_getValue(FLAG3_9E6_WW_PUMP_ROOM_KAZOOIE_SWITCH_PRESSED) && flag_getValue(FLAG3_9E7_WW_PUMP_ROOM_BANJO_SWITCH_PRESSED)) {
                arg0->unk58 = 3.5f;
                func_80101FDC(arg0, 2);
                _capod_entrypoint_13(arg0->unk0, NULL, 0, 0x10);
            }
            break;

        case EVENT_0B_CAMERA_PATH_ENDED:
            _capod_entrypoint_14();
            _glcutDll_entrypoint_6(0xE1, 0x20);
            return 4;

        default:
            return FALSE;
    }
    return TRUE;
}
