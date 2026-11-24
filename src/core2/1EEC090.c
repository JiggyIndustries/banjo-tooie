#include "core2/1EEC090.h"

// Yaw rotation component at camera+0x60.
typedef struct {
    u8 pad_0[12];
    s16 mode, priority;
    f32 target_yaw, yaw, speed, elapsed, duration;
} State112A84;
typedef struct {
    u8 pad_0[0x60];
    State112A84 *state;
} Actor112A84;
typedef struct {
    f32 unk_0, unk_4;
    s32 limit_mode;
} LocalAngle;
typedef struct {
    u8 pad_0[0x60];
    LocalAngle *limits;
} LocalActor;
typedef struct {
    u8 pad_0[0xC];
    s16 mode, priority;
    f32 target_yaw, yaw, speed, elapsed, duration;
} Motion112D90;
typedef struct {
    u8 pad_0[0x60];
    Motion112D90 *state;
} Actor112D90;

void func_801127A8(PlayerState* arg0, f32* arg1);
void func_801128D4(f32 arg0, f32* arg1, f32* arg2, f32 arg3, f32 arg4, f32 arg5);
void func_801127C8(f32 target_yaw, f32 *yaw, f32 *speed, f32 unk_0, f32 unk_1);
void func_80112A84(Actor112A84 *camera);
void func_80112D2C(s32 camera);
void func_80112D90(Actor112D90 *camera, f32 target_yaw, f32 rate, s32 mode, s32 priority);
short func_80112E84(s16 *camera);

s32 func_801127A0() 
{
    return 0x24;
}

void func_801127A8(PlayerState* arg0, f32* arg1)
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

void func_80112A84(Actor112A84 *camera)
{
    s32 limit_mode;
    f32 limit_yaw;
    f32 limit_target;
    f32 target_pos[3];
    f32 dir[3];
    f32 cam_pos[3];
    f32 angles[2];
    s32 arrived;
    if (camera->state->mode) {
        limit_mode = 5;
        camera->state->elapsed += time_getDelta();
        func_801127A8(camera, target_pos);
        func_801107F0(camera, cam_pos);
        ml_getdiff_vec3f(dir, cam_pos, target_pos);
        func_800F1A88(dir, angles);
        if (camera->state->elapsed > camera->state->duration)
            angles[1] = camera->state->target_yaw;
        arrived = mlAbsF(camera->state->target_yaw - angles[1]) < 1.0f;
        limit_yaw = camera->state->yaw;
        limit_target = camera->state->target_yaw;
        if (camera->state->mode == 1) {
            func_801127C8(camera->state->target_yaw, &camera->state->yaw,
                          &camera->state->speed, 50.0f, 3.0f);
            func_801160DC(camera, 0.0f);
        } else {
            func_801128D4(camera->state->target_yaw, &camera->state->yaw,
                          &camera->state->speed, 800.0f, 160.0f, 100.0f);
            func_801160DC(camera, 0.0f);
        }
        if (arrived) {
            camera->state->mode = 0;
            camera->state->priority = 0;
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
    switch (((LocalActor *)camera)->limits->limit_mode) {
        case 1:
        case 2:
        case 5:
            yaw = func_800F1738(yaw, ((LocalActor *)camera)->limits->unk_0, ((LocalActor *)camera)->limits->unk_4);
            break;
        case 3:
            if (func_800F1DCC(yaw, ((LocalActor *)camera)->limits->unk_0) < 0.0f)
                yaw = ((LocalActor *)camera)->limits->unk_0;
            break;
        case 4:
            if (func_800F1DCC(yaw, ((LocalActor *)camera)->limits->unk_0) > 0.0f)
                yaw = ((LocalActor *)camera)->limits->unk_0;
    }
    return yaw;
}

void func_80112D08(PlayerState* camera, s32 limit_mode, f32 unk_0, f32 unk_4)
{
    *(s32 *) ((s8 *) *(u8 **) ((s8 *) ((u8 *)camera) + 0x60) + 8) = limit_mode;
    *(f32 *) ((s8 *) *(u8 **) ((s8 *) ((u8 *)camera) + 0x60) + 0) = unk_0;
    *(f32 *) ((s8 *) *(u8 **) ((s8 *) ((u8 *)camera) + 0x60) + 4) = unk_4;
}

void func_80112D2C(s32 camera)
{
    f32 cam_pos[3];
    f32 dir[3];
    f32 target_pos[3];

    func_801107F0(camera, cam_pos);
    func_801127A8(camera, target_pos);
    ml_getdiff_vec3f(dir, cam_pos, target_pos);
    func_800F1EA4(dir, *(u8 **) (camera + 0x60) + 0x14);
    *(f32 *) ((char *) *(u8 **) (camera + 0x60) + 0x18) = 0.0f;
}

// Requests a rotation to target_yaw; ignored if priority is lower than the active request.
void func_80112D90(Actor112D90 *camera, f32 target_yaw, f32 rate, s32 mode, s32 priority)
{
    if (priority >= camera->state->priority) {
        if (mode != camera->state->mode)
            func_80112D2C(camera);
        camera->state->target_yaw = target_yaw;
        camera->state->elapsed = 0.0f;
        camera->state->duration =
            mlAbsF(func_800F1DCC(camera->state->target_yaw, camera->state->yaw)) * 1.2f /
            rate;
        camera->state->mode = mode;
        camera->state->priority = priority;
    }
}

// Offsets the target yaw of the active request with the given priority.
void func_80112E50(PlayerState* camera, f32 offset, s32 priority)
{
    u8 *state;

    state = *(u8 **) ((s8 *) ((u8 *)camera) + 0x60);
    if ((*(s16 *) ((s8 *) state + 0xC) != 0) && (priority == *(s16 *) ((s8 *) state + 0xE))) {
        *(f32 *) ((s8 *) state + 0x10) = (f32) (*(f32 *) ((s8 *) state + 0x14) + offset);
    }
}

short func_80112E84(s16 *camera)
{
    return ((s16 *) *((int *) camera + 0x18))[6];
}
