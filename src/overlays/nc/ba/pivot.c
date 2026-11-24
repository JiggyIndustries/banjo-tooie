#include "nc/ba/pivot.h"

s32 ncbapivot_entrypoint_0() 
{
    return 0x4;
}

void func_80800008_ncbapivot(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void ncbapivot_entrypoint_1(PlayerState* self)
{
    func_801120CC(self, 2000.0f, 4000.0f, -4000.0f);
    func_80111B8C(self, 4.0f, 8.0f);
    func_801124D0(self, 1);
    func_80115858(self, 1);
    func_80115870(self, 5.0f);
}

void ncbapivot_entrypoint_2(s32 arg0) 
{
}
void ncbapivot_entrypoint_3(PlayerState* self)
{
    f32 target[3];
    f32 sp60[3];
    f32 diff[3];
    f32 pos[3];
    f32 dist;
    f32 waypointDist;
    f32 angles[3];
    f32 pivot[3];

    func_8011607C(self, 1);
    func_80113978(self, 1, 0);
    func_80800008_ncbapivot(self, target);
    func_801107F0(self, pos);
    ml_vec3f_copy(pivot, target);
    if (self->waypoint->unk0) {
        waypointDist = _ncbawaypoint_entrypoint_3(self, pivot, pos);
    } else {
        waypointDist = 0.0f;
    }
    ml_getdiff_vec3f(diff, pos, pivot);
    angles[2] = ml_vec3f_magnitude(diff) + waypointDist;
    func_800F1A88(diff, angles);
    dist = func_80115358(self, angles[2]);
    angles[0] = func_80115750(self, angles[0]);
    angles[1] = func_80112C3C(self, angles[1]);
    angles[1] += func_801125E8(self);
    dist -= waypointDist;
    func_800EEBF0(diff, angles, dist);
    ml_vec3f_sum(pos, pivot, diff);
    if (func_80111FD4(self, pos)) {
        if (func_801138A0(self)) {
            if (func_801138F4(self)) {
                func_80110F44(self);
            }
        } else if (func_80115580(self, pivot) || func_80115580(self, target)) {
            if (func_801138F4(self)) {
                func_80110F44(self);
            }
        }
    }
    func_80110A68(self, sp60, target);
    func_80110790(self, sp60);
    if (waypointDist != 0.0f) {
        func_80111310(self);
    }
}
