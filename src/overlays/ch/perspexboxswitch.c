#include "ch/perspexboxswitch.h"
#include "ch/switch.h"

void func_80800080_chperspexboxswitch(Actor* arg0);
s32 func_80800000_chperspexboxswitch(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808000D0_chperspexboxswitch = {MARKER_343_SWITCH, PROP_4C1_PERSPEX_BOX_SWITCH, ASSET_7B8_MODEL_BANJO_SWITCH, 1, D_8011A220, _chswitch_update, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{16384, 2056}}, NULL, _chswitch_entrypoint_2,
    0, 0, func_80800080_chperspexboxswitch, actor_new, {{-32760, 11282}}, func_80800000_chperspexboxswitch,
    NULL};

s32 func_80800000_chperspexboxswitch(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_07_ACTIVATE) {
        event_sendToActorsOfType(PROP_4C0_PERSPEX_BOX, EVENT_07_ACTIVATE, 0);
        _capod_entrypoint_13(arg0->unk0, NULL, 0xE, 0x10);
        return _chswitch_entrypoint_10(arg0, msg, arg2);
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}

void func_80800080_chperspexboxswitch(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0, FLAG_43A_GI_WASTE_DISPOSAL_BOX_BROKEN);
    _chswitch_entrypoint_8(arg0, 0x201);
    _chswitch_entrypoint_9(arg0);
    func_80104E78(arg0);
}

ActorData* chperspexboxswitch_entrypoint_0(void)
{
    return &D_808000D0_chperspexboxswitch;
}
