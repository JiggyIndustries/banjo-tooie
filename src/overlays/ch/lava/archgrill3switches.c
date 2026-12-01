#include "ch/lava/archgrill3switches.h"
#include "ch/switch.h"

void func_808000C0_chlavaarchgrill3switches(Actor* arg0);
s32 func_808000F0_chlavaarchgrill3switches(Actor* arg0, s32 msg, s32 arg2);
void func_80800124_chlavaarchgrill3switches(Actor* arg0);
s32 func_80800154_chlavaarchgrill3switches(Actor* arg0, s32 msg, s32 arg2);
void func_80800188_chlavaarchgrill3switches(Actor* arg0);
s32 func_808001B8_chlavaarchgrill3switches(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808001F0_chlavaarchgrill3switches = {MARKER_343_SWITCH, PROP_492_HFP_ARCH_GRILL_SWITCH_1_BANJO, ASSET_7B8_MODEL_BANJO_SWITCH, 1, D_8011A220, _chswitch_update, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{16384, 2056}}, NULL, NULL, 0, 0, func_808000C0_chlavaarchgrill3switches,
    actor_new, {{-32760, 10258}}, func_808000F0_chlavaarchgrill3switches, NULL};
ActorData D_80800238_chlavaarchgrill3switches = {MARKER_343_SWITCH, PROP_493_HFP_ARCH_GRILL_SWITCH_2_KAZOOIE, ASSET_7B9_MODEL_KAZOOIE_SWITCH, 1, D_8011A220, _chswitch_update, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{16384, 2056}}, NULL, NULL, 0, 0, func_80800124_chlavaarchgrill3switches,
    actor_new, {{-32760, 10258}}, func_80800154_chlavaarchgrill3switches, NULL};
ActorData D_80800280_chlavaarchgrill3switches = {MARKER_343_SWITCH, PROP_494_HFP_ARCH_GRILL_SWITCH_3_BANJO, ASSET_7B8_MODEL_BANJO_SWITCH, 1, D_8011A220, _chswitch_update, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{16384, 2056}}, NULL, NULL, 0, 0, func_80800188_chlavaarchgrill3switches,
    actor_new, {{-32760, 10258}}, func_808001B8_chlavaarchgrill3switches, NULL};

void func_80800000_chlavaarchgrill3switches(Actor* arg0, s32 flag)
{
    _chswitch_entrypoint_7(arg0, flag);
}

s32 func_80800020_chlavaarchgrill3switches(Actor* arg0, s32 msg, s32 arg2, s32 onMsg, s32 offMsg)
{
    switch (msg) {
        case EVENT_07_ACTIVATE:
            event_sendToActorsOfType(PROP_288_HFP_ARCH_GRILL, onMsg, 0);
            return _chswitch_entrypoint_10(arg0, msg, arg2);

        case EVENT_08_DEACTIVATE:
            event_sendToActorsOfType(PROP_288_HFP_ARCH_GRILL, offMsg, 0);
            return _chswitch_entrypoint_10(arg0, msg, arg2);
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}

void func_808000C0_chlavaarchgrill3switches(Actor* arg0)
{
    func_80800000_chlavaarchgrill3switches(arg0, FLAG3_A1D_HFP_ARCH_GRILL_BANJO_SWITCH_1_PRESSED);
    _chswitch_entrypoint_8(arg0, 0x200);
}

s32 func_808000F0_chlavaarchgrill3switches(Actor* arg0, s32 msg, s32 arg2)
{
    return func_80800020_chlavaarchgrill3switches(arg0, msg, arg2, EVENT_63_ARCH_GRILL_SWITCH_1_ON, EVENT_64_ARCH_GRILL_SWITCH_1_OFF);
}

ActorData* chlavaarchgrill3switches_entrypoint_0(void)
{
    return &D_808001F0_chlavaarchgrill3switches;
}

void func_80800124_chlavaarchgrill3switches(Actor* arg0)
{
    func_80800000_chlavaarchgrill3switches(arg0, FLAG3_A1E_HFP_ARCH_GRILL_KAZOOIE_SWITCH_PRESSED);
    _chswitch_entrypoint_8(arg0, 0x400);
}

s32 func_80800154_chlavaarchgrill3switches(Actor* arg0, s32 msg, s32 arg2)
{
    return func_80800020_chlavaarchgrill3switches(arg0, msg, arg2, EVENT_61_ARCH_GRILL_SWITCH_2_ON, EVENT_62_ARCH_GRILL_SWITCH_2_OFF);
}

ActorData* chlavaarchgrill3switches_entrypoint_1(void)
{
    return &D_80800238_chlavaarchgrill3switches;
}

void func_80800188_chlavaarchgrill3switches(Actor* arg0)
{
    func_80800000_chlavaarchgrill3switches(arg0, FLAG3_A1F_HFP_ARCH_GRILL_BANJO_SWITCH_2_PRESSED);
    _chswitch_entrypoint_8(arg0, 0x200);
}

s32 func_808001B8_chlavaarchgrill3switches(Actor* arg0, s32 msg, s32 arg2)
{
    return func_80800020_chlavaarchgrill3switches(arg0, msg, arg2, EVENT_5D_ARCH_GRILL_SWITCH_3_ON, EVENT_5E_ARCH_GRILL_SWITCH_3_OFF);
}

ActorData* chlavaarchgrill3switches_entrypoint_2(void)
{
    return &D_80800280_chlavaarchgrill3switches;
}
