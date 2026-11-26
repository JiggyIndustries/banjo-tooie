#include "nc/fixposrot.h"

NcFixPosRot* ncfixposrot_entrypoint_0(void)
{
    NcFixPosRot* self;

    self = heap_alloc(sizeof(NcFixPosRot));
    ml_vec3f_clear(self->position);
    ml_vec3f_clear(self->rotation);
    self->unk18 = 0;
    return self;
}

void ncfixposrot_entrypoint_1(NcFixPosRot* self) 
{
    heap_free(self);
}
void ncfixposrot_entrypoint_2(NcFixPosRot* self, f32* target)
{
    func_800F18FC(target, self->position, self->rotation);
    self->rotation[0] = ml_normalizeAngle_f(-self->rotation[0]);
    self->rotation[2] = 0.0f;
}

void ncfixposrot_entrypoint_3(NcFixPosRot* self, f32 roll)
{
    self->rotation[2] = ml_normalizeAngle_f(roll);
}

void ncfixposrot_entrypoint_4(NcFixPosRot* self, f32* rotation)
{
    ml_vec3f_copy(self->rotation, rotation);
}

void ncfixposrot_entrypoint_5(NcFixPosRot* self, f32* position)
{
    ml_vec3f_copy(self->position, position);
}

void ncfixposrot_entrypoint_6(NcFixPosRot* self, Unk8010FB34 *arg1)
{
    func_8010FE14(arg1, self->position, self->rotation);
}

void ncfixposrot_entrypoint_7(NcFixPosRot* self, s32 arg1)
{
    func_800A5800(arg1);
    _cadbfunc_entrypoint_0(self->position);
    _cadbfunc_entrypoint_2(self->rotation);
}

void ncfixposrot_entrypoint_8(Unk8010FB34 *arg0, s32 arg1)
{
    func_8010F9C0(arg0, 3);
    ncfixposrot_entrypoint_7(func_8011001C(arg0), arg1);
}

void ncfixposrot_entrypoint_9(Unk8010FB34 *arg0)
{
    NcFixPosRot* self;

    self = func_8011001C(arg0);
    if (self->unk18) {
        func_800C53EC(0, 0);
        self->unk18 = 0;
    }
    func_8010F9C0(arg0, 2);
}

void ncfixposrot_entrypoint_10(Unk8010FB34 *arg0, f32* position, f32* rotation)
{
    NcFixPosRot* self;

    func_8010F9C0(arg0, 3);
    self = func_8011001C(arg0);
    ml_vec3f_copy(self->position, position);
    ml_vec3f_copy(self->rotation, rotation);
}

void ncfixposrot_entrypoint_11(Unk8010FB34 *arg0, f32* position, f32* target)
{
    NcFixPosRot* self;

    func_8010F9C0(arg0, 3);
    self = func_8011001C(arg0);
    ml_vec3f_copy(self->position, position);
    ncfixposrot_entrypoint_2(self, target);
}

void ncfixposrot_entrypoint_12(NcFixPosRot* self, f32* position)
{
    ml_vec3f_copy(position, self->position);
}

void ncfixposrot_entrypoint_13(NcFixPosRot* self, f32* rotation)
{
    ml_vec3f_copy(rotation, self->rotation);
}

void ncfixposrot_entrypoint_14(NcFixPosRot* self)
{
    func_800C52F4(0, 0);
    self->unk18 = 1;
}
