#include "nc/ba/target.h"

s32 ncbatarget_entrypoint_0() 
{
    return 0x10;
}

void func_80800008_ncbatarget(PlayerState* arg0, f32* arg1)
{
    f32 diff[3];

    func_80112524(arg0, arg1);
    ml_getdiff_vec3f(diff, arg0->target->position, arg1);
    ml_vec3f_translate_scale(arg1, diff, arg0->target->unkC);
}

void func_80800058_ncbatarget(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void ncbatarget_entrypoint_1(PlayerState* self)
{
    func_801120CC(self, 2000.0f, 4000.0f, -4000.0f);
    func_80111B8C(self, 4.0f, 8.0f);
    func_801124D0(self, 1);
    func_80115858(self, 1);
    func_80115870(self, 5.0f);
    ml_vec3f_clear(self->target->position);
    self->target->unkC = 0.5f;
    func_8011607C(self, 1);
}

void ncbatarget_entrypoint_2(s32 arg0) 
{
}
void ncbatarget_entrypoint_3(PlayerState* self)
{
    f32 lookAt[3];
    f32 target[3];
    f32 diff[3];
    f32 pos[3];
    f32 sp34[3];
    f32 dist;
    f32 angles[2];
    f32 yaw;

    func_8011607C(self, 1);
    func_80800058_ncbatarget(self, target);
    func_80800008_ncbatarget(self, lookAt);
    func_801107F0(self, pos);
    ml_getdiff_vec3f(diff, pos, target);
    dist = ml_vec3f_magnitude(diff);
    func_800F1A88(diff, angles);
    dist = func_80115358(self, dist);
    angles[0] = func_80115750(self, angles[0]);
    func_800F1E6C(self->target->position, target, &yaw);
    func_80112D08(self, 5, yaw, yaw);
    angles[1] = func_80112C3C(self, angles[1]);
    func_800EEBF0(diff, angles, dist);
    ml_vec3f_sum(pos, target, diff);
    if (func_80111FD4(self, pos) && func_801138A0(self) && func_801138F4(self)) {
        func_80110F44(self);
    }
    func_80110A68(self, sp34, lookAt);
    func_80110790(self, sp34);
}

void ncbatarget_entrypoint_4(PlayerState* self, f32 arg1)
{
    self->target->unkC = arg1;
}

void ncbatarget_entrypoint_5(PlayerState* self, f32* arg1)
{
    ml_vec3f_copy(self->target->position, arg1);
}
