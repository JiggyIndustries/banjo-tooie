#include "ch/mole.h"

void func_80800090_chmole_factory(Actor* a0);
void func_80800024_chmole_factory(Actor* a0);
s32 func_80800000_chmole_factory(Actor* a0, s32 a1, s32 a2);

MoveData D_808000C0_chmole_factory[3] = {{1, ASSET_D9E_DIALOG_JAMJARS_CLAW_CLAMBER_BOOTS_NOT_ENOUGH_NOTES, ASSET_D9C_DIALOG_JAMJARS_CLAW_CLAMBER_BOOTS_LEARN, ASSET_D9D_DIALOG_JAMJARS_CLAW_CLAMBER_BOOTS_REFRESHER, 37, 0xFF, 0x1F9, 0x16, 0}, {0x200, ASSET_DA1_DIALOG_JAMJARS_SNOOZE_PACK_NOT_ENOUGH_NOTES, ASSET_D9F_DIALOG_JAMJARS_SNOOZE_PACK_LEARN, ASSET_DA0_DIALOG_JAMJARS_SNOOZE_PACK_REFRESHER, 35,
    0xFF, 0x20D, 0x17, 0}, {0x400, ASSET_DA4_DIALOG_JAMJARS_LEG_SPRING_NOT_ENOUGH_NOTES, ASSET_DA2_DIALOG_JAMJARS_LEG_SPRING_LEARN, ASSET_DA3_DIALOG_JAMJARS_LEG_SPRING_REFRESHER, 36, 0xFF, 0x221, 0x18, 0}};
ActorData D_808000F0_chmole_factory = {MARKER_2EA_MOLE, PROP_185_GI_JAMJARS, 0, 1, NULL, func_80800090_chmole_factory, NULL, func_8010A730, 0x1F4,
    0, 0.0f, 0, 0, {{8, 4}}, NULL, NULL, 0, 0, func_80800024_chmole_factory, actor_new,
    {{-32768, 8706}}, func_80800000_chmole_factory, NULL};

s32 func_80800000_chmole_factory(Actor* a0, s32 a1, s32 a2)
{
	return _sumole_eventHandler(a0, a1, a2, D_808000C0_chmole_factory);
}

void func_80800024_chmole_factory(Actor* a0)
{
	_sumole_entrypoint_0(a0, 0);
	a0->unk74_7 = a0->unk74_7 - 0x32;
	a0->unk54 = a0->unk74_7;
}

void func_80800090_chmole_factory(Actor* a0)
{
	_sumole_entrypoint_4(a0, D_808000C0_chmole_factory);
}

ActorData* chmole_factory_entrypoint_0(void)
{
	return &D_808000F0_chmole_factory;
}

