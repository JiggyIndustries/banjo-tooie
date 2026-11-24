#include "ch/perspexbox.h"

s32 func_80800000_chperspexbox(Actor* arg0, s32 arg1, s32 arg2);

s32 D_80800090_chperspexbox[37] = {0x410001D, 0x9DD002B, 0x2000300, 0x220180, 0x2000480, 0x6000015, 38, 0x190000, 0x7002D,
    0x320064, 0x2071DE, 0xA7C0000A, 0xFF9C0019, 0xFF9C0064, 0x4B0064, 0x41A0710,
    0x1D08F3, 0x14002D, 0x1900258, 0x1BFCE0, 0xFDA80022, 0xE60100, 0xE600E6, 0x1E0032,
    0x32000D, 0x4B071A, 0x710001D, 0x8F70014, 0x2D0190, 0x258001B, 0xFCE0FDA8, 0x2200E6,
    0x10000E6, 0xE6001E, 0x320032, 0xD004B, 0x71A0000};
s32 D_80800124_chperspexbox[5] = {0x13048D, 0xA00E6, 0x166D60, 0x104E2, 0x9C40000};
ActorData D_80800138_chperspexbox = {344, 1216, 0x8F2, 1, NULL, NULL, func_80105834, func_80101870, 0, 0, 0.0f, 0x43A,
    0, {{2, 3072}}, NULL, func_80108ED0, 0, 0, NULL, func_80107C2C, {{-32760, 9218}},
    func_80800000_chperspexbox, 0, 0};

s32 func_80800000_chperspexbox(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 7)
    {
        func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_80800090_chperspexbox);
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800124_chperspexbox);
        func_800FC6B0(0x18);
        actor_mark_delete(arg0);
        return TRUE;
    }
    return FALSE;
}

ActorData* chperspexbox_entrypoint_0()
{
    return &D_80800138_chperspexbox;
}
