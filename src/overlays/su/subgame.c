#include "su/subgame.h"

void func_8080078C_susubgame(Unk8010FB34 *arg0, s32 arg1);
void func_80800814_susubgame(Actor* arg0, SubGame* arg1, s32 arg2);

int func_808008DC_susubgame(s32 player);

f32 D_80800970_susubgame[4] = {0.0f, 0.0f, 0.0f, 0.0f};

void susubgame_entrypoint_0(Actor* arg0, SubGame* arg1, s32 arg2)
{
    arg1->state = 0;
    arg1->unk2 = arg2;
    arg1->unk1 = 0;
    arg1->unk4 = 0x15;
    susubgame_entrypoint_12(arg1, D_80800970_susubgame);
}

void susubgame_entrypoint_1(Actor* arg0, SubGame* arg1, s32 arg2)
{
    arg1->unk4 = arg2;
}

s32 susubgame_entrypoint_2(Actor* arg0, SubGame* arg1)
{
    return arg1->state;
}

s32 susubgame_entrypoint_3(Actor* arg0, SubGame* arg1, s32 arg2, s32 arg3)
{
    if (_gcdialogcamera_entrypoint_0(arg2, arg3)) {
        if (arg1->state != 2) {
            susubgame_entrypoint_5(arg0, arg1, 5, 1, 0);
        }
        return 2;
    }
    return 1;
}

s32 susubgame_entrypoint_4(Actor* arg0, SubGame* arg1)
{
    s32 i;

    if (arg1->state != 0) {
        for (i = 0; i < 8; i++) {
            if (func_808008DC_susubgame(i)) {
                _ncpod_entrypoint_17(func_800A93E4(i), 0);
            }
        }
        arg1->state = 0;
        if (arg1->unk1) {
            arg1->unk1 = 0;
            _glcutDll_entrypoint_17();
        }
        return TRUE;
    }
    return FALSE;
}

void susubgame_entrypoint_5(Actor* arg0, SubGame* arg1, s32 arg2, s32 arg3, s32 arg4)
{
    s32 i;
    Unk8010FB34 *id;
    NcPod *pod;
    f32 sp5C[4];
    f32 sp50[3];

    if (game_isMultiplayer()) {
        arg4 |= 4;
    }
    switch (arg1->state) {
    case 0:
        func_80800814_susubgame(arg0, arg1, arg4);
    case 1:
    case 3:
        for (i = 0; i < 4; i++) {
            sp5C[i] = arg1->unk8[i] * arg0->scale;
        }
        for (i = 0; i < 8; i++) {
            if (func_808008DC_susubgame(i)) {
                id = func_800A93E4(i);
                pod = func_80110024(func_800A93E4(i));
                _ncpod_entrypoint_12(pod, 1);
                _ncpod_entrypoint_22(pod, 0, sp5C);
                _ncpod_entrypoint_23(pod, 0, arg0->position);
                if (arg1->unk2 & 1) {
                    ml_vec3f_assign_value(sp50, 0.0f, func_8010CD50(arg0, i), 0.0f);
                    _ncpod_entrypoint_24(pod, 0, sp50);
                } else {
                    _ncpod_entrypoint_24(pod, 0, arg0->rotation);
                }
                func_8080078C_susubgame(id, i);
            }
        }
        arg1->state = 2;
    case 2:
        for (i = 0; i < 8; i++) {
            if (func_808008DC_susubgame(i)) {
                _ncpod_entrypoint_21(func_800A93E4(i), arg2, arg3);
            }
        }
        break;
    }
}

void susubgame_entrypoint_6(Actor* arg0, SubGame* arg1, s32 arg2, s32 arg3, Unk80132ED0* arg4)
{
    if (arg4 == NULL) {
        arg4 = arg0->unk0;
    }
    switch (arg1->state) {
    case 0:
        func_80800814_susubgame(arg0, arg1, arg3);
    case 2:
    case 3:
        arg1->state = 1;
    case 1:
        _ncpod_entrypoint_20(func_800A93E4(character_getActiveIndex()), arg4, arg2, arg3 | 0x800);
        break;
    }
}

void susubgame_entrypoint_7(Actor* arg0, SubGame* arg1, s32* arg2, s32 arg3, Unk80132ED0* arg4)
{
    s32 i;

    if (arg4 == NULL) {
        arg4 = arg0->unk0;
    }
    switch (arg1->state) {
    case 0:
        func_80800814_susubgame(arg0, arg1, arg3);
    case 2:
    case 3:
        arg1->state = 1;
    case 1:
        for (i = 0; i < 8; i++) {
            if (func_808008DC_susubgame(i)) {
                _ncpod_entrypoint_20(func_800A93E4(i), arg4, arg2[i], arg3 | 0x800);
            }
        }
        break;
    }
}

void susubgame_entrypoint_8(Actor* arg0, SubGame* arg1, s32 arg2, s32 arg3, Unk80132ED0* arg4)
{
    s32 i;

    if (arg4 == NULL) {
        arg4 = arg0->unk0;
    }
    switch (arg1->state) {
    case 0:
        func_80800814_susubgame(arg0, arg1, arg3);
    case 1:
    case 2:
        arg1->state = 3;
    case 3:
        for (i = 0; i < 8; i++) {
            if (func_808008DC_susubgame(i)) {
                _ncpod_entrypoint_32(func_800A93E4(i), arg4, arg2, arg3 | 0x800);
            }
        }
        break;
    }
}

s32 susubgame_entrypoint_9(void)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        if (func_808008DC_susubgame(i) && !func_800F6F00(i)) {
            return FALSE;
        }
    }
    return TRUE;
}

s32 susubgame_entrypoint_10(Actor* arg0, s32 arg1, PropId arg2, s32 arg3)
{
    MarkerRecord record;
    s32 sp34;
    s32 player;
    f32 sp24[3];

    sp34 = !flag_getAndSetValue(arg3, 1);
    player = character_getActiveIndex();
    if (!_subaddiemarker_entrypoint_0(arg0, arg2, &record, 1)) {
        return 0;
    }
    if (sp34) {
        func_800F608C(player, arg1);
        func_800F497C(player);
        func_800F49A8(player, 1);
        func_800F49D4(player, actor_sendGotoDone, arg0->unk0);
        func_800F4A58(player, record.position, 200.0f);
    } else {
        ml_vec3f_assign_value(sp24, 0.0f, record.rotation, 0.0f);
        func_800F608C(player, arg1);
        func_800F8294(player, record.position);
        character_setRotation(player, sp24);
        func_800F497C(player);
    }
    return sp34;
}

void susubgame_entrypoint_11(s32 arg0)
{
    if (func_800CEAA8(arg0)) {
        func_800CE88C(arg0, 0);
    }
}

void func_8080078C_susubgame(Unk8010FB34 *arg0, s32 arg1)
{
    f32 sp3C[3];
    Vec3f sp30;
    f32 sp20[4];
    NcPod *pod;

    pod = func_80110024(func_800A93E4(arg1));
    character_getCoords(arg1, sp3C);
    character_getIdealRotation(arg1, &sp30);
    _ncpod_entrypoint_23(pod, 1, sp3C);
    _ncpod_entrypoint_24(pod, 1, sp30.f);
    _gcdialogcamera_entrypoint_7(arg1, sp20);
    _ncpod_entrypoint_22(pod, 1, sp20);
}

void func_80800814_susubgame(Actor* arg0, SubGame* arg1, s32 arg2)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        if (func_808008DC_susubgame(i)) {
            _ncpod_entrypoint_16(func_800A93E4(i), arg0->unk0, arg1->unk4, arg2 | 0x800);
        }
    }
    if (arg2 & 0x800) {
        arg1->unk1 = 0;
    } else {
        arg1->unk1 = 1;
    }
    if (arg1->unk1) {
        _glcutDll_entrypoint_6(map_getCurrent(), 0x79);
    }
}

int func_808008DC_susubgame(s32 player)
{
    if (game_isMultiplayer()) {
        return func_800F6438(player) != 0 && func_800A9420(player) != 0;
    }
    return character_getActiveIndex() == player;
}

void susubgame_entrypoint_12(SubGame* arg0, f32* arg1)
{
    arg0->unk8[0] = arg1[0];
    arg0->unk8[1] = arg1[1];
    arg0->unk8[2] = arg1[2];
    arg0->unk8[3] = arg1[3];
}
