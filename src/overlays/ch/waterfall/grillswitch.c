#include "ch/waterfall/grillswitch.h"

extern ActorAnimation D_8011A248[];

void func_80800054_chwaterfallgrillswitch(Actor* arg0);
s32 chwaterfallgrillswitch_update(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800090_chwaterfallgrillswitch = {12, 284, 0x680, 1, D_8011A248, _chswitch_update, func_80102EC0, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, NULL, 0, 0, func_80800054_chwaterfallgrillswitch,
    actor_new, {{-32768, 11266}}, chwaterfallgrillswitch_update, NULL};

// func_80800000_chwaterfallgrillswitch
s32 chwaterfallgrillswitch_update(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == 7) {
        event_sendToActorsOfType(0x11B, 7, 0);
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}

void func_80800054_chwaterfallgrillswitch(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0, FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
    _chswitch_entrypoint_8(arg0, 0x201);
}

ActorData* chwaterfallgrillswitch_entrypoint_0(void)
{
    return &D_80800090_chwaterfallgrillswitch;
}
