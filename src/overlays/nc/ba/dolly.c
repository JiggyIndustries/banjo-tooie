#include "nc/ba/dolly.h"

s32 ncbadolly_entrypoint_0(void) 
{
    return 0x2C;
}

void ncbadolly_entrypoint_1(DynCam* self)
{
    self->dolly->inactive = TRUE;
    func_801124D0(self, 1);
}

void ncbadolly_entrypoint_2(DynCam *arg0) 
{
}
void ncbadolly_entrypoint_3(DynCam* self)
{
    f32 target[3];
    f32 pos[3];
    f32 sp4C[3];
    f32 toDolly[3];
    f32 dist2;
    f32 offset[3];
    f32 dist;

    if (self->dolly->inactive) {
        return;
    }
    func_80112524(self, target);
    func_801107F0(self, pos);
    ml_getdiff_vec3f(offset, pos, target);
    offset[1] = 0.0f;
    dist = ml_vec2f_magnitude(offset);
    if (dist < self->dolly->minDist) {
        dist = self->dolly->minDist;
    }
    if (self->dolly->maxDist < dist) {
        dist = self->dolly->maxDist;
    }
    ml_getdiff_vec3f(toDolly, self->dolly->position, target);
    toDolly[1] = 0.0f;
    dist2 = ml_vec2f_magnitude(toDolly);
    if (dist2 < dist) {
        dist = dist2;
    }
    ml_vec3f_getVectorOfMagnitude(offset, toDolly, dist);
    ml_vec3f_add(offset, target);
    offset[1] = self->dolly->position[1];
    func_80111AE0(self, offset);
    if (self->dolly->unk20) {
        func_8011329C(self);
    }
    func_80112524(self, target);
    func_80110A68(self, sp4C, target);
    func_80110790(self, sp4C);
}

void ncbadolly_entrypoint_4(DynCam* self, s32 arg1)
{
    f32 a;
    f32 b;
    s32 flag;

    func_800A5800(arg1);
    _cadbfunc_entrypoint_29(1, &flag);
    self->dolly->unk20 = flag;
    _cadbfunc_entrypoint_4(self->dolly->target);
    _cadbfunc_entrypoint_0(self->dolly->position);
    _cadbfunc_entrypoint_6(&a, &b);
    func_80111B8C(self, a, b);
    _cadbfunc_entrypoint_8(&a, &b);
    self->dolly->unk24 = a;
    self->dolly->unk28 = b;
    _cadbfunc_entrypoint_18(&self->dolly->minDist);
    _cadbfunc_entrypoint_20(&self->dolly->maxDist);
    self->dolly->inactive = FALSE;
    func_80112570(self, self->dolly->target, 150.0f);
}
