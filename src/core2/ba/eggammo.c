#include "ba/eggammo.h"
#include "ba/playerstate.h"

void func_80094430(PlayerState *param_0, f32 param_1);
void func_80094D04(PlayerState *player);

void func_80094370(PlayerState* arg0);

u8 D_80117E20[8] = {1, 2, 4, 3, 5, 0, 0, 0};
u8 D_80117E28[4] = {1, 0, 0, 0};
u8 D_80117E2C[4] = {7, 0, 0, 0};
u8* D_80117E30[3] = {D_80117E20, D_80117E28, D_80117E2C};
u8 D_80117E3C[18][2] = {{0, 0}, {3, 0}, {2, 0}, {2, 0}, {1, 0}, {1, 0}, {1, 0}, {0, 1}, {0, 0x40}, {0, 0x41},
    {0, 0x42}, {0, 0x43}, {0, 0x44}, {0xFF, 0xFF}, {0, 0}, {0, 0}, {0, 0}, {0, 0}};

s32 func_80094340(void)
{
	return 0x4;
}

s32 func_80094348(PlayerState* arg0, s32 arg1)
{
    return arg0->unk64[2] & arg1 ? 1 : 0;
}
void func_80094370(PlayerState* arg0)
{
    func_800946C4(arg0,0);
}

// Ticks the unlimited-egg timer and shows it on the HUD.
void func_80094390(PlayerState *player)
{
    if ((func_800C954C() == 0) && (func_800F6774(player->unk184) != 0) &&
        (_batimer_decrement(player, 0xD) != 0)) {
        func_8009E9F0(0.0f);
        func_80094430(player, 0);
        event_sendToActorsOfType(PROP_1CD_NEST_GOLDEN_EGGS, EVENT_76_GOLDEN_EGG_TIMER_ENDED, 0);
    }

    if (gcdialog_hasCurrentTextId() == 0) {
        func_800D2498(0x105, (s32) _batimer_get(player, 0xD), 0);
    }
}

// Starts (duration > 0) or ends the unlimited-egg timer.
void func_80094430(PlayerState *player, f32 duration)
{
    if (duration != 0.0f) {
        func_800946C4(player, 2);
    } else {
        func_80094370(player);
    }
    if (duration > 0.0f) {
        func_800947EC(player, 0x10, 1);
        _batimer_set(player, 0xD, duration);
        return;
    }
    func_800947EC(player, 0x10, 0);
    _batimer_set(player, 0xD, 0);
}

s32 func_800944E0(PlayerState* arg0, s32 arg1)
{
    return D_80117E3C[arg1][0];
}

s32 func_800944F8(PlayerState* arg0, s32 arg1)
{
    return D_80117E3C[arg1][1];
}

//Return current egg type
s32 player_getCurrentEggType(PlayerState* arg0)
{
    //arg0->unk64[0] is the index of the egg cycle pointer to reference. arg0->unk64[1] is the current egg cycle index
    return *(arg0->unk64[1] + D_80117E30[arg0->unk64[0]]);
}

void func_80094538(PlayerState* player)
{
    func_8009E9E4(player_getCurrentEggType(player));
    func_8009E9F0(_batimer_get(player, 13));
}

// Selects wanted_egg if available, else the first available egg, else index 0.
void func_80094574(PlayerState *param_0, s32 wanted_egg)
{
    s32 local_0;
    param_0->unk64[1] = 0;
    while ((local_0 = player_getCurrentEggType(param_0)) != 0) {
        if (_egg_hasAbility(local_0) && local_0 == wanted_egg)
            return;
        param_0->unk64[1]++;
    }
    param_0->unk64[1] = 0;
    while ((local_0 = player_getCurrentEggType(param_0)) != 0) {
        if (_egg_hasAbility(local_0))
            return;
        param_0->unk64[1]++;
    }
    param_0->unk64[1] = 0;
}

void func_80094644(PlayerState* player)
{
    s32 timer;
    player->unk64[2] = 0;
    func_80094370(player);
    func_80094574(player, func_8009E964());
    timer = (s32) func_8009E970();
    if (timer != 0) {
        func_80094430(player, (f32) timer);
    }
    player->unk64[3] = 0;

}

void func_800946C4(PlayerState* arg0, s32 arg1)
{
    switch (arg1)
    {
    case 0:
        func_800947EC(arg0, 1, 0);
        func_800947EC(arg0, 2, 0);
        func_800947EC(arg0, 4, 0);
        func_800947EC(arg0, 8, 0);
        break;
    case 1:
        func_800947EC(arg0, 1, 1);
        func_800947EC(arg0, 2, 1);
        func_800947EC(arg0, 4, 1);
        func_800947EC(arg0, 8, 0);
        break;
    case 2:
        func_800947EC(arg0, 1, 1);
        func_800947EC(arg0, 2, 1);
        func_800947EC(arg0, 4, 1);
        func_800947EC(arg0, 8, 0);
        break;
    }
    arg0->unk64[0] = (u8)arg1;
    arg0->unk64[1] = 0;
}

void func_800947EC(PlayerState* arg0, s32 arg1, s32 arg2)
{
    if (arg2 != 0)
    {
        arg0->unk64[2] |= arg1;
    }
    else
    {
        arg0->unk64[2] &= ~arg1;
    }
}

void func_80094824(PlayerState *player)
{
    if (bainput_should_cycle_egg(player)) {
        func_80094A10(player);
        func_80094C88(player);
    }
    func_80094D04(player);
}

void func_80094864(PlayerState* arg0)
{
	s32 sp24;

	if (func_800F6774(arg0->unk184) != 0)
	{
		if (func_80094348(arg0, 0x10) != 0)
		{
			func_80094390(arg0);
		}
		if (func_80094348(arg0, 8) != 0)
		{
			sp24 = _egg_getInventoryId(player_getCurrentEggType(arg0));
			if (func_80094348(arg0, 4) == 0)
			{
				inventory_showValue(sp24);
			}
		}
		if (func_80094348(arg0, 1) == 0)
		{
			switch (arg0->unk64[3])
			{
			case 0:
				if (bainput_should_cycle_egg(arg0) != 0)
				{
					arg0->unk64[3] = 1U;
					egg_playSwapSound(player_getCurrentEggType(arg0));
					func_80094C88(arg0);
					return;
				}
				break;
			case 1:
				func_80094824(arg0);
				if (func_80094DA8(arg0) != 0)
				{
					arg0->unk64[3] = 2U;
					func_80094C88(arg0);
					return;
				}
				break;
			case 2:
				func_80094824(arg0);
				if (func_80094DA8(arg0) == 0)
				{
					arg0->unk64[3] = 0U;
				}
				break;
			}
		}
	}
}

int func_800949BC(PlayerState* arg0)
{
	return bs_currentStateHasFlag(arg0, 0x80000) || (_bafpctrl_entrypoint_5(arg0) && _baeggfire_entrypoint_8(arg0));
}

s32 func_80094A10(PlayerState* arg0)
{
	s32 nextEggType;
	s32 startEggType;

	startEggType = player_getCurrentEggType(arg0);
	if (func_800949BC(arg0) != 0)
	{
		return startEggType;
	}
	do
	{
		//arg0->unk64[1] points to the index in the egg cycle
		arg0->unk64[1]++;
		nextEggType = player_getCurrentEggType(arg0);
		if (nextEggType == 0)
		{
			arg0->unk64[1] = 0U;
			nextEggType = player_getCurrentEggType(arg0);
		}
	} //Returns true if we have the ability for the associated egg type
	while (_egg_hasAbility(nextEggType) == 0);

	if (nextEggType != startEggType)
	{
		egg_playSwapSound(nextEggType);
	}
	return nextEggType;
}

void func_80094AB4(PlayerState* arg0)
{
	s32 eggType;
	if (func_80094348(arg0, 2) == 0)
	{
		eggType = func_80094C64(arg0, (s32)arg0->unk64[1]);
		if (eggType != 0)
		{
			//If egg type is unlocked
			if (_egg_hasAbility(eggType) != 0)
			{
				//Show amount of eggs we have of the given type
				inventory_showValue(_egg_getInventoryId(eggType));
			}
		}
	}
}

s32 func_80094B14(PlayerState *player)
{
    s32 local_0;
    local_0 = _egg_getInventoryId(player_getCurrentEggType(player));
    if (baflag_isTrue(player, 0x34) || (!func_80094348(player, 4) && inventory_hasZeroItems(local_0))) {
        inventory_showValue(local_0);
        func_800FC660(0xF);
        return 0;
    }
    if (player_getCurrentEggType(player) == 5 && _character_findCharOfTransform(TRANSFORM_11_CLOCKWORK) != -1)
        return 0;
    return 1;
}

s32 func_80094BC0(PlayerState *player)
{
    if (func_80094348(player, 4)) {
        return 1;
    }
    return inventory_getValue(_egg_getInventoryId(player_getCurrentEggType(player)));
}

void func_80094C0C(PlayerState *player, s32 egg)
{
    if (func_80094348(player, 4)) {
        return;
    }
    if (egg != 2 || bs_getDragonKazooieState() == 0) {
        inventory_decrementValue(_egg_getInventoryId(egg));
    }
}

//Get the egg type at the given index
s32 func_80094C64(PlayerState* arg0, s32 eggCycleIndex)
{
    return D_80117E30[arg0->unk64[0]][eggCycleIndex];
}

void func_80094C88(PlayerState *player)
{
    s32 local_0;
    s32 local_1;
    s32 egg;
    local_1 = 0;
    egg = func_80094C64(player, 0);
    while (egg != 0) {
        if (_egg_hasAbility(egg)) {
            local_0 = _egg_getInventoryId(egg);
            inventory_showValue(local_0);
        }

        local_1++;
        egg = func_80094C64(player, local_1);
    }
}

void func_80094D04(PlayerState *player)
{
    s32 local_0;
    s32 local_1;
    s32 unk_0;
    s32 egg;
    s32 i;

    i = 0;
    local_0 = func_80094C64(player, 0);
    egg = local_0;
    if (local_0 != 0) {
        do {
            if ((i != player->unk64[1]) &&
                (_egg_hasAbility(egg) != 0)) {
                unk_0 = func_800D27C8(func_800D1C5C(_egg_getInventoryId(egg)));
                if (unk_0 >= 0) {
                    func_800FAA34(unk_0);
                }
            }
            i += 1;
            local_1 = func_80094C64(player, i);
            egg = local_1;
        } while (local_1 != 0);
    }
}

s32 func_80094DA8(PlayerState* arg0)
{
	s32 eggType;
	s32 eggCycleIndex;

	eggCycleIndex = 0;
	eggType = func_80094C64(arg0, 0);
	while (eggType != 0)
	{
		//If we have the egg type unlocked and the ui is being shown
		if ((_egg_hasAbility(eggType) != 0) && (func_800D27F4(func_800D1C5C(_egg_getInventoryId(eggType))) == 0))
		{
			return 0;
		}
		eggCycleIndex += 1;
		eggType = func_80094C64(arg0, eggCycleIndex);
	}
	return 1;
}

void egg_playSwapSound(s32 arg0)
{
    func_800FC660(_egg_getSwapSound(arg0));
}
