#include "core2/1EAD6C0.h"

typedef struct {
    /* 0x0 */ u16 unk0;
    /* 0x2 */ u16 unk2;
    /* 0x4 */ u16 unk4;
    /* 0x6 */ u16 unk6;
} CheatEntry;

typedef struct {
    /* 0x0 */ s16 inventoryId;
    /* 0x2 */ s16 ability;
} CheatItemEntry;

// TU-NOTE: D_8011B5B8 is the cheat table, 4 x u16 per cheat: unlock flag, disabled flag, active flag, value.
extern u16 D_8011B5B8[][4];
typedef struct {
    u16 unk_0;
    u16 unk_2;
    u16 unk_4;
    u16 unk_6;
} S8_D3F58;

CheatEntry D_8011B5C0[9] = {{0x6C, 0x71, 0x534, 0xA}, {0x6D, 0x72, 0x535, 5}, {0x6E, 0x73, 0x536, 2}, {0x6F,
    0x74, 0x537, 2}, {0x70, 0x75, 0x538, 0x55}, {0x76, 0x77, 0x539, 1}, {0, 0x78,
    0x53A, 0xC}, {0, 0x79, 0x53B, 0x22}, {0, 0x7A, 0x53C, 2}};
S8_D3F58 D_8011B608[3] = {0x0, 0x42, 0x53D, 0xB, 0x0, 0x4B, 0x4C, 0x97, 0x5A4, 0x446, 0x5A3, 0xCB};
CheatItemEntry D_8011B620[1] = {{64, 6}};
u32 D_8011B624[1] = {0x41002C};
u32 D_8011B628[6] = {0x42002F, 0x43002D, 0x44002E, 0x460009, 0x470012, 0x0};

s32 func_800D3DD0(s32 arg0)
{
    u16 flag = D_8011B5C0[arg0 - 1].unk0;

    if (flag != 0) {
        return flag_getValue(flag);
    }
    return FALSE;
}

s32 func_800D3E14(s32 arg0)
{
    return flag_getValue(D_8011B5C0[arg0 - 1].unk2);
}

s32 cheat_isActive(u32 arg0)
{
    return flag_getValue(D_8011B5C0[arg0 - 1].unk4);
}

s32 func_800D3E6C(s32 cheat)
{
    u16 unlock_flag;
    if (func_800D3E14(cheat)) {
        return 0;
    }
    unlock_flag = D_8011B5B8[cheat][0];
    if (unlock_flag) {
        return flag_getValue(unlock_flag);
    }
    return 1;
}

s32 func_800D3EC8(s32 arg0)
{
    if (func_800D3E14(arg0)) {
        return FALSE;
    }
    return TRUE;
}

void func_800D3EF4(s32 arg0)
{
    u16 flag = D_8011B5C0[arg0 - 1].unk0;

    if (flag != 0) {
        flag_setValueTrue(flag);
    }
}

void func_800D3F2C(s32 arg0)
{
    flag_setValueTrue(D_8011B5C0[arg0 - 1].unk2);
}

void func_800D3F58(s32 arg0, s32 arg1)
{
    flag_setValue(D_8011B5C0[arg0 - 1].unk4, arg1);
    if (arg0 == CHEAT_9_HONEYKING && arg1) {
        character_affectCurrentHealth(character_getActiveIndex(), 999);
    }
}

u16 func_800D3FC0(s32 arg0)
{
    return D_8011B5C0[arg0 - 1].unk6;
}

void func_800D3FD4(u32 arg0)
{
    s32 sp2C = FALSE;
    s32 sp28 = FALSE;
    s32 sp24 = FALSE;

    if (cheat_isActive(CHEAT_A_NESTKING)) {
        func_800D42E8(0x40, arg0);
        func_800D42E8(0x41, arg0);
        func_800D42E8(0x42, arg0);
        func_800D42E8(0x43, arg0);
        func_800D42E8(0x44, arg0);
        func_800D42E8(0x46, arg0);
        func_800D42E8(0x47, arg0);
        sp2C = sp28 = sp24 = TRUE;
    } else {
        if (cheat_isActive(CHEAT_2_EGGS)) {
            func_800D4398(0x40, arg0);
            func_800D4398(0x41, arg0);
            func_800D4398(0x42, arg0);
            func_800D4398(0x43, arg0);
            func_800D4398(0x44, arg0);
            sp2C = sp28 = TRUE;
        }
        if (cheat_isActive(CHEAT_1_FEATHERS)) {
            func_800D4398(0x46, arg0);
            func_800D4398(0x47, arg0);
            sp2C = TRUE;
            sp24 = TRUE;
        }
    }
    if (!sp2C) {
        func_800D433C(0x40, arg0);
        func_800D433C(0x41, arg0);
        func_800D433C(0x42, arg0);
        func_800D433C(0x43, arg0);
        func_800D433C(0x44, arg0);
        func_800D433C(0x46, arg0);
        func_800D433C(0x47, arg0);
        sp28 = sp24 = TRUE;
    }
    if (!arg0) {
        sp24 = FALSE;
        sp28 = FALSE;
    }
    func_800D4298(0x40, sp28);
    func_800D4298(0x41, sp28);
    func_800D4298(0x42, sp28);
    func_800D4298(0x43, sp28);
    func_800D4298(0x44, sp28);
    func_800D4298(0x46, sp24);
    func_800D4298(0x47, FALSE);
}

s32 func_800D41D8(s32 arg0)
{
    s32 i;

    for (i = 0; i < 7; i++) {
        if (arg0 == D_8011B620[i].inventoryId) {
            return D_8011B620[i].ability;
        }
    }
    return 0x3C;
}

void func_800D4298(s32 arg0, s32 arg1)
{
    s32 ability = func_800D41D8(arg0);

    if (ability != 0x3C && !ability_getValue(ability)) {
        arg1 = FALSE;
    }
    func_800D192C(arg0, arg1);
}

void func_800D42E8(s32 arg0, s32 arg1)
{
    s32 ability = func_800D41D8(arg0);

    if (ability != 0x3C && !ability_getValue(ability)) {
        arg1 = FALSE;
    }
    func_800D1960(arg0, -2, arg1);
}

void func_800D433C(s32 arg0, s32 arg1)
{
    s32 ability = func_800D41D8(arg0);

    if (ability != 0x3C && !ability_getValue(ability)) {
        arg1 = FALSE;
    }
    func_800D1960(arg0, func_800D1ACC(arg0), arg1);
}

void func_800D4398(s32 arg0, s32 arg1)
{
    s32 ability = func_800D41D8(arg0);

    if (ability != 0x3C && !ability_getValue(ability)) {
        arg1 = FALSE;
    }
    func_800D1960(arg0, func_800D1ACC(arg0) * 2, arg1);
}
