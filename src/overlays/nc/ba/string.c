#include "nc/ba/string.h"

s32 ncbastring_entrypoint_0() 
{
    return 0xC;
}

void func_80800008_ncbastring(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void ncbastring_entrypoint_1(PlayerState* self)
{
    func_80111B8C(self, 4.0f, 8.0f);
    func_801124D0(self, 1);
    func_80115858(self, 1);
    func_80115870(self, 5.0f);
}

void ncbastring_entrypoint_2(s32 arg0) 
{
}
void func_8080007C_ncbastring(PlayerState* arg0, f32* arg1)
{
    func_80112550(arg0, arg1);
}

void ncbastring_entrypoint_3(PlayerState* self)
{
    f32 target[3];
    f32 diff[3];
    f32 pos[3];
    f32 sp40[3];
    f32 dist;
    f32 waypointDist;
    f32 angles[3];
    f32 minDist;
    f32 maxDist;

    func_8080007C_ncbastring(self, target);
    func_801107F0(self, pos);
    if (self->waypoint->unk0) {
        waypointDist = _ncbawaypoint_entrypoint_3(self, target, pos);
    } else {
        waypointDist = 0.0f;
    }
    ml_getdiff_vec3f(diff, pos, target);
    angles[2] = ml_vec3f_magnitude(diff) + waypointDist;
    func_800F1A88(diff, angles);
    if (waypointDist == 0.0f) {
        func_80113978(self, 1, 0);
    }
    dist = func_80115358(self, angles[2]);
    angles[0] = func_80115750(self, angles[0]);
    angles[1] = func_80112C3C(self, angles[1]);
    dist -= waypointDist;
    func_800EEBF0(diff, angles, dist);
    ml_vec3f_sum(pos, target, diff);
    if (func_80111CC8(self, pos)) {
        if (!func_801138A0(self)) {
            func_80115444(self, &minDist, &maxDist);
            func_801107F0(self, pos);
            dist = ml_vec3f_distance(pos, target);
            if (maxDist * 1.5f < angles[2] && maxDist * 1.5f < dist) {
                if (func_801138F4(self)) {
                    func_80110F44(self);
                }
            }
        } else if (func_801138F4(self)) {
            func_80110F44(self);
        }
    }
    func_80800008_ncbastring(self, target);
    func_80110A68(self, sp40, target);
    func_80110790(self, sp40);
}

void ncbastring_entrypoint_4(PlayerState* self)
{
    f32 target[3];
    f32 pos[3];
    f32 diff[3];
    f32 minDist;
    f32 maxDist;

    func_8080007C_ncbastring(self, target);
    func_801107F0(self, pos);
    ml_getdiff_vec3f(diff, pos, target);
    self->string->unk0 = self->string->unk4 = ml_vec3f_magnitude(diff);
    func_80115444(self, &minDist, &maxDist);
    if (self->string->unk0 < minDist) {
        self->string->unk8 = TRUE;
        self->string->unk4 = maxDist;
    } else if (maxDist < self->string->unk4) {
        self->string->unk8 = TRUE;
        self->string->unk0 = minDist;
    } else {
        self->string->unk8 = FALSE;
    }
}
