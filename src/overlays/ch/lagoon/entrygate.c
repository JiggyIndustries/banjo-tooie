#include "ch/lagoonentrygate.h"

void func_8080008C_chlagoonentrygate(Actor* arg0);
void func_80800000_chlagoonentrygate(Actor* arg0);

ActorData D_80800150_chlagoonentrygate = {172, 914, 0x96E, 1, NULL, func_8080008C_chlagoonentrygate, func_80105834, func_80101870,
    0, 0, 0.0f, 0, 0, {{0, 3072}}, NULL, NULL, 0, 0, func_80800000_chlagoonentrygate,
    func_80107C2C, {{-32768, 9218}}, _chdoor_entrypoint_1, NULL};

void func_80800000_chlagoonentrygate(Actor* arg0)
{
    s32 var_a3;

    if (_sujiggy_entrypoint_20(3) != 0)
    {
        flag_setValueTrue(FLAG_395_PROGRESS_OPENED_WORLD_JRL);
    }
    if ((cheat_isActive(0xB) != 0) && (_glcutDll_entrypoint_19(0x7D) == 0))
    {
        var_a3 = -1;
        func_80101FDC(arg0, 4);
    }
    else
    {
        var_a3 = FLAG_395_PROGRESS_OPENED_WORLD_JRL;
    }
    _chdoormake_entrypoint_0(arg0, -150.0f, 0, var_a3);
    _chdoormake_entrypoint_5(arg0, 0.0f);
}

void func_8080008C_chlagoonentrygate(Actor* arg0)
{
    if (arg0->unk70_10 == 3)
    {
        if (!arg0->unk64_20)
        {
            func_800C3F48(0x66509D6D);
            ((f32*)arg0->actorData)[7] = 1.5f;
            arg0->unk64_20 = TRUE;
        }
        else if (timer_reachedZero_dupe(&((f32*)arg0->actorData)[7]))
        {
            func_800C3F48(0x66509CA1);
            ((f32*)arg0->actorData)[7] = 1.0f;
        }
    }
    _chdoor_entrypoint_0(arg0);
}

ActorData* chlagoonentrygate_entrypoint_0()
{
    return &D_80800150_chlagoonentrygate;
}
