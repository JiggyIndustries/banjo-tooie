#include "core2/1EEEC40.h"

s32 func_80115350() 
{
    return 0x1C;
}

f32 func_80115358(PlayerState* self, f32 arg1) {
    if (arg1 < self->ncUnk14->unkC) {
        arg1 = self->ncUnk14->unkC;
    } else if (self->ncUnk14->unk10 < arg1) {
        arg1 = self->ncUnk14->unk10;
    }
    return arg1;
}

void func_8011539C(PlayerState* self, f32 arg1, f32 arg2, f32 arg3) {
    self->ncUnk14->unk0 = arg1;
    self->ncUnk14->unk4 = arg2;
    self->ncUnk14->unk8 = arg3;
    func_80115428(self, sqrtf(arg1 * arg1 + arg3 * arg3), sqrtf(arg2 * arg2 + arg3 * arg3));
}

void func_80115428(PlayerState* self, f32 arg1, f32 arg2) {
    self->ncUnk14->unk14 = arg1;
    self->ncUnk14->unk18 = arg2;
}

void func_80115444(PlayerState* self, f32* arg1, f32* arg2) {
    *arg1 = self->ncUnk14->unkC;
    *arg2 = self->ncUnk14->unk10;
}

f32 func_80115460(PlayerState* self) {
    return self->ncUnk14->unk8;
}

f32 func_8011546C(PlayerState* self) {
    return self->ncUnk14->unk0;
}

f32 func_80115478(PlayerState* self) {
    return self->ncUnk14->unk4;
}

void func_80115484(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void func_801154A4(PlayerState* self) {
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];
    f32 dist;

    if (self->ncUnk14->unkC < self->ncUnk14->unk14) {
        func_80115484(self, sp38);
        func_801107F0(self, sp44);
        ml_getdiff_vec3f(sp2C, sp44, sp38);
        dist = ml_vec3f_magnitude(sp2C);
        if (self->ncUnk14->unk14 < dist) {
            self->ncUnk14->unkC = self->ncUnk14->unk14;
        } else if (self->ncUnk14->unkC < dist) {
            self->ncUnk14->unkC = dist;
        }
    } else {
        self->ncUnk14->unkC = self->ncUnk14->unk14;
    }
    self->ncUnk14->unk10 = self->ncUnk14->unk18;
}

void func_80115564(PlayerState* self) {
    self->ncUnk14->unkC = self->ncUnk14->unk14;
    self->ncUnk14->unk10 = self->ncUnk14->unk18;
}

s32 func_80115580(PlayerState* self, f32 arg1[3]) {
    f32 sp1C[3];

    func_801107F0(self, sp1C);
    return SQ(self->ncUnk14->unk10 * 1.5f) < ml_vec3f_distance_sq(sp1C, arg1);
}

f32 func_801155E8(PlayerState* self) {
    return self->ncUnk14->unk10 * 1.5f;
}
