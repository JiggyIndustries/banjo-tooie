#include "nc/ba/bee.h"

void ncbabee_entrypoint_0(PlayerState* self)
{
    func_801120CC(self, 2000.0f, 4000.0f, -4000.0f);
    func_80111B8C(self, 4.0f, 8.0f);
    func_80115858(self, 0);
    func_80115870(self, 0.0f);
    func_801124D0(self, 1);
}

void ncbabee_entrypoint_1(s32 arg0)
{
}
void func_80800070_ncbabee(PlayerState* arg0, f32* arg1)
{
    func_80112550(arg0,arg1);
}

void ncbabee_entrypoint_2(PlayerState* self)
{
    f32 sp64[3];
    f32 sp58[3];
    f32 sp4C[3];
    f32 sp48;
    f32 sp3C[3];
    f32 sp38;
    f32 sp2C[3];
    s32 sp28;
    f32 angle;

    sp28 = func_80110840(self);
    func_8011607C(self, 1);
    func_801107F0(self, sp58);
    func_80800070_ncbabee(self, sp64);
    func_80115444(self, &sp48, &sp38);
    angle = ml_absNormalizeAngle_f(func_800F5AE0(sp28));
    func_80115828(self, angle, angle);
    ml_getdiff_vec3f(sp2C, sp58, sp64);
    func_800F1A88(sp2C, sp3C);
    sp3C[0] = func_80115750(self, sp3C[0]);
    sp3C[1] = ml_normalizeAngle_f(func_801112B0(self) + 180.0f);
    func_800EEBF0(sp2C, sp3C, sp48);
    ml_vec3f_sum(sp58, sp64, sp2C);
    if (func_80111FD4(self, sp58)) {
        func_801138F4(self);
    }
    func_80112524(self, sp64);
    func_80110A68(self, sp4C, sp64);
    func_80110790(self, sp4C);
}
