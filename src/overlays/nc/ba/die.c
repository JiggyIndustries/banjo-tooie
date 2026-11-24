#include "nc/ba/die.h"

s32 ncbadie_entrypoint_0() 
{
    return 0x4;
}

void func_80800008_ncbadie(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0, arg1);
    arg1[1] += arg0->die->height;
}

void func_80800048_ncbadie(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void ncbadie_entrypoint_1(PlayerState* self)
{
    ncbadie_entrypoint_3(self, 30.0f);
    func_80111B8C(self, 1.4f, 14.0f);
    func_80115858(self, 0);
    func_80115870(self, 5.0f);
    func_801124D0(self, 4);
}

void ncbadie_entrypoint_2(s32 arg0) 
{
}
void ncbadie_entrypoint_3(PlayerState* self, f32 height)
{
    self->die->height = height;
}

void ncbadie_entrypoint_4(PlayerState* self)
{
    f32 target[3];
    f32 diff[3];
    f32 pos[3];
    f32 sp30[3];
    f32 dist;
    f32 angles[2];
    f32 pitch;

    func_80800048_ncbadie(self, target);
    func_801107F0(self, pos);
    ml_getdiff_vec3f(diff, pos, target);
    dist = ml_vec3f_magnitude(diff);
    func_800F1A88(diff, angles);
    dist = func_80115358(self, dist);
    if (220.0f < dist) {
        dist = 220.0f;
    }
    pitch = func_80013AAC((120.0f - self->die->height) / 220.0f);
    func_80115828(self, pitch, pitch);
    angles[0] = func_80115750(self, angles[0]);
    angles[1] = func_80112C3C(self, angles[1]);
    func_800EEBF0(diff, angles, dist);
    ml_vec3f_sum(pos, target, diff);
    if (func_80111CC8(self, pos) && func_801138A0(self) && func_801138F4(self)) {
        func_80110F44(self);
    }
    func_80800008_ncbadie(self, target);
    func_80110A68(self, sp30, target);
    func_80110790(self, sp30);
}
