#include "ba/yawmode.h"

s32 func_8009CF90(void) 
{
    return 0x8;
}

void func_8009CF98(PlayerState* self)
{
    yaw_init(self);
    self->unkFC->unk4 = 0.0f;
    self->unkFC->unk0 = 0;
    func_8009D2D8(self, 1);
}

void func_8009CFD8(PlayerState* self, f32 arg1)
{
    self->unkFC->unk4 = arg1;
}

void func_8009CFE8(PlayerState* self)
{
    f32 x;
    f32 delta;

    x = bastick_getX(self);
    if (mlAbsF(x) > 0.03f)
    {
        delta = ml_mapAbsRange_f(x, 0.0f, 1.0f, 1.0f, 6.0f);
    }
    else
    {
        delta = 0.0f;
    }
    yaw_setIdeal(self, yaw_getIdeal(self) + delta);
}

// Per-frame yaw control, by mode: 1 follow stick, 5 reversed, 3 keep ideal,
// 6 stick-X steering, 4 snap, 7 follow stick past threshold, 8 follow or keep current.
void func_8009D088(PlayerState* self)
{
    switch (self->unkFC->unk0) {
        case 0:
            break;
        case 1:
            if (bastick_distance(self) != 0.0f) {
                yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
            }
            yaw_update(self);
            return;
        case 5:
            if (bastick_distance(self) != 0.0f) {
                yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self) + 180.0f);
            }
            yaw_update(self);
            return;
        case 3:
            yaw_update(self);
            return;
        case 6:
            func_8009CFE8(self);
            yaw_update(self);
            return;
        case 4:
            if (bastick_distance(self) != 0.0f) {
                yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
                yaw_set(self, yaw_getIdeal(self));
            }
            yaw_update(self);
            return;
        case 7:
            if (bastick_distance(self) != 0.0f) {
                f32 stick_angle = bastick_getAngleRelativeToBanjo(self);
                if (self->unkFC->unk4 <=
                    mlAbsF(mlDiffDegF(yaw_getIdeal(self), stick_angle))) {
                    yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
                }
            }
            yaw_update(self);
            return;
        case 8:
            if (bastick_distance(self) != 0.0f) {
                yaw_setIdeal(self, bastick_getAngleRelativeToBanjo(self));
            } else {
                yaw_setIdeal(self, yaw_get(self));
            }
            yaw_update(self);
            return;
        case 9:
            yaw_update(self);
    }
}

void func_8009D2D8(PlayerState* self, s32 arg1)
{
    self->unkFC->unk0 = arg1;
}

s32 func_8009D2E4(PlayerState* self)
{
    return self->unkFC->unk0;
}

void func_8009D2F0(PlayerState* self, s32 arg1, f32 arg2)
{
    f32 sp34[3];
    f32 sp28[3];

    if (player_getFloorProperties(self) & 2)
    {
        return;
    }
    player_getFloorNormal(self, sp34);
    if (arg1)
    {
        func_800F1B78(sp28, sp34, ml_normalizeAngle_f(yaw_get(self) + 180.0f), arg2);
    }
    else
    {
        func_800F1B78(sp28, sp34, yaw_get(self), arg2);
    }
    bapitch_setIdeal(self, sp28[0]);
    baroll_setIdeal(self, sp28[2]);
}

void func_8009D3A8(PlayerState* self, s32 arg1)
{
    func_8009D2F0(self, arg1, 1.0f);
}
