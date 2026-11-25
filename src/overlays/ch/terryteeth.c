#include "ch/terryteeth.h"

void func_80800000_chterryteeth(Actor* arg0);
s32 func_8080006C_chterryteeth(Actor* arg0, s32 arg1, s32 arg2);

s16 D_80800150_chterryteeth[2] = {1552, 29};
s32 D_80800154_chterryteeth[15] = {0x9DD002B, 0x2000300, 0x220180, 0x2000480, 0x6000015,
    0x26, 0x190000, 0x7002D, 0x320064, 0x20DEA7, 0x71C0000A, 0xFF9C0019, 0xFF9C0064,
    0x4B0064, 0x61A0000};
s16 D_80800190_chterryteeth[2] = {19, 1043};
s32 D_80800194_chterryteeth[4] = {0xA00E6, 0x166D60, 0x11964, 0x19640000};
ActorData D_808001A4_chterryteeth = {172, 918, 0x970, 1, NULL, NULL, func_80105834, func_80101870, 0, 0, 0.0f, 0x396,
    0, {{2, 3072}}, NULL, NULL, 0, 0, func_80800000_chterryteeth, func_80107C2C,
    {{-32768, 9218}}, func_8080006C_chterryteeth, NULL};

void func_80800000_chterryteeth(Actor* arg0)
{
    if (_sujiggy_entrypoint_20(4U) != 0)
    {
        flag_setValueTrue(FLAG_396_PROGRESS_OPENED_WORLD_TDL);
        actor_mark_delete(arg0);
        return;
    }
    if ((cheat_isActive(0xB) != 0) && (_glcutDll_entrypoint_19(0x7EU) == 0))
    {
        actor_mark_delete(arg0);
    }
}

s32 func_8080006C_chterryteeth(Actor* arg0, s32 arg1, s32 arg2) 
{
    Actor* temp_v0;

    switch (arg1)
    {

    case 0x7:
        _chexploder_entrypoint_3(arg0, arg0->position, 8U);
        break;
    case 0x90:
        temp_v0 = func_80106790(func_80101080());
        _chexploder_entrypoint_13(temp_v0, 6U);
        _chexploder_entrypoint_15(temp_v0, 2U, 1.0f);
        func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_80800150_chterryteeth);
        func_800C4AF0(arg0->position, D_80800190_chterryteeth);
        flag_setValueTrue(FLAG_396_PROGRESS_OPENED_WORLD_TDL);
        break;
    default:
        return 0;
    }
    return 1;
}

ActorData* chterryteeth_entrypoint_0(void)
{
    return &D_808001A4_chterryteeth;
}
