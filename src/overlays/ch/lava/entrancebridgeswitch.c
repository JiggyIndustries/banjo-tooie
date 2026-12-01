#include "ch/lavaentrancebridgeswitch.h"

extern ActorAnimation D_8011A270[];

void func_8080005C_chlavaentrancebridgeswitch(Actor* arg0);
s32 func_80800000_chlavaentrancebridgeswitch(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808000A0_chlavaentrancebridgeswitch = {MARKER_343_SWITCH, PROP_38F_HFP_ENTRANCE_BRIDGE_SWITCH, ASSET_95B_MODEL_IOH_HFP_ENTRANCE_BRIDGE_SWITCH, 1, D_8011A270, _chswitch_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, NULL, 0, 0, func_8080005C_chlavaentrancebridgeswitch,
    actor_new, {{-32768, 11266}}, func_80800000_chlavaentrancebridgeswitch, NULL};

s32 func_80800000_chlavaentrancebridgeswitch(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_07_ACTIVATE) {
        event_sendToActorsOfType(PROP_38E_HFP_ENTRANCE_BRIDGE, EVENT_60_ENTRANCE_BRIDGE_SWITCH_ON, 0);
        _capod_entrypoint_13(arg0->unk0, NULL, 5, 0x10);
        return TRUE;
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}

void func_8080005C_chlavaentrancebridgeswitch(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG_391_IOH_HFP_BRIDGE_EXTENDED);
    _chswitch_entrypoint_9(arg0);
}

ActorData* chlavaentrancebridgeswitch_entrypoint_0(void)
{
    return &D_808000A0_chlavaentrancebridgeswitch;
}
