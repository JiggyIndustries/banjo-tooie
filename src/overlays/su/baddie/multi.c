#include "su/baddiemulti.h"

void subaddiemulti_entrypoint_0(s32 arg0)
{
    s32 i;

    for (i = 0; i < 8; i++)
    {
        if (func_800F6438(i))
        {
            func_800F82D4(i, 2);
            if (arg0 != 0)
            {
                func_800F608C(i, arg0);
            }
        }
    }
}

void subaddiemulti_entrypoint_1(s32 arg0, f32* arg1)
{
    s32 i;

    for (i = 0; i < 8; i++)
    {
        if (func_800F6438(i))
        {
            func_800F8300(i, 2, arg1);
            if (arg0 != 0)
            {
                func_800F608C(i, arg0);
            }
        }
    }
}

void subaddiemulti_entrypoint_2(void)
{
    s32 i;

    for (i = 0; i < 8; i++)
    {
        if (func_800F6438(i))
        {
            func_800F82D4(i, 0);
        }
    }
}

void subaddiemulti_entrypoint_3(s32 arg0)
{
    s32 i;
    Prop* prop;
    f32 position[3];
    f32 rotation[3];

    ml_vec3f_clear(rotation);
    for (i = 0; i < 8; i++, arg0++)
    {
        if (func_800F6438(i))
        {
            prop = _gccubesearch_entrypoint_14(arg0, NULL);
            ml_vec3s_to_vec3f(position, prop->position);
            rotation[1] = prop->FlagOrRotation;
            func_800F8294(i, position);
            character_setRotation(i, rotation);
            _plcamera_entrypoint_8(i);
        }
    }
}

void subaddiemulti_entrypoint_4(s32 arg0)
{
    s32 i;

    for (i = 0; i < 8; i++)
    {
        if (func_800F6438(i))
        {
            _ncfixposrot_entrypoint_8(character_getCamera(i), arg0);
        }
    }
}

s32 subaddiemulti_entrypoint_5(Unk80132ED0* arg0)
{
    if (_sueggmisc_entrypoint_0(arg0))
    {
        return _suegg_entrypoint_7(arg0);
    }
    if (arg0->unk24_22 == 0)
    {
        return arg0->unk18_5;
    }
    return character_getActiveIndex();
}

void subaddiemulti_entrypoint_6(f32* arg0, f32 arg1)
{
    s32 i;
    f32 position[3];
    f32 y;

    for (i = 0; i < 8; i++)
    {
        if (func_800F6438(i))
        {
            character_getCoords(i, position);
            if (arg1 < ml_vec3f_horizontal_distance_squared_zero_likely(arg0, position))
            {
                y = position[1];
                ml_vec3f_getVecFromYaw(position, func_800F1DF4(arg0, position), sqrtf(arg1));
                ml_vec3f_add(position, arg0);
                position[1] = y;
                func_800F8418(i, position);
            }
        }
    }
}
