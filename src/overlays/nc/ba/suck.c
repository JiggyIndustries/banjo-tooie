#include "nc/ba/suck.h"

void func_80800000_ncbasuck(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void func_80800020_ncbasuck(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void ncbasuck_entrypoint_0(PlayerState* self)
{
    func_80111B8C(self, 4.0f, 8.0f);
    func_801124D0(self, 1);
    func_80115858(self, 0);
    func_80115870(self, 0.0f);
}

void ncbasuck_entrypoint_1(s32 arg0) 
{
}
s32 func_80800094_ncbasuck(PlayerState* arg0)
{
    return func_80092BC4(character_getPlayerState(func_80110840(arg0)));
}

f32 func_808000C4_ncbasuck(PlayerState* arg0)
{
    return func_80092BD0(character_getPlayerState(func_80110840(arg0)));
}

void ncbasuck_entrypoint_2(PlayerState* self)
{
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp44[3];
    f32 sp38[3];
    f32 sp34;
    f32 sp2C[2];
    f32 yaw;
    s32 sp24;

    sp24 = func_80800094_ncbasuck(self);
    func_80800020_ncbasuck(self, sp5C);
    func_801107F0(self, sp44);
    ml_getdiff_vec3f(sp50, sp44, sp5C);
    sp34 = ml_vec3f_magnitude(sp50);
    func_800F1A88(sp50, sp2C);
    if (!sp24) {
        func_80113978(self, 1, 0);
    }
    sp34 = func_80115358(self, sp34);
    sp2C[0] = func_80115750(self, sp2C[0]);
    sp2C[1] = func_80112C3C(self, sp2C[1]);
    func_80115828(self, -60.0f, 60.0f);
    sp2C[0] = func_80115750(self, sp2C[0]);
    if (sp24) {
        yaw = func_808000C4_ncbasuck(self);
        func_80112D08(self, 5, yaw - 45.0f, yaw + 45.0f);
        sp2C[1] = func_80112C3C(self, sp2C[1]);
    }
    func_800EEBF0(sp50, sp2C, sp34);
    ml_vec3f_sum(sp44, sp5C, sp50);
    if (func_80111CC8(self, sp44) && (func_801138A0(self) || func_80115580(self, sp5C)) && func_801138F4(self)) {
        func_80110F44(self);
    }
    func_80800000_ncbasuck(self, sp5C);
    func_80110A68(self, sp38, sp5C);
    func_80110790(self, sp38);
}
