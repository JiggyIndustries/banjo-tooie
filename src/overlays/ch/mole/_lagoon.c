#include "ch/mole.h"

s32 func_80800000_chmole_lagoon(Actor*, s32, s32);
void func_80800024_chmole_lagoon(Actor*);
void func_80800090_chmole_lagoon(Actor*);

MoveData D_808000C0_chmole_lagoon[] = 
{
{ALLOW_BK,ASSET_D85_DIALOG_JAMJARS_TALON_TORPEDO_NOT_ENOUGH_NOTES,ASSET_D83_DIALOG_JAMJARS_TALON_TORPEDO_LEARN,ASSET_D84_DIALOG_JAMJARS_TALON_TORPEDO_REFRESHER,ABILITY_1E_TALON_TORPEDO,0xFF,290,0x11,0x3},
{ALLOW_BK,ASSET_D88_DIALOG_JAMJARS_SUB_AQUA_EGG_AIM_NOT_ENOUGH_NOTES,ASSET_D86_DIALOG_JAMJARS_SUB_AQUA_EGG_AIM_LEARN,ASSET_D87_DIALOG_JAMJARS_SUB_AQUA_EGG_AIM_REFRESHER,ABILITY_1F_SUB_AQUA_EGG_AIM,0xFF,275,0x12,0x0},
{ALLOW_KAZOOIE,ASSET_D8B_DIALOG_JAMJARS_WING_WHACK_NOT_ENOUGH_NOTES,ASSET_D89_DIALOG_JAMJARS_WING_WHACK_LEARN,ASSET_D8A_DIALOG_JAMJARS_WING_WHACK_REFRESHER,ABILITY_1D_WING_WHACK,0xFF,265,0x13,0x0}
};
ActorData D_808000F0_chmole_lagoon =
{
	/*0x0*/ MARKER_2EA_MOLE,
	/*0x2*/ PROP_315_JRL_JAMJARS,
	/*0x4*/ 0x0000,
	/*0x6*/ 0x0001,
	/*0x8*/ 0x00000000,
	/*0xC*/ func_80800090_chmole_lagoon,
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
	/*0x34*/ func_80800024_chmole_lagoon,
	/*0x38*/ actor_new,
	/*0x3C*/ 0x8000,
	/*0x3E*/ 0x2202,
	/*0x40*/ func_80800000_chmole_lagoon,
	/*0x44*/ NULL
};
s32 func_80800000_chmole_lagoon(Actor* a0, s32 a1, s32 a2)
{
	return _sumole_eventHandler(a0, a1, a2, D_808000C0_chmole_lagoon);
}

void func_80800024_chmole_lagoon(Actor* a0)
{
	_sumole_entrypoint_0(a0, 0);
	a0->unk74_7 = a0->unk74_7 - 0x32;
	a0->unk54 = a0->unk74_7;
}

void func_80800090_chmole_lagoon(Actor* a0)
{
	_sumole_entrypoint_4(a0, D_808000C0_chmole_lagoon);
}

ActorData* chmole_lagoon_entrypoint_0(void)
{
	return &D_808000F0_chmole_lagoon;
}

