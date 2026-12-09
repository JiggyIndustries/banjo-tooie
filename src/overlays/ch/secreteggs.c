#include "ch/secreteggs.h"

void func_80800118_chsecreteggs(Actor* arg0);
void func_808000C0_chsecreteggs(Actor* arg0);
s32 func_80800328_chsecreteggs(Actor* arg0, s32 arg1, s32 arg2);

ActorAnimation D_80800490_chsecreteggs[3] = {{0.0f, 0, 0}, {5.5f, ASSET_1D4_ANIM_EGG_IDLE, 9}, {1.5f, ASSET_1D5_ANIM_EGG_HATCH, 74}};
s16 D_808004A8_chsecreteggs[34] = {
    27, -800, -600, 45, 450, 650, 13, 60, 22, 4098, 39, 0, 300, 0, 600, 34, 76, 76, 0, 179, 21, 12,
    217, 43, 1024, 1280, 4, 179, 7, 4, 49, -150, -150, 0
};

void func_80800000_chsecreteggs(Actor* arg0)
{
    Emitter *temp_v0;

    temp_v0 = func_800B53A4(0x14);
    func_800BABB8(temp_v0, arg0->position, arg0->position, 1.0f, D_808004A8_chsecreteggs);
    switch (arg0->unk0->unk14)
    {
    case ASSET_974_MODEL_PINK_EGG:
        func_800BA3FC(temp_v0, ASSET_9DF_SPRITE_PURPLE_SPARKLE);
        break;
    case ASSET_975_MODEL_BLUE_EGG:
        func_800BA3FC(temp_v0, ASSET_9E0_SPRITE_BLUE_SPARKLE);
        break;
    case ASSET_976_MODEL_YELLOW_EGG:
        func_800BA3FC(temp_v0, ASSET_9E2_SPRITE_GOLD_SPARKLE);
        break;
    }
    func_800BA22C(temp_v0, 0x14);
}

void func_808000C0_chsecreteggs(Actor* arg0)
{
    if (arg0->unk7A_5)
    {
        if (flag_getValue(FLAG_3E7_SNS_YELLOW_EGG_HATCHED) != 0)
        {
            actorMarker_mark_delete(arg0->unk0);
            return;
        }
        actor_disableCollision(arg0);
    }
}

void func_80800118_chsecreteggs(Actor* arg0) 
{
    switch (arg0->unk70_10)
    {
    case 1:
    {
        f32 sp3C[5] = {0.0f, 0.08f, 0.38f, 0.45f, -1.0f};
        f32 sp30[3] = {0.78f, 0.84f, -1.0f};
        if (func_80101E4C(arg0, sp3C) != 0)
        {
            sfx_playFadeShorthand(0xF2EFA000 + SFX_53F_SECRET_EGG_IDLE, arg0->position, 0x04B000FA);
        }
        else if (func_80101E4C(arg0, sp30) != 0)
        {
            sfx_playFadeShorthand(0xBFCFA000 + SFX_53D_SECRET_EGG_BOUNCE, arg0->position, 0x04B000FA);
        }
        if (arg0->unk7A_5)
        {
            s32 temp_v0 = _marker_getCharacterOnTop(arg0->unk0);
            if (temp_v0 != -1)
            {
                func_800F7BC8(temp_v0, 0x53, arg0->unk0);
                return;
            }
        }
    }
    return;
    case 2:
        if (func_80101E14(arg0, 0.32f) != 0)
        {
            sfx_playFadeShorthand(0x7FFF4000 + SFX_561_EGG_HATCH, arg0->position, 0x04B000FA);
        }
        if (func_80101E14(arg0, 0.4f) != 0)
        {
            func_80800000_chsecreteggs(arg0);
            if (arg0->unk7A_5)
            {
                func_800F7700(character_getActiveIndex(), 9, arg0->position);
                return;
            }
        }
        else if (func_80101DDC(arg0) != 0)
        {
            if ((arg0->unk7A_5) && (flag_getValue(FLAG_3E7_SNS_YELLOW_EGG_HATCHED) == 0))
            {
                flag_setValueTrue(FLAG_3E7_SNS_YELLOW_EGG_HATCHED);

                event_sendToActorsOfType(PROP_514_HEGGY, EVENT_18_HATCH, arg0->unk7A_5 ? 1 : 0);
            }
            _subaddiefade_entrypoint_3(arg0);
        }
        break;
    }
}

ActorData D_8080050C_chsecreteggs = {MARKER_158_GENERIC, PROP_517_SECRET_EGGS, ASSET_976_MODEL_YELLOW_EGG, 1, D_80800490_chsecreteggs, func_80800118_chsecreteggs, func_80105834,
    actor_drawWithPreDrawEvent, 0x7D0, 0, 1.0f, 0, 0, {{0, 2056}}, NULL, func_80108ED0, 0, 0,
    func_808000C0_chsecreteggs, actor_new, {{-32768, 1026}}, func_80800328_chsecreteggs,
    NULL};

s32 func_80800328_chsecreteggs(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 var_a1;

    switch (arg1)
    {
        case EVENT_18_HATCH:
            if (arg0->unk70_10 != 2)
            {
                func_80102424(arg0, 2);
            }
            return 1;
        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(arg0);
            switch (D_80800490_chsecreteggs[arg0->unk70_10].anim_index)
            {
            case ASSET_1D4_ANIM_EGG_IDLE:
                modelRender_setAppendageVisibility(1, 1);
                break;
            case ASSET_1D5_ANIM_EGG_HATCH:
                modelRender_setAppendageVisibility(1, 2);
                break;
            }
            return 1;
        case EVENT_3E_ACTOR_TOUCHED:
            var_a1 = 0;
            if (arg0->unk0->unk14 != ASSET_974_MODEL_PINK_EGG)
            {
                if (arg0->unk0->unk14 == ASSET_975_MODEL_BLUE_EGG)
                {
                    flag_setValueTrue(FLAG_3E3_SNS_BLUE_EGG_ACQUIRED);
                    var_a1 = ASSET_1551_DIALOG_JAMJARS_SNS_BLUE_EGG_MEET;
                }
            }
            else
            {
                flag_setValueTrue(FLAG_3E5_SNS_PINK_EGG_ACQUIRED);
                var_a1 = ASSET_1552_DIALOG_JAMJARS_SNS_PINK_EGG_MEET;
            }
            if (var_a1 != 0)
            {
                _subaddiedialog_entrypoint_11(arg0->unk0, var_a1, 4, arg0->position, ZOOMBOX_SPRITE_6F_JAMJARS);
            }
            inventory_incrementValue(ITEM_52_SNS_EGG);
            func_80800000_chsecreteggs(arg0);
            func_800FC660(0xE);
            actorMarker_mark_delete(arg0->unk0);
            return 1;
        default:
            return 0;
    }
}

ActorData* chsecreteggs_entrypoint_0(void)
{
    return &D_8080050C_chsecreteggs;
}
