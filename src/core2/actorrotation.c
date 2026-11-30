#include "core2/actorrotation.h"

f32 D_80135AA0[3];

void func_80102780(Actor* arg0, f32* arg1)
{
    arg1[0] = arg0->rotation[0];
    arg1[1] = arg0->rotation[1];
    arg1[2] = arg0->rotation[2];
}

void func_8010279C(Actor* arg0, f32* arg1)
{
    arg0->rotation[0] = ml_normalizeAngle_f(arg1[0]);
    arg0->rotation[1] = ml_normalizeAngle_f(arg1[1]);
    arg0->rotation[2] = ml_normalizeAngle_f(arg1[2]);
}

f32* func_801027F4(Actor* arg0)
{
    if (arg0->unk94_31) {
        func_80102780(arg0, D_80135AA0);
        D_80135AA0[0] = -D_80135AA0[0];
        return D_80135AA0;
    }
    return arg0->rotation;
}

s32 func_80102844(Actor* arg0, f32 arg1, s32 arg2, f32* arg3)
{
    func_80102924(arg0, func_80102D78(arg0, arg3));
    func_80102B2C(arg0, arg1);
    if (func_80102CF4(arg0, 10.0f)) {
        if (arg2 != -1) {
            func_80102424(arg0, arg2);
        }
        return TRUE;
    }
    return FALSE;
}

f32 func_801028C4(Actor* arg0, f32* arg1, f32 arg2, f32 arg3, f32 arg4)
{
    arg0->unk54 = func_80102D78(arg0, arg1);
    arg0->rotation[1] = func_800F1FF0(arg0->rotation[1], arg0->unk54, arg2, arg3, arg4);
    return func_800F2094(arg0->rotation[1], arg0->unk54);
}

void func_80102924(Actor* arg0, f32 arg1)
{
    arg0->unk54 = ml_normalizeAngle_f(arg1);
}

void func_80102950(Actor* arg0, f32 arg1)
{
    arg0->unk50 = ml_normalizeAngle_f(arg1);
}

// Sets the target yaw to a random offset from `yaw`.
void func_8010297C(Actor* actor, f32 yaw, f32 min_offset, f32 max_offset)
{
    f32 offset;

    offset = 2.0f * ((rand_f() - 0.5f) * (max_offset - min_offset));
    func_80102924((actor), (offset >= 0.0f ? min_offset : -min_offset) + (yaw + offset));
}

f32 func_80102A04(Actor* arg0, f32 arg1, f32 arg2, s32 arg3)
{
    f32 diff;

    if (arg2 == arg1) {
        return arg1;
    }
    diff = ml_absNormalizeAngle_f(arg2 - arg1);
    if (arg0->unk74_4 && ((diff >= 50.0f) || (diff < -50.0f))) {
        return arg2;
    }
    diff = (0.0f < diff) ? ((diff < arg3) ? diff : arg3) : ((diff > -arg3) ? diff : -arg3);
    diff += arg1;
    return ml_normalizeAngle_f(diff);
}

void func_80102B2C(Actor* arg0, f32 arg1)
{
    arg0->rotation[1] = func_80102A04(arg0, arg0->rotation[1], arg0->unk54, (s32)arg1);
}

void func_80102B6C(Actor* arg0, f32 arg1)
{
    arg0->rotation[0] = func_80102A04(arg0, arg0->rotation[0], arg0->unk50, (s32)arg1);
}

void func_80102BAC(Actor* arg0, f32 arg1, f32 arg2, f32 arg3)
{
    arg0->rotation[1] = func_800F1FF0(arg0->rotation[1], arg0->unk54, arg1, arg2, arg3);
}

void func_80102BF8(Actor* arg0, f32 arg1, f32 arg2, f32 arg3)
{
    f32 dt = time_getDelta();

    arg0->rotation[1] = func_800F1FF0(arg0->rotation[1], arg0->unk54, arg1, dt * arg2, dt * arg3);
}

void func_80102C58(Actor* arg0, f32 arg1, f32 arg2, f32 arg3)
{
    arg0->rotation[0] = func_800F1FF0(arg0->rotation[0], arg0->unk50, arg1, arg2, arg3);
}

s32 func_80102CA4(Actor* arg0)
{
    return func_800F20BC(arg0->rotation[0], arg0->unk50, 3.0f);
}

s32 func_80102CCC(Actor* arg0)
{
    return func_800F20BC(arg0->rotation[1], arg0->unk54, 3.0f);
}

s32 func_80102CF4(Actor* arg0, f32 arg1)
{
    return func_800F20BC(arg0->rotation[1], arg0->unk54, arg1);
}

s32 func_80102D20(Actor* arg0, f32 arg1, f32 arg2)
{
    return func_800F20BC(arg0->rotation[1], arg2, arg1);
}

s32 func_80102D4C(Actor* arg0, f32 arg1)
{
    return func_800F20BC(arg0->rotation[0], arg0->unk50, arg1);
}

f32 func_80102D78(Actor* arg0, f32* arg1)
{
    return func_800F1DF4(arg0->position, arg1);
}

s32 func_80102D98(Actor* arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5)
{
    if (globalTimer_getTimeMasked(arg0->unk0->unk12_1 & arg1) == arg2 && rand_percentChance(arg3)) {
        func_8010297C(arg0, arg0->rotation[1], arg4, arg5);
        return TRUE;
    }
    return FALSE;
}

s32 func_80102E08(Actor* arg0)
{
    f32 start[3];
    f32 end[3];
    f32 sp34[3];
    s32 result = FALSE;
    f32 rotation[3];

    ml_vec3f_copy(start, arg0->position);
    ml_vec3f_copy(end, arg0->position);
    start[1] += 50.0f;
    end[1] -= 50.0f;
    if (mapModel_intersectLine(start, end, sp34, arg0->unk14)) {
        arg0->position[1] = end[1];
        if (func_800F1B78(rotation, sp34, arg0->rotation[1], 1.0f)) {
            arg0->rotation[0] = rotation[0];
            arg0->rotation[2] = rotation[2];
            result = TRUE;
        }
    }
    return result;
}
