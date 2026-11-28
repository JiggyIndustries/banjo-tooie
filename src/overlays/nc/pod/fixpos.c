#include "nc/pod/fixpos.h"

s32 func_80800000_ncpodfixpos(Unk80132ED0* arg0, s32 arg1)
{
    s32 ret;

    if (arg1 == -1) {
        ret = FALSE;
    } else {
        ret = arg1 == arg0->unk12_1;
    }
    return ret;
}

s16 ncpodfixpos_entrypoint_0(void)
{
    s16 handle;
    NcPodFixpos* self;

    handle = handle_alloc(0, sizeof(NcPodFixpos));
    self = ncpodfixpos_entrypoint_2(handle);
    self->unk18 = NULL;
    ml_vec3f_clear(self->target);
    ml_vec3f_clear(self->position);
    ml_vec3f_clear(self->rotation);
    self->unk2C = 0;
    self->unk38 = -1;
    self->unk40 = 0;
    self->unk41 = 0;
    self->unk42 = 0;
    self->unk3C = 0;
    self->unk18 = NULL;
    self->unk1C = -1;
    self->unk30 = 40.0f;
    self->unk34 = 1.0f;
    return handle;
}

void ncpodfixpos_entrypoint_1(s16 handle)
{
    handle_free(handle);
}

NcPodFixpos* ncpodfixpos_entrypoint_2(s16 handle)
{
    return handle_getPointer(handle);
}

void func_80800118_ncpodfixpos(NcPodFixpos* self, Unk8010FB34 *arg1, s32 arg2)
{
    self->unk3C = arg2;
    if (arg2 == 1) {
        func_800A5800(self->unk38);
        _cadbfunc_entrypoint_0(self->position);
        _cadbfunc_entrypoint_2(self->rotation);
        self->unk42 = FALSE;
    }
}

void ncpodfixpos_entrypoint_3(NcPodFixpos* self, Unk8010FB34 *arg1, s32 arg2)
{
    self->unk38 = arg2;
    func_80800118_ncpodfixpos(self, arg1, 1);
}

void ncpodfixpos_entrypoint_4(NcPodFixpos* self, Unk80132ED0* arg1)
{
    self->unk18 = arg1;
    self->unk1C = arg1->unk12_1;
}

void ncpodfixpos_entrypoint_5(NcPodFixpos* self, s32 arg1)
{
    self->unk2C = arg1;
}

s32 func_808001A8_ncpodfixpos(NcPodFixpos* self)
{
    f32 sp54[3];
    s32 pad;
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];

    if (self->unk2C & 1) {
        if (func_80800000_ncpodfixpos(self->unk18, self->unk1C)) {
            func_80103DFC(actorList_getFromMarker(self->unk18), sp54);
            if ((self->unk2C & 0x400) && self->unk42) {
                ml_getdiff_vec3f(sp44, sp54, self->target);
                ml_vec3f_apply_scale(sp44, 0.3f);
                ml_vec3f_add(self->target, sp44);
            } else {
                ml_vec3f_copy(self->target, sp54);
                self->unk42 = TRUE;
            }
        }
        return TRUE;
    }
    if (self->unk2C & 0x40) {
        func_800F5BC4(character_getActiveIndex(), sp38);
        character_getCoords(character_getActiveIndex(), sp54);
        ml_vec3f_add(sp54, sp38);
        if ((self->unk2C & 0x400) && self->unk42) {
            ml_getdiff_vec3f(sp2C, sp54, self->target);
            ml_vec3f_apply_scale(sp2C, 0.3f);
            ml_vec3f_add(self->target, sp2C);
        } else {
            self->unk42 = TRUE;
            ml_vec3f_copy(self->target, sp54);
        }
        return TRUE;
    }
    if (self->unk2C & 0x80) {
        return TRUE;
    }
    return FALSE;
}

s32 ncpodfixpos_entrypoint_6(s16 handle, Unk8010FB34 *arg1)
{
    NcPodFixpos* self;
    s32 pad;
    NcPod *pod;

    self = ncpodfixpos_entrypoint_2(handle);
    switch (self->unk3C) {
        case 0:
            break;
        case 1:
            pod = func_80110024(arg1);
            if (func_808001A8_ncpodfixpos(self)) {
                func_800F18FC(self->target, self->position, self->rotation);
                self->rotation[0] = ml_normalizeAngle_f(-self->rotation[0]);
            }
            _ncpod_entrypoint_8(pod, self->position, self->rotation);
            _ncpod_entrypoint_9(pod, self->unk30);
            if (40.0f == self->unk30) {
                _ncpod_entrypoint_11(pod, self->unk34);
            }
            break;
    }
    return 3;
}
