#include "ch/hagstraindoorswitch.h"
#include "ch/switch.h"

void func_80800040_chhagstraindoorswitch(Actor* arg0);
s32 func_80800000_chhagstraindoorswitch(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800080_chhagstraindoorswitch = {MARKER_343_SWITCH, PROP_38D_HAGS_TRAIN_DOOR_SWITCH, ASSET_86D_MODEL_CHUFFY_SWITCH, 1, D_8011A2C0, _chswitch_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, NULL, 0, 0, func_80800040_chhagstraindoorswitch,
    actor_new, {{-32767, 11266}}, func_80800000_chhagstraindoorswitch, NULL};

s32 func_80800000_chhagstraindoorswitch(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_07_ACTIVATE) {
        event_sendToActorsOfType(PROP_38C_HAGS_TRAIN_DOOR, EVENT_07_ACTIVATE, 0);
        return TRUE;
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}

void func_80800040_chhagstraindoorswitch(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG_403_IOH_TRAIN_STATION_UNLOCKED);
    _chswitch_entrypoint_9(arg0);
}

ActorData* chhagstraindoorswitch_entrypoint_0(void)
{
    return &D_80800080_chhagstraindoorswitch;
}
