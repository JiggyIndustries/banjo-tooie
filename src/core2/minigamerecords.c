#include "core2/minigamerecords.h"


// D_8012B260
s16 sRecords[23];
// D_8012B290
s16 sReplayRecords[23];

// func_800D1FC0
s16* minigameRecords_getPtr(s32 arg0)
{
    s16* ptr;

    arg0 -= RECORD_80_BALLOON_BURST_SCORE;
    if (game_isReplayMinigame())
    {
        ptr = &sReplayRecords[arg0];
    }
    else
    {
        ptr = &sRecords[arg0];
    }
    return ptr;
}

// func_800D2014
void minigameRecords_clear(void)
{
    s32 i;
    for (i = 0; i < 23; i++) {
        sRecords[i] = 0;
    }
}

// Stores value if it beats the record; mode selects the compare direction.
// Returns 1 for a new record, 0 for a tie, -1 otherwise.
// func_800D2054
s32 minigameRecords_submit(s32 mode, s32 id, s32 value)
{
    s32 result;
    s16 *record;
    s32 diff;
    record = minigameRecords_getPtr(id);
    if (*record == 0)
        result = 1;
    else {
        switch (mode) {
            case 0:
                diff = value - *record;
                break;
            case 1:
                diff = *record - value;
                break;
        }
        result = diff <= 0 ? (diff != 0 ? -1 : 0) : 1;
    }
    if (result == 1) {
        if (game_isReplayMinigame())
            flag_setValueTrue(FLAG5_D54_IF_GLOBALFLAGS_CHANGED);
        *record = value;
    }
    return result;
}

// func_800D211C
s32 minigameRecords_get(s32 arg0)
{
    return *minigameRecords_getPtr(arg0);
}

// func_800D2140
s32 minigameRecords_getSaveSize(void) 
{
    return 0x2E;
}

// func_800D2148
void minigameRecords_load(u8 *arg0, u32 arg1)
{
    s32 count = arg1 >> 1;

    if (count > 0x17)
    {
        count = 0x17;
    }
    rare_memcpy(sRecords, arg0, count * 2);
}

// func_800D2188
void minigameRecords_save(u8 *arg0)
{
    rare_memcpy(arg0, sRecords, 0x2E);
}

// func_800D21B0
void minigameRecords_getReplaySizeAndPtr(s32* size, u8 **ptr)
{
    *size = 0x2E;
    *ptr = (u8 *) sReplayRecords;
}
