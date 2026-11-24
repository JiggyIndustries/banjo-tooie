#include "core2/1EEEF00.h"

s32 func_80115610() 
{
    return 0x38;
}

void func_80115618(PlayerState* self, f32 arg1, f32 arg2)
{
    f32 sp54[3];
    f32 sp48[3];
    f32 angle;
    f32 dot;
    s32 sp3C;
    f32 sp38;
    f32 sp2C[3];

    sp3C = func_80110840(self);
    if (character_isStable(sp3C)) {
        func_800F5680(sp3C, sp54);
        if (sp54[1] > 0.6f) {
            func_801107B0(self, sp48);
            func_801107F0(self, sp2C);
            ml_vec3f_subtract(sp48, sp2C);
            ml_vec3f_normalizeMagnitude(sp48);
            dot = ml_vec3f_dot_product(sp48, sp54);
            sp38 = func_80013A7C(dot);
            angle = func_800F1DCC(90.0f, sp38);
            angle = ml_absNormalizeAngle_f(arg1 + angle + arg2);
            if (self->ncUnk3C->unk11) {
                if (self->ncUnk3C->unk0 < angle) {
                    self->ncUnk3C->unk0 = angle;
                }
            } else {
                self->ncUnk3C->unk0 = angle;
                self->ncUnk3C->unk11 = TRUE;
            }
            if (self->ncUnk3C->unk12 && self->ncUnk3C->unk4 < self->ncUnk3C->unk0) {
                self->ncUnk3C->unk4 = self->ncUnk3C->unk0;
            }
        }
    }
}

f32 func_80115750(PlayerState* self, f32 arg1)
{
    NcBaUnknown3C* mem;
    f32 diff;
    f32 min;
    f32 max;

    mem = self->ncUnk3C;
    if (mem->unk10 && !mem->unk1C) {
        func_80115618(self, arg1, mem->unk8);
        mem = self->ncUnk3C;
    }
    min = mem->unk0;
    max = mem->unk4;
    if (mem->unk11) {
        diff = func_800F1DCC(arg1, min);
        if (diff < 0.0f) {
            arg1 = min;
        }
    }
    if (self->ncUnk3C->unk12) {
        diff = func_800F1DCC(max, arg1);
        if (diff < 0.0f) {
            arg1 = max;
        }
    }
    return arg1;
}

void func_80115828(PlayerState* self, f32 arg1, f32 arg2)
{
    self->ncUnk3C->unk0 = arg1;
    self->ncUnk3C->unk4 = arg2;
    self->ncUnk3C->unk11 = TRUE;
    self->ncUnk3C->unk12 = TRUE;
}

void func_80115858(PlayerState* self, s32 arg1)
{
    self->ncUnk3C->unkC = arg1;
}

void func_80115864(PlayerState* self, s32 arg1)
{
    self->ncUnk3C->unk1C = arg1;
}

void func_80115870(PlayerState* self, f32 arg1)
{
    if (arg1 == 0.0f) {
        self->ncUnk3C->unk10 = FALSE;
    } else {
        self->ncUnk3C->unk10 = TRUE;
    }
    self->ncUnk3C->unk8 = arg1;
}

void func_801158B0(PlayerState* self, f32 arg1, f32 arg2)
{
    self->ncUnk3C->unk14 = arg1;
    self->ncUnk3C->unk18 = arg2;
}

void func_801158CC(PlayerState* arg0, f32* arg1)
{
    func_80112550(arg0, arg1);
}

void func_801158EC(f32 arg0, f32* arg1, f32* arg2, f32 arg3, f32 arg4, f32 arg5) {
    f32 phi_f0;
    f32 sp38;
    s32 pad34;
    f32 sp30;
    f32 sp2C;

    if (arg0 == *arg1) {
        *arg2 = 0.0f;
        return;
    }
    sp30 = time_getDelta();
    sp38 = func_800F1DCC(arg0, *arg1);
    if (mlAbsF(sp38) < arg5) {
        *arg2 = func_800F1344(sp38, 0.0f, arg5, 10.0f, arg4);
    }
    else {
        phi_f0 = arg3 * sp30;
        if (sp38 < 0.0f) {
            phi_f0 = -phi_f0;
        }
        *arg2 += phi_f0;
        if (*arg2 < 0.0f) {
            if (*arg2 < -arg4) {
                *arg2 = -arg4;
            }
        }
        else if (arg4 < *arg2) {
            *arg2 = arg4;
        }
    }
    sp2C = *arg2 * sp30;
    if ((mlAbsF(sp2C) > mlAbsF(sp38)) && ((sp2C * sp38) > 0.0f)) {
        *arg2 = 0.0f;
        *arg1 = arg0;
        sp2C = 0.0f;
    }
    *arg1 = ml_normalizeAngle_f(*arg1 + sp2C);
}

void func_80115A9C(PlayerState* self)
{
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp44[3];
    f32 sp3C[2];
    s32 done;

    self->ncUnk3C->unk11 = self->ncUnk3C->unk12 = FALSE;
    switch (self->ncUnk3C->unkC) {
        case 1:
            func_80115828(self, self->ncUnk3C->unk14, self->ncUnk3C->unk18);
            break;
        case 2:
            func_80115828(self, -80.0f, 80.0f);
            break;
    }
    if (self->ncUnk3C->unk1D) {
        self->ncUnk3C->unk2C += time_getDelta();
        func_801158CC(self, sp5C);
        func_801107F0(self, sp44);
        ml_getdiff_vec3f(sp50, sp44, sp5C);
        func_800F1A88(sp50, sp3C);
        if (self->ncUnk3C->unk30 < self->ncUnk3C->unk2C) {
            sp3C[0] = self->ncUnk3C->unk20;
        }
        done = mlAbsF(self->ncUnk3C->unk20 - sp3C[0]) < 1.0f;
        func_80115828(self, self->ncUnk3C->unk24, self->ncUnk3C->unk20);
        func_801158EC(self->ncUnk3C->unk20, &self->ncUnk3C->unk24, &self->ncUnk3C->unk28, 800.0f, 160.0f, 100.0f);
        func_801160DC(self, 0.0f);
        if (done) {
            self->ncUnk3C->unk1D = FALSE;
        }
    }
}

void func_80115C40(PlayerState* self, f32 arg1)
{
    if (self->ncUnk3C->unk11 && arg1 < self->ncUnk3C->unk0) {
        return;
    }
    if (self->ncUnk3C->unk12 && self->ncUnk3C->unk4 < arg1) {
        arg1 = self->ncUnk3C->unk4;
    }
    self->ncUnk3C->unk0 = arg1;
    self->ncUnk3C->unk11 = TRUE;
}

void func_80115CA4(PlayerState* self, f32 arg1)
{
    if (self->ncUnk3C->unk12 && self->ncUnk3C->unk4 < arg1) {
        return;
    }
    if (self->ncUnk3C->unk11 && arg1 < self->ncUnk3C->unk0) {
        arg1 = self->ncUnk3C->unk0;
    }
    self->ncUnk3C->unk4 = arg1;
    self->ncUnk3C->unk12 = TRUE;
}

void func_80115D08(PlayerState* self, f32 arg1, f32 arg2, f32 arg3, f32 arg4)
{
    f32 angle;
    f32 min;
    f32 max;

    angle = func_80013B7C(arg3, arg2);
    if (arg4 >= 0.0f) {
        min = angle;
        max = angle + arg4;
    } else {
        min = angle + arg4;
        max = angle - arg4;
    }
    func_801158B0(self, ml_normalizeAngle_f(min), ml_normalizeAngle_f(max));
}

void func_80115D88(PlayerState* self)
{
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    func_801107F0(self, sp34);
    func_801158CC(self, sp1C);
    ml_getdiff_vec3f(sp28, sp34, sp1C);
    func_800F1884(sp28, &self->ncUnk3C->unk24);
    self->ncUnk3C->unk28 = 0.0f;
}

void func_80115DEC(PlayerState* self, f32 arg1, f32 arg2)
{
    if (!self->ncUnk3C->unk1D) {
        func_80115D88(self);
    }
    self->ncUnk3C->unk20 = arg1;
    self->ncUnk3C->unk2C = 0.0f;
    self->ncUnk3C->unk30 = mlAbsF(func_800F1DCC(self->ncUnk3C->unk20, self->ncUnk3C->unk24)) * 1.2f / arg2;
    self->ncUnk3C->unk1D = TRUE;
}

f32 func_80115E88(PlayerState* self)
{
    return self->ncUnk3C->unk18;
}
