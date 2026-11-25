#include "ch/lavatraindoorswitch.h"

// TU-NOTE: the overlay .data is defined here in C (from the ROM); its tables point to functions of
// this file, and IDO's assembler schedules them differently otherwise.
extern u8 D_8011A248[];

void func_8080003C_chlavatraindoorswitch(Actor* arg0);
s32 func_80800000_chlavatraindoorswitch(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800080_chlavatraindoorswitch = {835, 645, 0x86D, 1, D_8011A248, _chswitch_entrypoint_6, func_80105834, func_80101870,
    0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, NULL, 0, 0, func_8080003C_chlavatraindoorswitch,
    func_80107C2C, {{-32767, 11266}}, func_80800000_chlavatraindoorswitch, NULL};

s32 func_80800000_chlavatraindoorswitch(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == 7) {
        _glcutDll_entrypoint_6(MAP_129_HP_FIRE_TRAIN_STATION, 0x4D);
        return TRUE;
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}

void func_8080003C_chlavatraindoorswitch(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG_1D0_STATION_UNLOCKED_HFPL);
    _chswitch_entrypoint_9(arg0);
}

ActorData* chlavatraindoorswitch_entrypoint_0()
{
    return &D_80800080_chlavatraindoorswitch;
}
