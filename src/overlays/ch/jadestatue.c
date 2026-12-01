#include "ch/jadestatue.h"

void func_808001C0_chjadestatue(Actor*);

void func_80800098_chjadestatue(Actor* arg0);
void func_80800104_chjadestatue(Actor* arg0, GraphicsBuffers *arg1);
void func_8080000C_chjadestatue(Actor* arg0);
s32 func_80800140_chjadestatue(Actor* arg0, s32 arg1, s32 arg2);
void func_808002A4_chjadestatue(Actor* arg0);
void func_8080026C_chjadestatue(Actor* arg0);

ActorData D_80800310_chjadestatue = {MARKER_158_GENERIC, PROP_2B3_JADE_TOTEM, ASSET_913_MODEL_MT_JADE_TOTEM, 1, NULL, func_80800098_chjadestatue, func_80105834, func_80800104_chjadestatue,
    0, 0, 0.0f, 0, 0, {{16384, 0}}, NULL, func_80108ED0, 0, 0, func_8080000C_chjadestatue,
    actor_new, {{-32768, 9232}}, func_80800140_chjadestatue, NULL};
ActorData D_80800358_chjadestatue = {MARKER_158_GENERIC, PROP_53C_JADE_TOTEM_CONTROLLER, 0, 1, NULL, func_808002A4_chjadestatue, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 0}}, NULL, NULL, 0, 0, func_8080026C_chjadestatue, actor_new,
    {{-32768, 1538}}, NULL, NULL};

ActorData* chjadestatue_entrypoint_0(void)
{
    return &D_80800310_chjadestatue;
}

void func_8080000C_chjadestatue(Actor* arg0)
{
	s32 collected;
	s32 count;

	func_80102FDC(arg0, 0.75f);
	collected = collectable_isCollected(arg0->unk74_7 - 0x32, TYPE_5_JADE_TOTEM);
	count = collectable_getCollectedTotal(TYPE_5_JADE_TOTEM);
	if (collected || count >= 0x14)
	{
		actorMarker_mark_delete(arg0->unk0);
	}
	arg0->unk64_20 = 0;
	actor_setCollision(arg0, !flag_getValue(FLAG2_680_ANTI_TAMPER_JADE_TOTEM));
}

void func_80800098_chjadestatue(Actor* arg0) {
	arg0->rotation[1] -= time_getDelta() * 120.0f;
	func_80103110(arg0, 0U);
	if (arg0->unk64_20)
	{
		func_808001C0_chjadestatue(arg0);
		actorMarker_mark_delete(arg0->unk0);
	}
}

void func_80800104_chjadestatue(Actor* arg0, GraphicsBuffers *arg1)
{
	actor_draw(arg0, arg1);
	if (arg0->unk7C_12) {
		func_80103110(arg0, 1U);
	}
}

s32 func_80800140_chjadestatue(Actor* arg0, s32 arg1, s32 arg2)
{
	switch (arg1)
	{

		case EVENT_95_ACTOR_SPAWNED:
			func_80109EEC(arg0, 0x44);
			break;
		case EVENT_3E_ACTOR_TOUCHED:
			arg0->unk64_20 = 1;
			_subaddieDll_entrypoint_4(arg0, 1U);
			break;

		case EVENT_2C_REMOVE:
			actor_mark_delete(arg0);
			return 1;
		default:
			return 0;
	}
	return 1;
}

void func_808001C0_chjadestatue(Actor* arg0)
{
	s32 temp_v0;
	_fxsparkle_entrypoint_1(arg0->position, 0xCU);
	collectable_collectItem((arg0->unk74_7) - 0x32, TYPE_5_JADE_TOTEM);
	temp_v0 = collectable_getCollectedTotal(TYPE_5_JADE_TOTEM);
	func_800D24E8(0xEE, temp_v0, 0);
	coMusicPlayer_playMusic(0xEU, 0x3E80U);
	switch (temp_v0)
	{
	case 10:
		event_sendToActorsOfType(PROP_2B4_MT_TEMPLE_BOSS_DOOR, EVENT_07_ACTIVATE, 0);
		return;
	case 20:
		event_sendToActorsOfType(PROP_2B4_MT_TEMPLE_BOSS_DOOR, EVENT_07_ACTIVATE, 1);
		return;
	}
}

void func_8080026C_chjadestatue(Actor* arg0)
{
	if (collectable_getCollectedTotal(TYPE_5_JADE_TOTEM) >= 0x14)
	{
		actor_mark_delete(arg0);
	}
}

void func_808002A4_chjadestatue(Actor* arg0)
{
	s32 temp_v0;

	temp_v0 = collectable_getCollectedTotal(TYPE_5_JADE_TOTEM);
	func_800D24E8(0xEE, temp_v0, 0);
	if (temp_v0 >= 0x14)
	{
		event_sendToActorsOfType(PROP_2B3_JADE_TOTEM, EVENT_2C_REMOVE, 0);
		actor_mark_delete(arg0);
	}
}

ActorData* chjadestatue_entrypoint_1(void)
{
    return &D_80800358_chjadestatue;
}
