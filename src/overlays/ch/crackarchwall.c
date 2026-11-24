#include "ch/crackarchwall.h"

s32 func_80800000_chcrackarchwall(Actor* arg0, s32 msg, s32 arg2);

s32 D_808000F0_chcrackarchwall[16] = {0x910001D, 0x9DD002B, 0x2000300, 0x220180, 0x2000480, 0x6000015, 38, 0x190000, 0x7002D,
    0x320064, 0x20DEA7, 0x71C0000A, 0xFF9C0019, 0xFF9C0064, 0x4B0064, 0x91A0000};
s32 D_80800130_chcrackarchwall[5] = {0x130413, 0xA00E6, 0x166D60, 0x104E2, 0x9C40000};
ActorData D_80800144_chcrackarchwall = {172, 299, 0x8F9, 1, NULL, func_80102EC0, func_80105834, func_80101870, 0, 0, 0.0f,
    0, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, NULL, func_80107C2C, {{-32768,
    11264}}, func_80800000_chcrackarchwall, 0, 0};

s32 func_80800000_chcrackarchwall(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case 0x95:
            if (flag_getValue(arg0->unk74_7)) {
                actor_mark_delete(arg0);
            }
            break;

        case 0x40:
            flag_setValueTrue(arg0->unk74_7);
            _chexploder_entrypoint_3(arg0, arg0->position, 0xC);
            break;

        case 0x90:
            func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_808000F0_chcrackarchwall);
            func_800C4AF0(arg0->position, D_80800130_chcrackarchwall);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

ActorData* chcrackarchwall_entrypoint_0()
{
    return &D_80800144_chcrackarchwall;
}
