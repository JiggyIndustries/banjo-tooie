#include "ba/move/spline.h"

void func_80800000_bamovespline(PlayerState *self)
{
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp28[3];

    ml_vec3f_getVecFromYaw(self->unkC8->unk1C, self->unkC8->unk40[0], self->unkC8->unk34[2]);
    sp34[0] = self->unkC8->unk10[0];
    sp34[1] = 0.0f;
    sp34[2] = self->unkC8->unk10[2];
    ml_vec3f_copy(sp28, self->unkC8->unk1C);
    sp28[1] = 0.0f;
    ml_getScaledVec3f(sp4C, sp28, func_800D8840(2));
    ml_getScaledVec3f(sp40, sp34, func_800D8840(2));
    ml_vec3f_subtract(sp4C, sp40);
    ml_vec3f_apply_scale(sp4C, time_getDelta() * 30.0f);
    ml_vec3f_add(self->unkC8->unk10, sp4C);
    func_800F2168(self->unkC8->unk10, 0.0001f);
}

void func_808000F4_bamovespline(PlayerState *self, s32 state)
{
    switch (state)
    {
        case 1:
            self->unkC8->unk91 = 0;
            self->unkC8->unk92 = 0;
            self->unkC8->unkA8 = 0.0f;
            break;
        case 2:
            break;
        case 3:
            player_getCoords(self, self->unkC8->unk9C);
            break;
        case 4:
            break;
    }
    self->unkC8->unk90 = state;
}

void bamovespline_entrypoint_0(PlayerState *self, f32 dst[3])
{
    Unk800C7A68 *spline;
    f32 sp20[3];

    if (self->unkC8->unk90 == 4)
    {
        spline = func_800D7520(self->unkC8->unk94);
        func_800C810C(spline, self->unkC8->unk98, dst, sp20);
    }
    else
    {
        ml_vec3f_assign_value(dst, 0.0f, 1.0f, 0.0f);
    }
}

s32 bamovespline_entrypoint_1(PlayerState *self, f32 dist)
{
    Unk800C7A68 *spline;
    f32 sp28[3];
    f32 sp1C[3];

    if (self->unkC8->unk90 != 4)
    {
        return FALSE;
    }
    if (self->unkC8->unkA8 >= 0.0f)
    {
        return FALSE;
    }
    spline = func_800D7520(self->unkC8->unk94);
    func_800C7A68(spline, self->unkC8->unk98, (s32)sp28);
    func_800C7A68(spline, 0.0f, (s32)sp1C);
    return ml_vec3f_distance_sq(sp28, sp1C) < dist * dist;
}

s32 bamovespline_entrypoint_2(PlayerState *self)
{
    return self->unkC8->unk91;
}

s32 bamovespline_entrypoint_3(PlayerState *self)
{
    return self->unkC8->unk92;
}

s32 bamovespline_entrypoint_4(PlayerState *self)
{
    return self->unkC8->unk90 == 4;
}

void bamovespline_entrypoint_5(s32 arg0) 
{
}

void bamovespline_entrypoint_6(PlayerState *self)
{
    self->unkC8->unk90 = 0;
    func_808000F4_bamovespline(self, 1);
}

void bamovespline_entrypoint_7(PlayerState *self, s32 arg1)
{
    self->unkC8->unk94 = arg1;
}

void bamovespline_entrypoint_8(PlayerState *self)
{
    func_808000F4_bamovespline(self,0x2);
}

void bamovespline_entrypoint_9(PlayerState *self, f32 arg1)
{
    self->unkC8->unk98 = arg1;
    func_808000F4_bamovespline(self, 4);
}

void func_80800374_bamovespline(PlayerState *self)
{
    f32 speed;
    f32 angle;
    f32 yaw;
    f32 diff;
    f32 pos[3];
    f32 start[3];
    Unk800C7A68 *spline;
    f32 abs_diff;

    spline = func_800D7520(self->unkC8->unk94);
    ml_vec3f_copy(start, self->unkC8->unk9C);
    func_800C7A68(spline, self->unkC8->unk98, (s32)pos);
    yaw = func_800F1DF4(start, pos);
    if (bastick_distance(self) != 0.0f)
    {
        angle = bastick_getAngleRelativeToBanjo(self);
        abs_diff = mlAbsF(func_800F1DCC(yaw, angle));
        if (abs_diff < 90.0f)
        {
            baphysics_set_target_yaw(self, yaw);
        }
        else
        {
            baphysics_set_target_yaw(self, ml_normalizeAngle_f(yaw + 180.0f));
        }
    }
    func_80800000_bamovespline(self);
    diff = func_800F1DCC(yaw, self->unkC8->unk40[0]);
    self->unkC8->unk92 = mlAbsF(diff) > 40.0f;
    speed = ml_vec2f_magnitude(self->unkC8->unk10) * time_getDelta();
    self->unkC8->unkA8 = speed;
    ml_getdiff_vec3f(self->unkC8->unk28, pos, start);
    ml_vec3f_set_length(self->unkC8->unk28, speed);
    if (mlAbsF(diff) > 90.0f)
    {
        ml_vec3f_apply_scale(self->unkC8->unk28, -1.0f);
    }
    ml_vec3f_add(self->unkC8->unk4, self->unkC8->unk28);
    if (ml_vec3f_distance(pos, start) < ml_vec3f_distance(self->unkC8->unk4, start))
    {
        func_808000F4_bamovespline(self, 4);
    }
}

void func_8080057C_bamovespline(PlayerState *self)
{
    f32 speed;
    f32 pos[3];
    Unk800C7A68 *spline;

    if (bastick_distance(self) != 0.0f)
    {
        baphysics_set_target_yaw(self, bastick_getAngle(self));
    }
    func_80800000_bamovespline(self);
    spline = func_800D7520(self->unkC8->unk94);
    func_800C7A68(spline, self->unkC8->unk98, (s32)pos);
    speed = ml_vec2f_magnitude(self->unkC8->unk10);
    if (func_8009BB18(self) > 180.0f)
    {
        speed = -speed;
    }
    self->unkC8->unk98 = func_800C7FD4(spline, self->unkC8->unk98, speed);
    self->unkC8->unkA8 = speed;
    self->unkC8->unk91 = (speed > 0.0f) && (self->unkC8->unk98 == 1.0f);
    self->unkC8->unk92 = (speed < 0.0f) && (self->unkC8->unk98 == 0);
    func_800C7A68(spline, self->unkC8->unk98, (s32)self->unkC8->unk4);
    ml_getdiff_vec3f(self->unkC8->unk28, self->unkC8->unk4, pos);
}

void bamovespline_entrypoint_10(PlayerState *self)
{
    f32 plyr_pos[3];
    Unk800C7A68 *spline;
    s32 pad;

    switch (self->unkC8->unk90)
    {
        case 2:
            player_getCoords(self, plyr_pos);
            spline = func_800D7520(self->unkC8->unk94);
            self->unkC8->unk98 = func_800C82CC(spline, plyr_pos);
            func_808000F4_bamovespline(self, 3);
            break;
        case 3:
            func_80800374_bamovespline(self);
            break;
        case 4:
            func_8080057C_bamovespline(self);
            break;
    }
}
