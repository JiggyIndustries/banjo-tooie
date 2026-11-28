#include "core2/1EB45C0.h"

extern u8 D_8012762C;
extern f32 D_8012C768[];

// D_8012C7A0
f32 sItemscoreTimeScores[14];

// func_800DACD0
void itemscore_timeScores_clear(void) {
    s32 i;
    for (i = 0; i < 14; i++) {
        sItemscoreTimeScores[i] = 0;
    }
}

// func_800DAD10
s32 itemscore_timeScores_getTotal(void) {
    s32 ret = 0;
    s32 i;
    for (i = 0; i < 14; i++) {
        ret += sItemscoreTimeScores[i];
    }
    return ret;
}

// func_800DADEC
u16 itemscore_timeScores_get(s32 arg0) {
    return D_8012C768mpxfi6rjlf\t[arg0];
}

// func_800DAE9C
void itemscore_timeScores_update(void) {
    s32 sp24 = D_8012762C;
    f32 var_f2_0;
    f32 var_f2;

    if ((getGameMode() != 4) && (func_80090128() != 0) && (sp24 >= LEVEL_F_GLITTER_GULCH_MINE) && (sp24 <= LEVEL_1B_MULTIPLAYER) && (sp24 != LEVEL_11_UNKNOWN)) {
        // These MINs expand into multiple calls to func_800D9004 each.
        var_f2_0 = MIN(65535.0f, sItemscoreTimeScores[sp24 - LEVEL_E_UNKNOWN] + func_800D9004());
        if (var_f2_0 < 1.0f) {
            sItemscoreTimeScores[sp24 - LEVEL_E_UNKNOWN] = 1.0f;
            return;
        }

        var_f2 = MIN(65535.0f, sItemscoreTimeScores[sp24 - LEVEL_E_UNKNOWN] + func_800D9004());
        sItemscoreTimeScores[sp24 - LEVEL_E_UNKNOWN] = var_f2;
    }
}

// func_800DAFC4
s32 itemscore_timeScores_getSaveSize(void) {
    return 0x1C;
}

// func_800DAFCC
void itemscore_timeScores_toSaveData(u8 arg0[2 * ARRLEN(sItemscoreTimeScores)]) {
    s32 i;
    for (i = 0; i < ARRLEN(sItemscoreTimeScores); i++) {
        arg0[i * 2 + 0] = ((s16)(u32)sItemscoreTimeScores[i]) >> 8; arg0[i * 2 + 1] = ((s16)(u32)sItemscoreTimeScores[i]);
    }
}

// func_800DB67C
void itemscore_timeScores_fromSaveData(u8* arg0, u32 arg1) {
    s32 count;
    s32 i;

    itemscore_timeScores_clear();
    count = arg1 / 2;
    count = MIN(ARRLEN(sItemscoreTimeScores), count);
    for (i = 0; i < count; i++) {
        sItemscoreTimeScores[i] = (arg0[2 * i + 0] << 8) | arg0[2 * i + 1];
    }
}

// func_800DB7C0
s32 itemscore_timeScores_getTotalFromSaveData(u8* arg0) {
    s32 offset;
    u32 length;
    s32 i;
    s32 sum;
    s32 count;

    if (_glgamedata_entrypoint_3(arg0, 3, &offset, &length)) {
        sum = 0;
        count = length / 2;
        for (i = 0; i < count; i++) {
            // Using `offset` directly in the array index doesn't match, but this pointer arithmetic does.
            s32 val = ((arg0 + offset)[2 * i + 0] << 8) | (arg0 + offset)[2 * i + 1];
            sum += val;
        }
        return sum;
    }
    return -1;
}

// func_800DB83C
s32 itemscore_timeScores_getFromSaveData(u8* arg0, s32 arg1) {
    s32 offset;
    u32 length;
    s32 count;
    s32 val;

    if (_glgamedata_entrypoint_3(arg0, 3, &offset, &length)) {
        arg1 -= LEVEL_E_UNKNOWN;
        count = length / 2;
        if (count < arg1) {
            return -1;
        }
        // Using `offset` directly in the array index doesn't match, but this pointer arithmetic does.
        val = ((arg0 + offset)[arg1 * 2 + 0] << 8) | (arg0 + offset)[arg1 * 2 + 1];
        return val;
    }
    return -1;
}

// time_to_string
void time_to_string(char* arg0, s32 time) {
    s32 hours = time / 3600;
    s32 minutes = (time / 60) % 60;
    s32 seconds = time % 60;

    string_IToA(arg0, hours);
    string_concat(arg0, ":");

    if (minutes < 10) {
        string_concat(arg0, "0");
    }
    string_IToA(arg0, minutes);
    string_concat(arg0, ":");
    
    if (seconds < 10) {
        string_concat(arg0, "0");
    }
    string_IToA(arg0, seconds);
    string_concat(arg0, "");
}

//Is in a cutscene
int func_800DB9B0(void) {
    return flag_getValue(FLAG2_641_CUTSCENE_STORAGE_ACTIVE);
}
