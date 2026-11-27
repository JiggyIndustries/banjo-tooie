#include "gs/propsDll.h"
#include "gc/cubeDll.h"
#include "gs/propprop.h"

void func_80800524_gspropsDll(Cube *cube);

void gspropsDll_entrypoint_0(Cube *cube, Prop** props, s32* count)
{
    Prop* prop;
    Prop* end;

    if ((cube != NULL) && (cube->unk2 != 0))
    {
        prop = func_800E9D68(cube);
        end = func_800E9D90(cube);
        for (; prop < end; prop++)
        {
            if (prop->unk6_1 == 6)
            {
                props[*count] = prop;
                (*count)++;
            }
        }
    }
}

void gspropsDll_entrypoint_1(Prop** props, s32 count)
{
    s32 i;
    s32 j;
    Prop* tmp;
    s32 pos[3];
    Prop* prop;
    Actor* actor;

    for (i = 0; i < count; i++)
    {
        for (j = 0; j < i; j++)
        {
            if (props[i]->PropID < (u32)props[j]->PropID)
            {
                tmp = props[j];
                props[j] = props[i];
                props[i] = tmp;
            }
        }
    }
    for (i = 0; i < count; i++)
    {
        prop = props[i];
        pos[0] = prop->position[0];
        pos[1] = prop->position[1];
        pos[2] = prop->position[2];
        actor = func_80108DC0(prop->PropID, pos, prop->FlagOrRotation, prop->unk10_5, prop->unk10_10, prop);
        if (actor != NULL)
        {
            actor->unk74_7 = prop->unk6_7;
            actor->unk7A_5 = TRUE;
            func_80102FDC(actor, _gspropmarker_entrypoint_3(prop));
        }
    }
}

void gspropsDll_entrypoint_2(Cube *cube, s32 arg1)
{
    Prop* prop;
    Prop* end;
    s32 type;

    if ((cube != NULL) && (cube->unk2 != 0))
    {
        prop = func_800E9D68(cube);
        end = func_800E9D90(cube);
        for (; prop < end; prop++)
        {
            if (prop->unk6_1 == 7)
            {
                if (((arg1 != 0) ? TRUE : FALSE) == ((prop->unk12_6 != 0) ? TRUE : FALSE))
                {
                    s32 radius = prop->unk6_7;
                    s32 time = prop->FlagOrRotation * 5;

                    if (time == 0)
                    {
                        time = 300;
                    }
                    if (prop->unk12_5)
                    {
                        radius *= 5;
                    }
                    func_800CBA68(prop->PropID, prop, radius, time, prop->unk10_5, prop->unk12_9_1, prop->unk12_6);
                }
            }
            if (arg1 == 0)
            {
                type = prop->unk6_1;
                if (type == 9)
                {
                    s32 radius = prop->unk6_7;
                    s32 time = prop->FlagOrRotation * 5;

                    if (time == 0)
                    {
                        time = 300;
                    }
                    if (prop->unk12_5)
                    {
                        radius *= 5;
                    }
                    func_800CBAC8(prop->PropID, prop, radius, prop->unk12_0_2, time);
                }
                else if (type == 10)
                {
                }
                else if (type == 12)
                {
                    s32 radius = prop->unk6_7;
                    s32 time = prop->FlagOrRotation * 5;

                    if (time == 0)
                    {
                        time = 300;
                    }
                    if (prop->unk12_5)
                    {
                        radius *= 5;
                    }
                    func_800CBB18(prop->PropID, prop, radius, time, prop->unk12_0_2, prop->unk12_9_1);
                }
            }
        }
    }
}

s32 func_808004E0_gspropsDll(Prop* prop)
{
    switch (prop->unk6_1)
    {
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            return FALSE;
    }
    return TRUE;
}

void func_80800524_gspropsDll(Cube *cube)
{
    s32 i;
    s32 j;
    s32 count;
    s32 n;
    Prop tmp;

    n = cube->unk2;
    count = 0;
    for (i = 0; i < n; i++)
    {
        if (func_808004E0_gspropsDll(func_800E9BF4(cube, i)))
        {
            count++;
            for (j = i; (j > 0) && func_808004E0_gspropsDll(func_800E9BF4(cube, j)) && !func_808004E0_gspropsDll(func_800E9BF4(cube, j - 1)); j--)
            {
                aligned4_memcpy(&tmp, func_800E9BF4(cube, j), sizeof(Prop));
                aligned4_memcpy(func_800E9BF4(cube, j), func_800E9BF4(cube, j - 1), sizeof(Prop));
                aligned4_memcpy(func_800E9BF4(cube, j - 1), &tmp, sizeof(Prop));
            }
        }
    }
    *func_800BE5C4(cube) = count;
}

void gspropsDll_entrypoint_3(Prop* prop)
{
    Cube *cube;
    s32 pos[3];
    Prop* new;

    ml_vec3s_to_vec3i(pos, prop->position);
    cube = cubeList_GetCubeAtPosition_s32(pos);
    new = func_800E9A24(cube);
    aligned4_memcpy(new, prop, sizeof(Prop));
    if (!new->unk6_0)
    {
        new->unk12_8 = TRUE;
    }
    func_80800524_gspropsDll(cube);
}

void gspropsDll_entrypoint_4(PropPropRecord* prop)
{
    Cube *cube;
    s32 pos[3];
    PropPropRecord* new;

    ml_vec3s_to_vec3i(pos, prop->position);
    cube = cubeList_GetCubeAtPosition_s32(pos);
    new = func_800E98C0(cube);
    aligned4_memcpy(new, prop, sizeof(PropPropRecord));
    new->unkA_4 = TRUE;
    if (new->unkA_1)
    {
        new->unkA_5 = FALSE;
    }
}
