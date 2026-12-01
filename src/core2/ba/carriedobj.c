#include "ba/carriedobj.h"

s32 func_8008F4F0(PlayerState* self, Unk80132ED0 *arg1)
{
	s32 ret = func_8008EF3C(self, arg1);

	if (ret == 0xB && baflag_isTrue(self, 0x26))
	{
		return ret;
	}
	if (ret == 1 && baflag_isTrue(self, BA_FLAG_27))
	{
		return ret;
	}
	return 0;
}

s32 func_8008F568(PlayerState* self, PropId arg1, Actor** arg2)
{
	Unk80132ED0* marker = (*arg2)->unk0;
	Unk80132ED0 *held;
	Actor* actor;

	held = _bahold_entrypoint_5(self);
	if (held)
	{
		actor = actorList_getFromMarker(held);
	}
	if (held && arg1 != actor->unk6C_9)
	{
		return 0;
	}
	func_8008E9A0(self, arg1);
	if (!inventory_hasZeroItems(inventory_getInventIdFromPropId(arg1)))
	{
		func_800904C8(0x12);
	}
	else
	{
		return 0;
	}
	*arg2 = actorList_getFromMarker(marker);
	return 1;
}

void func_8008F62C(s32 arg0, PropId arg1)
{
	PlayerState* player;
	Actor* actor;
	f32 pos[3];

	player = character_getPlayerState(arg0);
	func_80092D44(player, pos);
	actor = actor_spawnWithYaw_f32(arg1, pos, yaw_get(player));
	actor->unk64_23 = 1;
	_bahold_entrypoint_6(player, actor->unk0);
	if (!bs_currentStateHasFlag(player, 0x400))
	{
		bs_setState(player, 0x3A);
	}
}

void func_8008F6B8(PlayerState* self, PropId arg1)
{
	Unk80132ED0 *held;
	Actor* actor;

	held = _bahold_entrypoint_5(self);
	if (held)
	{
		actor = actorList_getFromMarker(held);
	}
	if (held && arg1 == actor->unk6C_9)
	{
		_bahold_entrypoint_6(self, held);
	}
	else
	{
		_chbaddiesetup_entrypoint_2(func_8008F62C, self->unk184, func_8008E9AC(self));
	}
}

void func_8008F748(PlayerState* self, PropId arg1, Actor* arg2)
{
	f32 pos[3];

	_gspropctrl_entrypoint_11(_gccubesearch_entrypoint_0(arg1, arg2), pos);
	func_800A3514(self, pos);
}

// func_8008F788
void inventory_incrementByProp(PlayerState *arg0, PropId arg1) {
	inventory_incrementValue(inventory_getInventIdFromPropId(arg1));
}

void func_8008F7B4(PlayerState* self, PropId arg1)
{
	Unk80132ED0 *held;
	Actor* actor;

	held = _bahold_entrypoint_5(self);
	if (held)
	{
		actor = actorList_getFromMarker(held);
	}
	if (held && arg1 == actor->unk6C_9)
	{
		_bahold_entrypoint_4(self);
	}
	inventory_decrementValue(inventory_getInventIdFromPropId(arg1));
}

// func_8008F828
s32 inventory_getValueByProp(PlayerState *arg0, PropId arg1) {
	return inventory_getValue(inventory_getInventIdFromPropId(arg1));
}

// func_8008F854
void inventory_showValueByProp(PlayerState *arg0, PropId arg1)
{
	inventory_showValue(inventory_getInventIdFromPropId(arg1));
}

void func_8008F880(Unk80132ED0* arg0, f32* arg1)
{
	ml_vec3f_copy(arg1, actorList_getFromMarker(arg0)->position);
}
