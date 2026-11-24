#include "ch/lagoon/lockerdoorhits.h"

void func_808001B0_chlagoonlockerdoorhits(void);
void func_8080022C_chlagoonlockerdoorhits(Actor* arg0);

void func_80800000_chlagoonlockerdoorhits(Actor* arg0);
s32 func_8080010C_chlagoonlockerdoorhits(Actor* arg0, s32 msg, s32 arg2);

s32 D_808003A0_chlagoonlockerdoorhits[11] = {0x1910001D, 0x8FB0014, 0x2D0190, 0x258001B, 0xFCE0FDA8, 0x2201B3, 0x1CC01B3, 0x1B3001E,
    0x320046, 0xD004B, 0x191A0000};
u32 D_808003CC_chlagoonlockerdoorhits[6] = {0x130413, 0x1B000A, 0xE60016, 0x7FF80001, 0x4E209C4, 0};
u16 D_808003E4_chlagoonlockerdoorhits[10] = {0x8E4, 0x8E5, 0x8E6, 0x8E7, 0x8E8, 0x8E9, 0x8EA, 0x8EB, 0x8EC, 0};
s16 D_808003F8_chlagoonlockerdoorhits[28] = {17, 0, 25, 5, 0, 10, -13, -3, 9, -31, -11, 10, -23, -11, -11, -5, -6, -3, 6, -4,
    -9, 21, -4, -8, 0, -10, -27, 0};
u8 D_80800430_chlagoonlockerdoorhits[44] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 0xA, 0xB, 0xC, 0xD, 0xE, 4, 1, 7, 3, 8, 2, 0xB, 5, 0xA,
    6, 0xD, 9, 0xE, 0xC, 2, 8, 0xB, 4, 0xA, 1, 0xD, 6, 0xE, 5, 3, 0xC, 9, 7, 0, 0};
ActorData D_8080045C_chlagoonlockerdoorhits = {885, 1174, 0xFFFF, 1, NULL, func_80102EC0, func_80105834, func_8010A73C, 0, 0, 0.0f,
    0, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, func_80800000_chlagoonlockerdoorhits,
    func_80107C2C, {{-32768, 11266}}, func_8080010C_chlagoonlockerdoorhits, 0, 0};

void func_80800000_chlagoonlockerdoorhits(Actor* arg0)
{
    s32 idx = arg0->unk74_7 - 0x33;
    s16* pos;

    if (flag_getValue(FLAG_3A8_RANDOMISER_JRL_TO_HIDE_DAVY_JONES_LOCKER_DOOR) && (flag_getMultipleValue(FLAG_3A4_RANDOMISER_JRL_DAVY_LOCKER_1, 4) == arg0->unk74_7 - 0x32)) {
        actor_mark_delete(arg0);
        return;
    }
    pos = &D_808003F8_chlagoonlockerdoorhits[idx * 3];
    arg0->position[0] = pos[0] * 100.0f + 8500.0f;
    arg0->position[1] = pos[1] * 100.0f + -8000.0f;
    arg0->position[2] = pos[2] * 100.0f + -8200.0f;
    func_80103014(arg0);
}

s32 func_8080010C_chlagoonlockerdoorhits(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == 0x40) {
        flag_setValue(FLAG_3A8_RANDOMISER_JRL_TO_HIDE_DAVY_JONES_LOCKER_DOOR, TRUE);
        actor_mark_delete(arg0);
        func_800C4AF0(arg0->position, D_808003CC_chlagoonlockerdoorhits);
        func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_808003A0_chlagoonlockerdoorhits);
        func_808001B0_chlagoonlockerdoorhits();
        return TRUE;
    }
    if (msg == 0x95) {
        func_8080022C_chlagoonlockerdoorhits(arg0);
        return TRUE;
    }
    return FALSE;
}

void func_808001B0_chlagoonlockerdoorhits(void)
{
    s32 locker;

    locker = flag_getMultipleValue(FLAG_3A4_RANDOMISER_JRL_DAVY_LOCKER_1, 4);
    func_800BF744(locker * 2 + 9, flag_getValue(FLAG_3A8_RANDOMISER_JRL_TO_HIDE_DAVY_JONES_LOCKER_DOOR) ? 0 : 1);
    func_800BF744(locker * 2 + 10, flag_getValue(FLAG_3A8_RANDOMISER_JRL_TO_HIDE_DAVY_JONES_LOCKER_DOOR) ? 0 : 0xF);
}

void func_8080022C_chlagoonlockerdoorhits(Actor* arg0)
{
    s32 idx = arg0->unk74_7 - 0x33;
    s32 locker;
    s32 i;
    s32 offset;

    locker = flag_getMultipleValue(FLAG_3A4_RANDOMISER_JRL_DAVY_LOCKER_1, 4);
    if (locker == 0) {
        while (locker == 0 || locker >= 10) {
            locker = rand_i() & 0xF;
            flag_setMultipleValue(FLAG_39F_RANDOMISER_JRL_LOCKER_NAMEPLATES_1, rand_i() & 0x1F, 5);
        }
        flag_setMultipleValue(FLAG_3A4_RANDOMISER_JRL_DAVY_LOCKER_1, locker, 4);
    }
    offset = flag_getMultipleValue(FLAG_39F_RANDOMISER_JRL_LOCKER_NAMEPLATES_1, 5);
    for (i = 0; i < 9; i++) {
        func_800BF744(i * 2 + 0xB, 1);
        func_800BF744(i * 2 + 0xC, D_80800430_chlagoonlockerdoorhits[offset + i]);
    }
    func_808001B0_chlagoonlockerdoorhits();
    if (flag_getMultipleValue(FLAG_3A4_RANDOMISER_JRL_DAVY_LOCKER_1, 4) == arg0->unk74_7 - 0x32) {
        actor_enableCollision(arg0);
    }
    func_80103140(arg0, D_808003E4_chlagoonlockerdoorhits[idx], 0);
}

ActorData* chlagoonlockerdoorhits_entrypoint_0()
{
    return &D_8080045C_chlagoonlockerdoorhits;
}
