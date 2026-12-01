#include "ch/inflatablebossdoor.h"

extern void _chdoor_update(Actor *);
extern s32 _chdoor_eventHandler(Actor *, s32, s32);

void func_8080000C_chinflatablebossdoor(Actor* arg0);

ActorData D_80800140_chinflatablebossdoor = {MARKER_0AC_DOOR, PROP_46E_MR_PATCH_DOOR, ASSET_943_MODEL_WW_MR_PATCH_DOOR, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, FLAG_09C_WW_MR_PATCH_DEFEATED, 0, {{0, 3072}}, NULL, NULL, 0, 0, func_8080000C_chinflatablebossdoor,
    actor_new, {{-32760, 11266}}, _chdoor_eventHandler, NULL};

ActorData* chinflatablebossdoor_entrypoint_0(void)
{
    return &D_80800140_chinflatablebossdoor;
}

void func_8080000C_chinflatablebossdoor(Actor* arg0)
{
    s32 sp34;
    s32 sp30;
    s32 sp2C;

    sp34 = flag_getValue(FLAG_17F_HAS_ENTERED_MR_PATCH_FIGHT);
    sp30 = character_includedInTransformMask(character_getActiveIndex(), ALLOW_BK);
    sp2C = game_isReplayMinigame();
    if (_glcutDll_entrypoint_20() != 0)
    {
        func_80101FDC(arg0, 1U);
    }
    else if ((sp34 == 0) && (sp2C != 0))
    {
        func_80101FDC(arg0, 4U);
    }
    else if ((sp34 != 0) && (sp30 != 0))
    {
        func_80101FDC(arg0, 1U);
    }
    func_80102FDC(arg0, arg0->scale * 1.4f);
    func_8010A800(arg0, 0);
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 600.0f, 0x822, 0x9C) != 0)
    {
        _chdoormake_entrypoint_5(arg0, 4.0f);
        _chdoormake_entrypoint_6(arg0, 0.8f);
    }
}
