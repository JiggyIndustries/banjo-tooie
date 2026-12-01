#include "ch/waterfall/grillswitch.h"

extern ActorAnimation D_8011A248[];

void func_80800054_chwaterfallgrillswitch(Actor* arg0);
s32 chwaterfallgrillswitch_update(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800090_chwaterfallgrillswitch = {MARKER_00C_WATERFALL_GRILL_SWITCH, PROP_11C_WATERFALL_GRILL_SWITCH, ASSET_680_MODEL_GGM_WATERFALL_CAVERN_GATE_SWITCH, 1, D_8011A248, _chswitch_update, func_80102EC0, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, NULL, 0, 0, func_80800054_chwaterfallgrillswitch,
    actor_new, {{-32768, 11266}}, chwaterfallgrillswitch_update, NULL};

// func_80800000_chwaterfallgrillswitch
s32 chwaterfallgrillswitch_update(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_07_ACTIVATE) {
        event_sendToActorsOfType(PROP_11B_WATERFALL_GRILL, EVENT_07_ACTIVATE, 0);
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}

void func_80800054_chwaterfallgrillswitch(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0, GGM_SPECIFIC_FLAG_0_WATERFALL_CAVERN_GATE_SWITCH_PRESSED);
    _chswitch_entrypoint_8(arg0, 0x201);
}

ActorData* chwaterfallgrillswitch_entrypoint_0(void)
{
    return &D_80800090_chwaterfallgrillswitch;
}
