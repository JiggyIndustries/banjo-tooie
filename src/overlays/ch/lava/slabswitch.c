#include "ch/lavaslabswitch.h"

extern ActorAnimation D_8011A270[];

void func_8080005C_chlavaslabswitch(Actor* arg0);
s32 chlavaslabswitch_eventHandler(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808000A0_chlavaslabswitch = {MARKER_343_SWITCH, PROP_246_HFP_LAVA_SLAB_SWITCH, ASSET_8D5_MODEL_HFP_LAVA_SIDE_SLAB_SWITCH, 1, D_8011A270, _chswitch_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, NULL, 0, 0, func_8080005C_chlavaslabswitch,
    actor_new, {{-32768, 11266}}, chlavaslabswitch_eventHandler, NULL};

// func_80800000_chlavaslabswitch
s32 chlavaslabswitch_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_07_ACTIVATE) {
        event_sendToActorsOfType(PROP_250_HFP_LAVA_SLAB, EVENT_07_ACTIVATE, 0);
        _capod_entrypoint_13(arg0->unk0, NULL, 0x16, 0x10);
        return TRUE;
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}

void func_8080005C_chlavaslabswitch(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG_38F_HFP_LAVA_SIDE_SLABS_OPEN);
    _chswitch_entrypoint_9(arg0);
}

ActorData* chlavaslabswitch_entrypoint_0(void)
{
    return &D_808000A0_chlavaslabswitch;
}
