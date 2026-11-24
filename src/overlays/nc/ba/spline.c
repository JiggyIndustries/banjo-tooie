#include "nc/ba/spline.h"

s32 ncbaspline_entrypoint_0()
{
    return 0x30;
}

Unk800C7A68* func_80800008_ncbaspline(PlayerState* self)
{
    return func_800D7520(self->spline->unk0);
}

void func_8080002C_ncbaspline(PlayerState* self)
{
    self->spline->unk0 = -1;
    self->spline->unk4 = 0.0f;
    self->spline->unk8 = 0.0f;
    self->spline->unk28 = 0;
    self->spline->unk2C = 0;
    self->spline->unk2E = self->spline->unk2F = 0;
    ml_vec3f_clear(self->spline->unkC);
    ml_vec3f_clear(self->spline->unk1C);
    self->spline->unk18 = 0.0f;
}

void ncbaspline_entrypoint_1(PlayerState* self)
{
    func_8080002C_ncbaspline(self);
}

void ncbaspline_entrypoint_2(PlayerState* self)
{
    func_801124D0(self, 1);
    func_80111B8C(self, 3.0f, 8.0f);
}

void ncbaspline_entrypoint_3(PlayerState* self)
{
    func_8080002C_ncbaspline(self);
}

void func_80800130_ncbaspline(PlayerState* self, f32 arg1[3])
{
    s32 sp1C;

    sp1C = func_80112518(self);
    func_801124D0(self, 1);
    func_80112524(self, arg1);
    func_801124D0(self, sp1C);
}

f32 func_8080017C_ncbaspline(PlayerState* self, Unk800C7A68* spline, f32 arg2[3], f32 arg3[3])
{
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 diff[3];
    f32 t;

    t = func_800C82CC(spline, arg2);
    if (t == 0.0f || t == 1.0f) {
        func_800C7A68(spline, t, sp40);
        if (t == 0.0f) {
            func_800C7A68(spline, t + 0.001f, sp34);
        } else {
            func_800C7A68(spline, t - 0.001f, sp34);
        }
        ml_getdiff_vec3f(diff, sp34, sp40);
        ml_vec3f_set_length(diff, 400.0f);
        ml_vec3f_sum(sp34, diff, sp40);
        func_800F018C(sp4C, sp40, sp34, arg2);
        return ml_vec3f_distance(sp4C, arg3);
    }
    func_800C7A68(spline, t, sp4C);
    if (t < self->spline->unk8) {
        return func_800C7B28(spline, t, self->spline->unk8, 0xF);
    } else {
        return func_800C7B28(spline, self->spline->unk8, t, 0xF);
    }
}

s32 func_80800318_ncbaspline(PlayerState* self, f32 arg1[3])
{
    f32 sp6C[3];
    f32 sp60[3];
    f32 pos[3];
    f32 dist1;
    f32 dist2;
    f32 t1;
    f32 t2;
    f32 speed;
    f32 dir;
    f32 dist;
    Unk800C7A68* spline;

    spline = func_80800008_ncbaspline(self);
    func_80800130_ncbaspline(self, pos);
    dist = func_8080017C_ncbaspline(self, spline, pos, arg1);
    t1 = func_800C7FD4(spline, self->spline->unk8, 1000.0f);
    t2 = func_800C7FD4(spline, self->spline->unk8, -1000.0f);
    func_800C7A68(spline, t1, sp6C);
    func_800C7A68(spline, t2, sp60);
    dist1 = ml_vec3f_distance(pos, sp6C);
    dist2 = ml_vec3f_distance(pos, sp60);
    speed = 0.0f;
    if (mlAbsF(dist1 - dist2) > 3.0f) {
        if (dist1 < dist2) {
            dir = 1.0f;
        } else {
            dir = -1.0f;
        }
        if (dist > 550.0f) {
            speed = ml_map_f(dist, 550.0f, 650.0f, 0.0f, 1500.0f) * dir;
        } else if (dist < 500.0f) {
            speed = ml_map_f(dist, 400.0f, 500.0f, 1500.0f, 0.0f) * -dir;
        }
        if (mlAbsF(self->spline->unk4) < mlAbsF(speed)) {
            self->spline->unk4 += (speed - self->spline->unk4) * 0.08f;
        } else {
            self->spline->unk4 = speed;
        }
        self->spline->unk8 = func_800C7FD4(spline, self->spline->unk8, self->spline->unk4);
        if ((speed > 0.0f && self->spline->unk8 == 1.0f && !self->spline->unk2F) || (speed < 0.0f && self->spline->unk8 == 0.0f && !self->spline->unk2E)) {
            return 0;
        }
    } else {
        return 1;
    }
    if (speed != 0) {
        return 1;
    }
    return 2;
}

void ncbaspline_entrypoint_4(PlayerState* self)
{
    f32 target[3];
    f32 diff[3];
    f32 scale;
    f32 pos[3];
    f32 sp34[3];

    if (self->spline->unk0 == -1) {
        return;
    }
    if (self->spline->unk2C == 1) {
        self->spline->unk2C = 2;
    }
    func_801107F0(self, pos);
    if (self->spline->unk28 == -1 || !func_80800318_ncbaspline(self, pos)) {
        self->spline->unk28 = 0;
        return;
    }
    func_800C7A68(func_80800008_ncbaspline(self), self->spline->unk8, pos);
    if (self->spline->unk18 < 1.0f) {
        scale = ml_map_f(self->spline->unk18, 0.5f, 1.0f, 0.05f, 0.01f);
        self->spline->unk18 += 30.0f * time_getDelta() * scale;
        if (self->spline->unk18 < 1.0f) {
            ml_getdiff_vec3f(diff, pos, self->spline->unkC);
            ml_vec3f_apply_scale(diff, self->spline->unk18);
            ml_vec3f_sum(pos, self->spline->unkC, diff);
        }
    }
    func_80110770(self, pos);
    func_80112524(self, target);
    func_80110A68(self, sp34, target);
    func_80110790(self, sp34);
}

void ncbaspline_entrypoint_5(PlayerState* self, void* arg1, void* arg2)
{
    if (self->spline->unk28 != 0) {
        self->spline->unk28 = -1;
    }
}

void ncbaspline_entrypoint_6(PlayerState* self, UNKncbaspline_entrypoint_6_ARG1* arg1, void* arg2)
{
    ncbaspline_entrypoint_7(self, func_800D5424(arg1->unk8));
}

void ncbaspline_entrypoint_7(PlayerState* self, s32 arg1)
{
    f32 pos[3];
    s32 posi[3];
    f32 sp34[3];
    s32 id;
    s32 type;
    Prop* prop;

    if (func_800F5C94(func_80110840(self)) == 4) {
        return;
    }
    id = func_800D542C(arg1);
    if (id == self->spline->unk28 || self->spline->unk28 == -1) {
        return;
    }
    func_801107B0(self, pos);
    ml_vec3f_to_vec3i(posi, pos);
    prop = _gccubesearch_entrypoint_14(id, posi);
    if (prop == NULL) {
        return;
    }
    _gspropctrl_entrypoint_11(prop, pos);
    type = _gspropctrl_entrypoint_13(prop);
    switch (type) {
        default:
            self->spline->unk2E = FALSE;
            self->spline->unk2F = FALSE;
            break;
        case 1:
            self->spline->unk2E = TRUE;
            self->spline->unk2F = FALSE;
            break;
        case 2:
            self->spline->unk2E = FALSE;
            self->spline->unk2F = TRUE;
            break;
        case 3:
            self->spline->unk2E = TRUE;
            self->spline->unk2F = TRUE;
            break;
    }
    self->spline->unk2D = func_801106A0(self);
    func_801107F0(self, sp34);
    ml_vec3f_copy(self->spline->unkC, sp34);
    self->spline->unk18 = 0.0f;
    self->spline->unk28 = id;
    self->spline->unk0 = _glsplinefind_entrypoint_3(pos);
    self->spline->unk8 = func_800C82CC(func_80800008_ncbaspline(self), sp34);
    self->spline->unk8 = func_800FB1EC(func_80800008_ncbaspline(self), self->spline->unk8, sp34, 0x20020);
    self->spline->unk2C = 1;
    func_800C7A68(func_80800008_ncbaspline(self), self->spline->unk8, self->spline->unk1C);
    if (func_80800318_ncbaspline(self, self->spline->unk1C) == 1) {
        func_801106A8(self, 0xE);
        func_800F7E9C(func_80110840(self), 1);
    } else {
        self->spline->unk28 = 0;
    }
}

s32 ncbaspline_entrypoint_8(PlayerState* self)
{
    return self->spline->unk28 <= 0;
}
