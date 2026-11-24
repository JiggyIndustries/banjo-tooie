#include "ch/dino/traindoorswitch.h"

// TU-NOTE: the overlay .data is defined here in C (from the ROM); its tables point to functions of
// this file, and IDO's assembler schedules them differently otherwise.
extern u8 D_8011A248[];

void func_8080003C_chdinotraindoorswitch(Actor* arg0);
s32 func_80800000_chdinotraindoorswitch(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800080_chdinotraindoorswitch = {835, 1180, 0x86D, 1, D_8011A248, _chswitch_entrypoint_6, func_80105834, func_80101870,
    0, 0, 0.0f, 0, 0, {{16384, 2056}}, NULL, NULL, 0, 0, func_8080003C_chdinotraindoorswitch,
    func_80107C2C, {{-32760, 11282}}, func_80800000_chdinotraindoorswitch, 0, 0};

s32 func_80800000_chdinotraindoorswitch(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == 7) {
        _glcutDll_entrypoint_6(MAP_114_TDL_TRAIN_STATION, 0x3C);
        return TRUE;
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}

void func_8080003C_chdinotraindoorswitch(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0, FLAG_164_STATION_UNLOCKED_TDL);
    _chswitch_entrypoint_9(arg0);
    func_80104E78(arg0);
}

ActorData* chdinotraindoorswitch_entrypoint_0()
{
    return &D_80800080_chdinotraindoorswitch;
}
