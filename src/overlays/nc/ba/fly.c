#include "nc/ba/fly.h"

s32 ncbafly_entrypoint_0(void) 
{
    return 0x4;
}

void ncbafly_entrypoint_1(DynCam* self)
{
    func_80111590(self, 10.0f, 20.0f, 120.0f, 200.0f);
    ncbafly_entrypoint_4(self, 2.0f, 800.0f, 350.0f);
#ifdef AVOID_UB
    ncbafly_entrypoint_5(self);
#else
    ncbafly_entrypoint_5(self, 0);
#endif
    func_80111B8C(self, 4.0f, 8.0f);
    func_80115858(self, 0);
    func_80115870(self, 0.0f);
    func_801124D0(self, 1);
}

void ncbafly_entrypoint_2(DynCam *arg0) 
{
}

void func_808000A4_ncbafly(DynCam* arg0, f32* arg1)
{
    func_80112550(arg0,arg1);
}

void ncbafly_entrypoint_3(DynCam* self)
{
    f32 target[3];
    f32 pos[3];
    f32 sp54[3];
    f32 dist;
    f32 angles[3];
    f32 sp40;
    f32 diff[3];
    s32 chr;
    f32 angle;

    chr = func_80110840(self);
    func_8011607C(self, 1);
    func_801107F0(self, pos);
    func_808000A4_ncbafly(self, target);
    func_80115444(self, &dist, &sp40);
    angle = ml_absNormalizeAngle_f(func_800F5AE0(chr));
    if (angle < 0.0f) {
        angle = ml_map_f(angle, -30.0f, -60.0f, 0.0f, 84.0f);
        func_80115828(self, angle, angle);
    } else {
        func_80115828(self, angle, angle);
    }
    ml_getdiff_vec3f(diff, pos, target);
    func_800F1A88(diff, angles);
    angles[0] = func_80115750(self, angles[0]);
    angles[1] = ml_normalizeAngle_f(func_801112B0(self) + 180.0f);
    func_800EEBF0(diff, angles, dist);
    ml_vec3f_sum(pos, target, diff);
    if (func_80111CC8(self, pos)) {
        func_801138F4(self);
    }
    func_80112524(self, target);
    func_80110A68(self, sp54, target);
    func_80110790(self, sp54);
}

void ncbafly_entrypoint_4(DynCam* self, f32 arg1, f32 arg2, f32 arg3)
{
}

void ncbafly_entrypoint_5(DynCam* self)
{
}
