#include "ch/inflatablebossdoor.h"

extern void _chdoor_entrypoint_0();
extern void _chdoor_entrypoint_1();

void func_8080000C_chinflatablebossdoor(Actor* arg0);

ActorData D_80800140_chinflatablebossdoor = {172, 1134, 0x943, 1, NULL, _chdoor_entrypoint_0, func_80105834, func_80101870, 0,
    0, 0.0f, 0x9C, 0, {{0, 3072}}, NULL, NULL, 0, 0, func_8080000C_chinflatablebossdoor,
    func_80107C2C, {{-32760, 11266}}, _chdoor_entrypoint_1, 0, 0};

ActorData* chinflatablebossdoor_entrypoint_0(void)
{
    return &D_80800140_chinflatablebossdoor;
}

void func_8080000C_chinflatablebossdoor(Actor* arg0)
{
    s32 sp34;
    s32 sp30;
    s32 sp2C;

    sp34 = flag_getValue(FLAG_17F_RETRY_BOSS_MR_PATCH);
    sp30 = character_includedInTransformMask(character_getActiveIndex(), ALLOW_BK);
    sp2C = func_800D395C();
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
