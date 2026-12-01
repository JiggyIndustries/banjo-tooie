#include "ch/factory/liftdoor.h"
#include "ch/switch.h"

extern void _chdoor_update(Actor *);
extern s32 _chdoor_eventHandler(Actor *, s32, s32);
extern void _bsbtrot_entrypoint_10(PlayerState *);

void func_80800018_chfactoryliftdoor(Actor* arg0);
void func_8080008C_chfactoryliftdoor(Actor* arg0);
s32 func_808000F0_chfactoryliftdoor(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800140_chfactoryliftdoor = {MARKER_0AC_DOOR, PROP_3B8_GI_LIFT_DOOR, ASSET_748_MODEL_GI_LIFT_DOOR, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{16384, 2048}}, NULL, NULL, 0, 0, func_80800018_chfactoryliftdoor,
    actor_new, {{-32760, 11346}}, _chdoor_eventHandler, NULL};
ActorData D_80800188_chfactoryliftdoor = {
    MARKER_0A9_GI_LIFT_DOOR_SWITCH, PROP_3B9_GI_LIFT_DOOR_SWITCH, ASSET_749_MODEL_SWITCH_UNKNOWN, 1, D_8011A298, _chswitch_entrypoint_13, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, _chswitch_entrypoint_0, 0, 0,
    func_8080008C_chfactoryliftdoor, actor_new, {{-32760, 11280}},
    func_808000F0_chfactoryliftdoor, NULL
};

ActorData* chfactoryliftdoor_entrypoint_0(void)
{
    return &D_80800140_chfactoryliftdoor;
}
ActorData* chfactoryliftdoor_entrypoint_1(void)
{
    return &D_80800188_chfactoryliftdoor;
}

void func_80800018_chfactoryliftdoor(Actor* arg0)
{
    s32 flag;

    flag = arg0->unk74_7 - 0x32 + FLAG_03E_GI_FLOOR_2_LIFT_DOOR_OPEN;
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 300.0f, 1, flag)) {
        _chdoormake_entrypoint_5(arg0, 1.5f);
        _chdoormake_entrypoint_8(arg0, 4);
    }
    func_8010A800(arg0, 0);
}

void func_8080008C_chfactoryliftdoor(Actor* arg0)
{
    s32 flag;

    flag = arg0->unk74_7 - 0x32 + FLAG_03E_GI_FLOOR_2_LIFT_DOOR_OPEN;
    _chswitch_entrypoint_14(arg0, flag);
    func_80109EEC(arg0, 0x40);
    func_80105010(arg0);
    if (flag_getValue(flag)) {
        actor_disableCollision(arg0);
    }
}

s32 func_808000F0_chfactoryliftdoor(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_07_ACTIVATE:
            event_sendToActorsOfType(PROP_3B8_GI_LIFT_DOOR, msg, 0);
            actor_disableCollision(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}
