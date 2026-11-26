#include "ch/hagstraindoorswitch.h"
#include "ch/switch.h"

void func_80800040_chhagstraindoorswitch(Actor* arg0);
s32 func_80800000_chhagstraindoorswitch(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800080_chhagstraindoorswitch = {835, 909, 0x86D, 1, D_8011A2C0, _chswitch_entrypoint_6, func_80105834, func_80101870,
    0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, NULL, 0, 0, func_80800040_chhagstraindoorswitch,
    func_80107C2C, {{-32767, 11266}}, func_80800000_chhagstraindoorswitch, NULL};

s32 func_80800000_chhagstraindoorswitch(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == 7) {
        event_sendToActorsOfType(0x38C, 7, 0);
        return TRUE;
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}

void func_80800040_chhagstraindoorswitch(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG_403_STATION_UNLOCKED_IoH);
    _chswitch_entrypoint_9(arg0);
}

ActorData* chhagstraindoorswitch_entrypoint_0(void)
{
    return &D_80800080_chhagstraindoorswitch;
}
