#include "nc/ba/1p.h"

void *D_exp_ncba1p_entrypoint_5[] = {(void *) ncba1p_entrypoint_5};

s32 ncba1p_entrypoint_0() 
{
    return 0x54;
}

s32 func_80800008_ncba1p(PlayerState* self, f32 arg1[3], f32 arg2[3])
{
    return ml_vec3f_distance(arg1, arg2) < 40.0f;
}

void func_8080004C_ncba1p(PlayerState* self, s32 arg1)
{
    s32 temp_v0;

    temp_v0 = func_80110840(self);
    if (!self->firstperson->unk51) {
        func_800F7B9C(temp_v0, arg1);
        self->firstperson->unk51 = TRUE;
    }
}

void func_808000A0_ncba1p(PlayerState* self, f32 arg1[3], f32 arg2[3])
{
    s32 i;
    f32 duration = 1.0f;
    f32 t;

    timer_reachedZero(&self->firstperson->transitionTimer);
    t = self->firstperson->transitionTimer * duration;
    func_801163A0(self, t);
    for (i = 0; i < 3; i++) {
        self->firstperson->position[i] = func_800F130C(self->firstperson->transitionTimer, duration, 0.0f, self->firstperson->zoomedOutPosition[i], self->firstperson->zoomedInPosition[i]);
        self->firstperson->rotation[i] = ml_normalizeAngle_f(self->firstperson->zoomedOutRotation[i] + func_800F130C(self->firstperson->transitionTimer, 0.5f, 0, 0, func_800F1DCC(self->firstperson->zoomedInRotation[i], self->firstperson->zoomedOutRotation[i])));
    }
    if (self->firstperson->transitionTimer == 0.0f) {
        ncba1p_entrypoint_5(self, 2);
    }
    if (func_80800008_ncba1p(self, self->firstperson->position, self->firstperson->zoomedInPosition)) {
        func_8080004C_ncba1p(self, 0x62);
    }
    ml_vec3f_copy(arg1, self->firstperson->position);
    ml_vec3f_copy(arg2, self->firstperson->rotation);
}

void func_80800230_ncba1p(PlayerState* self, f32 arg1[3], f32 arg2[3])
{
    s32 i;
    f32 duration = 1.0f;
    f32 t;

    timer_reachedZero(&self->firstperson->transitionTimer);
    t = 1.0f - self->firstperson->transitionTimer * duration;
    func_801163A0(self, t);
    for (i = 0; i < 3; i++) {
        self->firstperson->position[i] = func_800F130C(self->firstperson->transitionTimer, duration, 0.0f, self->firstperson->zoomedInPosition[i], arg1[i]);
        self->firstperson->rotation[i] = ml_normalizeAngle_f(self->firstperson->zoomedInRotation[i] + func_800F130C(self->firstperson->transitionTimer, duration, 0.5f, 0.0f, func_800F1DCC(arg2[i], self->firstperson->zoomedInRotation[i])));
    }
    if (self->firstperson->transitionTimer == 0.0f) {
        ncba1p_entrypoint_5(self, 4);
    }
    if (!func_80800008_ncba1p(self, self->firstperson->zoomedInPosition, self->firstperson->position)) {
        func_8080004C_ncba1p(self, 0x63);
    }
    ml_vec3f_copy(arg1, self->firstperson->position);
    ml_vec3f_copy(arg2, self->firstperson->rotation);
}

void func_808003DC_ncba1p(PlayerState* self, f32 arg1[3], f32 arg2[3])
{
    func_801163A0(self, 0.0f);
    ml_vec3f_copy(self->firstperson->position, self->firstperson->zoomedInPosition);
    if (self->firstperson->unk50) {
        func_80111410(self, self->firstperson->zoomedInRotation, self->firstperson->rotation, 120.0f);
    } else {
        ml_vec3f_copy(self->firstperson->rotation, self->firstperson->zoomedInRotation);
    }
    ml_vec3f_copy(arg1, self->firstperson->position);
    ml_vec3f_copy(arg2, self->firstperson->rotation);
}

void ncba1p_entrypoint_1(PlayerState* self)
{
    if (!_plcamera_entrypoint_1(func_80110840(self))) {
        ml_vec3f_clear(self->firstperson->position);
        ml_vec3f_clear(self->firstperson->rotation);
        ml_vec3f_clear(self->firstperson->zoomedInPosition);
        ml_vec3f_clear(self->firstperson->zoomedInRotation);
        ml_vec3f_clear(self->firstperson->zoomedOutPosition);
        ml_vec3f_clear(self->firstperson->zoomedOutRotation);
        self->firstperson->state = 0;
        self->firstperson->unk50 = TRUE;
        self->firstperson->unk51 = FALSE;
        func_80111590(self, 10.0f, 20.0f, 120.0f, 300.0f);
    }
}

void ncba1p_entrypoint_2(PlayerState* self)
{
    f32 position[3];
    f32 rotation[3];

    self->firstperson->state = 2;
    self->firstperson->unk50 = FALSE;
    ncba1p_entrypoint_3(self, position, rotation);
}

void ncba1p_entrypoint_3(PlayerState* self, f32 arg1[3], f32 arg2[3])
{
    if (self->firstperson->state != 4 && self->firstperson->state != 0) {
        func_8011607C(self, 0);
    }
    switch (self->firstperson->state) {
        case 1:
            func_808000A0_ncba1p(self, arg1, arg2);
            break;
        case 2:
            func_808003DC_ncba1p(self, arg1, arg2);
            break;
        case 3:
            func_80800230_ncba1p(self, arg1, arg2);
            break;
        case 4:
            break;
    }
}

void ncba1p_entrypoint_4(PlayerState* self, s32 arg1)
{
    self->firstperson->unk50 = arg1;
}

void ncba1p_entrypoint_5(PlayerState* cam, s32 new_state)
{
    NcBa1p *data;

    switch (cam->firstperson->state) {
        case 1:
            if (new_state == 1)
                break;
            func_8080004C_ncba1p(cam, 0x62);
            break;
        case 3:
            if (new_state == 3)
                break;
            func_8080004C_ncba1p(cam, 0x63);
    }
    switch (new_state) {
        case 1:
            func_80110728(cam, 1);
            data = cam->firstperson;
            if (data->state == 3) {
                ml_vec3f_copy(cam->firstperson->zoomedOutPosition, cam->firstperson->position);
                ml_vec3f_copy(cam->firstperson->zoomedOutRotation, cam->firstperson->rotation);
            } else {
                func_801107F0(cam, cam->firstperson->position);
                func_80110818(cam, cam->firstperson->rotation);
                func_801107F0(cam, cam->firstperson->zoomedOutPosition);
                func_80110818(cam, cam->firstperson->zoomedOutRotation);
            }
            cam->firstperson->transitionTimer = 1.0f;
            cam->firstperson->unk51 = FALSE;
            break;

        case 3:
            cam->firstperson->transitionTimer = 1.0f;
            cam->firstperson->unk51 = FALSE;
            break;

        case 4:
            func_801163A0(cam, 1.0f);
            func_80110728(cam, 0);
            break;

        case 2:
            break;
    }
    cam->firstperson->state = new_state;
}

void ncba1p_entrypoint_6(PlayerState* self, f32 arg1[3])
{
    ml_vec3f_copy(self->firstperson->zoomedInPosition, arg1);
}

void ncba1p_entrypoint_7(PlayerState* self, f32 arg1[3])
{
    self->firstperson->zoomedInRotation[0] = ml_normalizeAngle_f(arg1[0]);
    self->firstperson->zoomedInRotation[1] = ml_normalizeAngle_f(arg1[1]);
    self->firstperson->zoomedInRotation[2] = ml_normalizeAngle_f(arg1[2]);
}

void ncba1p_entrypoint_8(PlayerState* self, f32 arg1[3])
{
    ml_vec3f_copy(arg1, self->firstperson->zoomedInRotation);
}

f32 ncba1p_entrypoint_9(PlayerState* self)
{
    return self->firstperson->rotation[1];
}

s32 ncba1p_entrypoint_10(PlayerState* self)
{
    return self->firstperson->state;
}

f32 ncba1p_entrypoint_11(PlayerState* self)
{
    return self->firstperson->transitionTimer;
}

void ncba1p_entrypoint_12(PlayerState* self, f32 arg1)
{
    self->firstperson->transitionTimer = arg1;
}

void ncba1p_entrypoint_13(PlayerState* self, f32 arg1[3], f32 arg2[3])
{
    ml_vec3f_copy(arg1, self->firstperson->position);
    ml_vec3f_copy(arg2, self->firstperson->rotation);
}
