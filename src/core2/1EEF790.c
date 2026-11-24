#include "core2/1EEF790.h"

s32 func_80115EA0() 
{
    return 0x5C;
}

void func_80115EA8(f32 target, f32* cur, f32* arg2, f32 arg3, f32 arg4, f32 arg5)
{
    f32 diff;
    f32 absDiff;
    f32 step;

    diff = target - *cur;
    absDiff = mlAbsF(diff);
    if (absDiff > 0.001f) {
        step = func_800FF060(diff, arg2, arg4, arg5, arg3, time_getDelta());
        if (absDiff < mlAbsF(step)) {
            *arg2 = 0.0f;
            *cur = target;
        } else {
            *cur += step;
        }
    } else {
        *arg2 = 0.0f;
        *cur = target;
    }
}

void func_80115F98(f32* arg0)
{
    arg0[0] = arg0[1] = arg0[2] = 0.0f;
}

void func_80115FB0(PlayerState* self)
{
    func_80115F98(self->ncUnk4->unk0);
    func_80115F98(self->ncUnk4->unk14);
    self->ncUnk4->unk4C = 0.0f;
    self->ncUnk4->unk50[0] = self->ncUnk4->unk50[1] = self->ncUnk4->unk4C;
    self->ncUnk4->unk2E = 0;
    self->ncUnk4->unk58 = 1.0f;
}

void func_80116024(PlayerState* self, f32* arg1)
{
    func_80116218(self, arg1);
    self->ncUnk4->unk2C = FALSE;
}

void func_80116050(PlayerState* self, f32 arg1)
{
    self->ncUnk4->unk0[1] = arg1;
    self->ncUnk4->unk14[1] = arg1 * 0.5f;
    self->ncUnk4->unk40 = arg1;
}

void func_8011607C(PlayerState* self, s32 arg1)
{
    self->ncUnk4->unk2E = arg1;
}

void func_80116088(PlayerState* self, f32* arg1)
{
    f32 pos[3];

    func_801107B0(self, pos);
    if (func_800F1E6C(pos, arg1, &self->ncUnk4->unk28)) {
        self->ncUnk4->unk2C = TRUE;
    }
}

void func_801160DC(PlayerState* self, f32 arg1)
{
    self->ncUnk4->unk20 = arg1;
    self->ncUnk4->unkC = self->ncUnk4->unk20;
    self->ncUnk4->unk24 = TRUE;
    self->ncUnk4->unk10 = self->ncUnk4->unk24;
    self->ncUnk4->unk44 = arg1;
    self->ncUnk4->unk48 = TRUE;
}

// 2D version of the spring approach.
void func_80116120(f32 *target, f32 *value, f32 *velocity, f32 unk_3, f32 unk_4, f32 unk_5)
{
    f32 delta[2];
    f32 dist;
    f32 step;
    f32 ratio;

    func_800F2388(delta, target, value);
    dist = func_800F22EC(delta);
    if (0.01f < dist) {
        step = func_800FF060(dist, velocity, unk_4, unk_5, unk_3, time_getDelta());
        if (dist < step) {
            ratio = 1.0f;
            *velocity = 0.0f;
        } else {
            ratio = step / dist;
        }
        value[0] += delta[0] * ratio;
        value[1] += delta[1] * ratio;
        return;
    }
    *velocity = 0.0f;
}

void func_80116218(PlayerState* self, f32* arg1)
{
    f32 angle;
    f32 target;
    f32 cosine;
    f32 delta[3];

    if (self->ncUnk4->unk2C) {
        angle = self->ncUnk4->unk28;
    } else {
        angle = func_800F5F50(func_80110840(self));
    }
    angle = ml_normalizeAngle_f(arg1[1] - angle + 180.0f);
    if (self->ncUnk4->unk2E) {
        if (self->ncUnk4->unk48) {
            target = self->ncUnk4->unk44;
        } else {
            target = self->ncUnk4->unk40;
        }
    } else {
        target = 0.0f;
    }
    func_80115EA8(target, &self->ncUnk4->unk34, &self->ncUnk4->unk3C, 20.0f, 40.0f, -10.0f);
    cosine = ml_cosf(angle);
    delta[0] = -ml_sinf() * self->ncUnk4->unk34;
    delta[1] = self->ncUnk4->unk34 * cosine;
    func_80116120(delta, self->ncUnk4->unk50, &self->ncUnk4->unk4C, 20.0f, 40.0f, -10.0f);
    arg1[0] += self->ncUnk4->unk58 * (self->ncUnk4->unk50[1] * 0.5f);
    arg1[1] += self->ncUnk4->unk58 * self->ncUnk4->unk50[0];
    self->ncUnk4->unk48 = FALSE;
}

void func_801163A0(PlayerState* self, f32 arg1)
{
    self->ncUnk4->unk58 = arg1;
}

