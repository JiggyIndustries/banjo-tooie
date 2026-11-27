#include "core2/1EA0690.h"
#include "core2/1EB3750.h"
#include "core2/1ED4E30.h"
#include "core2/1EDA900.h"
#include "memory.h"


#ifndef NON_MATCHING
extern void debug_call(s32, s32, s32, s32, s32, s32, s32, s32);
#endif

s32 D_8012AAD0[4];
u32 D_8012AAE0;

// Learned/used ability flags and the first-use jingle.
// First use of an ability: marks it used and plays music track 0xE.
void func_800C6DA0(s32 ability_id)
{
    // Matching: always-zero flag guards an 8-arg call that IDO removes but whose
    // outgoing-arg frame area stays. debug_call is a stand-in callee.
#ifndef NON_MATCHING
    s32 debug = 0;
#endif
    s32 play_music;
    play_music = 1;
    if (func_800C6E18(ability_id)) {
        return;
    }
    switch (ability_id - 0x3C) {
        case 0:
        case 1:
            break;

        case 6:
            play_music = 0;

        case 7:
        case 9:
            break;
    }
    if (play_music) {
        comusic_playTrack(0xE);
    }
    ability_offsetSetValue(ability_id, 1);
#ifndef NON_MATCHING
    if (debug)
        debug_call(1, 2, 3, 4, 5, 6, 7, 8);
#endif
}

s32 func_800C6E18(s32 arg0)
{
    return flag_getValue(arg0 + 0xEE);
}

//Has Ability
s32 ability_getValue(AbilityId AbilityID) {
    return flag_getValue(AbilityID + FLAG_0ED_ABILITY_BK_BEAK_BARGE);
}

//Immediate Return
void func_800C6E58(void) {
}

void func_800C6E60(void) {
    ability_setValue(ABILITY_00_BK_BEAK_BARGE, 1);
    ability_setValue(ABILITY_01_BK_BEAK_BOMB, 1);
    ability_setValue(ABILITY_02_BK_BEAK_BUSTER, 1);
    ability_setValue(ABILITY_03_UNK, 1);
    ability_setValue(ABILITY_04_BK_STANDING_PECK, 1);
    ability_setValue(ABILITY_05_BK_CLIMB_TREES, 1);
    ability_setValue(ABILITY_06_BK_USE_EGGS, 1);
    ability_setValue(ABILITY_07_BK_FEATHERY_FLAP, 1);
    ability_setValue(ABILITY_08_BK_FLAP_FLIP, 1);
    ability_setValue(ABILITY_09_BK_FLYING, 1);
    ability_setValue(ABILITY_0A_BK_FULL_JUMP_HEIGHT, 1);
    ability_setValue(ABILITY_0B_BK_RAT_A_TAT_RAP, 1);
    ability_setValue(ABILITY_0C_BK_ROLL, 1);
    ability_setValue(ABILITY_0D_BK_SHOCK_SPRING_JUMP, 1);
    ability_setValue(ABILITY_0E_BK_WADING_BOOTS, 1);
    ability_setValue(ABILITY_0F_BK_DIVING, 1);
    ability_setValue(ABILITY_10_BK_TALON_TROT, 1);
    ability_setValue(ABILITY_11_BK_SPEED_SHOES, 1);
    ability_setValue(ABILITY_12_BK_WONDERWING, 1);
    ability_setValue(ABILITY_13_UNK, 1);
    ability_setValue(ABILITY_31_EGGS_BLUE, 1);
    ability_offsetSetValue(0x3C, 1);
    ability_offsetSetValue(0x3D, 1);
    ability_offsetSetValue(0x3E, 1);
    ability_offsetSetValue(0x3F, 1);
    ability_offsetSetValue(0x40, 1);
    ability_offsetSetValue(0x41, 1);
    ability_offsetSetValue(0x42, 1);
    ability_offsetSetValue(0x43, 1);
    ability_offsetSetValue(0x44, 1);
    ability_offsetSetValue(0x45, 1);
    ability_offsetSetValue(0x46, 1);
    ability_offsetSetValue(0x47, 1);
    ability_offsetSetValue(0x48, 1);
}

//Give all Abilities
void func_800C7010(void) {
    s32 var_s0 = 0;
    while (var_s0 < 0x3C)
    {
        ability_setValue(var_s0, 1);
        var_s0++;
    }
    var_s0 = 0x3C;
    while (var_s0 < 0x50)
    {
        ability_offsetSetValue(var_s0, 1);
        var_s0 += 1;
    }
}

void func_800C7074(s32 arg0, s32 arg1) {
    ability_setValue(arg0, arg1);
    if (arg1 != 0) {
        event_sendToAllActors(0x1A, arg0);
    }
}

//Set Ability Flag
void ability_setValue(AbilityId arg0, s32 set) {
    flag_setValue(arg0 + FLAG_0ED_ABILITY_BK_BEAK_BARGE, set);
}

//Set Ability Flag offset by 1
void ability_offsetSetValue(s32 arg0, s32 set) {
    flag_setValue(arg0 + FLAG_0EE_ABILITY_BK_BEAK_BOMB, set);
}

void func_800C70F0(s32 arg0) {
    D_8012AAD0[arg0] = D_8012AAE0;
}

s32 func_800C710C(s32 arg0)
{

    if (D_8012AAD0[arg0] + 5 < D_8012AAE0)
    {
        D_8012AAD0[arg0] = D_8012AAE0;
        return 1;
    }
    return 0;
}

struct ZoomBox *func_800C7150(struct ZoomBox *arg0) 
{
    return defrag(arg0);
}
void func_800C7170(void)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        D_8012AAD0[i] = 0;
    }
}

void func_800C718C(void) {
    D_8012AAE0 += 1;
}