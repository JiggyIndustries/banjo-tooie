#include "pl/camera.h"

s32 D_80800510_plcamera[4] = {PROP_4C8_TRANSITION_CAMERA, -1, 0, 0};

void plcamera_entrypoint_0(s32 arg0)
{
    Unk8010FB34 *camera = character_getCamera(arg0);

    func_801108A0(func_80110014(camera));
    func_8010FD88(camera);
}

s32 plcamera_entrypoint_1(s32 arg0)
{
    PlayerState* self = character_getPlayerStateBounded(arg0);

    if (self == NULL)
    {
        return FALSE;
    }
    if (func_800A3404(self) && func_800F693C(arg0) && func_800EA068(8))
    {
        _bsfirstp_entrypoint_2(self);
        return TRUE;
    }
    if (func_800A3404(self))
    {
        return TRUE;
    }
    return FALSE;
}

void plcamera_entrypoint_2(s32 arg0, s32 arg1)
{
    func_801106A8(func_80110014(character_getCamera(arg0)), arg1);
}

void plcamera_entrypoint_3(s32 arg0, s32 arg1)
{
    func_80110720(func_80110014(character_getCamera(arg0)), arg1);
}

void plcamera_entrypoint_4(s32 arg0, f32 arg1[3])
{
    func_80110770(func_80110014(character_getCamera(arg0)), arg1);
}

void plcamera_entrypoint_5(s32 arg0, f32 arg1[3])
{
    func_80110790(func_80110014(character_getCamera(arg0)), arg1);
}

void plcamera_entrypoint_6(s32 arg0, f32 center[3], f32 top, f32 bottom, f32 radius)
{
    Unk8010FB34 *camera = character_getCamera(arg0);
    DynCam *ps;

    if (camera != NULL)
    {
        ps = func_80110014(camera);
        if (ps != NULL)
        {
            _ncbadeflect_entrypoint_0(ps, center, top, bottom, radius, 1000.0f);
        }
    }
}

void plcamera_entrypoint_7(s32 arg0, f32 center[3], f32 height, f32 radius)
{
    Unk8010FB34 *camera = character_getCamera(arg0);
    DynCam *ps;

    if (camera != NULL)
    {
        ps = func_80110014(camera);
        if (ps != NULL)
        {
            _ncbadeflect_entrypoint_1(ps, center, height, radius, 1000.0f);
        }
    }
}

void plcamera_entrypoint_8(s32 arg0)
{
    Unk8010FB34 *camera = character_getCamera(arg0);

    func_80110928(func_80110014(camera));
    func_8010FD88(camera);
}

s32 plcamera_entrypoint_9(s32 arg0, f32 arg1[3], f32 arg2)
{
    return func_801110EC(func_80110014(character_getCamera(arg0)), arg1, arg2);
}

s32 plcamera_entrypoint_10(s32 arg0)
{
    return func_801106A0(func_80110014(character_getCamera(arg0)));
}

s32 func_80800300_plcamera(f32 arg0[3], f32 arg1[3])
{
    Prop* prop = _gccubesearch_entrypoint_6(D_80800510_plcamera, arg0);

    if (prop == NULL)
    {
        return FALSE;
    }
    _gspropctrl_entrypoint_11(prop, arg1);
    return ml_vec3f_distance_sq(arg0, arg1) < 4000000.0f;
}

void plcamera_entrypoint_11(s32 arg0, f32 arg1[3])
{
    Unk8010FB34 *camera;
    DynCam *ps;
    f32 propPos[3];
    f32 playerPos[3];
    f32 diff1[3];
    f32 diff2[3];
    f32 dot;
    f32 target[3];

    camera = character_getCamera(arg0);
    ps = func_80110014(camera);
    character_getCoords(arg0, playerPos);
    func_801107F0(ps, propPos);
    ml_getdiff_vec3f(diff1, propPos, playerPos);
    ml_getdiff_vec3f(diff2, arg1, playerPos);
    dot = ml_vec3f_dot_product(diff1, diff2);
    func_80110720(ps, 0);
    if (0.0f < dot && func_80800300_plcamera(playerPos, propPos))
    {
        func_800A516C(target, arg1, propPos);
        target[0] += 10.0f;
        func_8010FE14(camera, propPos, target);
    }
}

void plcamera_entrypoint_12(s32 arg0, f32 arg1[3], f32 arg2[3])
{
    func_8010FDA8(character_getCamera(arg0), arg1, arg2);
}

void plcamera_entrypoint_13(s32 arg0, f32 arg1)
{
    func_8010FDEC(character_getCamera(arg0), arg1);
}

void plcamera_entrypoint_14(s32 arg0, f32 arg1[3], f32 arg2[3])
{
    func_80110848(func_80110014(character_getCamera(arg0)), arg1, arg2);
}
