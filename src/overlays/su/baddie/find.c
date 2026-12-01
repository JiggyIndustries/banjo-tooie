#include "su/baddiefind.h"

Actor* subaddiefind_entrypoint_11(PropId, s32);

Actor* subaddiefind_entrypoint_0(f32* arg0, PropId propId, s32 arg2, f32* arg3)
{
    Actor* var_v0;
    Actor* var_s3;
    f32 temp_f0;
    f32 var_f20;
    s32 sp54;
    //Set to True after finding the first object matching the necessary parameters
    s32 found;
    var_s3 = NULL;
    var_f20 = 0.0f;
    found = 0;
    var_v0 = actorList_getLast(&sp54);
    while (var_v0 != NULL)
    {
        if (((propId == var_v0->unk6C_9) || (propId < 0)) && (arg2 != (var_v0->unk70_10)) && (var_v0->unk6C_9 != PROP_215_PLAYER_SHADOW) && (var_v0->unk6C_9 != PROP_243_BAD_SHAD) && !(var_v0->unk64_17))
        {
            //Get Distance between given coords and actor coords with matching propId
            temp_f0 = ml_vec3f_distance_sq(arg0, var_v0->position);
            //If this object is closer than the last stored distance
            if (temp_f0 < var_f20 || found == 0)
            {
                var_f20 = temp_f0;
                var_s3 = var_v0;
                found = 1;
            }
        }
        var_v0 = actorList_getNext(&sp54);
    }
    if (arg3 != NULL)
    {
        arg3[0] = sqrtf(var_f20);
    }
    return var_s3;
}

Actor* subaddiefind_entrypoint_1(Actor* arg0, PropId arg1, s32 arg2, f32* arg3)
{
    Actor* var_s5;
    Actor* var_v0;
    f32 temp_f0;
    s32 sp48;
    f32 var_f20;

    var_s5 = NULL;
    var_f20 = 1e10f;
    var_v0 = actorList_getLast(&sp48);
    while (var_v0 != NULL)
    {
        if (((arg1 == var_v0->unk6C_9) || (arg1 < 0)) && (arg2 != var_v0->unk70_10) && (var_v0->unk6C_9 != PROP_215_PLAYER_SHADOW) && (var_v0->unk6C_9 != PROP_243_BAD_SHAD) && !(var_v0->unk64_17) && (var_v0->unk0 != arg0->unk0))
        {
            temp_f0 = ml_vec3f_distance(arg0->position, var_v0->position);
            if (temp_f0 < var_f20)
            {
                var_f20 = temp_f0;
                var_s5 = var_v0;
            }
        }
        var_v0 = actorList_getNext(&sp48);
    }
    if (arg3 != NULL)
    {
        *arg3 = var_f20;
    }
    return var_s5;
}

Actor* subaddiefind_entrypoint_2(PropId propId, s32* arg1)
{
    Actor* var_v0;
    s32 sp20;

    var_v0 = actorList_getLast(&sp20);
    while (var_v0 != NULL)
    {
        if ((propId == var_v0->unk6C_9) && !(var_v0->unk64_17))
        {
            if (arg1 != NULL)
            {
                arg1[0] = sp20;
            }
            return var_v0;
        }
        var_v0 = actorList_getNext(&sp20);
    }
    return NULL;
}

Actor* subaddiefind_entrypoint_3(PropId propId, s32* arg1)
{
    Actor* var_v0;

    var_v0 = actorList_getNext(arg1);
    while (var_v0 != NULL)
    {
        if ((propId == var_v0->unk6C_9) && !(var_v0->unk64_17))
        {
            return var_v0;
        }
        var_v0 = actorList_getNext(arg1);
    }
    return NULL;
}

s32 subaddiefind_entrypoint_4(PropId propId, Actor** arg1, s32 arg2)
{
    Actor* var_v0;
    s32 sp38;
    s32 var_s1;

    var_s1 = 0;
    var_v0 = actorList_getLast(&sp38);
    while (var_v0 != NULL)
    {
        if ((propId == var_v0->unk6C_9) && !(var_v0->unk64_17))
        {
            var_s1++;
            *arg1 = var_v0;
            arg1++;
            if (var_s1 == arg2)
            {
                return var_s1;
            }
        }
        var_v0 = actorList_getNext(&sp38);
    }
    return var_s1;
}

s32 subaddiefind_entrypoint_5(PropId propId, Actor** arg1, s32 arg2, f32* arg3, f32 arg4, f32 (*arg5)(f32*, f32*))
{
    Actor* var_v0;
    s32 sp48;
    s32 var_s1;

    var_s1 = 0;
    arg4 *= arg4;
    var_v0 = actorList_getLast(&sp48);
    while (var_v0 != NULL)
    {
        if ((propId == var_v0->unk6C_9) && !(var_v0->unk64_17) && (arg5(arg3, var_v0->position) < arg4))
        {
            var_s1++;
            *arg1 = var_v0;
            arg1++;
            if (var_s1 == arg2)
            {
                return var_s1;
            }
        }
        var_v0 = actorList_getNext(&sp48);
    }
    return var_s1;
}

s32 subaddiefind_entrypoint_6(s16* arg0, Actor** arg1, s32 arg2)
{
    Actor* var_v0;
    s32 var_s1;
    s32 sp3C;
    s16* var_v1;

    var_s1 = 0;
    var_v0 = actorList_getLast(&sp3C);
    while (var_v0 != NULL)
    {
        if (!(var_v0->unk64_17))
        {
            for (var_v1 = arg0; *var_v1 != -1; var_v1++)
            {
                if (var_v0->unk6C_9 == *var_v1)
                {
                    var_s1++;
                    *arg1 = var_v0;
                    arg1++;
                    if (var_s1 == arg2)
                    {
                        return var_s1;
                    }
                }
            }
        }
        var_v0 = actorList_getNext(&sp3C);
    }
    return var_s1;
}

s32 subaddiefind_entrypoint_7(Actor* arg0, PropId propId, s32 arg2)
{
    f32 sp24;
    Actor* temp_v0;

    temp_v0 = subaddiefind_entrypoint_0(arg0->position, propId, -1, &sp24);
    if ((temp_v0 != NULL) && (sp24 < (f32)arg2))
    {
        arg0->unk3C = temp_v0->unk0;
    }
    else
    {
        arg0->unk3C = 0;
    }
    return arg0->unk3C != NULL ? sp24 : -1.0f;
}

Actor* subaddiefind_entrypoint_8(s32 arg0)
{
    Actor* var_v0;
    s32 sp20;

    var_v0 = actorList_getLast(&sp20);
    while (var_v0 != NULL)
    {
        if ((arg0 == var_v0->unk0->unk12_1) && !(var_v0->unk64_17))
        {
            return var_v0;
        }
        var_v0 = actorList_getNext(&sp20);
    }
    return NULL;
}

s32 subaddiefind_entrypoint_9(PropId propId)
{
    Actor* var_v0;
    s32 var_s0;
    s32 sp2C;

    var_s0 = 0;
    var_v0 = actorList_getLast(&sp2C);
    while (var_v0 != NULL)
    {
        if (propId == var_v0->unk6C_9 && !var_v0->unk64_17)
        {
            var_s0 += 1;
        }
        var_v0 = actorList_getNext(&sp2C);
    }
    return var_s0;
}

s32 subaddiefind_entrypoint_10(Actor* arg0, PropId propId, s32 arg2)
{
    Actor* temp_v0;
    temp_v0 = subaddiefind_entrypoint_11(propId, arg2);
    arg0->unk3C = (temp_v0 != NULL) ? temp_v0->unk0 : 0;
    return arg0->unk3C != 0 ? 1 : 0;
}

Actor* subaddiefind_entrypoint_11(PropId propId, s32 arg1)
{
    Actor* sp28[20];
    s32 count;
    s32 i;

    count = subaddiefind_entrypoint_4(propId, sp28, 20);
    for (i = 0; i < count; i++)
    {
        if (arg1 == sp28[i]->unk74_7)
        {
            return sp28[i];
        }
    }
    return NULL;
}

Actor* subaddiefind_entrypoint_12(s32 arg0)
{
    Actor* var_v0;
    s32 sp20;

    var_v0 = actorList_getLast(&sp20);
    while (var_v0 != NULL)
    {
        if (!(var_v0->unk64_17) && (arg0 == var_v0->unk6C_21))
        {
            return var_v0;
        }
        var_v0 = actorList_getNext(&sp20);
    }
    return NULL;
}

Actor** subaddiefind_entrypoint_13(f32* arg0)
{
    Actor** list;
    s32 count;
    Cube **cube;
    Unk80132ED0_2* prop;
    Unk80132ED0_2* end;
    Actor* actor;

    list = func_8010413C();
    count = 0;
    for (cube = func_800BE3F8(arg0); *cube != NULL; cube++)
    {
        prop = func_800E9E88(*cube);
        end = func_800E9EB4(*cube);
        for (prop; prop < end; prop++)
        {
            if ((prop->unkA_0) && (prop->unk0->unk18_16))
            {
                actor = actorList_getFromMarker(prop->unk0);
                if (!(actor->unk64_17))
                {
                    list[count] = actor;
                    count++;
                }
            }
        }
    }
    list[count] = NULL;
    return list;
}
