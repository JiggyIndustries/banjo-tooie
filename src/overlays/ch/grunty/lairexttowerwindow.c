#include "ch/grunty/lairexttowerwindow.h"

void func_80800070_chgruntylairexttowerwindow(Actor* arg0);

void func_80800000_chgruntylairexttowerwindow(s32 arg0);
s32 func_80800008_chgruntylairexttowerwindow(Actor* arg0, s32 arg1, s32 arg2);

s16 D_808000D0_chgruntylairexttowerwindow[2] = {1552, 29};
s32 D_808000D4_chgruntylairexttowerwindow[26] = {0x9DD002B, 0x2000300, 0x220180,
    0x2000480, 0x6000015, 0x26, 0x190000, 0x7002D, 0x320064, 0x20DEA7, 0x71C0000A,
    0xFF9C0019, 0xFF9C0064, 0x4B0064, 0x61A1910, 0x1D06A0, 0x14002D, 0x1900258, 0x1BFCE0,
    0xFDA80022, 0xB300CC, 0xB300B3, 0x1E0032, 0x32000D, 0x4B191A, 0};
s16 D_8080013C_chgruntylairexttowerwindow[2] = {19, 1043};
s32 D_80800140_chgruntylairexttowerwindow[4] = {0xA00E6, 0x166D60, 0x104E2, 0x9C40000};
ActorData D_80800150_chgruntylairexttowerwindow = {172, 907, 0x682, 1, NULL, func_80102EC0, func_80105834, func_80101870, 0, 0, 0.0f,
    0, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, func_80800000_chgruntylairexttowerwindow,
    func_80107C2C, {{-32768, 10240}}, func_80800008_chgruntylairexttowerwindow, NULL};

void func_80800000_chgruntylairexttowerwindow(s32 arg0) 
{
}

s32 func_80800008_chgruntylairexttowerwindow(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 0x40:
        _chexploder_entrypoint_3(arg0, arg0->position, 0xCU);
        break;
    case 0x90:
        func_80800070_chgruntylairexttowerwindow(arg0);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800070_chgruntylairexttowerwindow(Actor* arg0)
{
    func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_808000D0_chgruntylairexttowerwindow);
    func_800C4AF0(arg0->position, D_8080013C_chgruntylairexttowerwindow);
}


ActorData* chgruntylairexttowerwindow_entrypoint_0()
{
    return &D_80800150_chgruntylairexttowerwindow;
}
