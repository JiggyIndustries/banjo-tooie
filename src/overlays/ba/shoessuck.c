#include "ba/shoessuck.h"

f32 D_80800740_bashoessuck[8][6] = {{-24.0f, 8.0f, 0.0f, 24.0f, 8.0f, 0.0f}, {24.0f, 8.0f, 0.0f, -24.0f, 8.0f, 0.0f},
    {0.0f, 8.0f, -24.0f, 0.0f, 8.0f, 24.0f}, {0.0f, 8.0f, 24.0f, 0.0f, 8.0f, -24.0f},
    {-24.0f, -8.0f, 0.0f, 24.0f, -8.0f, 0.0f}, {24.0f, -8.0f, 0.0f, -24.0f, -8.0f,
    0.0f}, {0.0f, -8.0f, -24.0f, 0.0f, -8.0f, 24.0f}, {0.0f, -8.0f, 24.0f, 0.0f,
    -8.0f, -24.0f}};
s32 D_80800800_bashoessuck[4] = {PROP_16B_CLAW_CLAMBER_PATH_POINT, PROP_16C_CLAW_CLAMBER_PATH_POINT_TO_EXIT, -1, 0};

s32 bashoessuck_entrypoint_0(PlayerState* self, f32 normal[3])
{
    s32 i;
    f32 pos[3];
    f32 start[3];
    f32 end[3];
    f32 hit[3];
    s32 j;
    s32 pad[2];

    player_getCoords(self, pos);
    for (i = 0; i < 8; i++)
    {
        for (j = 0; j < 3; j++)
        {
            start[j] = pos[j] + D_80800740_bashoessuck[i][j];
        }
        for (j = 0; j < 3; j++)
        {
            end[j] = pos[j] + D_80800740_bashoessuck[i][j + 3];
        }
        if (func_800C6A7C(start, end, hit, 0x20020) && hit[1] < 0.8f)
        {
            ml_vec3f_copy(normal, hit);
            return TRUE;
        }
    }
    ml_vec3f_assign_value(normal, 0.0f, 1.0f, 0.0f);
    return FALSE;
}

void bashoessuck_entrypoint_1(PlayerState* self, f32 arg1[3])
{
    Prop* prop;

    player_getCoords(self, arg1);
    prop = _gccubesearch_entrypoint_1(PROP_16D_CLAW_CLAMBER_EXIT, arg1);
    if (prop != NULL)
    {
        _gspropctrl_entrypoint_11(prop, arg1);
    }
}

void bashoessuck_entrypoint_2(PlayerState* self)
{
    func_800932CC(self, 0);
    bapitch_setIdeal(self, 0.0f);
    baroll_setIdeal(self, 0.0f);
    func_800961AC(self, 1);
}

void bashoessuck_entrypoint_3(PlayerState* self)
{
    func_800961AC(self, 0xA);
}

void bashoessuck_entrypoint_4(PlayerState* self)
{
    f32 yaw;
    f32 spA8;
    f32 roll;
    f32 spA0;
    f32 pitch;
    f32 sp90[3];
    f32 sp84[3];
    f32 sp78[3];
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp54[3];
    f32 normal[3];
    f32 sp3C[3];
    s32 sp38;
    f32 sp2C[3];

    sp38 = func_80092BC4(self);
    func_800932CC(self, 0);
    if (!_bamovespline_entrypoint_4(self))
    {
        ml_vec3f_assign_value(sp2C, 0.0f, baphysics_get_target_yaw(self), 0.0f);
        yaw_setIdeal(self, sp2C[1]);
        return;
    }
    _bamovespline_entrypoint_0(self, sp78);
    if (bashoessuck_entrypoint_0(self, normal))
    {
        func_800932CC(self, 1);
        _bashoes_entrypoint_10(self, 1.0f);
        ml_getScaledVec3f(sp6C, normal, ml_vec3f_dot_product(sp78, normal));
        ml_getdiff_vec3f(sp60, sp78, sp6C);
        ml_vec3f_assign_value(sp54, 0.0f, 1.0f, 0.0f);
        if (0.99f < normal[1])
        {
            pitch = 0.0f;
            roll = 0.0f;
            yaw = 0.0f;
        }
        else
        {
            ml_vec3f_assign_value(sp3C, normal[0], 0.0f, normal[2]);
            func_800F1EA4(sp3C, &pitch);
            roll = ml_asinf_deg(ml_vec3f_sin_of_angle_between_vectors(sp54, normal));
            ml_vec3f_cross_product(sp90, sp54, sp3C);
            yaw = (ml_asinf_deg(ml_vec3f_sin_of_angle_between_vectors(sp60, sp90)) - 90.0f) + 180.0f;
            if (sp60[1] < 0.0f)
            {
                yaw = 180.0f - yaw;
            }
            ml_vec3f_yaw_rotate_copy(sp84, sp60, -pitch);
            if (sp84[0] < 0.0f)
            {
                yaw = 360.0f - yaw;
            }
        }
        if (sp38 && (180.0f < baphysics_get_target_yaw(self)))
        {
            yaw += 180.0f;
        }
        func_800932BC(self, pitch);
        bapitch_setIdeal(self, roll);
        yaw_setIdeal(self, yaw);
        baroll_setIdeal(self, 0.0f);
        if (!sp38)
        {
            yaw_applyIdeal(self);
        }
    }
}

s32 bashoessuck_entrypoint_5(PlayerState* self, f32 arg1[3])
{
    f32 dist;
    f32 sp70;
    f32 sp6C;
    f32 yaw;
    f32 sp64;
    f32 sp58[3];
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    Unk800C7A68* sp30;
    Prop* prop;
    Prop* prop2;
    s32 sp24;

    if (_bashoes_entrypoint_9(self))
    {
        return FALSE;
    }
    baphysics_get_velocity_vec3f(self, sp58);
    sp58[1] = 0.0f;
    if (ml_vec3f_magnitude_sq(sp58) < 1.0f)
    {
        return FALSE;
    }
    yaw = yaw_get(self);
    prop = _gccubesearch_entrypoint_5(D_80800800_bashoessuck, arg1);
    if (prop == NULL)
    {
        return FALSE;
    }
    _gspropctrl_entrypoint_11(prop, sp34);
    sp24 = _glsplinefind_entrypoint_3(sp34);
    func_800C7A68(func_800D7520(sp24), 1.0f, arg1);
    prop2 = _gccubesearch_entrypoint_5(D_80800800_bashoessuck, arg1);
    if (prop2 == NULL)
    {
        return FALSE;
    }
    switch (prop2->PropID)
    {
    case PROP_16B_CLAW_CLAMBER_PATH_POINT:
        _bashoes_entrypoint_11(self, 1);
        break;
    case PROP_16C_CLAW_CLAMBER_PATH_POINT_TO_EXIT:
        _bashoes_entrypoint_11(self, 2);
        break;
    }
    player_getCoords(self, sp4C);
    sp30 = func_800D7520(sp24);
    sp6C = func_800C82CC(sp30, sp4C);
    func_800C7A68(sp30, sp6C, sp40);
    dist = ml_vec3f_distance_sq(sp4C, sp40);
    if (dist < 1764.0f)
    {
        baphysics_set_type(self, 0x12);
        _bamovespline_entrypoint_7(self, sp24);
        _bamovespline_entrypoint_9(self, sp6C);
        return TRUE;
    }
    func_800F1E6C(sp4C, sp34, &sp64);
    if (45.0f < mlAbsF(mlDiffDegF(sp64, yaw)))
    {
        return FALSE;
    }
    sp70 = sp4C[1] - sp34[1];
    if (20.0f < mlAbsF(sp70))
    {
        return FALSE;
    }
    if (ml_vec3f_horizontal_distance_zero_likely(sp4C, sp34) < sp70)
    {
        return FALSE;
    }
    baphysics_set_type(self, 0x12);
    _bamovespline_entrypoint_7(self, sp24);
    _bamovespline_entrypoint_8(self);
    return TRUE;
}
