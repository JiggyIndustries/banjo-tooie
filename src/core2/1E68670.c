#include "core2/1E68670.h"

extern s32 func_8008E92C(PlayerState *);
extern s32 _bstrexsmall_entrypoint_7(PlayerState *, f32 *);
extern s32 _bstrexlarge_entrypoint_7(PlayerState *, f32 *);

s32 func_8008EE04(s32 arg0, s32 arg1);

s32 func_8008ED80(void)
{
	return 0x1;
}

void func_8008ED88(PlayerState* self, f32 *arg1, Unk80132ED0* arg2)
{
	Actor* actor = actorList_getFromMarker(arg2);

	func_800F497C(self->unk184);
	func_800F49A8(self->unk184, 1);
	func_800F49D4(self->unk184, actor_sendGotoDone, actor->unk0);
	func_800F4A58(self->unk184, actor->position, 500.0f);
}

s32 func_8008EE04(s32 arg0, s32 arg1) {
	if (arg0 != 0)
	{
		return arg1;
	}
	return 0;
}

int func_8008EE1C(Actor* arg0, s32 arg1)
{
	switch (bs_getCurrentState(character_getPlayerState(arg1)))
	{
		case BS_STATE_F_BBUSTER:
			return !arg0->unk74_19;
		case 0x13:
			return !arg0->unk74_16;
		default:
			return TRUE;
	}
}

void func_8008EE88(PlayerState* self, f32 arg1)
{
	f32 pos[3];

	player_getCoords(self, pos);
	func_8008EEC4(self, pos, arg1, 0x270);
}

void func_8008EEC4(PlayerState* self, f32* pos, f32 arg2, s32 arg3)
{
	func_800CB840(1, self->unk184);
	func_80109C4C(pos, arg2, 2, func_8008EE1C, self->unk184, func_8008E938(self), arg3);
	func_800CB870();
}

// Returns the current attack type of the player, 0 if none.
s32 func_8008EF3C(PlayerState* player, Unk80132ED0 *target)
{
    struct {
        s32 predicate, flag, state, result;
    } info; // Matching: locals grouped in a struct.

    info.state = bs_getCurrentState(player);
    switch (player_getTransformation(player)) {
        case 2:
            return func_8008EE04(baflag_isTrue(player, 0x3C), 9);
        case 0xD:
            if (info.state == 0xF7)
                return func_8008EE04(baflag_isTrue(player, BA_FLAG_2C), 0xF);
            return 0;
        case 0xE:
            if (info.state == 0xFC)
                return func_8008EE04(baflag_isTrue(player, 0x2B), 0xE);
            if (info.state == 0xFB)
                return func_8008EE04(baflag_isTrue(player, 0x2D), 0x10);
            return 0;
        case 0xF:
            if (info.state == 0x10E)
                return func_8008EE04(baflag_isTrue(player, 0x32), 0x11);
            return 0;
        case 0x10:
            return 0x12;
        case 0xB:
            switch (info.state) {
                case 0xC2:
                case 0xC4:
                    return func_8008EE04(baflag_isTrue(player, BA_FLAG_36), 0x15);
                case 0x18A:
                case 0x18B:
                    return 0x19;
            }
            if (baflag_isTrue(player, 0x35)) {
                if (target) {
                    if (func_8008DC90(player, actorList_getFromMarker(target)->position, 90.0f))
                        return 0x14;
                    return 0;
                }
                return 0x14;
            }
            return 0;
        case 9:
            info.flag = baflag_isTrue(player, 0x3B);
            info.predicate = !func_8008E92C(player);
            if (info.flag && info.predicate)
                return 0x16;
            return 0;
        case 0x12:
            if (target && _bstrexsmall_entrypoint_7(player, actorList_getFromMarker(target)->position))
                return 0x18;
            return 0;
        case 0x13:
            if (target && _bstrexlarge_entrypoint_7(player, actorList_getFromMarker(target)->position))
                return 0x17;
            return 0;
    }

    if (*player->unk18)
        return 3;
    switch (info.state) {
        case 0x189:
            return func_8008EE04(baflag_isTrue(player, 0x3E), 0xD);
        case 0xE4:
            return func_8008EE04(baflag_isTrue(player, BA_FLAG_28), 0xC);
        case 0xA9:
            return 5;
        case 0xB6:
            return func_8008EE04(baflag_isTrue(player, 0x22), 0xB);
        case 0xF:
            return func_8008EE04(baflag_isTrue(player, BA_FLAG_21), 1);
        case 0x13:
            return func_8008EE04(baflag_isTrue(player, 0x20), 2);
        case 0xB4:
            return func_8008EE04(baflag_isTrue(player, 0x20), 2);
        case 0x2A:
            return func_8008EE04(baflag_isTrue(player, BA_FLAG_1C), 3);
        case 6:
            if (target && !func_8008DAE8(player, actorList_getFromMarker(target)->position, 90.0f))
                return 0;
            info.result = func_8008EE04(baflag_isTrue(player, 0x1F), 4);
            if (info.result)
                return info.result;
            return 8;
        case 0x11:
            if (target && !func_8008DAE8(player, actorList_getFromMarker(target)->position, 60.0f))
                return 0;
            return func_8008EE04(baflag_isTrue(player, 0x2A), 5);
        case 0x1A:
        case 0x1B:
        case 0x1C:
        case 0x1D:
        case 0x1E:
        case 0xA4:
        case 0xA5:
            return 6;
        case 0x31:
            return func_8008EE04(baflag_isTrue(player, 0x29), 7);
        case 5:
        case 0x3D:
            if (baphysics_get_vertical_velocity(player) < 0.0f && !player_isStable(player))
                return 0xA;
        case 0x2F:
            if (baphysics_get_vertical_velocity(player) < -1400.0f && !player_isStable(player))
                return 0xA;
        case 0x124:
            return func_8008EE04(baflag_isTrue(player, 0x33), 0x13);
        case 0x18A:
            return 0x19;
    }
    return 0;
}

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

s32 func_8008F568(PlayerState* self, s32 arg1, Actor** arg2)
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

void func_8008F62C(s32 arg0, s32 arg1)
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

void func_8008F6B8(PlayerState* self, s32 arg1)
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

void func_8008F748(PlayerState* self, s32 arg1, Actor* arg2)
{
	f32 pos[3];

	_gspropctrl_entrypoint_11(_gccubesearch_entrypoint_0(arg1, arg2), pos);
	func_800A3514(self, pos);
}

// func_8008F788
void inventory_incrementByProp(PlayerState *arg0, s32 arg1) {
	inventory_incrementValue(inventory_getInventIdFromPropId(arg1));
}

void func_8008F7B4(PlayerState* self, s32 arg1)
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
s32 inventory_getValueByProp(PlayerState *arg0, s32 arg1) {
	return inventory_getValue(inventory_getInventIdFromPropId(arg1));
}

// func_8008F854
void inventory_showValueByProp(PlayerState *arg0, s32 arg1)
{
	inventory_showValue(inventory_getInventIdFromPropId(arg1));
}

void func_8008F880(Unk80132ED0* arg0, f32* arg1)
{
	ml_vec3f_copy(arg1, actorList_getFromMarker(arg0)->position);
}
