#include "nc/ba/dive.h"

s32 ncbadive_entrypoint_0() 
{
    return 0x10;
}

void ncbadive_entrypoint_1(PlayerState* self)
{
    ml_vec3f_clear(self->dive->direction);
    self->dive->time = 0.0f;
    func_801120CC(self, 4200.0f, 8400.0f, -8400.0f);
}

void ncbadive_entrypoint_2(PlayerState* self)
{
    func_801120CC(self, 2000.0f, 4000.0f, -4000.0f);
}

void func_80800080_ncbadive(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void ncbadive_entrypoint_3(PlayerState* self)
{
    f32 target[3];
    f32 pos[3];
    f32 diff[3];
    f32 offset[3];
    f32 oldPos[3];
    f32 sp38[3];
    f32 dist;
    f32 scale;

    func_801107F0(self, oldPos);
    func_80800080_ncbadive(self, target);
    ml_getdiff_vec3f(diff, oldPos, target);
    dist = ml_vec3f_magnitude(diff);
    scale = ml_map_f(self->dive->time, 0.2f, 0.5f, dist, 300.0f);
    self->dive->time += time_getDelta();
    ml_getScaledVec3f(offset, self->dive->direction, scale);
    ml_getdiff_vec3f(pos, target, offset);
    if (func_80111FD4(self, pos)) {
        func_8011309C(self, 0);
    }
    func_80800080_ncbadive(self, target);
    func_80110A68(self, sp38, target);
    func_80110790(self, sp38);
}

void ncbadive_entrypoint_4(PlayerState* self, f32* arg1)
{
    ml_vec3f_getNormalized(self->dive->direction, arg1);
}
