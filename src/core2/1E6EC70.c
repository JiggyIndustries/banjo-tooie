#include "core2/1E6EC70.h"

// TU-NOTE: the .data of this file (formerly asm/data/core2/1E6EC70.data.s) is defined here in C;
// values are taken from the ROM. The extern above is declared as s32[] (same address) and used as NAME[0].
// Entries are {s16 threshold, u8 type, u8 amount}, terminated by a negative threshold.
unkStruct80095388 D_80117E60[12] = {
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

s32 func_80095380(void)
{
	return 0x18;
}

s32 func_80095388(s32* arg0, s32 arg1, unkStruct80095388* arg2, s32 arg3)
{
	s32 i;
	s32 threshold;

	threshold = arg3 + 1000;
	for (i = 3; arg2[i].unk0 >= 0; i++)
	{
		if (arg2[i].unk0 + threshold < arg1)
		{
			*arg0 = arg2[i].unk2;
			return arg2[i].unk3;
		}
	}
	return 0;
}

// Fall damage for a fall height; one transformation gets +1000 tolerance with an ability.
s32 func_800953E0(PlayerState* player, s32* out_type, s32 fall_height)
{
    s32 transform;

    *out_type = 0;
    if (fall_height < 0) {
        return 0;
    }
    transform = player_getTransformation(((s32)player));
    switch (transform) {
        case 10:
            if (func_8009E71C(((s32)player), 0x13) != 0) {
                return func_80095388(out_type, fall_height, D_80117E60, 0x3E8);
            }
        default:;
        case 2:
        case 3:;
        case 4:
        case 19:
            return func_80095388(out_type, fall_height, D_80117E60, 0);
    }
}

void func_80095490(PlayerState* self)
{
	f32 coords[3];

	player_getCoords(self, coords);
	self->unk7C->unk14 = func_800953E0(self, &self->unk7C->unk10, self->unk7C->unk0[1] - coords[1]);
}

s32 func_800954E8(PlayerState* self, s32* arg1)
{
	if (cheat_isActive(3))
	{
		*arg1 = 0;
	}
	else
	{
		*arg1 = self->unk7C->unk10;
	}
	return self->unk7C->unk14;
}

f32 func_80095534(PlayerState* self)
{
	f32 coords[3];
	s32 height;

	player_getCoords(self, coords);
	height = self->unk7C->unk0[1] - coords[1];
	return height;
}

s32 func_8009557C(PlayerState* self)
{
	return self->unk7C->unkC;
}

void func_80095588(PlayerState* self, s32 arg1)
{
	self->unk7C->unkC = arg1;
	if ((self->unk7C->unkC == 2) || (self->unk7C->unkC == 3))
	{
		func_800956B8(self);
	}
}

void func_800955CC(PlayerState* self)
{
	player_getCoords(self, self->unk7C->unk0);
	self->unk7C->unkC = 0;
	func_80095588(self, 1);
	self->unk7C->unk10 = 0;
	self->unk7C->unk14 = self->unk7C->unk10;
}

void func_8009561C(PlayerState* self)
{
	s32 sp2C;
	s32 stable;
	BanjoStateId state;

	sp2C = func_800F3ED0(self);
	stable = player_isStable(self);
	state = bs_getCurrentState(self);
	if (stable || func_800F40EC(self) || (state == BS_STATE_BE) || (state == BS_STATE_15C) || (sp2C == 0xA))
	{
		func_800956B8(self);
		func_80095588(self, 1);
	}
	func_80095490(self);
}

void func_800956B8(PlayerState* self)
{
	player_getCoords(self, self->unk7C->unk0);
}
