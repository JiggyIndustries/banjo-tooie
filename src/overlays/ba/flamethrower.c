#include "ba/flamethrower.h"

s32 baflamethrower_entrypoint_0(void) 
{
    return 0x10;
}

void func_80800008_baflamethrower(PlayerState* self)
{
    f32 sp2C[3];
    f32 sp20[3];

    self->flamethrower->unk0(self, sp2C, sp20);
    _baflameline_entrypoint_4(self, sp2C);
    _baflameline_entrypoint_5(self, sp20);
    _baflameline_entrypoint_6(self, self->flamethrower->unk4);
    self->flamethrower->unk4 = func_800F15F8(self->flamethrower->unk4, self->flamethrower->unk8, 20.0f);
}

void func_80800088_baflamethrower(PlayerState* self, s32 arg1)
{
    s32 state = self->flamethrower->unkC;

    if ((state == 1 || state == 3) && arg1 == 3)
    {
        return;
    }
    self->flamethrower->unkC = arg1;
    switch (arg1)
    {
    case 0:
        break;
    case 1:
        self->flamethrower->unk8 = 0.0f;
        self->flamethrower->unk4 = self->flamethrower->unk8;
        func_80800008_baflamethrower(self);
        break;
    case 2:
        self->flamethrower->unk4 = 150.0f;
        self->flamethrower->unk8 = 300.0f;
        func_80800008_baflamethrower(self);
        break;
    case 3:
        self->flamethrower->unk8 = 150.0f;
        _baflameline_entrypoint_1(self);
        break;
    }
}

void baflamethrower_entrypoint_1(PlayerState* self)
{
    func_80800088_baflamethrower(self, 0);
    _baflameline_entrypoint_2(self);
}

void baflamethrower_entrypoint_2(PlayerState* self, void (*arg1)(PlayerState*, f32*, f32*))
{
    _baflameline_entrypoint_3(self);
    self->flamethrower->unk0 = arg1;
    self->flamethrower->unkC = 0;
    func_80800088_baflamethrower(self, 1);
}

void baflamethrower_entrypoint_3(PlayerState* self)
{
    func_80800088_baflamethrower(self, 0x2);
}

void baflamethrower_entrypoint_4(PlayerState* self)
{
    func_80800088_baflamethrower(self, 0x3);
}

void baflamethrower_entrypoint_5(PlayerState* self)
{
    switch (self->flamethrower->unkC)
    {
    case 1:
        break;
    case 2:
        func_80800008_baflamethrower(self);
        break;
    case 3:
        func_80800008_baflamethrower(self);
        if (self->flamethrower->unk4 == self->flamethrower->unk8)
        {
            func_80800088_baflamethrower(self, 1);
        }
        break;
    }
    _baflameline_entrypoint_7(self);
}
