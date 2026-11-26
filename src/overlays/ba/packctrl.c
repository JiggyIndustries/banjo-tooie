#include "ba/packctrl.h"

s32 bapackctrl_entrypoint_0(void) 
{
    return 0x20;
}

void func_80800008_bapackctrl(PlayerState* self)
{
    f32 scale[3];

    if (bapackctrl_entrypoint_1(self)) {
        ml_vec3f_assign_value(scale, 1.7f, 1.7f, 2.6f);
    } else {
        ml_vec3f_assign_value(scale, 1.0f, 1.0f, 1.0f);
    }
    func_800984F0(self, scale);
}

s32 bapackctrl_entrypoint_1(PlayerState* self)
{
    return func_8009EA58();
}

void bapackctrl_entrypoint_2(PlayerState* self)
{
    bapackctrl_entrypoint_5(self,0);
}

void bapackctrl_entrypoint_3(PlayerState* self)
{
    self->packctrl->unk0 = self->packctrl->unk4 = self->packctrl->unk8 = self->packctrl->unkC;
    ml_vec3f_clear(self->packctrl->unk10);
    func_80800008_bapackctrl(self);
    self->packctrl->unk1C = 0;
    bapackctrl_entrypoint_5(self, 1);
}

void bapackctrl_entrypoint_4(PlayerState* self, s32 arg1)
{
    func_8009EADC(arg1);
    func_80800008_bapackctrl(self);
}

void bapackctrl_entrypoint_5(PlayerState* self, s32 arg1)
{
    self->packctrl->unk1C = arg1;
    switch (arg1) {
    case 0:
        func_80098480(self, 0, 0);
        break;
    case 1:
        func_80098480(self, 0, 0);
        break;
    case 2:
        func_80098480(self, 1, 0);
        self->packctrl->unk0 = 80.0f;
        self->packctrl->unk4 = 13.0f;
        self->packctrl->unk8 = 50.0f;
        self->packctrl->unkC = 40.0f;
        break;
    case 3:
        func_80098480(self, 1, 1);
        self->packctrl->unk0 = 80.0f;
        self->packctrl->unk4 = 13.0f;
        self->packctrl->unk8 = 50.0f;
        self->packctrl->unkC = 40.0f;
        ml_vec3f_assign_value(self->packctrl->unk10, 0.0f, -0.2f, -0.4f);
        break;
    case 4:
        func_80098480(self, 1, 1);
        self->packctrl->unk0 = 50.0f;
        self->packctrl->unk4 = 13.0f;
        self->packctrl->unk8 = 50.0f;
        self->packctrl->unkC = 40.0f;
        ml_vec3f_assign_value(self->packctrl->unk10, 0.0f, -0.2f, -0.4f);
        break;
    case 5:
        func_80098480(self, 1, 1);
        self->packctrl->unkC = 0.0f;
        self->packctrl->unk0 = self->packctrl->unk4 = self->packctrl->unk8 = self->packctrl->unkC;
        ml_vec3f_clear(self->packctrl->unk10);
        break;
    }
    func_80098494(self, self->packctrl->unk0, self->packctrl->unk4, self->packctrl->unk8, self->packctrl->unkC);
    func_800984CC(self, self->packctrl->unk10);
}
