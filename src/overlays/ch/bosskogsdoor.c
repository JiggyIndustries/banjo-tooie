#include "ch/bosskogsdoor.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
} BossKogsDoorData;

#define DOOR_DATA(a) ((BossKogsDoorData*)((a)->actorData))

void func_80800090_chbosskogsdoor(Actor* arg0);
void func_80800000_chbosskogsdoor(Actor* arg0);
s32 func_80800458_chbosskogsdoor(Actor* arg0, s32 arg1, s32 arg2);
void func_80800544_chbosskogsdoor(Actor* arg0);
void func_808004F4_chbosskogsdoor(Actor* arg0);
s32 func_80800714_chbosskogsdoor(Actor* arg0, s32 arg1, s32 arg2);

s32 D_808008B0_chbosskogsdoor[14] = {0x1D09CD, 0x1BFC18, 0xFCE0002D, 0x12C0190, 0x161100, 0x180000, 0x41E00, 0x23000022,
    0x400059, 0x190033, 0x150000, 0xCC002B, 0x800080, 0};
u32 D_808008E8_chbosskogsdoor[4] = {0x130528, 0xA00C0, 0x100C8, 0x17700000};
s32 D_808008F8_chbosskogsdoor[3] = {0x1304A0, 0xA0099, 0};
s32 D_80800904_chbosskogsdoor[2] = {0x1304CE, 0};
u32 D_8080090C_chbosskogsdoor[3] = {0x1304E2, 0xA0066, 0};
ActorData D_80800918_chbosskogsdoor = {280, 1021, 0x880, 1, NULL, func_80800090_chbosskogsdoor, func_80105834, func_80101870,
    0, 0, 0.0f, 0, 0, {{0, 3072}}, NULL, NULL, 0, 0, func_80800000_chbosskogsdoor,
    func_80107C2C, {{-32760, 1026}}, func_80800458_chbosskogsdoor, 0, 0};
u32 D_80800960_chbosskogsdoor[10] = {0x0,      0x0,        0x3F000000, 0xD40044,   0x3F800000,
                                     0xD40042, 0x3F000000, 0xD40084,   0x3F000000, 0xD40084};
s32 D_80800988_chbosskogsdoor[3] = {0x130456, 0xA00CC, 0};
s32 D_80800994_chbosskogsdoor[3] = {0x13051B, 0xA0080, 0};
s32 D_808009A0_chbosskogsdoor[4] = {0x13051C, 0xA0133, 0x100C8, 0x17700000};
s32 D_808009B0_chbosskogsdoor[15] = {0x1D09C9, 0x2B0200, 0x3000022, 0x1000180, 0x3000400, 0x150000, 0x33000D, 0x640019,
    7, 0x2CFFEC, 0x140014, 0x140028, 0x140020, 0x826E6080, 0};
ActorData D_808009EC_chbosskogsdoor = {281, 1020, 0x87E, 1, D_80800960_chbosskogsdoor, func_80800544_chbosskogsdoor, func_80105834,
    func_80101870, 0, 0, 0.0f, 0, 0, {{0, 3080}}, NULL, func_80108ED0, 0, 0, func_808004F4_chbosskogsdoor,
    func_80107C2C, {{-32760, 9216}}, func_80800714_chbosskogsdoor, 0, 0};

void func_80800000_chbosskogsdoor(Actor* arg0)
{
    if (flag_getValue(FLAG_1B8_UNK) != 0)
    {
        arg0->unk58 = arg0->unk74_7 / 10.0f;
        func_80101FDC(arg0, 9);
    }
    else
    {
        arg0->unk58 = 0.0f;
    }
    DOOR_DATA(arg0)->unk1C = arg0->position[1];
}

void func_80800090_chbosskogsdoor(Actor* arg0)
{
    switch (arg0->unk70_10)
    {
    case 1:
        break;
    case 2:
        if (timer_reachedZero_dupe(&DOOR_DATA(arg0)->unk14) != 0)
        {
            func_80101FDC(arg0, 3);
            flag_setValueTrue(FLAG_1B8_UNK);
        }
        break;
    case 3:
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_8080090C_chbosskogsdoor);
        DOOR_DATA(arg0)->unk0[2] += 1200.0f * time_getDelta();
        if (DOOR_DATA(arg0)->unk0[2] > -220.0f)
        {
            DOOR_DATA(arg0)->unk0[2] = -220.0f;
            func_80101FDC(arg0, 4);
        }
        func_800BBCB8(DOOR_DATA(arg0)->unk0, DOOR_DATA(arg0)->unk0, 1.0f, 1, D_808008B0_chbosskogsdoor);
        break;
    case 4:
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_8080090C_chbosskogsdoor);
        DOOR_DATA(arg0)->unk0[1] += 1200.0f * time_getDelta();
        if (DOOR_DATA(arg0)->unk0[1] > 2480.0f)
        {
            DOOR_DATA(arg0)->unk0[1] = 2480.0f;
            func_80101FDC(arg0, 5);
        }
        func_800BBCB8(DOOR_DATA(arg0)->unk0, DOOR_DATA(arg0)->unk0, 1.0f, 1, D_808008B0_chbosskogsdoor);
        break;
    case 5:
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_8080090C_chbosskogsdoor);
        DOOR_DATA(arg0)->unk0[2] += 1200.0f * time_getDelta();
        if (DOOR_DATA(arg0)->unk0[2] > 0.0f)
        {
            DOOR_DATA(arg0)->unk0[2] = 0.0f;
            func_80101FDC(arg0, 6);
        }
        func_800BBCB8(DOOR_DATA(arg0)->unk0, DOOR_DATA(arg0)->unk0, 1.0f, 1, D_808008B0_chbosskogsdoor);
        break;
    case 6:
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_8080090C_chbosskogsdoor);
        DOOR_DATA(arg0)->unk0[1] -= 1200.0f * time_getDelta();
        if (DOOR_DATA(arg0)->unk0[1] < 2204.0f)
        {
            func_80101FDC(arg0, 7);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800904_chbosskogsdoor);
            _subaddieaudioloop_entrypoint_2(arg0);
        }
        func_800BBCB8(DOOR_DATA(arg0)->unk0, DOOR_DATA(arg0)->unk0, 1.0f, 4, D_808008B0_chbosskogsdoor);
        break;
    case 7:
        if (timer_reachedValueInc(&arg0->unk58, arg0->unk74_7 / 10.0f) != 0)
        {
            func_80101FDC(arg0, 8);
            _subaddieaudioloop_entrypoint_2(arg0);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808008F8_chbosskogsdoor);
        }
        else
        {
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808008E8_chbosskogsdoor);
        }
        break;
    case 9:
        func_80103110(arg0, 0);
        break;
    }
    arg0->position[1] = ml_map_f(arg0->unk58, 0.0f, arg0->unk74_7 / 10.0f, 0.0f, func_80103EF4(arg0)) + DOOR_DATA(arg0)->unk1C;
}

s32 func_80800458_chbosskogsdoor(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x49)
    {
        if (arg2 == 0x40)
        {
            _capod_entrypoint_13(arg0->unk0, NULL, 1, 0x930);
            func_80101FDC(arg0, 2);
            ml_vec3f_assign_value(DOOR_DATA(arg0)->unk0, -7472.0f, 2405.0f, -1240.0f);
            DOOR_DATA(arg0)->unk14 = 5.0f;
            return 1;
        }
        return 0;
    }
    return 0;
}

ActorData* chbosskogsdoor_entrypoint_0()
{
    return &D_80800918_chbosskogsdoor;
}
void func_808004F4_chbosskogsdoor(Actor* arg0)
{
    if (flag_getValue(FLAG_1B8_UNK) != 0)
    {
        func_80102424(arg0, 4);
        arg0->unk74_30 = 1;
    }
    else
    {
        func_80102424(arg0, 1);
    }
}

void func_80800544_chbosskogsdoor(Actor* arg0)
{
    f32 sp34[3];

    switch (arg0->unk70_10)
    {
    case 1:
        if (arg0->unk64_20)
        {
            func_80102424(arg0, 2);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800994_chbosskogsdoor);
            DOOR_DATA(arg0)->unk10 = 0.0f;
        }
        else
        {
            func_80103110(arg0, 0);
        }
        break;
    case 2:
        if (func_80101E14(arg0, 0.35f) != 0)
        {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800988_chbosskogsdoor);
        }
        else if (func_80101E14(arg0, 0.4f) != 0)
        {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808009A0_chbosskogsdoor);
            func_800BBCB8(arg0->position, NULL, arg0->scale, 4, D_808009B0_chbosskogsdoor);
        }
        if (func_80101F24(arg0) > 0.4f)
        {
            ml_vec3f_assign_value(sp34, -247.0f, DOOR_DATA(arg0)->unk10 + 150.0f, 1720.0f);
            DOOR_DATA(arg0)->unk10 += 1200.0f * time_getDelta();
            func_800BBCB8(sp34, sp34, 1.0f, 2, D_808008B0_chbosskogsdoor);
        }
        if (func_80101DDC(arg0) != 0)
        {
            arg0->unk58 = 2.0f;
            func_80102424(arg0, 3);
        }
        break;
    case 3:
        break;
    case 4:
        break;
    }
}

s32 func_80800714_chbosskogsdoor(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case EVENT_91_ACTOR_STOOD_ON:
        if (character_includedInTransformMask(character_getActiveIndex(), 0x40) != 0)
        {
            if ((flag_getValue(FLAG3_A06_UNK) != 0) && (arg0->unk70_10 == 1))
            {
                arg0->unk64_20 = 1;
                func_80103110(arg0, 1);
                _capod_entrypoint_13(arg0->unk0, NULL, 0x18, 0x810);
                return 1;
            }
        }
        else if (!arg0->unk74_30)
        {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1354, 6, arg0->position, 0);
            arg0->unk74_30 = 1;
        }
        return 1;
    case EVENT_95_ACTOR_SPAWNED:
        func_80102424(arg0, arg0->unk70_10);
        func_80102204(arg0);
        return 1;
    case 0xB:
        if (arg2 == 0x18)
        {
            _capod_entrypoint_14();
            func_80102424(arg0, 4);
            _glcutDll_entrypoint_6(0x10F, 0x40);
            return 4;
        }
        return 3;
    }
    return 0;
}

ActorData* chbosskogsdoor_entrypoint_1()
{
    return &D_808009EC_chbosskogsdoor;
}
