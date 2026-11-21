// Extra honeycomb health: counts the extra pieces (max 5) and adds more with clamping before
// refreshing the health maximum. Used by Honey B and the health code.
#include "common.h"

// Extra health pieces are stored as a 3-bit field at game flag 0x4EA.
s32 gcextra_entrypoint_0(void)
{
    flag_getMultipleValue(0x4EA, 3);
}

// Maximum number of extra health pieces.
s32 gcextra_entrypoint_1()
{
    return 0x5;
}

// Adds extra health pieces, clamped to the maximum, then refreshes health.
void gcextra_entrypoint_2(s32 amount)
{
    s32 total;
    s32 max_pieces;

    total = gcextra_entrypoint_0() + amount;
    max_pieces = gcextra_entrypoint_1();
    if (max_pieces < total) {
        total = max_pieces;
    }
    flag_setMultipleValue(0x4EA, total, 3);
    transformation_setAllMaxHealth();
}

// TU-NOTE: the .data of this overlay (formerly asm/data/overlays/gc/extra.data.s) is defined
// here in C. Values are taken from the ROM.
