#include "ch/waterfall/grillswitch.h"

// TU-NOTE: the overlay .data is defined here in C; its tables point to functions of this file, and IDO schedules them differently otherwise.
extern u8 D_8011A248[];

void func_80800054_chwaterfallgrillswitch(Actor* arg0);
s32 func_80800000_chwaterfallgrillswitch(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800090_chwaterfallgrillswitch = {12, 284, 0x680, 1, D_8011A248, _chswitch_entrypoint_6, func_80102EC0, func_80101870,
    0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, NULL, 0, 0, func_80800054_chwaterfallgrillswitch,
    func_80107C2C, {{-32768, 11266}}, func_80800000_chwaterfallgrillswitch, NULL};

s32 func_80800000_chwaterfallgrillswitch(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == 7) {
        event_sendToActorsOfType(0x11B, 7, 0);
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}

void func_80800054_chwaterfallgrillswitch(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0, 0);
    _chswitch_entrypoint_8(arg0, 0x201);
}

ActorData* chwaterfallgrillswitch_entrypoint_0()
{
    return &D_80800090_chwaterfallgrillswitch;
}
