#include "ch/lavatraindoorswitch.h"

extern ActorAnimation D_8011A248[];

void func_8080003C_chlavatraindoorswitch(Actor* arg0);
s32 chlavatraindoorswitch_eventHandler(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800080_chlavatraindoorswitch = {MARKER_343_SWITCH, PROP_285_HFP_LAVA_TRAIN_DOOR_SWITCH, ASSET_86D_MODEL_CHUFFY_SWITCH, 1, D_8011A248, _chswitch_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, NULL, 0, 0, func_8080003C_chlavatraindoorswitch,
    actor_new, {{-32767, 11266}}, chlavatraindoorswitch_eventHandler, NULL};

// func_80800000_chlavatraindoorswitch
s32 chlavatraindoorswitch_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_07_ACTIVATE) {
        _glcutDll_entrypoint_6(MAP_129_HFP_LAVA_TRAIN_STATION, 0x4D);
        return TRUE;
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}

void func_8080003C_chlavatraindoorswitch(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG_1D0_HFP_LAVA_TRAIN_STATION_UNLOCKED);
    _chswitch_entrypoint_9(arg0);
}

ActorData* chlavatraindoorswitch_entrypoint_0(void)
{
    return &D_80800080_chlavatraindoorswitch;
}
