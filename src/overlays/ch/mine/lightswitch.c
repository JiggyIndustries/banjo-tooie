#include "ch/minelightswitch.h"

extern ActorAnimation D_8011A248[];

void func_80800094_chminelightswitch(Actor* arg0);
s32 func_80800000_chminelightswitch(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808000C0_chminelightswitch = {MARKER_2C7_GGM_MINE_LIGHT_SWITCH, PROP_302_GGM_MINE_LIGHT_SWITCH, ASSET_6A7_MODEL_GGM_MINE_LIGHT_SWITCH, 1, D_8011A248, _chswitch_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, NULL, 0, 0, func_80800094_chminelightswitch,
    actor_new, {{-32768, 11266}}, func_80800000_chminelightswitch, NULL};

s32 func_80800000_chminelightswitch(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_07_ACTIVATE:
            if (!flag_getValue(FLAG2_673_GGM_POWER_HUT_BASEMENT_LIGHT_SWITCH_CUTSCENE)) {
                _glcutDll_entrypoint_6(MAP_CF_GGM_POWER_HUT_BASEMENT, 0x15);
            }
            break;

        case EVENT_08_DEACTIVATE:
            if (!flag_getValue(FLAG2_673_GGM_POWER_HUT_BASEMENT_LIGHT_SWITCH_CUTSCENE)) {
                flag_setValueTrue(FLAG2_673_GGM_POWER_HUT_BASEMENT_LIGHT_SWITCH_CUTSCENE);
                _glcutDll_entrypoint_6(MAP_CF_GGM_POWER_HUT_BASEMENT, 0x15);
            }
            break;

        default:
            return _chswitch_entrypoint_10(arg0, msg, arg2);
    }
    return TRUE;
}

void func_80800094_chminelightswitch(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG3_9E0_GGM_POWER_HUT_BASEMENT_LIGHT_SWITCH_PRESSED);
}

ActorData* chminelightswitch_entrypoint_0(void)
{
    return &D_808000C0_chminelightswitch;
}
