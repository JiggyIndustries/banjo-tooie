#include "ch/mine/grill2switches.h"
#include "ch/switch.h"

void func_80800094_chminegrill2switches(Actor* arg0);
s32 func_808000B8_chminegrill2switches(Actor* arg0, s32 msg, s32 arg2);
void func_808000EC_chminegrill2switches(Actor* arg0);
s32 func_80800110_chminegrill2switches(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800150_chminegrill2switches = {MARKER_343_SWITCH, PROP_49D_MINE_GRILL_BANJO_SWITCH, ASSET_7B8_MODEL_BANJO_SWITCH, 1, D_8011A220, _chswitch_update, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, _chswitch_entrypoint_2, 0,
    0, func_80800094_chminegrill2switches, actor_new, {{-32760, 11266}}, func_808000B8_chminegrill2switches,
    NULL};
ActorData D_80800198_chminegrill2switches = {MARKER_343_SWITCH, PROP_49E_MINE_GRILL_KAZOOIE_SWITCH, ASSET_7B9_MODEL_KAZOOIE_SWITCH, 1, D_8011A220, _chswitch_update, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, _chswitch_entrypoint_2, 0,
    0, func_808000EC_chminegrill2switches, actor_new, {{-32760, 11266}}, func_80800110_chminegrill2switches,
    NULL};

void func_80800000_chminegrill2switches(Actor* arg0, s32 flag, s32 arg2)
{
    _chswitch_entrypoint_7(arg0, flag);
    _chswitch_entrypoint_8(arg0, arg2);
}

s32 func_80800030_chminegrill2switches(Actor* arg0, s32 msg, s32 arg2, s32 onMsg, s32 offMsg)
{
    switch (msg) {
        case EVENT_07_ACTIVATE:
            event_sendToActorsOfType(PROP_4C2_MINE_GRILL_DOOR, onMsg, 0);
            return _chswitch_entrypoint_10(arg0, msg, arg2);
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}

void func_80800094_chminegrill2switches(Actor* arg0)
{
    func_80800000_chminegrill2switches(arg0, FLAG3_A26_GGM_GRILL_BANJO_SWITCH_PRESSED, 0x200);
}

s32 func_808000B8_chminegrill2switches(Actor* arg0, s32 msg, s32 arg2)
{
    return func_80800030_chminegrill2switches(arg0, msg, arg2, EVENT_7A_MINE_GRILL_SWITCH_1_ON, 0x79);
}

ActorData* chminegrill2switches_entrypoint_0(void)
{
    return &D_80800150_chminegrill2switches;
}

void func_808000EC_chminegrill2switches(Actor* arg0)
{
    func_80800000_chminegrill2switches(arg0, FLAG3_A28_GGM_GRILL_KAZOOIE_SWITCH_PRESSED, 0x400);
}

s32 func_80800110_chminegrill2switches(Actor* arg0, s32 msg, s32 arg2)
{
    return func_80800030_chminegrill2switches(arg0, msg, arg2, EVENT_7C_MINE_GRILL_SWITCH_2_ON, 0x7B);
}

ActorData* chminegrill2switches_entrypoint_1(void)
{
    return &D_80800198_chminegrill2switches;
}
