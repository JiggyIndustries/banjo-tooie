#include "ch/lagoonentrygate.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ f32 unk1C;
} LagoonEntrygateData;

#define LAGOONENTRYGATE_DATA(a) ((LagoonEntrygateData *) (a)->actorData)

void chlagoonentrygate_update(Actor* arg0);
void func_80800000_chlagoonentrygate(Actor* arg0);

ActorData D_80800150_chlagoonentrygate = {MARKER_0AC_DOOR, PROP_392_JRL_ENTRY_GATE, ASSET_96E_MODEL_IOH_JRL_GATE_ENTRANCE, 1, NULL, chlagoonentrygate_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 3072}}, NULL, NULL, 0, 0, func_80800000_chlagoonentrygate,
    actor_new, {{-32768, 9218}}, _chdoor_eventHandler, NULL};

void func_80800000_chlagoonentrygate(Actor* arg0)
{
    s32 var_a3;

    if (_sujiggy_entrypoint_20(3) != 0)
    {
        flag_setValueTrue(FLAG_395_JRL_OPEN);
    }
    if ((cheat_isActive(0xB) != 0) && (_glcutDll_entrypoint_19(0x7D) == 0))
    {
        var_a3 = -1;
        func_80101FDC(arg0, 4);
    }
    else
    {
        var_a3 = FLAG_395_JRL_OPEN;
    }
    _chdoormake_entrypoint_0(arg0, -150.0f, 0, var_a3);
    _chdoormake_entrypoint_5(arg0, 0.0f);
}

// func_8080008C_chlagoonentrygate
void chlagoonentrygate_update(Actor* arg0)
{
    if (arg0->unk70_10 == 3)
    {
        if (!arg0->unk64_20)
        {
            func_800C3F48(0x66509800 + SFX_56D_DOOR_OPEN);
            LAGOONENTRYGATE_DATA(arg0)->unk1C = 1.5f;
            arg0->unk64_20 = TRUE;
        }
        else if (timer_reachedZero_dupe(&LAGOONENTRYGATE_DATA(arg0)->unk1C))
        {
            func_800C3F48(0x66509800 + SFX_4A1_GRIMLET_SQUEAK);
            LAGOONENTRYGATE_DATA(arg0)->unk1C = 1.0f;
        }
    }
    _chdoor_update(arg0);
}

ActorData* chlagoonentrygate_entrypoint_0(void)
{
    return &D_80800150_chlagoonentrygate;
}
