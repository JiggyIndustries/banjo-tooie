#include "ba/deathmatch.h"

void badeathmatch_entrypoint_8(PlayerState* self, f32 arg1);

typedef struct {
    s16 max_ammo[8];
    s16 ammo[8];
    u8 current;
} DeathmatchEggState;
typedef struct {
    u8 pad_0[0x158];
    DeathmatchEggState *eggs;
} DeathmatchEggPlayer;

s32 badeathmatch_entrypoint_0(DeathmatchEggPlayer *player);
int func_80800028_badeathmatch(s32 index);

u8 D_80800550_badeathmatch[16] = {2, 4, 5, 3, 6, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

void func_80800000_badeathmatch(PlayerState* self)
{
    self->deathmatch->unk20 = 1;
    self->deathmatch->unk21 = 0;
    self->deathmatch->unk22 = 0;
    self->deathmatch->unk23 = 0;
}

int func_80800028_badeathmatch(s32 index)
{
    u8 *table;
    table = ((u8 *)&D_80800550_badeathmatch);
    table--;
    return table[index];
}

// Selects the next egg type that has ammo.
s32 badeathmatch_entrypoint_0(DeathmatchEggPlayer *player)
{
    DeathmatchEggState *state;
    s32 i;
    s32 type;

    state = player->eggs;
    type = state->current;
    for (i = 1; i < 8; i++) {
        type = func_80800028_badeathmatch(type);
        if (state->ammo[type])
            break;
    }
    while (!state->max_ammo[type]) {
        type = func_80800028_badeathmatch(type);
    }
    player->eggs->current = type;
    func_800FC6B0(_gcegg_entrypoint_2(type));
    return type;
}

void badeathmatch_entrypoint_1(PlayerState* self)
{
    BaDeathmatch* temp_v0;

    if (func_800EA068(0x40) != 0)
    {
        temp_v0 = heap_alloc(0x30);
        self->deathmatch = temp_v0;
        aligned8_memset(temp_v0, 0U, 0x30);
        func_80800000_badeathmatch(self);
    }
}

void badeathmatch_entrypoint_2(PlayerState* self)
{
    if (self->deathmatch != NULL)
    {
        heap_free(self->deathmatch);
        self->deathmatch = NULL;
        func_800C968C(func_800A4C68(self), 9);
    }
}

void badeathmatch_entrypoint_3(PlayerState* self)
{
    if ((player_getTransformation(self) != TRANSFORM_11_CLOCKWORK) && (bs_getCurrentState(self) != 0xD7))
    {
        if (self->deathmatch->unk21 == 0)
        {
            if (((!self->deathmatch->unk23) & 1) && (bainput_func_80097D28(self) != 0))
            {
                badeathmatch_entrypoint_0(self);
            }
        }
        else if ((self->deathmatch->unk22 != 0) && (_batimer_decrement(self, 0xD) != 0))
        {
            badeathmatch_entrypoint_8(self, 0.0f);
        }
    }
}

s32 badeathmatch_entrypoint_4(s32 arg0)
{
    switch (arg0)
    {
    case 0x40:
        return 1;
    case 0x41:
        return 2;
    case 0x42:
        return 3;
    case 0x43:
        return 4;
    case 0x44:
        return 5;
    case 0x45:
        return 6;
    default:
        return 0;
    }
}

s32 badeathmatch_entrypoint_5(PlayerState* self, s32 arg1, s32 arg2)
{
    s16 max = self->deathmatch->unk0[arg1];
    s32 count;
    s32 msg;

    if (max < 0)
    {
        return 1;
    }
    count = self->deathmatch->unk10[arg1] + arg2;
    self->deathmatch->unk10[arg1] = ml_clamp_i(count, 0, max);
    if (arg2 > 0)
    {
        msg = (arg1 << 4) + self->unk184;
        if (self->deathmatch->unk10[self->deathmatch->unk20] == 0)
        {
            self->deathmatch->unk20 = arg1;
        }
        func_80101238(0x72, msg);
    }
    return self->deathmatch->unk10[arg1];
}

int badeathmatch_entrypoint_6(PlayerState* self)
{
    return self->deathmatch->unk21 ? 7 : self->deathmatch->unk20;
}

void badeathmatch_entrypoint_7(PlayerState* self, s32 arg1)
{
    self->deathmatch->unk20 = arg1;
}

void badeathmatch_entrypoint_8(PlayerState* self, f32 arg1)
{
    if (arg1 != 0.0f)
    {
        self->deathmatch->unk21 = 1;
    }
    else
    {
        self->deathmatch->unk21 = 0;
    }
    if (arg1 > 0.0f)
    {
        self->deathmatch->unk22 = 1;
    }
    else
    {
        self->deathmatch->unk22 = 0;
    }
    _batimer_set(self, 0xD, arg1);
    if (self->deathmatch->unk21 == 0)
    {
        event_sendToActorsOfType(0x1CD, 0x76, 0);
    }
}

s32 badeathmatch_entrypoint_9(PlayerState* self, s32 arg1)
{
    BaDeathmatch* dm = self->deathmatch;
    s32 max;
    s32 count;

    if (dm->unk21)
    {
        return _batimer_get(self, 0xD) + 0.5f;
    }
    max = dm->unk0[arg1];
    count = dm->unk10[arg1];
    return (max < 0) ? 1 : count;
}

void badeathmatch_entrypoint_10(PlayerState* self, s32 arg1, s32 arg2, s32 arg3)
{
    self->deathmatch->unk10[arg1] = arg2;
    self->deathmatch->unk0[arg1] = arg3;
}

void badeathmatch_entrypoint_11(PlayerState* self, s32 arg1, s32 arg2)
{
    if (arg2 != 0)
    {
        self->deathmatch->unk23 = (self->deathmatch->unk23 | arg1);
        return;
    }
    self->deathmatch->unk23 = (self->deathmatch->unk23 & ~arg1);
}
