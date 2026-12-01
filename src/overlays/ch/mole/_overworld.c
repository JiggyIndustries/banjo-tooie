#include "ch/mole.h"

void func_80800160_chmole_overworld(Actor* arg0);
void func_808000F4_chmole_overworld(Actor* arg0);
s32 func_80800000_chmole_overworld(Actor* arg0, s32 eventId, s32 arg2);

MoveData D_80800190_chmole_overworld[5] = {
    {1, ASSET_DB8_DIALOG_JAMJARS_FIRE_EGGS_NOT_ENOUGH_NOTES, ASSET_DAB_DIALOG_JAMJARS_FIRE_EGGS_LEARN, ASSET_DAC_DIALOG_JAMJARS_FIRE_EGGS_REFRESHER, 44, 255, 45, 1, 0},
    {1, ASSET_DB9_DIALOG_JAMJARS_GRENADE_EGGS_NOT_ENOUGH_NOTES, ASSET_DAD_DIALOG_JAMJARS_GRENADE_EGGS_LEARN, ASSET_DAE_DIALOG_JAMJARS_GRENADE_EGGS_REFRESHER, 45, 255, 110, 2, 0},
    {1, ASSET_DBA_DIALOG_JAMJARS_CLOCKWORK_KAZOOIE_EGGS_NOT_ENOUGH_NOTES, ASSET_DAF_DIALOG_JAMJARS_CLOCKWORK_KAZOOIE_EGGS_LEARN, ASSET_DB0_DIALOG_JAMJARS_CLOCKWORK_KAZOOIE_EGGS_REFRESHER, 46, 255, 315, 3, 0},
    {1, ASSET_DBB_DIALOG_JAMJARS_ICE_EGGS_NOT_ENOUGH_NOTES, ASSET_DB1_DIALOG_JAMJARS_ICE_EGGS_LEARN, ASSET_DB2_DIALOG_JAMJARS_ICE_EGGS_REFRESHER, 47, 255, 200, 4, 0},
    {1, 0, ASSET_D4B_DIALOG_JAMJARS_EGG_SELECT_LEARN, 0, 24, 255, 85, 11, 0},
};
s32 D_808001E0_chmole_overworld[4] = {ITEM_41_FIRE_EGGS, ITEM_43_GRENADE_EGGS, ITEM_44_CLOCKWORK_KAZOOIE_EGGS, ITEM_42_ICE_EGGS};
ActorData D_808001F0_chmole_overworld = {MARKER_2EA_MOLE, PROP_311_IOH_JAMJARS, 0, 1, NULL, func_80800160_chmole_overworld, NULL, func_8010A730, 0x1F4,
    0, 0.0f, 0, 0, {{8, 4}}, NULL, NULL, 0, 0, func_808000F4_chmole_overworld, actor_new,
    {{-32768, 8706}}, func_80800000_chmole_overworld, NULL};

s32 func_80800000_chmole_overworld(Actor* arg0, s32 eventId, s32 arg2)
{
    switch (eventId)
    {
    case EVENT_2F_ACTOR_DIALOG_EVENT:
    {
        if (((s16*)&arg2)[1] == 3)
        {
            inventory_addValue(D_808001E0_chmole_overworld[(s32)arg0->unk54], inventory_getMaxCount(D_808001E0_chmole_overworld[(s32)arg0->unk54]) - inventory_getValue(D_808001E0_chmole_overworld[(s32)arg0->unk54]));
            break;
        }
        return _sumole_eventHandler(arg0, eventId, arg2, D_80800190_chmole_overworld);
    }
    default:
        return _sumole_eventHandler(arg0, eventId, arg2, D_80800190_chmole_overworld);
    }
    return 1;
}

void func_808000F4_chmole_overworld(Actor* arg0) 
{
    _sumole_entrypoint_0(arg0, 0);
    arg0->unk74_7 = arg0->unk74_7 - 0x32;
    arg0->unk54 = arg0->unk74_7;
}

void func_80800160_chmole_overworld(Actor* arg0) {
    _sumole_entrypoint_4(arg0, D_80800190_chmole_overworld);
}

ActorData* chmole_overworld_entrypoint_0(void)
{
    return &D_808001F0_chmole_overworld;
}
