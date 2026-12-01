#include "ch/dino/traindoorswitch.h"

extern ActorAnimation D_8011A248[];

void func_8080003C_chdinotraindoorswitch(Actor* arg0);
s32 chdinotraindoorswitch_eventHandler(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800080_chdinotraindoorswitch = {MARKER_343_SWITCH, PROP_49C_TDL_TRAIN_DOOR_SWITCH, ASSET_86D_MODEL_CHUFFY_SWITCH, 1, D_8011A248, _chswitch_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{16384, 2056}}, NULL, NULL, 0, 0, func_8080003C_chdinotraindoorswitch,
    actor_new, {{-32760, 11282}}, chdinotraindoorswitch_eventHandler, NULL};

// func_80800000_chdinotraindoorswitch
s32 chdinotraindoorswitch_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_07_ACTIVATE) {
        _glcutDll_entrypoint_6(MAP_114_TDL_TRAIN_STATION, 0x3C);
        return TRUE;
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}

void func_8080003C_chdinotraindoorswitch(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0, FLAG_164_TDL_TRAIN_STATION_UNLOCKED);
    _chswitch_entrypoint_9(arg0);
    func_80104E78(arg0);
}

ActorData* chdinotraindoorswitch_entrypoint_0(void)
{
    return &D_80800080_chdinotraindoorswitch;
}
