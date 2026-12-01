#include "ch/boggy/fish.h"

#define BOGGYFISH_DATA(arg0) ((BoggyFishActorData*)(arg0->actorData))

typedef struct {
	u16 pad0[0x12];
	u32 unk24;
} unkStructBoggyFish;

void func_8080018C_chboggyfish(Actor*);
s32 func_80800064_chboggyfish(Actor*, s32, s32);
void func_80800000_chboggyfish(Actor*, unkStructBoggyFish*);
ActorAnimation D_80800210_chboggyfish[2] = {{0.0f, 0, 0}, {1.2f, ASSET_444_ANIM_BOGGY_FISH_IDLE, 73}};
ActorData D_80800220_chboggyfish =
{
	/*0x0*/ MARKER_37A_BOGGY_FISH,
	/*0x2*/ PROP_4BA_BOGGY_FISH,
	/*0x4*/ ASSET_8FA_MODEL_BOGGY_FISH,
	/*0x6*/ 0x0001,
	/*0x8*/ D_80800210_chboggyfish,
	/*0xC*/ func_8080018C_chboggyfish,
	/*0x10*/ func_80105834,
	/*0x14*/ actor_drawWithPreDrawEvent,
	/*0x18*/ 0x0000,
	/*0x1A*/ 0x0000,
	/*0x1C*/ 0.0f,
	/*0x20*/ 0x0000,
	/*0x22*/ 0x0000,
	/*0x24*/ 0x0000,
	/*0x26*/ 0x0000,
	/*0x28*/ 0x00000000,
	/*0x2C*/ func_80108ED0,
	/*0x30*/ 0x0000,
	/*0x32*/ 0x0014,
	/*0x34*/ 0x00000000,
	/*0x38*/ actor_new,
	/*0x3C*/ 0x8040,
	/*0x3E*/ 0x5404,
	/*0x40*/ func_80800064_chboggyfish,
	/*0x44*/ NULL
};



void func_80800000_chboggyfish(Actor* arg0, unkStructBoggyFish* arg1)
{
	if ((arg1->unk24 >> 0x16) == 0)
	{
		character_incrementInventByProp(character_getActiveIndex(), PROP_4BA_BOGGY_FISH);
		inventory_incrementValue(ITEM_51_BOGGY_FISH);
		comusic_playTrack(0xEU);
		flag_setValueTrue(FLAG_438_HFP_BOGGYS_FISH_COLLECTED);
		actorMarker_mark_delete(arg0->unk0);
	}
}

s32 func_80800064_chboggyfish(Actor* arg0, s32 arg1, s32 arg2)
{
	u8 temp_v0;
	s32 temp_f6;

	switch (arg1)
	{
		case EVENT_3E_ACTOR_TOUCHED:
			func_80800000_chboggyfish(arg0, (unkStructBoggyFish *) arg2);
			break;
			//On Screen
		case EVENT_1F_ACTOR_PRE_DRAW:
			actor_predrawMethod(arg0);
			temp_v0 = func_800D731C(arg0->unk0->unk14);
			if (temp_v0 != 0)
			{
				temp_f6 = BOGGYFISH_DATA(arg0)->unk10;
				func_800DBE60(temp_v0, 0, temp_f6);
				func_800DBE60(temp_v0, 1, temp_f6);
				func_800DBE60(temp_v0, 2, temp_f6);
				func_800DBE60(temp_v0, 3, temp_f6);
			}
			break;
			//Start
		case EVENT_95_ACTOR_SPAWNED:
			if ((flag_getValue(FLAG_438_HFP_BOGGYS_FISH_COLLECTED) != 0) && (_glcutDll_entrypoint_20() == 0))
			{
				actor_mark_delete(arg0);
				return 0;
			}
			BOGGYFISH_DATA(arg0)->unk10 = 0;
			BOGGYFISH_DATA(arg0)->unk14 = 0.5f;
			break;
		default:
			return 0;
	}
	if (arg2)
	{
	}
	return 1;
}

void func_8080018C_chboggyfish(Actor* arg0)
{
	BOGGYFISH_DATA(arg0)->unk10 = (BOGGYFISH_DATA(arg0)->unk10 + BOGGYFISH_DATA(arg0)->unk14);
	if (BOGGYFISH_DATA(arg0)->unk10 <= 0.0f)
	{
		BOGGYFISH_DATA(arg0)->unk10 = 0.0f;
		BOGGYFISH_DATA(arg0)->unk14 = (0.0f - BOGGYFISH_DATA(arg0)->unk14);
	}
	if (BOGGYFISH_DATA(arg0)->unk10 >= 4.0f)
	{
		BOGGYFISH_DATA(arg0)->unk10 = 4.0f;
		BOGGYFISH_DATA(arg0)->unk14 = 0.0f - BOGGYFISH_DATA(arg0)->unk14;
	}
}

ActorData* chboggyfish_entrypoint_0(void)
{
    return &D_80800220_chboggyfish;
}
