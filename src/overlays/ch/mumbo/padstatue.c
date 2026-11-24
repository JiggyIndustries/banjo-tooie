#include "ch/mumbo/padstatue.h"

void func_80800000_chmumbopadstatue(s32 arg0);
s32 func_80800008_chmumbopadstatue(Actor* arg0, s32 msg, s32 arg2);

s32 D_808000A0_chmumbopadstatue[27] = {0x610001D, 0x9DD002B, 0x2000300, 0x220180, 0x2000480, 0x6000015, 38, 0x190000, 0x7002D,
    0x320064, 0x20DEA7, 0x71C0000A, 0xFF9C0019, 0xFF9C0064, 0x4B0064, 0x61A1910,
    0x1D06A0, 0x14002D, 0x1900258, 0x1BFCE0, 0xFDA80022, 0xB300CC, 0xB300B3, 0x1E0032,
    0x32000D, 0x4B191A, 0};
s32 D_8080010C_chmumbopadstatue[5] = {0x130413, 0xA00E6, 0x166D60, 0x11964, 0x19640000};
ActorData D_80800120_chmumbopadstatue = {172, 514, 0x682, 1, NULL, func_80102EC0, func_80105834, func_80101870, 0, 0, 0.0f,
    0, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, func_80800000_chmumbopadstatue,
    func_80107C2C, {{-32768, 10240}}, func_80800008_chmumbopadstatue, 0, 0};

void func_80800000_chmumbopadstatue(s32 arg0) 
{
}

s32 func_80800008_chmumbopadstatue(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == 0x40) {
        _chexploder_entrypoint_3(arg0, arg0->position, 0xC);
        func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_808000A0_chmumbopadstatue);
        func_800C4AF0(arg0->position, D_8080010C_chmumbopadstatue);
        return TRUE;
    }
    return FALSE;
}

ActorData* chmumbopadstatue_entrypoint_0()
{
    return &D_80800120_chmumbopadstatue;
}
