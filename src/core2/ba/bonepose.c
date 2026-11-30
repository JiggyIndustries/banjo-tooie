#include "ba/bonepose.h"

f32 D_80117E90[3] = {0.0f, 0.0f, 0.0f};
f32 D_80117E9C[3] = {1.0f, 1.0f, 1.0f};
s32 D_80117EA8[2] = {0, 0};

s32 func_80098210(void) 
{
    return 0x30;
}

void func_80098218(PlayerState* self, BoneTransformList *arg1) {
    f32 sp34[3];

    switch (player_getCurrentModel(self)) {
        case 0x607:
        case 0x608:
            if (self->unkAC->unk28) {
                ml_vec3f_clear(sp34);
                sp34[0] = self->unkAC->unk0;
                func_800DFFDC(arg1, 0x2C, sp34);
                sp34[0] = self->unkAC->unk4;
                func_800DFFDC(arg1, 0x2D, sp34);
                sp34[0] = self->unkAC->unk8;
                func_800DFFDC(arg1, 0x2E, sp34);
                sp34[0] = self->unkAC->unkC;
                func_800DFFDC(arg1, 0x3D, sp34);
            }
            if (self->unkAC->unk2A) {
                boneTransformList_setBoneTranslation(arg1, 0x3C, self->unkAC->unk1C);
            }
            if (self->unkAC->unk29) {
                boneTransformList_setBoneScale(arg1, 0x3C, self->unkAC->unk10);
                if (self->unkAC->unk10[0] == self->unkAC->unk10[1] && self->unkAC->unk10[1] == self->unkAC->unk10[2] && self->unkAC->unk10[2] == 1.0f) {
                    self->unkAC->unk29 = 0;
                }
            }
            if (self->unkAC->unk2C != 1.0f) {
                boneTransformList_getBoneTranslation(arg1, 0x6C, sp34);
                ml_vec3f_assign_value(sp34, sp34[0] * self->unkAC->unk2C, sp34[1] * self->unkAC->unk2C, sp34[2] * self->unkAC->unk2C);
                boneTransformList_setBoneTranslation(arg1, 0x6C, sp34);
            }
            break;
        case 0x61C:
            break;
        case 0x623:
            break;
    }
}

void func_80098408(PlayerState* self) {
    func_80098480(self, 0, 0);
    func_80098494(self, 0.0f, 0.0f, 0.0f, 0.0f);
    func_800984F0(self, D_80117E9C);
    func_800984CC(self, D_80117E90);
    func_80098520(self, 1.0f);
}

void func_80098480(PlayerState* self, s32 arg1, s32 arg2) {
    self->unkAC->unk28 = arg1;
    self->unkAC->unk2A = arg2;
}

void func_80098494(PlayerState* self, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    self->unkAC->unk0 = arg1;
    self->unkAC->unk4 = arg2;
    self->unkAC->unk8 = arg3;
    self->unkAC->unkC = arg4;
}

void func_800984CC(PlayerState* self, f32 arg1[3]) {
    ml_vec3f_copy(self->unkAC->unk1C, arg1);
}

void func_800984F0(PlayerState* self, f32 arg1[3]) {
    self->unkAC->unk29 = 1;
    ml_vec3f_copy(self->unkAC->unk10, arg1);
}

void func_80098520(PlayerState* self, f32 arg1) {
    self->unkAC->unk2C = arg1;
}
