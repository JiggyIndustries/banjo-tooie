#include "ch/mole.h"

s32 chmole_cuckoo_eventHandler(Actor*, s32, s32);
void func_80800024_chmole_cuckoo(Actor*);
void chmole_cuckoo_update(Actor*);


MoveData D_808000C0_chmole_cuckoo[] =
{
	{ALLOW_BANJO,ASSET_DB5_DIALOG_JAMJARS_SACK_PACK_NOT_ENOUGH_NOTES,ASSET_DB3_DIALOG_JAMJARS_SACK_PACK_LEARN,ASSET_DB4_DIALOG_JAMJARS_SACK_PACK_REFRESHER,ABILITY_2A_SACK_PACK,0xFF,765,0x19,0x0}
};
ActorData D_808000D0_chmole_cuckoo = 
{
	/*0x0*/ MARKER_2EA_MOLE,
	/*0x2*/ PROP_376_CCL_JAMJARS,
	/*0x4*/ 0x0,
	/*0x6*/ 0x1,
	/*0x8*/ 0,
	/*0xC*/ chmole_cuckoo_update,
	/*0x10*/ 0,
	/*0x14*/ func_8010A730,
	/*0x18*/ 0x1F4,
	/*0x1A*/ 0,
	/*0x1C*/ 0,
	/*0x20*/ 0,
	/*0x22*/ 0,
	/*0x24*/ 0x8,
	/*0x26*/ 0x4,
	/*0x28*/ 0,
	/*0x2C*/ 0,
	/*0x30*/ 0,
	/*0x32*/ 0,
	/*0x34*/ func_80800024_chmole_cuckoo,
	/*0x38*/ actor_new,
	/*0x3C*/ 0x8000,
	/*0x3E*/ 0x2202,
	/*0x40*/ chmole_cuckoo_eventHandler,
	/*0x44*/ NULL
};

s32 chmole_cuckoo_eventHandler(Actor* a0, s32 a1,s32 a2)
{
	return _sumole_eventHandler(a0, a1, a2, D_808000C0_chmole_cuckoo);
}

void func_80800024_chmole_cuckoo(Actor* a0)
{
	_sumole_entrypoint_0(a0, 0);
	a0->unk74_7 = a0->unk74_7 - 0x32;
	a0->unk54 = a0->unk74_7;
}

void chmole_cuckoo_update(Actor* a0)
{
	_sumole_entrypoint_4(a0, D_808000C0_chmole_cuckoo);
}

ActorData* chmole_cuckoo_entrypoint_0(void)
{
	return &D_808000D0_chmole_cuckoo;
}

