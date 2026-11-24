#include "nc/ba/spiral.h"

s32 ncbaspiral_entrypoint_0() 
{
    return 0x10;
}

void func_80800008_ncbaspiral(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void func_80800028_ncbaspiral(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void ncbaspiral_entrypoint_1(PlayerState* self)
{
    func_80111B8C(self, 4.0f, 8.0f);
    func_801124D0(self, 1);
    func_80115858(self, 1);
    func_80115870(self, 5.0f);
    ml_vec3f_clear(self->spiral->center);
    self->spiral->unk0 = -1;
}

void ncbaspiral_entrypoint_2(s32 arg0) 
{
}
void ncbaspiral_entrypoint_3(PlayerState* self)
{
    f32 target[3];
    f32 diff[3];
    f32 pos[3];
    f32 sp30[3];
    f32 dist;
    f32 angles[2];
    f32 yaw;

    func_80800028_ncbaspiral(self, target);
    func_801107F0(self, pos);
    ml_getdiff_vec3f(diff, pos, target);
    dist = ml_vec3f_magnitude(diff);
    func_800F1A88(diff, angles);
    dist = func_80115358(self, dist);
    angles[0] = func_80115750(self, angles[0]);
    func_800F1E6C(self->spiral->center, target, &yaw);
    func_80112D08(self, 5, yaw - 10.0f, yaw + 10.0f);
    angles[1] = func_80112C3C(self, angles[1]);
    func_800EEBF0(diff, angles, dist);
    ml_vec3f_sum(pos, target, diff);
    if (func_80111CC8(self, pos) && (func_801138A0(self) || func_80115580(self, target)) && func_801138F4(self)) {
        func_80110F44(self);
    }
    func_80800008_ncbaspiral(self, target);
    func_80110A68(self, sp30, target);
    func_80110790(self, sp30);
}

void ncbaspiral_entrypoint_4(PlayerState* self, f32* arg1)
{
    ml_vec3f_copy(self->spiral->center, arg1);
    self->spiral->unk0 = -1;
}

void ncbaspiral_entrypoint_5(PlayerState* self, s32 arg1)
{
    s32 sp2C;
    Prop* prop;
    f32 pos[3];

    if (arg1 != self->spiral->unk0) {
        func_800A5800(arg1);
        _cadbfunc_entrypoint_24(&sp2C);
        func_801107B0(self, pos);
        prop = _gccubesearch_entrypoint_1(sp2C + 0x1D1, pos);
        _gspropctrl_entrypoint_11(prop, self->spiral->center);
        self->spiral->unk0 = arg1;
    }
}
