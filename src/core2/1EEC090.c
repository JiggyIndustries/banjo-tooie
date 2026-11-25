#include "core2/1EEC090.h"

// The yaw rotation component of the camera (component 24, size 0x24, see func_801127A0).
typedef struct {
    /* 0x00 */ f32 limit_yaw;
    /* 0x04 */ f32 limit_target;
    /* 0x08 */ s32 limit_mode;
    /* 0x0C */ s16 mode;
    /* 0x0E */ s16 priority;
    /* 0x10 */ f32 target_yaw;
    /* 0x14 */ f32 yaw;
    /* 0x18 */ f32 speed;
    /* 0x1C */ f32 elapsed;
    /* 0x20 */ f32 duration;
} DynCamYaw;

// The header of the camera block; the components follow it. The headers call it PlayerState.
typedef struct {
    union {
        /* 0x00 */ void *components[25];
        struct {
            /* 0x00 */ void *unk0[24];
            /* 0x60 */ DynCamYaw *yaw;
        };
    };
    /* 0x64 */ u8 *camera;
    /* 0x68 */ s32 player;
    /* 0x6C */ s32 mode;
    /* 0x70 */ u8 active;
    /* 0x71 */ u8 first_person;
    /* 0x72 */ u8 frozen;
    /* 0x73 */ u8 pad73;
    /* 0x74 */ f32 position[3];
    /* 0x80 */ f32 rotation[3];
    /* 0x8C */ f32 velocity[3];
} DynCam;

void func_801127A8(DynCam *arg0, f32 *arg1);
void func_801128D4(f32 arg0, f32* arg1, f32* arg2, f32 arg3, f32 arg4, f32 arg5);
void func_801127C8(f32 target_yaw, f32 *yaw, f32 *speed, f32 unk_0, f32 unk_1);
void func_80112A84(DynCam *camera);
void func_80112D2C(DynCam *camera);
void func_80112D90(DynCam *camera, f32 target_yaw, f32 rate, s32 mode, s32 priority);
short func_80112E84(DynCam *camera);

s32 func_801127A0() 
{
    return 0x24;
}

void func_801127A8(DynCam *arg0, f32 *arg1)
{
    func_80112550(arg0, arg1);
}

// Generic angular approach helpers (accelerate toward a target angle with a speed limit).
void func_801127C8(f32 target_yaw, f32 *yaw, f32 *speed, f32 unk_0, f32 unk_1)
{
    f32 diff;
    f32 abs_diff;
    f32 step;
    diff = func_800F1DCC(target_yaw, *yaw);
    abs_diff = mlAbsF(diff);
    if (0.1f < abs_diff) {
        step = func_800FF060(diff, speed, 1000.0f, -560.0f, 75.0f, time_getDelta());
        if (abs_diff < mlAbsF(step) && *speed * diff > 0.0f) {
            step = diff;
            *speed = 0.0f;
        }
        *yaw = ml_normalizeAngle_f(*yaw + step);
    } else {
        *speed = 0.0f;
        *yaw = target_yaw;
    }
}

void func_801128D4(f32 arg0, f32* arg1, f32* arg2, f32 arg3, f32 arg4, f32 arg5) {
    f32 phi_f0;
    f32 sp38;
    s32 pad34;
    f32 sp30;
    f32 sp2C;

    if (arg0 == *arg1) {
        *arg2 = 0.0f;
        return;
    }
    sp30 = time_getDelta();
    sp38 = func_800F1DCC(arg0, *arg1);
    if (mlAbsF(sp38) < arg5) {
        *arg2 = func_800F1344(sp38, 0.0f, arg5, 10.0f, arg4);
    }
    else {
        phi_f0 = arg3 * sp30;
        if (sp38 < 0.0f) {
            phi_f0 = -phi_f0;
        }
        *arg2 += phi_f0;
        if (*arg2 < 0.0f) {
            if (*arg2 < -arg4) {
                *arg2 = -arg4;
            }
        }
        else if (arg4 < *arg2) {
            *arg2 = arg4;
        }
    }
    sp2C = *arg2 * sp30;
    if ((mlAbsF(sp2C) > mlAbsF(sp38)) && ((sp2C * sp38) > 0.0f)) {
        *arg2 = 0.0f;
        *arg1 = arg0;
        sp2C = 0.0f;
    }
    *arg1 = ml_normalizeAngle_f(*arg1 + sp2C);
}

void func_80112A84(DynCam *camera)
{
    s32 limit_mode;
    f32 limit_yaw;
    f32 limit_target;
    f32 target_pos[3];
    f32 dir[3];
    f32 cam_pos[3];
    f32 angles[2];
    s32 arrived;
    if (camera->yaw->mode) {
        limit_mode = 5;
        camera->yaw->elapsed += time_getDelta();
        func_801127A8(camera, target_pos);
        func_801107F0(camera, cam_pos);
        ml_getdiff_vec3f(dir, cam_pos, target_pos);
        func_800F1A88(dir, angles);
        if (camera->yaw->elapsed > camera->yaw->duration)
            angles[1] = camera->yaw->target_yaw;
        arrived = mlAbsF(camera->yaw->target_yaw - angles[1]) < 1.0f;
        limit_yaw = camera->yaw->yaw;
        limit_target = camera->yaw->target_yaw;
        if (camera->yaw->mode == 1) {
            func_801127C8(camera->yaw->target_yaw, &camera->yaw->yaw,
                          &camera->yaw->speed, 50.0f, 3.0f);
            func_801160DC(camera, 0.0f);
        } else {
            func_801128D4(camera->yaw->target_yaw, &camera->yaw->yaw,
                          &camera->yaw->speed, 800.0f, 160.0f, 100.0f);
            func_801160DC(camera, 0.0f);
        }
        if (arrived) {
            camera->yaw->mode = 0;
            camera->yaw->priority = 0;
        }
    } else {
        limit_mode = 0;
        limit_target = 0.0f;
        limit_yaw = 0.0f;
    }
    func_80112D08(camera, limit_mode, limit_yaw, limit_target);
}

f32 func_80112C3C(PlayerState* camera, f32 yaw)
{
    switch (((DynCam *) camera)->yaw->limit_mode) {
        case 1:
        case 2:
        case 5:
            yaw = func_800F1738(yaw, ((DynCam *) camera)->yaw->limit_yaw, ((DynCam *) camera)->yaw->limit_target);
            break;
        case 3:
            if (func_800F1DCC(yaw, ((DynCam *) camera)->yaw->limit_yaw) < 0.0f)
                yaw = ((DynCam *) camera)->yaw->limit_yaw;
            break;
        case 4:
            if (func_800F1DCC(yaw, ((DynCam *) camera)->yaw->limit_yaw) > 0.0f)
                yaw = ((DynCam *) camera)->yaw->limit_yaw;
    }
    return yaw;
}

void func_80112D08(PlayerState* camera, s32 limit_mode, f32 unk_0, f32 unk_4)
{
    ((DynCam *) camera)->yaw->limit_mode = limit_mode;
    ((DynCam *) camera)->yaw->limit_yaw = unk_0;
    ((DynCam *) camera)->yaw->limit_target = unk_4;
}

void func_80112D2C(DynCam *camera)
{
    f32 cam_pos[3];
    f32 dir[3];
    f32 target_pos[3];

    func_801107F0(camera, cam_pos);
    func_801127A8(camera, target_pos);
    ml_getdiff_vec3f(dir, cam_pos, target_pos);
    func_800F1EA4(dir, &camera->yaw->yaw);
    camera->yaw->speed = 0.0f;
}

// Requests a rotation to target_yaw; ignored if priority is lower than the active request.
void func_80112D90(DynCam *camera, f32 target_yaw, f32 rate, s32 mode, s32 priority)
{
    if (priority >= camera->yaw->priority) {
        if (mode != camera->yaw->mode)
            func_80112D2C(camera);
        camera->yaw->target_yaw = target_yaw;
        camera->yaw->elapsed = 0.0f;
        camera->yaw->duration =
            mlAbsF(func_800F1DCC(camera->yaw->target_yaw, camera->yaw->yaw)) * 1.2f /
            rate;
        camera->yaw->mode = mode;
        camera->yaw->priority = priority;
    }
}

// Offsets the target yaw of the active request with the given priority.
void func_80112E50(PlayerState* camera, f32 offset, s32 priority)
{
    DynCamYaw *state;

    state = ((DynCam *) camera)->yaw;
    if ((state->mode != 0) && (priority == state->priority)) {
        state->target_yaw = state->yaw + offset;
    }
}

short func_80112E84(DynCam *camera)
{
    return camera->yaw->mode;
}
