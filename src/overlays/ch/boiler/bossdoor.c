#include "ch/boiler/bossdoor.h"

extern void _chdoor_update(Actor *);
extern s32 _chdoor_eventHandler(Actor *, s32, s32);

void func_8080000C_chboilerbossdoor(Actor* arg0);

ActorData D_808000F0_chboilerbossdoor = {MARKER_0AC_DOOR, PROP_46D_OLD_KING_COAL_DOOR, ASSET_77B_MODEL_GGM_OLD_KING_COAL_DOOR, 4, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, FLAG_086_GGM_OLD_KING_COAL_DEFEATED, 0, {{0, 1024}}, NULL, NULL, 0, 0, func_8080000C_chboilerbossdoor,
    actor_new, {{-32760, 11266}}, _chdoor_eventHandler, NULL};

ActorData* chboilerbossdoor_entrypoint_0(void)
{
    return &D_808000F0_chboilerbossdoor;
}

void func_8080000C_chboilerbossdoor(Actor* arg0)
{
    s32 pad;
    s32 var_v1;

    var_v1 = flag_getValue(FLAG_179_HAS_ENTERED_OLD_KING_COAL_FIGHT) != 0;
    if (var_v1 == 0)
    {
        var_v1 = _glcutDll_entrypoint_20() != 0;
    }
    if (var_v1 != 0)
    {
        func_80101FDC(arg0, 1U);
    }
    func_80102FDC(arg0, arg0->scale * 1.1f);
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 400.0f, 0x802, -1) != 0)
    {
        _chdoormake_entrypoint_5(arg0, 4.0f);
        _chdoormake_entrypoint_8(arg0, 0xCU);
    }
    if (var_v1 == 0)
    {
        event_sendToActor(arg0, EVENT_08_DEACTIVATE, 0);
    }
}