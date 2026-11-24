#include "nc/ba/glide.h"

void ncbaglide_entrypoint_0(PlayerState* self)
{
    func_80111590(self, 10.0f, 20.0f, 120.0f, 200.0f);
    func_80111B8C(self, 4.0f, 8.0f);
    func_80115858(self, 0);
    func_80115870(self, 0.0f);
    func_801124D0(self, 1);
}

void ncbaglide_entrypoint_1(s32 arg0)
{
}
void func_8080007C_ncbaglide(PlayerState* arg0, f32* arg1)
{
    func_80112550(arg0, arg1);
}

void ncbaglide_entrypoint_2(PlayerState* self)
{
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp54[3];
    f32 sp50;
    f32 sp44[3];
    f32 sp40;
    f32 sp34[3];
    s32 sp30;
    f32 angle;

    sp30 = func_80110840(self);
    func_8011607C(self, 1);
    func_801107F0(self, sp60);
    func_8080007C_ncbaglide(self, sp6C);
    func_80115444(self, &sp50, &sp40);
    angle = ml_absNormalizeAngle_f(func_800F5AE0(sp30));
    if (angle < 0.0f) {
        angle = ml_map_f(angle, -30.0f, -60.0f, 0.0f, 84.0f);
        func_80115828(self, angle, angle);
    } else {
        func_80115828(self, angle, angle);
    }
    ml_getdiff_vec3f(sp34, sp60, sp6C);
    func_800F1A88(sp34, sp44);
    sp44[0] = func_80115750(self, sp44[0]);
    sp44[1] = ml_normalizeAngle_f(func_801112B0(self) + 180.0f);
    func_800EEBF0(sp34, sp44, sp50);
    ml_vec3f_sum(sp60, sp6C, sp34);
    if (func_80111CC8(self, sp60)) {
        func_801138F4(self);
    }
    func_80112524(self, sp6C);
    func_80110A68(self, sp54, sp6C);
    func_80110790(self, sp54);
}
