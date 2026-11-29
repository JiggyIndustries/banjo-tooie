#include "ch/lava/archgrill3switches.h"
#include "ch/switch.h"

void func_808000C0_chlavaarchgrill3switches(Actor* arg0);
s32 func_808000F0_chlavaarchgrill3switches(Actor* arg0, s32 msg, s32 arg2);
void func_80800124_chlavaarchgrill3switches(Actor* arg0);
s32 func_80800154_chlavaarchgrill3switches(Actor* arg0, s32 msg, s32 arg2);
void func_80800188_chlavaarchgrill3switches(Actor* arg0);
s32 func_808001B8_chlavaarchgrill3switches(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808001F0_chlavaarchgrill3switches = {835, 1170, ASSET_7B8_MODEL_BANJO_SWITCH, 1, D_8011A220, _chswitch_update, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{16384, 2056}}, NULL, NULL, 0, 0, func_808000C0_chlavaarchgrill3switches,
    actor_new, {{-32760, 10258}}, func_808000F0_chlavaarchgrill3switches, NULL};
ActorData D_80800238_chlavaarchgrill3switches = {835, 1171, ASSET_7B9_MODEL_KAZOOIE_SWITCH, 1, D_8011A220, _chswitch_update, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{16384, 2056}}, NULL, NULL, 0, 0, func_80800124_chlavaarchgrill3switches,
    actor_new, {{-32760, 10258}}, func_80800154_chlavaarchgrill3switches, NULL};
ActorData D_80800280_chlavaarchgrill3switches = {835, 1172, ASSET_7B8_MODEL_BANJO_SWITCH, 1, D_8011A220, _chswitch_update, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{16384, 2056}}, NULL, NULL, 0, 0, func_80800188_chlavaarchgrill3switches,
    actor_new, {{-32760, 10258}}, func_808001B8_chlavaarchgrill3switches, NULL};

void func_80800000_chlavaarchgrill3switches(Actor* arg0, s32 flag)
{
    _chswitch_entrypoint_7(arg0, flag);
}

s32 func_80800020_chlavaarchgrill3switches(Actor* arg0, s32 msg, s32 arg2, s32 onMsg, s32 offMsg)
{
    switch (msg) {
        case 7:
            event_sendToActorsOfType(0x288, onMsg, 0);
            return _chswitch_entrypoint_10(arg0, msg, arg2);

        case 8:
            event_sendToActorsOfType(0x288, offMsg, 0);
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
    return func_80800020_chlavaarchgrill3switches(arg0, msg, arg2, 0x63, 0x64);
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
    return func_80800020_chlavaarchgrill3switches(arg0, msg, arg2, 0x61, 0x62);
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
    return func_80800020_chlavaarchgrill3switches(arg0, msg, arg2, 0x5D, 0x5E);
}

ActorData* chlavaarchgrill3switches_entrypoint_2(void)
{
    return &D_80800280_chlavaarchgrill3switches;
}
