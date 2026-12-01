#include "ch/mole.h"


s32 func_80800000_chmole_witchy(Actor*, s32, s32);
void func_80800024_chmole_witchy(Actor*);
void func_80800090_chmole_witchy(Actor*);

MoveData D_808000C0_chmole_witchy[] = 
{
	{ALLOW_BK,ASSET_D63_DIALOG_JAMJARS_AIRBORNE_EGG_AIM_NOT_ENOUGH_NOTES,ASSET_D64_DIALOG_JAMJARS_AIRBORNE_EGG_AIM_LEARN,ASSET_D65_DIALOG_JAMJARS_AIRBORNE_EGG_AIM_REFRESHER,ABILITY_1B_AIRBORNE_EGG_AIM,0xFF,180,0x05,0x0},
	{ALLOW_BK,ASSET_D66_DIALOG_JAMJARS_SPLIT_UP_NOT_ENOUGH_NOTES,ASSET_D67_DIALOG_JAMJARS_SPLIT_UP_LEARN,ASSET_D68_DIALOG_JAMJARS_SPLIT_UP_REFRESHER,ABILITY_1C_SPLIT_UP,0xFF,160,0x06,0x0},
	{ALLOW_BANJO,ASSET_D69_DIALOG_JAMJARS_PACK_WHACK_NOT_ENOUGH_NOTES,ASSET_D6A_DIALOG_JAMJARS_PACK_WHACK_LEARN,ASSET_D6B_DIALOG_JAMJARS_PACK_WHACK_REFRESHER,ABILITY_29_PACK_WHACK,0xFF,170,0x7,0x0}
};
ActorData D_808000F0_chmole_witchy =
{
	/*0x0*/ MARKER_2EA_MOLE,
	/*0x2*/ PROP_182_WW_JAMJARS,
	/*0x4*/ 0x0000,
	/*0x6*/ 0x0001,
	/*0x8*/ 0x00000000,
	/*0xC*/ func_80800090_chmole_witchy,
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
	/*0x34*/ func_80800024_chmole_witchy,
	/*0x38*/ actor_new,
	/*0x3C*/ 0x8000,
	/*0x3E*/ 0x2202,
	/*0x40*/ func_80800000_chmole_witchy,
	/*0x44*/ NULL
};

s32 func_80800000_chmole_witchy(Actor* a0, s32 a1, s32 a2)
{
	return _sumole_eventHandler(a0, a1, a2, D_808000C0_chmole_witchy);
}

void func_80800024_chmole_witchy(Actor* a0)
{
	_sumole_entrypoint_0(a0, 0);
	a0->unk74_7 = a0->unk74_7 - 0x32;
	a0->unk54 = a0->unk74_7;
}

void func_80800090_chmole_witchy(Actor* a0)
{
	_sumole_entrypoint_4(a0, D_808000C0_chmole_witchy);
}

ActorData* chmole_witchy_entrypoint_0(void)
{
	return &D_808000F0_chmole_witchy;
}

