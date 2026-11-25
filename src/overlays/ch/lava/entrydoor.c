#include "ch/lavaentrydoor.h"

void func_808000CC_chlavaentrydoor(Actor* arg0);
s32 func_80800000_chlavaentrydoor(Actor* arg0, s32 arg1, s32 arg2);

s16 D_80800150_chlavaentrydoor[2] = {1552, 29};
s32 D_80800154_chlavaentrydoor[15] = {0x9DD002B, 0x2000300, 0x220180, 0x2000480,
    0x6000015, 0x26, 0x190000, 0x7002D, 0x320064, 0x20DEA7, 0x71C0000A, 0xFF9C0019,
    0xFF9C0064, 0x4B0064, 0x61A0000};
s16 D_80800190_chlavaentrydoor[2] = {19, 1043};
s32 D_80800194_chlavaentrydoor[4] = {0xA00E6, 0x166D60, 0x11964, 0x19640000};
ActorData D_808001A4_chlavaentrydoor = {172, 916, 0x96F, 1, NULL, NULL, func_80105834, func_80101870, 0, 0, 0.0f, 0x398,
    0, {{2, 3072}}, NULL, NULL, 0, 0, func_808000CC_chlavaentrydoor, func_80107C2C,
    {{-32768, 10242}}, func_80800000_chlavaentrydoor, NULL};

s32 func_80800000_chlavaentrydoor(Actor* arg0, s32 arg1, s32 arg2)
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
        func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_80800150_chlavaentrydoor);
        func_800C4AF0(arg0->position, D_80800190_chlavaentrydoor);
        flag_setValueTrue(FLAG_398_PROGRESS_OPENED_WORLD_HFP);
        return 1;
    default:
        return 0;
    }
    return 1;
}

void func_808000CC_chlavaentrydoor(Actor* arg0)
{
    if (_sujiggy_entrypoint_20(6U) != 0)
    {
        flag_setValueTrue(FLAG_398_PROGRESS_OPENED_WORLD_HFP);
        actor_mark_delete(arg0);
        return;
    }
    if ((cheat_isActive(0xBU) != 0) && (_glcutDll_entrypoint_19(0x80U) == 0))
    {
        actor_mark_delete(arg0);
    }
}

ActorData* chlavaentrydoor_entrypoint_0(void) {
    return &D_808001A4_chlavaentrydoor;
}
