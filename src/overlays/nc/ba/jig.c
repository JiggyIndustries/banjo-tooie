#include "nc/ba/jig.h"

s32 ncbajig_entrypoint_0() 
{
    return 0xC;
}

void func_80800008_ncbajig(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void func_80800028_ncbajig(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void ncbajig_entrypoint_1(PlayerState* self)
{
    func_80111B8C(self, 1.8f, 14.0f);
    self->jig->maxDist = 290.0f;
    self->jig->pitch = 12.0f;
    func_80115858(self, 0);
    func_80115870(self, 5.0f);
    func_801124D0(self, 5);
}

void ncbajig_entrypoint_2(s32 arg0) 
{
}
void ncbajig_entrypoint_3(PlayerState* self)
{
    f32 target[3];
    f32 diff[3];
    f32 pos[3];
    f32 sp38[3];
    f32 dist;
    f32 angles[2];
    f32 maxDist;
    f32 pitch;

    func_80800028_ncbajig(self, target);
    func_801107F0(self, pos);
    ml_getdiff_vec3f(diff, pos, target);
    dist = ml_vec3f_magnitude(diff);
    func_800F1A88(diff, angles);
    dist = func_80115358(self, dist);
    maxDist = self->jig->maxDist;
    if (maxDist < dist) {
        dist = maxDist;
    }
    pitch = self->jig->pitch;
    func_80115828(self, pitch, pitch);
    angles[0] = func_80115750(self, angles[0]);
    angles[1] = func_80112C3C(self, angles[1]);
    func_800EEBF0(diff, angles, dist);
    ml_vec3f_sum(pos, target, diff);
    if (func_80111CC8(self, pos) && func_801138A0(self) && func_801138F4(self)) {
        func_80110F44(self);
    }
    func_80800008_ncbajig(self, target);
    func_80110A68(self, sp38, target);
    func_80110790(self, sp38);
}
