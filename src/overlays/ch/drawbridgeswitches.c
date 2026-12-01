#include "ch/drawbridgeswitches.h"
#include "ch/switch.h"

void func_808000D0_chdrawbridgeswitches(Actor* arg0);
s32 func_808000F4_chdrawbridgeswitches(Actor* arg0, s32 msg, s32 arg2);
void func_80800128_chdrawbridgeswitches(Actor* arg0);
s32 func_8080014C_chdrawbridgeswitches(Actor* arg0, s32 msg, s32 arg2);
void func_80800180_chdrawbridgeswitches(Actor* arg0);
s32 func_808001B0_chdrawbridgeswitches(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800210_chdrawbridgeswitches = {MARKER_343_SWITCH, PROP_4A0_DRAWBRIDGE_BANJO_SWITCH, ASSET_7B8_MODEL_BANJO_SWITCH, 1, D_8011A220, _chswitch_update, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, _chswitch_entrypoint_2, 0,
    0, func_808000D0_chdrawbridgeswitches, actor_new, {{-32768, 11266}}, func_808000F4_chdrawbridgeswitches,
    NULL};
ActorData D_80800258_chdrawbridgeswitches = {MARKER_343_SWITCH, PROP_4A1_DRAWBRIDGE_KAZOOIE_SWITCH, ASSET_7B9_MODEL_KAZOOIE_SWITCH, 1, D_8011A220, _chswitch_update, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, _chswitch_entrypoint_2, 0,
    0, func_80800128_chdrawbridgeswitches, actor_new, {{-32768, 11266}}, func_8080014C_chdrawbridgeswitches,
    NULL};
ActorData D_808002A0_chdrawbridgeswitches = {MARKER_343_SWITCH, PROP_53D_DRAWBRIDGE_BANJO_KAZOOIE_SWITCH, ASSET_942_MODEL_BANJO_KAZOOIE_SWITCH, 1, D_8011A220, _chswitch_update, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, NULL, 0, 0, func_80800180_chdrawbridgeswitches,
    actor_new, {{-32768, 11266}}, func_808001B0_chdrawbridgeswitches, NULL};

void func_80800000_chdrawbridgeswitches(Actor* arg0, s32 flag, s32 arg2)
{
    _chswitch_entrypoint_7(arg0, flag);
    _chswitch_entrypoint_8(arg0, arg2);
}

s32 func_80800030_chdrawbridgeswitches(Actor* arg0, s32 msg, s32 arg2, s32 onMsg, s32 offMsg)
{
    switch (msg) {
        case EVENT_07_ACTIVATE:
            event_sendToActorsOfType(PROP_49F_CK_DRAWBRIDGE, onMsg, 0);
            return _chswitch_entrypoint_10(arg0, msg, arg2);

        case EVENT_08_DEACTIVATE:
            event_sendToActorsOfType(PROP_49F_CK_DRAWBRIDGE, offMsg, 0);
            return _chswitch_entrypoint_10(arg0, msg, arg2);
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}

void func_808000D0_chdrawbridgeswitches(Actor* arg0)
{
    func_80800000_chdrawbridgeswitches(arg0, FLAG3_A20_CK_DRAWBRIDGE_BANJO_SWITCH_PRESSED, 0x200);
}

s32 func_808000F4_chdrawbridgeswitches(Actor* arg0, s32 msg, s32 arg2)
{
    return func_80800030_chdrawbridgeswitches(arg0, msg, arg2, EVENT_69_DRAWBRIDGE_SWITCH_1_ON, EVENT_68_DRAWBRIDGE_SWITCH_1_OFF);
}

ActorData* chdrawbridgeswitches_entrypoint_0(void)
{
    return &D_80800210_chdrawbridgeswitches;
}

void func_80800128_chdrawbridgeswitches(Actor* arg0)
{
    func_80800000_chdrawbridgeswitches(arg0, FLAG3_A21_CK_DRAWBRIDGE_KAZOOIE_SWITCH_PRESSED, 0x400);
}

s32 func_8080014C_chdrawbridgeswitches(Actor* arg0, s32 msg, s32 arg2)
{
    return func_80800030_chdrawbridgeswitches(arg0, msg, arg2, EVENT_6B_DRAWBRIDGE_SWITCH_2_ON, EVENT_6A_DRAWBRIDGE_SWITCH_2_OFF);
}

ActorData* chdrawbridgeswitches_entrypoint_1(void)
{
    return &D_80800258_chdrawbridgeswitches;
}

void func_80800180_chdrawbridgeswitches(Actor* arg0)
{
    func_80800000_chdrawbridgeswitches(arg0, FLAG_58E_CK_LASER_GRID_DEACTIVATED, 1);
    _chswitch_entrypoint_9(arg0);
}

s32 func_808001B0_chdrawbridgeswitches(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_07_ACTIVATE) {
        event_sendToActorsOfType(PROP_395_CAULDRON_KEEP_LASER_GRID, EVENT_07_ACTIVATE, 0);
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}

ActorData* chdrawbridgeswitches_entrypoint_2(void)
{
    return &D_808002A0_chdrawbridgeswitches;
}
