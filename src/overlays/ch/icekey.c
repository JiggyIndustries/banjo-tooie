#include "ch/icekey.h"

s32 func_80800000_chicekey(Actor* arg0, s32 arg1, s32 arg2);

s16 D_808000A0_chicekey[2] = {29, 2528};
s32 D_808000A4_chicekey[18] = {0x1BFCE0, 0xFDA8002D, 0xC8015E, 0xE0000, 0x500016,
    0x10020027, 0x12C, 0x1F4, 0x22004C, 0x4C0059, 0x800015, 0xCC, 0x2B0180, 0x3000004,
    0x990007, 0x40031, 0xFFB5FFCE, 0};
ActorData D_808000EC_chicekey = {344, 1299, 0x63B, 1, NULL, NULL, func_80105834, func_80101870, 0, 0, 0.0f, 0, 0,
    {{0, 0}}, NULL, func_80108ED0, 0, 0, NULL, func_80107C2C, {{-32768, 1024}}, func_80800000_chicekey,
    NULL};

s32 func_80800000_chicekey(Actor* arg0, s32 arg1, s32 arg2)
{

    if (arg1 == 0x3E)
    {
        func_800BBCB8(arg0->position, arg0->position, 1.0f, 0x14, D_808000A0_chicekey);
        inventory_incrementValue(0x53);
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x1550U, 4U, arg0->position, 0x6FU);
        func_800FC660(0xE);
        func_800FFA88(arg0->unk0);
        return 1;
    }
    return 0;
}

ActorData* chicekey_entrypoint_0()
{
    return &D_808000EC_chicekey;
}
