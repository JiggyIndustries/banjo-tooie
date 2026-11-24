#include "core2/1EEBA50.h"

s32 func_80112160() 
{
    return 0x34;
}

f32 func_80112168(PlayerState* self, f32 arg1[3]) {
    f32 sp2C;
    f32 sp20[3];
    s32 character;

    character = func_80110840(self);
    sp2C = func_800F5BC4(character, arg1);
    character_getCoords(character, sp20);
    ml_vec3f_add(arg1, sp20);
    return sp2C;
}

void func_801121B8(PlayerState* arg0, f32* arg1)
{
    func_80112168(arg0,arg1);
}

void func_801121D8(PlayerState* self, f32 arg1[3]) {
    character_getCoords(func_80110840(self), arg1);
}

void func_80112204(PlayerState* self, f32 arg1[3]) {
    f32 sp1C[3];

    func_80112168(self, arg1);
    func_800F5470(func_80110840(self), sp1C);
    arg1[0] = sp1C[0];
    arg1[2] = sp1C[2];
}

void func_80112250(PlayerState* self, f32 arg1[3]) {
    f32 sp44[3];
    f32 sp38[3];
    f32 dist;
    f32 length;
    f32 angle;
    s32 character;

    character = func_80110840(self);
    func_80112168(self, arg1);
    func_801107F0(self, sp38);
    dist = ml_vec3f_distance(sp38, arg1);
    ml_vec3f_assign_value(sp44, 0.0f, 200.0f, 0.0f);
    func_800F51F0(character, (s32)sp44, (s32)sp44);
    length = ml_map_f(dist, 700.0f, 1500.0f, 100.0f, 200.0f);
    angle = ml_absNormalizeAngle_f(func_800F5AE0(character));
    if (angle < 0.0f) {
        length *= ml_map_f(angle, -30.0f, -60.0f, 1.0f, 0.0f);
    }
    ml_vec3f_set_length(sp44, length);
    ml_vec3f_add(arg1, sp44);
}

void func_80112354(PlayerState* self, f32 arg1[3]) {
    func_80112168(self, arg1);
    arg1[0] = self->ncUnk30->unk28[0];
    arg1[2] = self->ncUnk30->unk28[2];
}

void func_80112398(PlayerState* self) {
    self->ncUnk30->unk0 = 0;
    func_801124D0(self, 1);
    ml_vec3f_clear(self->ncUnk30->unk4);
}

void func_801123D4(PlayerState* self) {
    f32 sp2C[3];

    switch (self->ncUnk30->unk0) {
        case 1:
        case 5:
            func_801121B8(self, sp2C);
            break;
        case 4:
            func_801121D8(self, sp2C);
            break;
        case 3:
            func_80112250(self, sp2C);
            break;
        case 2:
            func_80112204(self, sp2C);
            break;
        case 6:
            func_80112354(self, sp2C);
            break;
    }
    if (func_8010FFD0(func_80110898(self))) {
        ml_vec3f_copy(self->ncUnk30->unk4, sp2C);
    } else {
        func_80111F70(self, sp2C, self->ncUnk30->unk4, &self->ncUnk30->unk10, &self->ncUnk30->unk14);
    }
}

void func_801124D0(PlayerState* self, s32 arg1) {
    if (arg1 == 6) {
        func_801121B8(self, self->ncUnk30->unk28);
    }
    self->ncUnk30->unk0 = arg1;
}

s32 func_80112518(PlayerState* self) {
    return self->ncUnk30->unk0;
}

void func_80112524(PlayerState* self, f32 arg1[3]) {
    ml_vec3f_copy(arg1, self->ncUnk30->unk4);
}

void func_80112550(PlayerState* arg0, f32* arg1)
{
    func_80112168(arg0,arg1);
}

void func_80112570(PlayerState* self, f32 arg1[3], f32 arg2) {
    ml_vec3f_copy(self->ncUnk30->unk18, arg1);
    self->ncUnk30->unk24 = arg2;
}
