#include "ch/boggy/kids.h"

u16 D_808000E0_chboggykids[8] = {FLAG_59D_WW_MOGGY_PATTERN, FLAG_59F_WW_SOGGY_PATTERN, FLAG_5A1_WW_GROGGY_PATTERN, 0, 0, 0, 0, 0};

s32 chboggykids_entrypoint_0(Actor* arg0)
{
    s32 sp1C;
    s32 temp;

    if (flag_getMultipleValue(FLAG_59D_WW_MOGGY_PATTERN, 2) == 0)
    {
        flag_setMultipleValue(FLAG_59D_WW_MOGGY_PATTERN, rand_iBounded(0, 3) + 1, 2);
        flag_setMultipleValue(FLAG_59F_WW_SOGGY_PATTERN, rand_iBounded(0, 3) + 1, 2);
        flag_setMultipleValue(FLAG_5A1_WW_GROGGY_PATTERN, rand_iBounded(0, 3) + 1, 2);
    }
    sp1C = (arg0->unk74_7) - 0x32;
    temp = arg0->unk0->unk24_22 - 0x192;
    if (flag_getMultipleValue((enum flag_e)D_808000E0_chboggykids[temp], 2) != (sp1C + 1))
    {
        return 0;
    }
    return 1;
}