#include "ba/move/thrust.h"

void func_80800000_bamovethrust(PlayerState* self, f32* dst, f32 thrust)
{
    f32 pitch = func_8009BFCC(self);

    func_800EF4E4(dst, pitch, yaw_get(self), 0.0f, 0.0f, thrust);
}

void bamovethrust_entrypoint_0(PlayerState *arg0) 
{
}

void bamovethrust_entrypoint_1(PlayerState* self)
{
    self->unkC8->unk8C = 1.0f;
    self->unkC8->unk84 = 1.0f;
    self->unkC8->unk88 = 1.0f;
}

void bamovethrust_entrypoint_2(PlayerState* self, f32 thrust)
{
    func_80800000_bamovethrust(self, self->unkC8->unk10, thrust);
}

void bamovethrust_entrypoint_3(PlayerState* self, f32 thrust)
{
    self->unkC8->unk8C = thrust;
}

void bamovethrust_entrypoint_4(PlayerState* self, f32 arg1)
{
    self->unkC8->unk84 = arg1;
}

void bamovethrust_entrypoint_5(PlayerState* self)
{
    f32 dt;
    f32 sp38[3];
    f32 sp2C[3];

    func_80800000_bamovethrust(self, sp38, self->unkC8->unk8C);
    ml_vec3f_copy(sp2C, self->unkC8->unk10);
    ml_vec3f_apply_scale(sp2C, self->unkC8->unk84);
    ml_vec3f_sum(self->unkC8->unk10, sp2C, sp38);
    dt = time_getDelta();
    self->unkC8->unk10[1] += self->unkC8->unk34[0] * dt;
    if (self->unkC8->unk10[1] < self->unkC8->unk34[1])
    {
        self->unkC8->unk10[1] = self->unkC8->unk34[1];
    }
    ml_getScaledVec3f(self->unkC8->unk28, self->unkC8->unk10, dt);
    ml_vec3f_add(self->unkC8->unk4, self->unkC8->unk28);
}

f32 bamovethrust_entrypoint_6(PlayerState* self)
{
    return self->unkC8->unk8C;
}
