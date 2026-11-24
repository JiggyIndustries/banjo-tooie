#include "ba/squash.h"

typedef struct {
    u8 index;
    u8 pad_1[3];
    f32 time;
    f32 scale;
} SquashState30;

void func_80800140_basquash();

s32 D_808006B0_basquash[5] = {0x13041D, 0x1B0016, 0x7FFF0001, 0x12C157C, 0};
u8 D_808006C4_basquash[44] = {0x0,  0xB, 0x1, 0x0, 0x1,  0x80, 0x2,  0x0, 0x0, 0x11, 0x0,
                              0x0,  0x0, 0xB, 0x0, 0xC0, 0x1,  0x40, 0x2, 0x0, 0x0,  0x11,
                              0x0,  0x0, 0x0, 0xB, 0x0,  0x80, 0x1,  0x0, 0x2, 0x0,  0x0,
                              0x11, 0x0, 0x0, 0x0, 0x0,  0x0,  0x0,  0x0, 0x0, 0x0,  0x0};

s32 basquash_entrypoint_0() 
{
    return 0xC;
}

void func_80800008_basquash(PlayerState* self, s32 state)
{
    switch (state)
    {
    case 1:
        self->squash->unk4 = 0.0f;
        self->squash->unk8 = 0;
        func_8009ADF0(self, 0xA, 0);
        break;
    case 2:
        self->squash->unk0 = 0;
        self->squash->unk4 = 5.0f;
        self->squash->unk8 = 1.0f;
        func_8009ADF0(self, 0xA, 1);
        break;
    case 3:
        self->squash->unk4 = 1.7f;
        break;
    }
    self->squash->state = state;
}

void basquash_entrypoint_1(s32 arg0) {}

void basquash_entrypoint_2(PlayerState* self)
{
    self->squash->unk2 = 0;
    self->squash->state = 0;
    func_80800008_basquash(self, 1);
}

void basquash_entrypoint_3(PlayerState* self, s32 arg1)
{
    self->squash->unk2 = arg1;
    func_80800008_basquash(self, 2);
}

// Spring-back phase: plays a sound at each step and computes the wobbling scale.
void func_80800140_basquash(player) u8 *player;
{
    s32 pad[2]; // Matching: padding local needed for the stack layout.
    f32 phase;
    f32 wave;
    s32 step;
    SquashState30 *squash;
    f32 amplitude;
    f32 wave_phase;
    squash = *(SquashState30 **) (player + 0x11C);
    step = (s32) (squash->time / 0.5666666627f);
    if (step != squash->index) {
        func_8009D454(player, (u8) func_8009D454(player, 0, ((u8 *)&D_808006B0_basquash)),
                      D_808006C4_basquash + step * 12);
        squash = *(SquashState30 **) (player + 0x11C);
    }
    squash->index = step;
    phase = ml_remainder_f((*(SquashState30 **) (player + 0x11C))->time, 0.5666666627f);
    wave_phase = func_800F0F9C(phase, 0.15f);
    wave = func_80013970(wave_phase * 360.0f);
    amplitude = ml_map_f(phase, 0.0f, 0.5666666627f, 0.0f, 0.6f);
    (*(SquashState30 **) (player + 0x11C))->scale = wave * amplitude + (f32) step / 3.0f;
}

void func_80800260_basquash(PlayerState* self)
{
    f32 sp44;
    f32 sp40;
    Unkfunc_800E0960_1* model;
    s32 sp38;
    s32 sp34;
    s32 sp30;

    sp30 = 0;
    sp34 = 0;
    sp38 = 0;
    model = func_80092AD8(self);
    func_800E0AF0(model, 1);
    sp44 = ml_max_f(ml_mapRange_f(self->squash->unk8, 0.0f, 1.0f, 1, 0.08f), 0.08f);
    sp40 = 1 / sp44;
    switch (func_80092B80(self))
    {
    case 0x607:
    case 0x608:
    case 0x61F:
        sp38 = 1;
        break;
    case 0x61C:
    case 0x83A:
        sp34 = 1;
        break;
    case 0x60C:
        sp30 = 1;
        break;
    }
    switch (self->squash->unk2)
    {
    case 1:
        if (sp30)
        {
            func_800E0B8C(model, 0x43, 1.0f, 1.0f, sp44, 1.0f);
        }
        else if (sp34)
        {
            func_800E0B8C(model, 0x6B, 1.0f, 1.0f, sp44, 1.0f);
        }
        else if (sp38)
        {
            func_800E0B8C(model, 1, 1.0f, 1.0f, sp44, 1.0f);
            func_800E0B8C(model, 0x1C, 1.0f, 1.0f, sp40, 1.0f);
            func_800E0B8C(model, 0xE, 1.0f, 1.0f, sp40, 1.0f);
        }
        else
        {
            func_800E0B8C(model, 1, 1.0f, 1.0f, sp44, 1.0f);
            func_800E0B8C(model, 0x1C, 1.0f, 1.0f, sp40, 1.0f);
            func_800E0B8C(model, 0xE, 1.0f, 1.0f, sp40, 1.0f);
        }
        break;
    case 2:
        func_800E0B8C(model, 3, 1.0f, sp44, 1.0f, 1.0f);
        if (sp38 || sp34)
        {
            func_800E0B8C(model, 0xA, 1.0f, sp40, sp44, 1.0f);
            func_800E0B8C(model, 0x18, 1.0f, sp40, sp44, 1.0f);
            func_800E0B8C(model, 0xE, 1.0f, sp40, sp44, 1.0f);
            func_800E0B8C(model, 0x1C, 1.0f, sp40, sp44, 1.0f);
        }
        break;
    }
}

void basquash_entrypoint_4(PlayerState* self)
{
    timer_reachedZero(&self->squash->unk4);
    switch (self->squash->state)
    {
    case 1:
        break;
    case 2:
        func_80800260_basquash(self);
        if (self->squash->unk4 == 0.0f)
        {
            func_80800008_basquash(self, 3);
        }
        break;
    case 3:
        func_80800140_basquash(self);
        func_80800260_basquash(self);
        if (self->squash->unk4 == 0.0f)
        {
            func_80800008_basquash(self, 1);
        }
        break;
    }
}
