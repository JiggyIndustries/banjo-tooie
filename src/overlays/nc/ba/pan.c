#include "nc/ba/pan.h"

s32 ncbapan_entrypoint_0() 
{
    return 0x4;
}

void func_80800008_ncbapan(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void func_80800028_ncbapan(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void func_80800048_ncbapan(PlayerState* self)
{
    f32 pos[3];
    f32 diff[3];
    f32 target[3];

    func_801107F0(self, pos);
    func_80800028_ncbapan(self, target);
    ml_getdiff_vec3f(diff, pos, target);
    func_800F1EA4(diff, &self->pan->yaw);
}

void ncbapan_entrypoint_1(PlayerState* self)
{
    func_801120CC(self, 2000.0f, 4000.0f, -4000.0f);
    func_80111B8C(self, 4.0f, 8.0f);
    func_801124D0(self, 1);
    func_80115858(self, 1);
    func_80115870(self, 5.0f);
    func_80800048_ncbapan(self);
}

void ncbapan_entrypoint_2(s32 arg0) 
{
}
void ncbapan_entrypoint_3(PlayerState* self)
{
    f32 target[3];
    f32 diff[3];
    f32 pos[3];
    f32 sp30[3];
    f32 dist;
    f32 angles[2];
    f32 yaw;

    func_80800028_ncbapan(self, target);
    func_801107F0(self, pos);
    ml_getdiff_vec3f(diff, pos, target);
    dist = ml_vec3f_magnitude(diff);
    func_800F1A88(diff, angles);
    func_80113978(self, 1, 0);
    dist = func_80115358(self, dist);
    angles[0] = func_80115750(self, angles[0]);
    yaw = func_80112C3C(self, angles[1]);
    if (yaw != angles[1]) {
        self->pan->yaw = yaw;
    }
    angles[1] = self->pan->yaw;
    func_800EEBF0(diff, angles, dist);
    ml_vec3f_sum(pos, target, diff);
    if (func_80111FD4(self, pos)) {
        if ((func_801138A0(self) || func_80115580(self, target)) && func_801138F4(self)) {
            func_80110F44(self);
        }
        func_80800048_ncbapan(self);
    }
    func_80800008_ncbapan(self, target);
    func_80110A68(self, sp30, target);
    func_80110790(self, sp30);
}
