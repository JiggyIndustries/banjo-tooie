#include "core2/collision.h"

f32 D_801357C0;

CollisionTri *func_800FAB50(f32* arg0, f32* arg1, f32* arg2, s32 arg3, f32 arg4)
{
    f32 diff[3];
    f32 to[3];
    CollisionTri *hit;

    ml_vec3f_copy(to, arg1);
    ml_getdiff_vec3f(diff, to, arg0);
    ml_vec3f_set_length(diff, arg4);
    ml_vec3f_add(to, diff);
    hit = func_800C6A7C(arg0, to, arg2, arg3);
    if (hit == NULL)
    {
        return NULL;
    }
    ml_vec3f_subtract(to, diff);
    ml_vec3f_copy(arg1, to);
    return hit;
}

CollisionTri *func_800FABF4(f32* arg0, f32* arg1, f32* arg2, s32 arg3, f32 arg4, f32 arg5)
{
    f32 from[3];
    f32 to[3];
    CollisionTri *hit;

    ml_vec3f_copy(from, arg0);
    ml_vec3f_copy(to, arg1);
    from[1] += arg5;
    to[1] += arg5;
    hit = func_800FAB50(from, to, arg2, arg3, arg4);
    if (hit == NULL)
    {
        return NULL;
    }
    to[1] -= arg5;
    ml_vec3f_copy(arg1, to);
    return hit;
}

void func_800FACA0(f32* arg0, f32 arg1, s32 arg2)
{
    f32 normal[3];
    f32 from[3];
    f32 to[3];
    CollisionTri *tri;

    ml_vec3f_copy(from, arg0);
    ml_vec3f_copy(to, arg0);
    from[1] += 100.0f;
    to[1] -= 500.0f;
    tri = func_800C6A7C(from, to, normal, arg2);
    if (tri != NULL)
    {
        if ((normal[1] < 0.0f) && !(tri->flags & 0x10000))
        {
            return;
        }
        if (arg0[1] < to[1])
        {
            arg0[1] = to[1];
        }
    }
}

void func_800FAD68(f32* arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4)
{
    f32 normal[3];
    f32 from[3];
    f32 scale = 1.3f;

    ml_vec3f_assign_value(from, arg0[0], arg0[1] + arg2, arg0[2]);
    if (func_800C6C94(from, arg1, normal, arg4))
    {
        arg0[0] += scale * normal[0];
        arg0[1] += scale * normal[1];
        arg0[2] += scale * normal[2];
        if (arg3)
        {
            func_800FACA0(arg0, arg2 + arg1, arg4);
        }
    }
}

void func_800FAE44(f32* arg0, f32* arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5)
{
    f32 pos[3];
    f32 normal[3];
    f32 from[3];
    f32 scale = 2.0f;
    s32 pad;

    ml_vec3f_assign_value(from, arg0[0], arg0[1] + arg3, arg0[2]);
    ml_vec3f_copy(arg1, arg0);
    if (func_800C6C94(from, arg2, normal, arg5))
    {
        arg1[0] = arg0[0] + normal[0] * scale;
        arg1[1] = arg0[1] + normal[1] * scale;
        arg1[2] = arg0[2] + normal[2] * scale;
        pos[0] = arg0[0] + normal[0] * scale;
        pos[1] = arg0[1] + normal[1] * scale;
        pos[2] = arg0[2] + normal[2] * scale;
        ml_vec3f_copy(arg0, pos);
        if (arg4)
        {
            func_800FACA0(arg0, arg3 + arg2, arg5);
        }
    }
}

void func_800FAF78(f32* arg0, f32* arg1, f32* arg2, f32* arg3, f32* arg4)
{
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp24[3];
    f32 speed;

    ml_getdiff_vec3f(sp3C, arg1, arg0);
    ml_getdiff_vec3f(sp30, arg3, arg2);
    ml_getdiff_vec3f(sp24, sp3C, sp30);
    speed = -ml_vec3f_dot_product(arg4, sp24);
    if (speed < 5.0f)
    {
        speed = 5.0f;
    }
    arg1[0] += speed * arg4[0];
    arg1[1] += speed * arg4[1];
    arg1[2] += speed * arg4[2];
}

void func_800FB040(f32* arg0, f32* arg1, f32* arg2, f32* arg3, f32* arg4, s32 arg5)
{
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp54[3];
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp30[3];
    f32 sign;
    f32 dot;
    f32 speed;

    ml_getdiff_vec3f(sp6C, arg1, arg0);
    ml_getdiff_vec3f(sp60, arg3, arg2);
    ml_getdiff_vec3f(sp54, sp6C, sp60);
    ml_vec3f_getNormalized(sp3C, sp54);
    ml_vec3f_yaw_rotate_copy(sp30, sp3C, 90.0f);
    dot = ml_vec3f_dot_product(arg4, sp3C);
    if (arg5)
    {
        D_801357C0 = ml_vec3f_dot_product(arg4, sp30);
    }
    if (D_801357C0 < 0.0f)
    {
        sign = -1.0f;
    }
    else
    {
        sign = 1.0f;
    }
    ml_vec3f_yaw_rotate_copy(sp48, arg4, sign * dot * 45.0f);
    speed = -ml_vec3f_dot_product(sp48, sp54);
    if (speed < 5.0f)
    {
        speed = 5.0f;
    }
    arg1[0] += speed * sp48[0];
    arg1[1] += speed * sp48[1];
    arg1[2] += speed * sp48[2];
}

CollisionTri *func_800FB1B0(f32* arg0, f32* arg1, s32 arg2)
{
    f32 normal[3];
    f32 to[3];

    ml_vec3f_copy(to, arg1);
    return func_800C6A7C(arg0, to, normal, arg2);
}

f32 func_800FB1EC(Unk800C7A68* arg0, f32 arg1, f32 arg2[3], s32 arg3)
{
    f32 pos[3];

    func_800C7A68(arg0, arg1, pos);
    if (!func_800FB1B0(arg2, pos, arg3))
    {
        return arg1;
    }
    func_800C7A68(arg0, 1.0f, pos);
    if (!func_800FB1B0(arg2, pos, arg3))
    {
        return 1.0f;
    }
    func_800C7A68(arg0, 0.0f, pos);
    if (!func_800FB1B0(arg2, pos, arg3))
    {
        return 0.0f;
    }
    return arg1;
}

CollisionTri *func_800FB2AC(f32* arg0, f32 arg1)
{
    f32 normal[3];
    f32 to[3];
    f32 from[3];
    f32 offset[3];
    CollisionTri *hit;

    ml_vec3f_assign_value(offset, 0.0f, arg1, 0.0f);
    ml_vec3f_sum(from, arg0, offset);
    ml_getdiff_vec3f(to, arg0, offset);
    hit = mapModel_intersectLine(from, to, normal, 0x1F00);
    if (hit)
    {
        ml_vec3f_copy(arg0, to);
    }
    return hit;
}

s32 func_800FB338(f32* arg0, CollisionTri *arg1, struct IdWater **arg2, f32* arg3)
{
    *arg3 = arg0[1];
    return 0;
}

s32 func_800FB350(f32* arg0, struct IdWater **arg1, f32* arg2)
{
    CollisionTri *hit;
    f32 pos[3];

    *arg1 = NULL;
    *arg2 = arg0[1];
    ml_vec3f_copy(pos, arg0);
    hit = func_800FB2AC(pos, 20.0f);
    if (hit == NULL)
    {
        return 0;
    }
    return func_800FB338(pos, hit, arg1, arg2);
}

CollisionTri *func_800FB3C0(f32* arg0, f32* arg1, f32 arg2, f32 *arg3, s32 arg4, s32 arg5)
{
    if (arg2 * arg2 < ml_vec3f_distance_sq(arg0, arg1))
    {
        return 0;
    }
    return func_800C6B78(arg0, arg1, arg2, arg3, arg4, arg5);
}

CollisionTri *func_800FB434(f32* arg0, f32* arg1, f32 arg2, f32 arg3, f32* arg4, s32 arg5, s32 arg6)
{
    CollisionTri *hit;
    f32 from[3];
    f32 to[3];

    ml_vec3f_assign_value(from, arg0[0], arg0[1] + arg2, arg0[2]);
    ml_vec3f_assign_value(to, arg1[0], arg1[1] + arg2, arg1[2]);
    hit = func_800C6B78(from, to, arg3, arg4, arg5, arg6);
    if (hit)
    {
        ml_vec3f_assign_value(arg1, to[0], to[1] - arg2, to[2]);
    }
    return hit;
}

// func_800FB508
void collisionTri_copy(CollisionTri *arg0, CollisionTri *arg1)
{
    arg0->vertex[0] = arg1->vertex[0];
    arg0->vertex[1] = arg1->vertex[1];
    arg0->vertex[2] = arg1->vertex[2];
    arg0->flags = arg1->flags;
    arg0->unk6 = arg1->unk6;
}
