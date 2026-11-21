// Shared helper for Boggy's three lost kids: randomly picks one of three hiding spots per kid
// on first call, then tells a kid actor whether it is the instance at the chosen spot.
#include "common.h"

extern u16 D_808000E0_chboggykids[];

// Returns 1 if this actor is the instance placed at the randomly chosen hiding spot of its kid.
// First call picks a spot (1..3) for each kid.
s32 chboggykids_entrypoint_0(Actor *actor)
{
    s32 spot;
    s32 kid;

    if (!flag_getMultipleValue(0x59D, 2)) {
        flag_setMultipleValue(0x59D, rand_iBounded(0, 3) + 1, 2);
        flag_setMultipleValue(0x59F, rand_iBounded(0, 3) + 1, 2);
        flag_setMultipleValue(0x5A1, rand_iBounded(0, 3) + 1, 2);
    }
    spot = actor->unk74_7 - 0x32;
    kid = (actor->unk0->unk24 >> 22) - 0x192;
    if (flag_getMultipleValue(D_808000E0_chboggykids[kid], 2) != spot + 1)
        return 0;
    return 1;
}

u16 D_808000E0_chboggykids[8] = {0x59D, 0x59F, 0x5A1, 0x0, 0x0, 0x0, 0x0, 0x0};
