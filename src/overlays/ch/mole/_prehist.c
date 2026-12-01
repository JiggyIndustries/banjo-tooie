#include "ch/mole.h"

s32 func_80800000_chmole_prehist(Actor*, s32, s32);
void func_80800024_chmole_prehist(Actor*);
void func_80800090_chmole_prehist(Actor*);

MoveData D_808000C0_chmole_prehist[] = 
{
	{ALLOW_BK,ASSET_D8F_DIALOG_JAMJARS_SPRINGY_STEP_SHOES_NOT_ENOUGH_NOTES,ASSET_D8D_DIALOG_JAMJARS_SPRINGY_STEP_SHOES_LEARN,ASSET_D8E_DIALOG_JAMJARS_SPRINGY_STEP_SHOES_REFRESHER,ABILITY_26_SPRINGY_STEP_SHOES,0xFF,390,0x8,0x0},
	{ALLOW_BANJO,ASSET_D92_DIALOG_JAMJARS_TAXI_PACK_NOT_ENOUGH_NOTES,ASSET_D90_DIALOG_JAMJARS_TAXI_PACK_LEARN,ASSET_D91_DIALOG_JAMJARS_TAXI_PACK_REFRESHER,ABILITY_27_TAXI_PACK,0xFF,405,0x09,0x0},
	{ALLOW_KAZOOIE,ASSET_D95_DIALOG_JAMJARS_HATCH_EGGS_NOT_ENOUGH_NOTES,ASSET_D93_DIALOG_JAMJARS_HATCH_EGGS_LEARN,ASSET_D94_DIALOG_JAMJARS_HATCH_EGGS_REFRESHER,ABILITY_28_HATCH_EGGS,0xFF,420,0xA,0x0}
};
ActorData D_808000F0_chmole_prehist =
{
	/*0x0*/ MARKER_2EA_MOLE,
	/*0x2*/ PROP_186_TDL_JAMJARS,
	/*0x4*/ 0x0000,
	/*0x6*/ 0x0001,
	/*0x8*/ 0x00000000,
	/*0xC*/ func_80800090_chmole_prehist,
	/*0x10*/ 0x00000000,
	/*0x14*/ func_8010A730,
	/*0x18*/ 0x01F4,
	/*0x1A*/ 0x0000,
	/*0x1C*/ 0x00000000,
	/*0x20*/ 0x0000,
	/*0x22*/ 0x0000,
	/*0x24*/ 0x0008,
	/*0x26*/ 0x0004,
	/*0x28*/ 0x00000000,
	/*0x2C*/ 0x00000000,
	/*0x30*/ 0x0000,
	/*0x32*/ 0x0000,
	/*0x34*/ func_80800024_chmole_prehist,
	/*0x38*/ actor_new,
	/*0x3C*/ 0x8000,
	/*0x3E*/ 0x2202,
	/*0x40*/ func_80800000_chmole_prehist,
	/*0x44*/ NULL
};

s32 func_80800000_chmole_prehist(Actor* a0, s32 a1, s32 a2)
{
	return _sumole_eventHandler(a0, a1, a2, D_808000C0_chmole_prehist);
}

void func_80800024_chmole_prehist(Actor* a0)
{
	_sumole_entrypoint_0(a0, 0);
	a0->unk74_7 = a0->unk74_7 - 0x32;
	a0->unk54 = a0->unk74_7;
}

void func_80800090_chmole_prehist(Actor* a0)
{
	_sumole_entrypoint_4(a0, D_808000C0_chmole_prehist);
}

ActorData* chmole_prehist_entrypoint_0(void)
{
	return &D_808000F0_chmole_prehist;
}

