#include "ch/platuegrill.h"

extern void _chdoor_update(Actor *);
extern s32 _chdoor_eventHandler(Actor *, s32, s32);

void func_80800000_chplatuegrill(Actor* arg0);
void func_808000DC_chplatuegrill(Actor* arg0);
void func_808000A0_chplatuegrill(Actor* arg0);
s32 func_80800148_chplatuegrill(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808001D0_chplatuegrill = {MARKER_158_GENERIC, PROP_518_IOH_PLATEAU_GRILL, ASSET_96A_MODEL_IOH_PLATEAU_GRILL, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0x1F40, 0.0f, FLAG_3EA_IOH_PLATEAU_GRILL_OPEN, 0, {{0, 3072}}, NULL, func_80108ED0, 0, 0, func_80800000_chplatuegrill,
    actor_new, {{-32768, 9218}}, _chdoor_eventHandler, NULL};
ActorAnimation D_80800218_chplatuegrill[4] = {{0.0f, 0, 0}, {0.4f, ASSET_8E_ANIM_SWITCH_PRESS, 68}, {0.4f, ASSET_8E_ANIM_SWITCH_PRESS, 2}, {0.01f, ASSET_8E_ANIM_SWITCH_PRESS, 2}};
ActorData D_80800238_chplatuegrill = {MARKER_111_FIRE_EGG_SWITCH, PROP_519_FIRE_EGG_SWITCH, ASSET_99B_MODEL_FIRE_EGG_SWITCH, 1, D_80800218_chplatuegrill, func_808000DC_chplatuegrill, func_80105834,
    actor_draw, 0, 0x1388, 0.0f, 0, 0, {{0, 2088}}, NULL, func_80108ED0, 0, 0,
    func_808000A0_chplatuegrill, actor_new, {{-32766, 9216}}, func_80800148_chplatuegrill,
    NULL};

void func_80800000_chplatuegrill(Actor* arg0)
{
    _chdoormake_entrypoint_3(arg0, arg0->rotation[1], 90.0f, func_80103EF4(arg0) * 1.1f, 1, FLAG_3EA_IOH_PLATEAU_GRILL_OPEN);
    _chdoormake_entrypoint_5(arg0, 2.0f);
    _chdoormake_entrypoint_6(arg0, 4.0f);
    _chdoormake_entrypoint_8(arg0, 2);
    _chdoormake_entrypoint_9(arg0, 0, 0x10, 0x10);
}

ActorData* chplatuegrill_entrypoint_0(void)
{
    return &D_808001D0_chplatuegrill;
}

void func_808000A0_chplatuegrill(Actor* arg0)
{
    if (flag_getValue(FLAG_3EA_IOH_PLATEAU_GRILL_OPEN)) {
        arg0->unk58 = 0.0f;
        func_80102424(arg0, 2);
    }
}

void func_808000DC_chplatuegrill(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 3:
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 2);
                event_sendToActorsOfType(PROP_518_IOH_PLATEAU_GRILL, EVENT_07_ACTIVATE, 0);
            }
            break;

        case 2:
            func_80103110(arg0, 0);
            break;
    }
}

s32 func_80800148_chplatuegrill(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_40_ACTOR_KILLED) {
        if (arg0->unk70_10 == 1) {
            func_80103110(arg0, 1);
            func_80102424(arg0, 3);
            func_800FC660(0xE);
        }
        return TRUE;
    }
    return FALSE;
}

ActorData* chplatuegrill_entrypoint_1(void)
{
    return &D_80800238_chplatuegrill;
}
