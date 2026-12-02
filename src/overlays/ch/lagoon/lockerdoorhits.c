#include "ch/lagoon/lockerdoorhits.h"

void func_808001B0_chlagoonlockerdoorhits(void);
void func_8080022C_chlagoonlockerdoorhits(Actor* arg0);

void func_80800000_chlagoonlockerdoorhits(Actor* arg0);
s32 chlagoonlockerdoorhits_eventHandler(Actor* arg0, s32 msg, s32 arg2);

s16 D_808003A0_chlagoonlockerdoorhits[22] = {
    6416, 29, ASSET_8FB_MODEL_JRL_LOCKER_DOOR_PIECE, 20, 45, 400, 600, 27, -800, -600, 34, 435, 460, 435, 435, 30, 50, 70, 13, 75,
    6426, 0
};
s16 D_808003CC_chlagoonlockerdoorhits[12] = {19, SFX_413_EXPLOSION_1, 27, 10, 230, 22, 32760, 1, 1250, 2500, 0, 0};
u16 D_808003E4_chlagoonlockerdoorhits[10] = {ASSET_8E4_MODEL_JRL_LOCKER_DOOR_1, ASSET_8E5_MODEL_JRL_LOCKER_DOOR_2, ASSET_8E6_MODEL_JRL_LOCKER_DOOR_3, ASSET_8E7_MODEL_JRL_LOCKER_DOOR_4, ASSET_8E8_MODEL_JRL_LOCKER_DOOR_5, ASSET_8E9_MODEL_JRL_LOCKER_DOOR_6, ASSET_8EA_MODEL_JRL_LOCKER_DOOR_7, ASSET_8EB_MODEL_JRL_LOCKER_DOOR_8, ASSET_8EC_MODEL_JRL_LOCKER_DOOR_9, 0};
s16 D_808003F8_chlagoonlockerdoorhits[28] = {17, 0, 25, 5, 0, 10, -13, -3, 9, -31, -11, 10, -23, -11, -11, -5, -6, -3, 6, -4,
    -9, 21, -4, -8, 0, -10, -27, 0};
u8 D_80800430_chlagoonlockerdoorhits[44] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 0xA, 0xB, 0xC, 0xD, 0xE, 4, 1, 7, 3, 8, 2, 0xB, 5, 0xA,
    6, 0xD, 9, 0xE, 0xC, 2, 8, 0xB, 4, 0xA, 1, 0xD, 6, 0xE, 5, 3, 0xC, 9, 7, 0, 0};
ActorData D_8080045C_chlagoonlockerdoorhits = {MARKER_375_JRL_LOCKER_DOOR_HITS, PROP_496_JRL_LOCKER_DOOR_HITS, 0xFFFF, 1, NULL, func_80102EC0, func_80105834, func_8010A73C, 0, 0, 0.0f,
    0, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, func_80800000_chlagoonlockerdoorhits,
    actor_new, {{-32768, 11266}}, chlagoonlockerdoorhits_eventHandler, NULL};

void func_80800000_chlagoonlockerdoorhits(Actor* arg0)
{
    s32 idx = arg0->unk74_7 - 0x33;
    s16* pos;

    if (flag_getValue(FLAG_3A8_JRL_DAVY_JONES_LOCKER_DOOR_BROKEN) && (flag_getMultipleValue(FLAG_3A4_JRL_DAVY_JONES_LOCKER_PATTERN, 4) == arg0->unk74_7 - 0x32)) {
        actor_mark_delete(arg0);
        return;
    }
    pos = &D_808003F8_chlagoonlockerdoorhits[idx * 3];
    arg0->position[0] = pos[0] * 100.0f + 8500.0f;
    arg0->position[1] = pos[1] * 100.0f + -8000.0f;
    arg0->position[2] = pos[2] * 100.0f + -8200.0f;
    func_80103014(arg0);
}

// func_8080010C_chlagoonlockerdoorhits
s32 chlagoonlockerdoorhits_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_40_ACTOR_KILLED) {
        flag_setValue(FLAG_3A8_JRL_DAVY_JONES_LOCKER_DOOR_BROKEN, TRUE);
        actor_mark_delete(arg0);
        sfx_playCommandList(arg0->position, D_808003CC_chlagoonlockerdoorhits);
        func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_808003A0_chlagoonlockerdoorhits);
        func_808001B0_chlagoonlockerdoorhits();
        return TRUE;
    }
    if (msg == EVENT_95_ACTOR_SPAWNED) {
        func_8080022C_chlagoonlockerdoorhits(arg0);
        return TRUE;
    }
    return FALSE;
}

void func_808001B0_chlagoonlockerdoorhits(void)
{
    s32 locker;

    locker = flag_getMultipleValue(FLAG_3A4_JRL_DAVY_JONES_LOCKER_PATTERN, 4);
    func_800BF744(locker * 2 + 9, flag_getValue(FLAG_3A8_JRL_DAVY_JONES_LOCKER_DOOR_BROKEN) ? 0 : 1);
    func_800BF744(locker * 2 + 10, flag_getValue(FLAG_3A8_JRL_DAVY_JONES_LOCKER_DOOR_BROKEN) ? 0 : 0xF);
}

void func_8080022C_chlagoonlockerdoorhits(Actor* arg0)
{
    s32 idx = arg0->unk74_7 - 0x33;
    s32 locker;
    s32 i;
    s32 offset;

    locker = flag_getMultipleValue(FLAG_3A4_JRL_DAVY_JONES_LOCKER_PATTERN, 4);
    if (locker == 0) {
        while (locker == 0 || locker >= 10) {
            locker = rand_i() & 0xF;
            flag_setMultipleValue(FLAG_39F_JRL_LOCKER_NAMEPLATES_PATTERN, rand_i() & 0x1F, 5);
        }
        flag_setMultipleValue(FLAG_3A4_JRL_DAVY_JONES_LOCKER_PATTERN, locker, 4);
    }
    offset = flag_getMultipleValue(FLAG_39F_JRL_LOCKER_NAMEPLATES_PATTERN, 5);
    for (i = 0; i < 9; i++) {
        func_800BF744(i * 2 + 0xB, 1);
        func_800BF744(i * 2 + 0xC, D_80800430_chlagoonlockerdoorhits[offset + i]);
    }
    func_808001B0_chlagoonlockerdoorhits();
    if (flag_getMultipleValue(FLAG_3A4_JRL_DAVY_JONES_LOCKER_PATTERN, 4) == arg0->unk74_7 - 0x32) {
        actor_enableCollision(arg0);
    }
    func_80103140(arg0, D_808003E4_chlagoonlockerdoorhits[idx], 0);
}

ActorData* chlagoonlockerdoorhits_entrypoint_0(void)
{
    return &D_8080045C_chlagoonlockerdoorhits;
}
