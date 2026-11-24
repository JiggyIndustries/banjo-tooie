#include "nc/ba/deflect.h"

void ncbadeflect_entrypoint_0(PlayerState* self, f32* center, f32 top, f32 bottom, f32 radius, f32 speed)
{
    f32 dist;
    f32 pad[2];
    f32 len;
    f32 pad2;
    f32 pos[3];
    f32 diff[3];

    func_80111094(self, pos);
    if (pos[1] + 40.0f < center[1] + bottom) {
        return;
    }
    if (center[1] + top < pos[1] - 40.0f) {
        return;
    }
    ml_vec3f_assign_value(diff, pos[0] - center[0], 0.0f, pos[2] - center[2]);
    dist = SQ(diff[0]) + SQ(diff[1]) + SQ(diff[2]);
    if (SQ(radius + 80.0f) < dist) {
        return;
    }
    dist = sqrtf(dist);
    len = ml_min_f(time_getDelta() * speed, radius + 80.0f - dist);
    if (dist == 0.0f) {
        ml_vec3f_assign_value(diff, rand_f(), 0.0f, rand_f());
    }
    ml_vec3f_set_length(diff, len);
    ml_vec3f_add(pos, diff);
    func_801110C4(self, pos);
}

void ncbadeflect_entrypoint_1(PlayerState* self, f32* arg1, f32 height, f32 radius, f32 speed)
{
    f32 dist;
    f32 pad[2];
    f32 len;
    f32 pos[3];
    f32 diff[3];
    f32 center[3];

    ml_vec3f_assign_value(center, arg1[0], arg1[1] + height, arg1[2]);
    func_80111094(self, pos);
    ml_getdiff_vec3f(diff, pos, center);
    dist = SQ(diff[0]) + SQ(diff[1]) + SQ(diff[2]);
    if (SQ(radius + 80.0f) < dist) {
        return;
    }
    dist = sqrtf(dist);
    len = ml_min_f(time_getDelta() * speed, radius + 80.0f - dist);
    if (dist == 0.0f) {
        ml_vec3f_assign_value(diff, rand_f(), rand_f(), rand_f());
    }
    ml_vec3f_set_length(diff, len);
    ml_vec3f_add(pos, diff);
    func_801110C4(self, pos);
}
