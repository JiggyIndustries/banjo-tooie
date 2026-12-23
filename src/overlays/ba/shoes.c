#include "ba/shoes.h"

s16 D_80800AD0_bashoes[62] = {
    29, ASSET_9DF_SPRITE_PURPLE_SPARKLE, 10242, 22, 544, 21, 25, 28, 14, 20, 20, 34, 89, 102, 38, 38, 39, 400, 400, 800, 800,
    43, 51, 64, 27, -200, 200, 282, 20482, 14, 24, 24, 43, 76, 76, 34, 64, 76, 20, 20, 27, 200, 400,
    538, -19454, 14, 32, 32, 43, 102, 102, 34, 38, 38, 10, 10, 27, 400, 1000, 794, 0, 0
};
s16 D_80800B4C_bashoes[34] = {
    29, ASSET_9DF_SPRITE_PURPLE_SPARKLE, -14334, 22, 544, 21, 25, 51, 46, -45, 0, 480, -20, 359, 580, 27, -1000, -1000, 34, 76,
    89, 12, 23, 39, 400, 400, 800, 800, 43, 115, 140, 7706, 0, 0
};
s16 D_80800B90_bashoes[34] = {
    29, ASSET_9DF_SPRITE_PURPLE_SPARKLE, -14334, 22, 544, 21, 25, 28, 46, -30, 0, 300, -30, 359, 300, 27, -500, -500, 34, 64,
    64, 12, 12, 39, 400, 400, 800, 800, 43, 94, 94, 2586, 0, 0
};
s16 D_80800BD4_bashoes[38] = {
    29, ASSET_9DE_SPRITE_WHITE_SPARKLE, 21, 25, 28, 10, -12, 0, -12, 12, 2, 12, 27, -400, -800, 34, 76, 89, 25, 25, 44, -20,
    50, -20, 20, 250, 20, 39, 400, 400, 800, 800, 43, 102, 128, 0, 0, 0
};

s32 bashoes_entrypoint_0(void)
{
    return 0x18;
}

ShoeType bashoes_entrypoint_1(PlayerState* self)
{
    return self->shoes->unk4;
}

s32 bashoes_entrypoint_2(PlayerState* self)
{
    return self->shoes->unk10;
}

void func_80800020_bashoes(PlayerState* self)
{
    bastatetimer_set(self, BA_STATE_TIMER_ID_3_TURBO_TALON, self->shoes->unk0);
    if (func_800EA068(0x800))
    {
        if (self->shoes->unk4 == SHOETYPE_TURBO_TRAINER)
        {
            func_800FC660(0x2B);
        }
    }
    else
    {
        switch (self->shoes->unk4)
        {
            case SHOETYPE_TURBO_TRAINER:
                func_800C77DC(3);
                break;
            case SHOETYPE_CLAW_CLAMBER:
                func_800C77DC(6);
                break;
            case SHOETYPE_SPRINGY_STEP:
                func_800C77DC(5);
                break;
        }
    }
}

void func_808000D4_bashoes(PlayerState* self, s32 type)
{
    _baalarm_free(self);
    func_800A0DB8(self, 1);
    if (type)
    {
        func_800C77DC(1);
        bastatetimer_set(self, BA_STATE_TIMER_ID_3_TURBO_TALON, 0.0f);
    }
}

void func_80800128_bashoes(PlayerState* self, BaFlagId flag, s32 arg2, s32 prev_type)
{
    _baalarm_new(self);
    baflag_clear(self, flag);
    func_800A0DB8(self, arg2);
    if (prev_type)
    {
        func_80800020_bashoes(self);
    }
}

void func_80800180_bashoes(PlayerState* self, BaFlagId flag)
{
    f32 prev;
    f32 now;

    prev = bastatetimer_getPrevious(self, BA_STATE_TIMER_ID_3_TURBO_TALON);
    now = bastatetimer_get(self, BA_STATE_TIMER_ID_3_TURBO_TALON);
    if (self->shoes->unk5 == 0)
    {
        _baalarm_entrypoint_3(self, prev, now);
        if (now == 0.0f && prev != now && baflag_isFalse(self, BA_FLAG_14_LOSE_BOGGY_RACE))
        {
            func_8009DE38(self, (player_getTransformation(self) == TRANSFORM_B_KAZOOIE) ? 0x4000 + SFX_59D_KAZOOIE_HATCH_FAIL : SFX_3EB_BANJO_TIMEOUT, 1.0f);
        }
    }
    if (baflag_isTrue(self, flag))
    {
        baflag_clear(self, flag);
        func_80800020_bashoes(self);
        bastatetimer_set(self, BA_STATE_TIMER_ID_3_TURBO_TALON, self->shoes->unk0);
    }
    if (bastatetimer_isDone(self, BA_STATE_TIMER_ID_3_TURBO_TALON) && self->shoes->unk5 == 0)
    {
        bashoes_entrypoint_6(self, SHOETYPE_NO_SHOES);
    }
}

void bashoes_entrypoint_3(PlayerState* self)
{
    bashoes_entrypoint_6(self,0);
}

void bashoes_entrypoint_4(PlayerState* self)
{
    s32 type;

    self->shoes->unk10 = 0;
    self->shoes->unk14 = 0.0f;
    self->shoes->unk5 = 0;
    self->shoes->unk8 = NULL;
    self->shoes->unk4 = 0;
    if (func_8008DAA8(self) && func_8009EA4C() == 2)
    {
        type = func_8009EA70();
        if (type)
        {
            bashoes_entrypoint_6(self, type);
        }
        else
        {
            bashoes_entrypoint_6(self, 1);
        }
    }
    else
    {
        bashoes_entrypoint_6(self, 1);
    }
}

void bashoes_entrypoint_5(PlayerState* self, s32 arg1)
{
    self->shoes->unk5 = arg1;
}

void bashoes_entrypoint_6(PlayerState* self, s32 type)
{
    s32 prev_type;

    prev_type = self->shoes->unk4;
    switch (prev_type)
    {
        case SHOETYPE_TURBO_TRAINER:
            func_808000D4_bashoes(self, type);
            break;
        case SHOETYPE_CLAW_CLAMBER:
            func_808000D4_bashoes(self, type);
            break;
        case SHOETYPE_SPRINGY_STEP:
            func_808000D4_bashoes(self, type);
            break;
    }
    self->shoes->unk4 = type;
    switch (type)
    {
        case 1:
            func_8009ADF0(self, 0xD, 0);
            break;
        case SHOETYPE_NO_SHOES:
            func_8009ADF0(self, 0xD, 1);
            break;
        case SHOETYPE_TURBO_TRAINER:
            func_8009ADF0(self, 0xD, 1);
            func_80800128_bashoes(self, BA_FLAG_10_TOUCHING_TURBO_TRAINERS, 2, prev_type);
            break;
        case SHOETYPE_CLAW_CLAMBER:
            func_8009ADF0(self, 0xD, 1);
            func_80800128_bashoes(self, 0x37, 3, prev_type);
            break;
        case SHOETYPE_SPRINGY_STEP:
            func_8009ADF0(self, 0xD, 1);
            func_80800128_bashoes(self, 0x38, 4, prev_type);
            break;
    }
    if (self->shoes->unk8 != NULL)
    {
        self->shoes->unk8(self, prev_type, type);
    }
}

void bashoes_entrypoint_7(PlayerState* self, void (*callback)(PlayerState *, s32, s32))
{
    self->shoes->unk8 = callback;
}

void bashoes_entrypoint_8(PlayerState* self, void (*callback)(PlayerState *, s32))
{
    self->shoes->unkC = callback;
}

s32 bashoes_entrypoint_9(PlayerState* self)
{
    return (self->shoes->unk14 > 0.0f) ? TRUE : FALSE;
}

void bashoes_entrypoint_10(PlayerState* self, f32 arg1)
{
    self->shoes->unk14 = arg1;
}

void bashoes_entrypoint_11(PlayerState* self, s32 arg1)
{
    self->shoes->unk10 = arg1;
}

void bashoes_entrypoint_12(PlayerState* self, f32 arg1)
{
    self->shoes->unk0 = arg1;
}

void bashoes_entrypoint_13(PlayerState* self)
{
    if (self->shoes->unkC != NULL)
    {
        self->shoes->unkC(self, self->shoes->unk4);
    }
    switch (self->shoes->unk4)
    {
        case 1:
            break;
        case SHOETYPE_NO_SHOES:
            if (baflag_isTrue(self, BA_FLAG_10_TOUCHING_TURBO_TRAINERS))
            {
                bashoes_entrypoint_6(self, SHOETYPE_TURBO_TRAINER);
            }
            else if (baflag_isTrue(self, 0x37))
            {
                bashoes_entrypoint_6(self, SHOETYPE_CLAW_CLAMBER);
            }
            else if (baflag_isTrue(self, 0x38))
            {
                bashoes_entrypoint_6(self, SHOETYPE_SPRINGY_STEP);
            }
            break;
        case SHOETYPE_TURBO_TRAINER:
            func_80800180_bashoes(self, BA_FLAG_10_TOUCHING_TURBO_TRAINERS);
            if (baflag_isTrue(self, 0x37))
            {
                bashoes_entrypoint_6(self, SHOETYPE_CLAW_CLAMBER);
            }
            else if (baflag_isTrue(self, 0x38))
            {
                bashoes_entrypoint_6(self, SHOETYPE_SPRINGY_STEP);
            }
            break;
        case SHOETYPE_CLAW_CLAMBER:
            timer_reachedZero(&self->shoes->unk14);
            func_80800180_bashoes(self, 0x37);
            if (baflag_isTrue(self, BA_FLAG_10_TOUCHING_TURBO_TRAINERS))
            {
                bashoes_entrypoint_6(self, SHOETYPE_TURBO_TRAINER);
            }
            else if (baflag_isTrue(self, 0x38))
            {
                bashoes_entrypoint_6(self, SHOETYPE_SPRINGY_STEP);
            }
            break;
        case SHOETYPE_SPRINGY_STEP:
            func_80800180_bashoes(self, 0x38);
            if (baflag_isTrue(self, BA_FLAG_10_TOUCHING_TURBO_TRAINERS))
            {
                bashoes_entrypoint_6(self, SHOETYPE_TURBO_TRAINER);
            }
            else if (baflag_isTrue(self, 0x37))
            {
                bashoes_entrypoint_6(self, SHOETYPE_CLAW_CLAMBER);
            }
            break;
    }
}

void bashoes_entrypoint_14(PlayerState* self)
{
    s32 temp;
    s32 temp2;

    temp = bs_nextStateHasFlag(self, 0x80);
    temp2 = func_800F6B34();
    if (!temp && !temp2)
    {
        bashoes_entrypoint_6(self, 1);
    }
}

void bashoes_entrypoint_15(PlayerState* self)
{
    if (!bs_previousStateHasFlag(self, 0x80))
    {
        self->shoes->unk8 = NULL;
        self->shoes->unkC = NULL;
        if (bashoes_entrypoint_1(self) == 1)
        {
            if (baflag_isTrue(self, BA_FLAG_10_TOUCHING_TURBO_TRAINERS))
            {
                bashoes_entrypoint_6(self, SHOETYPE_TURBO_TRAINER);
            }
            else if (baflag_isTrue(self, 0x37))
            {
                bashoes_entrypoint_6(self, SHOETYPE_CLAW_CLAMBER);
            }
            else if (baflag_isTrue(self, 0x38))
            {
                bashoes_entrypoint_6(self, SHOETYPE_SPRINGY_STEP);
            }
            else
            {
                bashoes_entrypoint_6(self, SHOETYPE_NO_SHOES);
            }
        }
    }
}

void bashoes_entrypoint_16(PlayerState* self)
{
    f32 pos[3];
    Emitter *particle;

    particle = func_800B53A4(6);
    player_getCoords(self, pos);
    func_800BABB8(particle, pos, pos, 1.0f, D_80800AD0_bashoes);
}

void bashoes_entrypoint_17(PlayerState* self)
{
    f32 pos[3];
    Emitter *particle;

    particle = func_800B53A4(0x1E);
    player_getCoords(self, pos);
    func_800BABB8(particle, pos, pos, 1.0f, D_80800B4C_bashoes);
}

void bashoes_entrypoint_18(PlayerState* self)
{
    f32 pos[3];
    Emitter *particle;

    particle = func_800B53A4(0xA);
    func_80092E08(self, pos);
    pos[1] -= 30.0f;
    func_800BABB8(particle, pos, pos, 1.0f, D_80800B90_bashoes);
}

void bashoes_entrypoint_19(PlayerState* self)
{
    f32 pos[3];
    Emitter *particle;

    particle = func_800B53A4(0xA);
    func_80092E2C(self, pos);
    pos[1] -= 30.0f;
    func_800BABB8(particle, pos, pos, 1.0f, D_80800B90_bashoes);
}

void bashoes_entrypoint_20(PlayerState* self)
{
    f32 offset[3];
    f32 pos[3];
    f32 speed;
    f32 scale;
    f32 yaw;

    player_getCoords(self, pos);
    speed = baphysics_get_horizontal_velocity(self);
    scale = ml_map_f(speed, 0.0f, 1000.0f, 10.0f, 50.0f);
    yaw = activePlayer_getYaw();
    func_800EFCD8(offset, yaw, scale);
    offset[1] = 0.0f;
    pos[0] += offset[0];
    pos[1] += offset[1];
    pos[2] += offset[2];
    pos[1] += 6.0f;
    func_800BBCB8(pos, NULL, 1.0f, 1, D_80800BD4_bashoes);
}
