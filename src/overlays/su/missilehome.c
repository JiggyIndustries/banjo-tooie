#include "su/missilehome.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk10[3];
} MissilehomeData;

#define MISSILEHOME_DATA(a) ((MissilehomeData *) (a)->actorData)

void sumissilehome_entrypoint_0(Actor* arg0, MissileHome* arg1)
{
    arg1->unk8 = FALSE;
    arg1->unk9 = FALSE;
    arg1->unk0 = -1;
    arg1->unk1 = -1;
    arg1->unk4 = 6000.0f;
    arg1->unkA = 2;
    _subaddielink_entrypoint_0(&arg1->unkC);
}

void sumissilehome_entrypoint_1(Actor* arg0, MissileHome* arg1, MarkerId arg2)
{
    arg1->unk8 = TRUE;
    arg1->unk2 = arg2;
}

void sumissilehome_entrypoint_2(Actor* arg0, MissileHome* arg1, f32 arg2)
{
    arg1->unkA = 1;
    arg1->unk4 = arg2;
}

void sumissilehome_entrypoint_3(Actor* arg0, MissileHome* arg1, s32 arg2)
{
    arg1->unk0 = arg2;
}

void sumissilehome_entrypoint_4(Actor* arg0, MissileHome* arg1, s32 arg2)
{
    arg1->unk9 = arg2;
}

void sumissilehome_entrypoint_5(Actor* arg0, MissileHome* arg1, f32 arg2, f32 arg3)
{
    s32 player = -1;
    Unk80132ED0* marker;

    if (arg1->unk8 || arg1->unk9) {
        if (arg1->unk8) {
            marker = func_8010A01C(arg0->position, MISSILEHOME_DATA(arg0)->unk10, arg2, arg3, arg1->unk2);
            _subaddielink_entrypoint_1(&arg1->unkC, marker);
            if (!_subaddielink_entrypoint_4(&arg1->unkC)) {
                arg1->unk8 = FALSE;
            }
        }
        if (arg1->unk9) {
            if (!arg1->unk8) {
                if (func_800EA068(0x4000)) {
                    player = func_8010D490(arg0->position, MISSILEHOME_DATA(arg0)->unk10, arg2, arg3, arg1->unk0);
                }
            }
            arg1->unk1 = player;
        }
    }
}

void func_80800178_sumissilehome(Actor* arg0, f32* target)
{
    f32 speed;

    speed = ml_vec3f_magnitude(MISSILEHOME_DATA(arg0)->unk10);
    ml_getdiff_vec3f(MISSILEHOME_DATA(arg0)->unk10, target, arg0->position);
    ml_vec3f_set_length(MISSILEHOME_DATA(arg0)->unk10, speed);
}

void func_808001C8_sumissilehome(Actor* arg0, f32* target, f32 arg2)
{
    f32 diff[3];
    f32 speed;

    speed = ml_vec3f_magnitude(MISSILEHOME_DATA(arg0)->unk10);
    ml_getdiff_vec3f(diff, target, arg0->position);
    ml_vec3f_set_length(diff, time_getDelta() * arg2);
    ml_vec3f_add(MISSILEHOME_DATA(arg0)->unk10, diff);
    ml_vec3f_set_length(MISSILEHOME_DATA(arg0)->unk10, speed);
}

void sumissilehome_entrypoint_6(Actor* arg0, MissileHome* arg1)
{
    f32 target[3];
    Actor* linked;

    if (arg1->unk8) {
        linked = _subaddielink_entrypoint_4(&arg1->unkC);
        if (linked == NULL) {
            arg1->unk8 = FALSE;
            return;
        }
        func_8010A2FC(linked, target, arg0->position);
    } else if (arg1->unk9) {
        if (arg1->unk1 < 0) {
            return;
        }
        character_getCoords(arg1->unk1, target);
        target[1] += 60.0f;
    } else {
        return;
    }
    if (arg1->unkA == 1) {
        func_808001C8_sumissilehome(arg0, target, arg1->unk4);
    } else {
        func_80800178_sumissilehome(arg0, target);
    }
}
