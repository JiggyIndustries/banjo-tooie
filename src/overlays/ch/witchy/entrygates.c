#include "ch/witchyentrygates.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ f32 timer;
} WitchyEntryGatesData;

#define ENTRYGATES_DATA(a) ((WitchyEntryGatesData*)(a)->actorData)

void func_808000B8_chwitchyentrygates(Actor* arg0);
void func_80800000_chwitchyentrygates(Actor* arg0);
s32 func_80800168_chwitchyentrygates(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808001F0_chwitchyentrygates = {MARKER_0AC_DOOR, PROP_489_WW_ENTRY_GATES, ASSET_96C_MODEL_IOH_WW_GATE_ENTRANCE_1, 1, NULL, func_808000B8_chwitchyentrygates, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{2, 3072}}, NULL, NULL, 0, 0, func_80800000_chwitchyentrygates,
    actor_new, {{-32760, 9218}}, func_80800168_chwitchyentrygates, NULL};

void func_80800000_chwitchyentrygates(Actor* arg0)
{
    f32 var_f0;
    s32 var_a3;
    if (_sujiggy_entrypoint_20(2U) != 0)
    {
        flag_setValueTrue(FLAG_394_WW_OPEN);
    }
    if ((cheat_isActive(0xB) != 0) && (_glcutDll_entrypoint_19(0x7CU) == 0))
    {
        var_a3 = -1;
        func_80101FDC(arg0, 4);
    }
    else
    {
        var_a3 = 0x394;
    }
    if (arg0->unk74_7 == 0x33)
    {
        var_f0 = 75.0f;
    }
    else
    {
        var_f0 = -75.0f;
    }
    _chdoormake_entrypoint_0(arg0, var_f0, 0, var_a3);
    _chdoormake_entrypoint_5(arg0, 0.0f);
}

void func_808000B8_chwitchyentrygates(Actor* arg0)
{
    if (arg0->unk70_10 == 3)
    {
        if (!arg0->unk64_20)
        {
            func_800C3F48(0x66509800 + SFX_56D_DOOR_OPEN);
            ENTRYGATES_DATA(arg0)->timer = 1.5f;
            arg0->unk64_20 = TRUE;
        }
        else if (timer_reachedZero_dupe(&ENTRYGATES_DATA(arg0)->timer))
        {
            func_800C3F48(0x66509800 + SFX_4A1_GRIMLET_SQUEAK);
            ENTRYGATES_DATA(arg0)->timer = 1.0f;
        }
    }
    _chdoor_update(arg0);
}

s32 func_80800168_chwitchyentrygates(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_95_ACTOR_SPAWNED)
    {
        func_80103140(arg0, (u16)((arg0->unk74_7 == 0x33) ? ASSET_96C_MODEL_IOH_WW_GATE_ENTRANCE_1 : ASSET_96D_MODEL_IOH_WW_GATE_ENTRANCE_2), arg0->unk0->unk16);
    }
    return _chdoor_eventHandler(arg0, msg, arg2);
}

ActorData* chwitchyentrygates_entrypoint_0(void) {
    return &D_808001F0_chwitchyentrygates;
}
