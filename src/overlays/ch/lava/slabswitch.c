#include "ch/lavaslabswitch.h"

extern ActorAnimation D_8011A270[];

void func_8080005C_chlavaslabswitch(Actor* arg0);
s32 func_80800000_chlavaslabswitch(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808000A0_chlavaslabswitch = {835, 582, 0x8D5, 1, D_8011A270, _chswitch_entrypoint_6, func_80105834, func_80101870,
    0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, NULL, 0, 0, func_8080005C_chlavaslabswitch,
    func_80107C2C, {{-32768, 11266}}, func_80800000_chlavaslabswitch, NULL};

s32 func_80800000_chlavaslabswitch(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == 7) {
        event_sendToActorsOfType(0x250, 7, 0);
        _capod_entrypoint_13(arg0->unk0, NULL, 0x16, 0x10);
        return TRUE;
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}

void func_8080005C_chlavaslabswitch(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG_38F_UNK);
    _chswitch_entrypoint_9(arg0);
}

ActorData* chlavaslabswitch_entrypoint_0(void)
{
    return &D_808000A0_chlavaslabswitch;
}
