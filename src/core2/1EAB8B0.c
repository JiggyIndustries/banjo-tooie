#include "core2/1EAB8B0.h"


s16 D_8012B260[23];
s16 D_8012B290[23];

s16* func_800D1FC0(s32 arg0)
{
    s16* ptr;

    arg0 -= 0x80;
    if (game_isReplayMinigame())
    {
        ptr = &D_8012B290[arg0];
    }
    else
    {
        ptr = &D_8012B260[arg0];
    }
    return ptr;
}

void func_800D2014(void)
{
    s32 i;
    for (i = 0; i < 23; i++) {
        D_8012B260[i] = 0;
    }
}

// Stores value if it beats the record; mode selects the compare direction.
// Returns 1 for a new record, 0 for a tie, -1 otherwise.
s32 func_800D2054(s32 mode, s32 id, s32 value)
{
    s32 result;
    s16 *record;
    s32 diff;
    record = func_800D1FC0(id);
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

s32 func_800D211C(s32 arg0)
{
    return *func_800D1FC0(arg0);
}

s32 func_800D2140(void) 
{
    return 0x2E;
}

void func_800D2148(u8 *arg0, u32 arg1)
{
    s32 count = arg1 >> 1;

    if (count > 0x17)
    {
        count = 0x17;
    }
    rare_memcpy(D_8012B260, arg0, count * 2);
}

void func_800D2188(u8 *arg0)
{
    rare_memcpy(arg0, D_8012B260, 0x2E);
}

void func_800D21B0(s32* size, u8 **ptr)
{
    *size = 0x2E;
    *ptr = (u8 *) D_8012B290;
}
