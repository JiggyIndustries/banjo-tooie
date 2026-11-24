#include "nc/ba/fixpos.h"

s32 ncbafixpos_entrypoint_0() 
{
    return 0x1C;
}

void ncbafixpos_entrypoint_1(PlayerState* self)
{
    self->fixpos->inactive = TRUE;
    func_801124D0(self, 1);
}

void ncbafixpos_entrypoint_2(s32 arg0) 
{
}
f32 func_8080003C_ncbafixpos(PlayerState* self)
{
    s32 chr;
    f32 height;

    chr = func_80110840(self);
    character_getGroundHeight(chr);
    if (func_800F71D4(chr)) {
        height = func_800F5E7C(chr);
    } else {
        height = character_getGroundHeight(chr);
    }
    return func_80115460(self) + height;
}

void ncbafixpos_entrypoint_3(PlayerState* self)
{
    f32 target[3];
    f32 pos[3];
    f32 sp34[3];
    f32 sp28[3];

    if (self->fixpos->inactive) {
        return;
    }
    func_801107F0(self, pos);
    ml_vec3f_copy(sp28, self->fixpos->target);
    pos[0] = self->fixpos->position[0];
    pos[2] = self->fixpos->position[2];
    if (self->fixpos->unk18) {
        pos[1] = self->fixpos->position[1];
    } else {
        pos[1] = func_8080003C_ncbafixpos(self);
    }
    func_80111AE0(self, pos);
    if (self->fixpos->unk19) {
        func_8011329C(self);
    }
    func_80112524(self, target);
    func_80110A68(self, sp34, target);
    func_80110790(self, sp34);
}

void ncbafixpos_entrypoint_4(PlayerState* self, s32 arg1)
{
    f32 a;
    f32 b;
    s32 flag;

    func_800A5800(arg1);
    _cadbfunc_entrypoint_29(2, &flag);
    self->fixpos->unk18 = flag;
    _cadbfunc_entrypoint_29(1, &flag);
    self->fixpos->unk19 = flag;
    _cadbfunc_entrypoint_4(self->fixpos->target);
    _cadbfunc_entrypoint_0((s32*)self->fixpos->position);
    _cadbfunc_entrypoint_6(&a, &b);
    func_80111B8C(self, a, b);
    _cadbfunc_entrypoint_8(&a, &b);
    self->fixpos->inactive = FALSE;
    func_80112570(self, self->fixpos->target, 100.0f);
}
