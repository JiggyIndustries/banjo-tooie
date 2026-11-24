#include "db/palette.h"

void dbpalette_entrypoint_0(u32* palette, s32 index, s32 rgba[4])
{
    rgba[0] = palette[index] & 0xFF;
    rgba[1] = (palette[index] >> 8) & 0xFF;
    rgba[2] = (palette[index] >> 16) & 0xFF;
    rgba[3] = (palette[index] >> 24) & 0xFF;
}

void dbpalette_entrypoint_1(u32* palette, s32 index, s32 rgba[4])
{
    palette[index] = 0;
    palette[index] |= rgba[0];
    palette[index] |= rgba[1] << 8;
    palette[index] |= rgba[2] << 16;
    palette[index] |= rgba[3] << 24;
}
