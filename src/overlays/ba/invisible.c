#include "ba/invisible.h"

void func_808001BC_bainvisible(PlayerState* self);

void func_80800000_bainvisible(PlayerState* self, BaInvisibleFade* fade, s32 state)
{
    BaInvisibleFade* fade0;
    BaInvisibleFade* fade1;

    fade->state = state;
    fade1 = &self->invisible->fade[1];
    fade0 = &self->invisible->fade[0];
    switch (state)
    {
    case 0:
        if (fade0->state == 0 && fade1->state == 0)
        {
            func_8009ADF0(self, 0xC, 0);
        }
        break;
    case 2:
        if (!func_8009AD78(self, 0xC))
        {
            func_8009ADF0(self, 0xC, 1);
            bainvisible_entrypoint_1(self, 750.0f, 135.0f);
            baphysics_get_target_coords(self, self->invisible->unk0);
            self->invisible->unkC = yaw_get(self);
            fade1->unk1C = 0;
            fade1->unkC = 1.0f;
            fade1->unk4 = 0.67f;
            fade0->unk1C = 0;
            fade0->unkC = 1.0f;
            fade0->unk4 = 0.67f;
            self->invisible->unk10 = 0.0f;
            func_808001BC_bainvisible(self);
        }
        break;
    case 3:
        if (fade == fade0)
        {
            func_8009DBF0(self, SFX_65E_DISAPPEAR, 1.0f);
        }
        break;
    case 4:
        if (!func_8009AD78(self, 0xC))
        {
            func_8009ADF0(self, 0xC, 1);
            fade1->unkC = 1.0f;
            fade0->unkC = 1.0f;
        }
        fade->unk24 = fade->unkC;
        fade->unk28 = 0.0f;
        break;
    case 1:
        fade->unk1C = 0;
        fade->unk8 = 1.0f;
        break;
    }
}

void func_808001BC_bainvisible(PlayerState* self)
{
    BaInvisibleFade* fade;
    f32 speed;
    f32 turn;
    f32 scale;
    f32 sp44[3];
    f32 yaw;
    f32 alpha;
    s32 i;

    fade = self->invisible->fade;
    scale = 1.0f / time_getDelta();
    baphysics_get_target_coords(self, sp44);
    speed = ml_vec3f_horizontal_distance_zero_likely(sp44, self->invisible->unk0) * scale;
    ml_vec3f_copy(self->invisible->unk0, sp44);
    if (self->invisible->unk14 < speed)
    {
        speed = 1.0f;
    }
    else
    {
        speed = speed / self->invisible->unk14;
    }
    yaw = yaw_get(self);
    turn = mlAbsF(ml_absNormalizeAngle_f(yaw - self->invisible->unkC)) * scale;
    self->invisible->unkC = yaw;
    if (self->invisible->unk18 < turn)
    {
        turn = 1.0f;
    }
    else
    {
        turn = turn / self->invisible->unk18;
    }
    self->invisible->unk10 = (turn < speed) ? speed : turn;
    alpha = (turn < speed) ? speed : turn;
    if (fade[0].state == 3)
    {
        fade[0].unk8 = 0.255f * alpha + 0.074999996f;
    }
    if (fade[1].state == 3)
    {
        fade[1].unk8 = 0.19999999f * alpha + 0.39999998f;
    }
    for (i = 0; i < 2; i++)
    {
        if (fade[i].unk1C)
        {
            if (fade[i].unk8 < fade[i].unk10)
            {
                fade[i].unk8 = fade[i].unk10;
            }
            if (fade[i].unk14 < fade[i].unk8)
            {
                fade[i].unk8 = fade[i].unk14;
            }
        }
    }
}

s32 func_808003AC_bainvisible(BaInvisibleFade* fade)
{
    f32 diff;

    diff = fade->unk8 - fade->unkC;
    fade->unkC += diff * 0.25f;
    return func_800F214C(diff, 0.01f) == 0.0f;
}

s32 bainvisible_entrypoint_0(void)
{
    return 0x7C;
}

void bainvisible_entrypoint_1(PlayerState* self, f32 arg1, f32 arg2)
{
    self->invisible->unk14 = arg1;
    self->invisible->unk18 = arg2;
}

f32 bainvisible_entrypoint_2(PlayerState* self, s32 index)
{
    return self->invisible->fade[index].unkC;
}

void bainvisible_entrypoint_3(PlayerState* self)
{
    BaInvisibleFade* fade;

    fade = self->invisible->fade;
    func_80800000_bainvisible(self, fade, 1);
    fade++;
    func_80800000_bainvisible(self, fade, 1);
    bastatetimer_clear(self, BA_STATE_TIMER_ID_9_UNKNOWN);
}

void bainvisible_entrypoint_4(PlayerState* self)
{
    BaInvisibleFade* fade;

    fade = self->invisible->fade;
    func_80800000_bainvisible(self, fade, 0);
    fade++;
    func_80800000_bainvisible(self, fade, 0);
    bastatetimer_clear(self, BA_STATE_TIMER_ID_9_UNKNOWN);
}

void bainvisible_entrypoint_5(PlayerState* self, f32 duration)
{
    BaInvisibleFade* fade;

    fade = self->invisible->fade;
    func_80800000_bainvisible(self, fade, 2);
    fade++;
    func_80800000_bainvisible(self, fade, 2);
    bastatetimer_set(self, BA_STATE_TIMER_ID_9_UNKNOWN, duration);
}

void bainvisible_entrypoint_6(PlayerState* self)
{
    BaInvisibleFade* fade;
    s32 i;
    f32 t;

    if (self->invisible->fade[0].state == 3)
    {
        func_808001BC_bainvisible(self);
    }
    for (i = 0; i < 2; i++)
    {
        fade = &self->invisible->fade[i];
        switch (fade->state)
        {
        case 2:
            fade->unk4 -= time_getDelta();
            if (fade->unk4 < 0.0f)
            {
                func_80800000_bainvisible(self, fade, 3);
            }
            break;
        case 3:
            func_808003AC_bainvisible(fade);
            if (bastatetimer_isDone(self, BA_STATE_TIMER_ID_9_UNKNOWN))
            {
                func_80800000_bainvisible(self, fade, 1);
                func_8009DBF0(self, SFX_65D_INVISIBLE_APPEAR, 1.0f);
            }
            if (fade->unk1C)
            {
                fade->unk18 -= time_getDelta();
                if (fade->unk18 <= 0.0f)
                {
                    fade->unk1C = 0;
                }
            }
            break;
        case 4:
            fade->unk28 += time_getDelta();
            t = (fade->unk28 < fade->unk2C) ? fade->unk28 / fade->unk2C : 1.0f;
            fade->unkC = fade->unk24 + (fade->unk20 - fade->unk24) * t;
            break;
        case 1:
            if (func_808003AC_bainvisible(fade))
            {
                func_80800000_bainvisible(self, fade, 0);
            }
            break;
        }
    }
}

void bainvisible_entrypoint_7(PlayerState* self, s32 mask, f32 min, f32 max, f32 duration)
{
    BaInvisibleFade* fade;
    s32 active;

    active = (duration != 0.0f) ? TRUE : FALSE;
    if (mask & 1)
    {
        fade = &self->invisible->fade[0];
        fade->unk1C = active;
        fade->unk18 = duration;
        fade->unk10 = min;
        fade->unk14 = max;
    }
    if (mask & 2)
    {
        fade = &self->invisible->fade[1];
        fade->unk1C = active;
        fade->unk18 = duration;
        fade->unk10 = min;
        fade->unk14 = max;
    }
}

void func_808007CC_bainvisible(PlayerState* self, BaInvisibleFade* fade, f32 target, f32 duration)
{
    func_80800000_bainvisible(self, fade, 4);
    fade->unk20 = target;
    fade->unk2C = duration;
}

void bainvisible_entrypoint_8(PlayerState* self, s32 mask, f32 target, f32 duration)
{
    if (mask & 1)
    {
        func_808007CC_bainvisible(self, &self->invisible->fade[0], target, duration);
    }
    if (mask & 2)
    {
        func_808007CC_bainvisible(self, &self->invisible->fade[1], target, duration);
    }
}

void bainvisible_entrypoint_9(PlayerState** list, s32 count, f32 pos[3])
{
    f32 sp7C[3];
    f32 dist[8];
    s32 i;
    s32 j;
    PlayerState* player;
    f32 d;

    for (i = 0; i < count; i++)
    {
        baphysics_get_target_coords(list[i], sp7C);
        d = ml_vec3f_horizontal_distance_squared_zero_likely(sp7C, pos);
        player = list[i];
        for (j = i; j > 0 && dist[j - 1] < d; j--)
        {
            list[j] = list[j - 1];
            dist[j] = dist[j - 1];
        }
        list[j] = player;
        dist[j] = d;
    }
}
