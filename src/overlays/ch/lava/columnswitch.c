#include "ch/lavacolumnswitch.h"

extern ActorAnimation D_8011A270[];

void func_8080003C_chlavacolumnswitch(Actor* arg0);
s32 chlavacolumnswitch_eventHandler(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800080_chlavacolumnswitch = {MARKER_343_SWITCH, PROP_27E_HFP_LAVA_COLUMN_SWITCH, ASSET_8D6_MODEL_HFP_LAVA_SIDE_COLUMN_SWITCH, 1, D_8011A270, _chswitch_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, NULL, 0, 0, func_8080003C_chlavacolumnswitch,
    actor_new, {{-32760, 11266}}, chlavacolumnswitch_eventHandler, NULL};

// func_80800000_chlavacolumnswitch
s32 chlavacolumnswitch_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_07_ACTIVATE) {
        _glcutDll_entrypoint_6(MAP_127_HFP_LAVA_SIDE, 0x4E);
        return TRUE;
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}

void func_8080003C_chlavacolumnswitch(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG_390_HFP_LAVA_SIDE_COLUMNS_RAISED);
    _chswitch_entrypoint_9(arg0);
}

ActorData* chlavacolumnswitch_entrypoint_0(void)
{
    return &D_80800080_chlavacolumnswitch;
}
