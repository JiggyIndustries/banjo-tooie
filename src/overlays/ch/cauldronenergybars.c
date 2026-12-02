#include "ch/cauldronenergybars.h"

#define CAULDRONENERGYBARS_DATA(arg0) ((CauldronEnergyBarsData*)(arg0->actorData))

void func_808000B8_chcauldronenergybars(Actor* arg0);
void func_80800000_chcauldronenergybars(Actor* arg0);
s32 func_808001C4_chcauldronenergybars(Actor* arg0, s32 arg1, s32 arg2);

s16 D_808002C0_chcauldronenergybars[10] = {19, SFX_5B7_FORCE_FIELD_LOOP, 1, 200, 2000, 10, 358, 22, 32000, 0};
ActorData D_808002D4_chcauldronenergybars = {MARKER_331_ELECTRIC_BARRIER, PROP_48D_CK_ENERGY_BARS, ASSET_978_MODEL_CK_ENERGY_BARS, 1, NULL, func_808000B8_chcauldronenergybars, func_80105834, actor_draw,
    0x7D0, 0, 0.0f, 0, 0, {{0, 3072}}, NULL, func_80108ED0, 0, 0, func_80800000_chcauldronenergybars,
    actor_new, {{-32768, 9216}}, func_808001C4_chcauldronenergybars, NULL};

void func_80800000_chcauldronenergybars(Actor* arg0)
{
    s32 var_a1;
    s32 sp18;
    u8 var_a0;


    if (arg0->unk74_7 == 0x32)
    {
        var_a0 = 8;
        var_a1 = FLAG_39A_CK_OPEN;
        sp18 = 0x82;
    }
    else
    {
        var_a0 = 9;
        var_a1 = FLAG_39B_HAG_1_BATTLE_OPEN;
        sp18 = 0x83;
    }
    if (_sujiggy_entrypoint_20(var_a0) != 0)
    {
        flag_setValueTrue(var_a1);
    }
    if (flag_getValue(var_a1) != 0)
    {
        actor_mark_delete(arg0);
        return;
    }
    if ((cheat_isActive(0xB) != 0) && (_glcutDll_entrypoint_19(sp18) == 0))
    {
        actor_mark_delete(arg0);
    }
}

void func_808000B8_chcauldronenergybars(Actor* arg0)
{
    switch (arg0->unk70_10)
    {
    case 1:
        if (timer_reachedZero(&CAULDRONENERGYBARS_DATA(arg0)->unk10) != 0)
        {
            actor_enableCollision(arg0);
        }
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808002C0_chcauldronenergybars);
        return;
    case 2:
        if (timer_reachedZero_dupe(&arg0->unk58) != 0)
        {
            actor_mark_delete(arg0);
        }
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808002C0_chcauldronenergybars);
        _subaddieaudioloop_entrypoint_0(arg0, ml_map_f(arg0->unk58, CAULDRONENERGYBARS_DATA(arg0)->unk1C, 0.0f, 1.4f, 0.7f));
        arg0->alpha = (u8)(s32)ml_map_f(arg0->unk58, CAULDRONENERGYBARS_DATA(arg0)->unk1C, 0.0f, 255.0f, 0.0f);
        return;
    }
}

s32 func_808001C4_chcauldronenergybars(Actor* arg0, s32 arg1, s32 arg2)
{
    union {
        f32 f;
        s32 s;
        void* p;
    } temp;
    f32 sp30[3];
    s32 new_var[1];

    switch (arg1)
    {
    case EVENT_07_ACTIVATE:
        temp.f = arg2;
        CAULDRONENERGYBARS_DATA(arg0)->unk1C = temp.f;
        arg0->unk58 = temp.f;
        func_80101FDC(arg0, 2);
        _subaddieDll_entrypoint_4(arg0, 1);
        actor_disableCollision(arg0);
        flag_setValueTrue((arg0->unk74_7 == 0x32) ? (FLAG_39A_CK_OPEN) : (FLAG_39B_HAG_1_BATTLE_OPEN));
        return 1;

    case EVENT_3F_ACTOR_HIT:
        new_var[0] = *(s32*)&arg2;
        func_800EC75C((Unk80132ED0 *) new_var[0], sp30);
        _chelectricfence_entrypoint_1(arg0, sp30);
        CAULDRONENERGYBARS_DATA(arg0)->unk10 = 0.2f;
        actor_disableCollision(arg0);
        return 1;
    }

    return 0;
}

ActorData* chcauldronenergybars_entrypoint_0(void)
{
    return &D_808002D4_chcauldronenergybars;
}
