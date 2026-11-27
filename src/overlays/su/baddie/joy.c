#include "su/baddiejoy.h"

s32 subaddiejoy_entrypoint_0(Actor* arg0, s32 arg1)
{
    s32 angle;

    angle = func_80016A74(arg0->unk64_27, NULL);
    if (angle == -1)
    {
        angle = arg1;
    }
    else
    {
        angle = (s32)viewport_getYaw() + angle + 90;
    }
    return ml_normalizeAngle_f(angle);
}

s32 subaddiejoy_entrypoint_1(Actor* arg0)
{
    s32 sp1C[3];

    controller_copySideButtons(arg0->unk64_27, sp1C);
    return sp1C[0] == 1;
}

s32 subaddiejoy_entrypoint_2(Actor* arg0, s32 arg1, f32* magnitude)
{
    s32 angle;

    angle = func_80016A74(arg0->unk64_27, magnitude);
    if (angle == -1)
    {
        angle = arg1;
    }
    else
    {
        angle = (s32)viewport_getYaw() + angle + 90;
    }
    return ml_normalizeAngle_f(angle);
}

f32 subaddiejoy_entrypoint_3(Actor* arg0)
{
    f32 stick[2];
    f32 mag;

    controller_copyJoystick(arg0->unk64_27, stick);
    mag = sqrtf(stick[0] * stick[0] + stick[1] * stick[1]);
    if (mag != 0.0f)
    {
        arg0->unk54 = ml_normalizeAngle_f(func_80013B70(stick[1], stick[0], mag) + viewport_getYaw() + 90.0f);
        mag = ml_min_f(1.0f, mag);
    }
    return mag;
}

s32 subaddiejoy_entrypoint_4(Actor* arg0)
{
    s32 sp34[3];
    s32 sp1C[6];

    controller_copySideButtons(arg0->unk64_27, sp34);
    if (sp34[0] != 0)
    {
        return TRUE;
    }
    controller_copyFaceButtons(arg0->unk64_27, sp1C);
    if (sp1C[0] != 0 || sp1C[1] != 0)
    {
        return TRUE;
    }
    return FALSE;
}

s32 subaddiejoy_entrypoint_5(Actor* arg0)
{
    s32 sp34[3];
    s32 sp1C[6];

    controller_copySideButtons(arg0->unk64_27, sp34);
    if (sp34[0] == 1)
    {
        return TRUE;
    }
    controller_copyFaceButtons(arg0->unk64_27, sp1C);
    if (sp1C[0] == 1 || sp1C[1] == 1)
    {
        return TRUE;
    }
    return FALSE;
}

s32 subaddiejoy_entrypoint_6(Actor* arg0, s32 button)
{
    return controller_getHeldFrames(arg0->unk64_27, button);
}

s32 subaddiejoy_entrypoint_7(Actor* arg0, s32 button)
{
    return func_80016B54(arg0->unk64_27, button);
}

void subaddiejoy_entrypoint_8(Actor* arg0, f32* stick)
{
    controller_copyJoystick(arg0->unk64_27, stick);
}

f32 subaddiejoy_entrypoint_9(Actor* arg0, f32* arg1, s32 arg2)
{
    f32 stick[2];
    f32 mag;
    f32 angle;

    controller_copyJoystick(arg0->unk64_27, stick);
    mag = sqrtf(stick[0] * stick[0] + stick[1] * stick[1]);
    if (mag != 0.0f)
    {
        angle = ml_normalizeAngle_f(func_80013B70(stick[1], stick[0], mag) + viewport_getYaw() + 90.0f);
        mag = ml_min_f(1.0f, mag);
        if (arg2 & 1)
        {
            *arg1 = angle;
        }
    }
    else if (arg2 & 2)
    {
        *arg1 = arg0->rotation[1];
    }
    return mag;
}

void subaddiejoy_entrypoint_10(Actor* arg0, f32 arg1, f32 arg2)
{
    if (arg0->unk64_29)
    {
        func_80018820(arg0->unk64_27, arg1, arg2);
    }
}
