#include "core2/1E6EC70.h"

// Entries are {height, damage, state}, terminated by a negative height.
// D_80117E60
unkStruct80095388 bafalldamage_lookup_table[12] = {
    {1000, 0, 0},
    {1500, 0, 0},
    {2000, 0, 0},
    {7000, 8, 2},
    {6000, 7, 1},
    {5000, 6, 1},
    {4000, 5, 1},
    {3000, 4, 1},
    {2000, 3, 1},
    {1000, 2, 1},
    {0, 1, 1},
    {-1, 0, 0},
};

// func_80095380
s32 bafalldamage_getStructSize(void)
{
	return 0x18;
}

// func_80095388
s32 __bafalldamage_lookup(s32* arg0, s32 arg1, unkStruct80095388* arg2, s32 arg3)
{
	s32 i;
	s32 threshold;

	threshold = arg3 + 1000;
	for (i = 3; arg2[i].height >= 0; i++)
	{
		if (arg2[i].height + threshold < arg1)
		{
			*arg0 = arg2[i].damage;
			return arg2[i].state;
		}
	}
	return 0;
}

// Fall damage for a fall height; one transformation gets +1000 tolerance with an ability.
// func_800953E0
s32 __bafalldamage_get_damage(PlayerState* player, s32* out_damage, s32 fall_height)
{
    s32 transform;

    *out_damage = 0;
    if (fall_height < 0) {
        return 0;
    }
    transform = player_getTransformation((player));
    switch (transform) {
        case 10:
            if (bs_matchesCurrentStateType((player), BS_STATETYPE_13_BANSHACK) != 0) {
                return __bafalldamage_lookup(out_damage, fall_height, bafalldamage_lookup_table, 0x3E8);
            }
        default:;
        case 2:
        case 3:;
        case 4:
        case 19:
            return __bafalldamage_lookup(out_damage, fall_height, bafalldamage_lookup_table, 0);
    }
}

// func_80095490
void __bafalldamage_update(PlayerState* self)
{
	f32 coords[3];

	player_getCoords(self, coords);
	self->unk7C->damage_state = __bafalldamage_get_damage(self, &self->unk7C->damage, self->unk7C->start_position[1] - coords[1]);
}

// func_800954E8
s32 bafalldamage_get_damage(PlayerState* self, s32* arg1)
{
	if (cheat_isActive(3))
	{
		*arg1 = 0;
	}
	else
	{
		*arg1 = self->unk7C->damage;
	}
	return self->unk7C->damage_state;
}

// func_80095534
f32 bafalldamage_get_distance_fallen(PlayerState* self)
{
	f32 coords[3];
	s32 height;

	player_getCoords(self, coords);
	height = self->unk7C->start_position[1] - coords[1];
	return height;
}

// func_8009557C
s32 bafalldamage_get_state(PlayerState* self)
{
	return self->unk7C->state;
}

// func_80095588
void bafalldamage_set_state(PlayerState* self, s32 arg1)
{
	self->unk7C->state = arg1;
	if ((self->unk7C->state == 2) || (self->unk7C->state == 3))
	{
		bafalldamage_start(self);
	}
}

// func_800955CC
void bafalldamage_init(PlayerState* self)
{
	player_getCoords(self, self->unk7C->start_position);
	self->unk7C->state = 0;
	bafalldamage_set_state(self, 1);
	self->unk7C->damage = 0;
	self->unk7C->damage_state = self->unk7C->damage;
}

// func_8009561C
void bafalldamage_update(PlayerState* self)
{
	s32 sp2C;
	s32 stable;
	BanjoStateId state;

	sp2C = player_movementGroup(self);
	stable = player_isStable(self);
	state = bs_getCurrentState(self);
	if (stable || func_800F40EC(self) || (state == BS_STATE_BE) || (state == BS_STATE_15C) || (sp2C == 0xA))
	{
		bafalldamage_start(self);
		bafalldamage_set_state(self, 1);
	}
	__bafalldamage_update(self);
}

// func_800956B8
void bafalldamage_start(PlayerState* self)
{
	player_getCoords(self, self->unk7C->start_position);
}
