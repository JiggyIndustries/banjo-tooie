#include "nc/ba/climb.h"

s32 ncbaclimb_entrypoint_0()
{
    return 0x4;
}

void func_80800008_ncbaclimb(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void func_80800028_ncbaclimb(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void ncbaclimb_entrypoint_1(PlayerState* self)
{
    func_80111B8C(self, 4.0f, 8.0f);
    func_801124D0(self, 2);
    func_80115858(self, 0);
    func_80115870(self, 0.0f);
}

void ncbaclimb_entrypoint_2(s32 arg0)
{
}

void ncbaclimb_entrypoint_3(PlayerState* self)
{
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp54[3];
    f32 sp48[3];
    f32 sp44;
    f32 sp3C[2];
    f32 yaw;
    s32 sp34;

    sp34 = func_8009861C(character_getPlayerState(func_80110840(self))) == 2;
    if (!sp34) {
        func_80113978(self, 1, 0);
    }
    func_80800028_ncbaclimb(self, sp6C);
    func_801107F0(self, sp54);
    ml_getdiff_vec3f(sp60, sp54, sp6C);
    sp44 = ml_vec3f_magnitude(sp60);
    func_800F1A88(sp60, sp3C);
    sp44 = func_80115358(self, sp44);
    sp3C[0] = func_80115750(self, sp3C[0]);
    sp3C[1] = func_80112C3C(self, sp3C[1]);
    func_80115828(self, -60.0f, 60.0f);
    sp3C[0] = func_80115750(self, sp3C[0]);
    if (sp34) {
        yaw = func_800F1DCC(func_801112B0(self), 180.0f);
        func_80112D08(self, 5, yaw - 45.0f, yaw + 45.0f);
        sp3C[1] = func_80112C3C(self, sp3C[1]);
    }
    func_800EEBF0(sp60, sp3C, sp44);
    ml_vec3f_sum(sp54, sp6C, sp60);
    if (func_80111CC8(self, sp54) && (func_801138A0(self) || func_80115580(self, sp6C)) && func_801138F4(self)) {
        func_80110F44(self);
    }
    func_80800008_ncbaclimb(self, sp6C);
    func_80110A68(self, sp48, sp6C);
    func_80110790(self, sp48);
}
