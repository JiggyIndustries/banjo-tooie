#include "ch/flysaucerdoor.h"
#include "ch/switch.h"

extern void _chdoor_entrypoint_0(Actor *);
extern s32 _chdoor_entrypoint_1(Actor *, s32, s32);

void func_80800018_chflysaucerdoor(Actor* arg0);
void func_80800140_chflysaucerdoor(Actor *arg0);
s32 func_8080006C_chflysaucerdoor(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800160_chflysaucerdoor = {721, 780, 0x76A, 1, NULL, _chdoor_entrypoint_0, func_80105834, func_80101870, 0x5DC,
    0, 0.0f, 0xB3, 0, {{8, 3076}}, NULL, NULL, 0, 0, func_80800018_chflysaucerdoor,
    func_80107C2C, {{-32768, 8194}}, _chdoor_entrypoint_1, NULL};
ActorData D_808001A8_chflysaucerdoor = {722, 781, 0x685, 1, D_8011A298, _chswitch_entrypoint_13, func_80105834,
    func_80101870, 0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, _chswitch_entrypoint_0, 0,
    0, func_80800140_chflysaucerdoor, func_80107C2C, {{-32768, 11264}}, func_8080006C_chflysaucerdoor,
    NULL};

ActorData* chflysaucerdoor_entrypoint_0(void)
{
    return &D_80800160_chflysaucerdoor;
}
ActorData* chflysaucerdoor_entrypoint_1(void)
{
    return &D_808001A8_chflysaucerdoor;
}
void func_80800018_chflysaucerdoor(Actor* arg0)
{
    _chdoormake_entrypoint_3(arg0, arg0->rotation[1], 90.0f, 300.0f, 0x45, FLAG0_008_UNK);
    _chdoormake_entrypoint_5(arg0, 3.5f);
    _chdoormake_entrypoint_8(arg0, 0x10);
}

s32 func_8080006C_chflysaucerdoor(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case 7:
            if (!func_800DA9E4(FLAG_0B3_UNK, 1)) {
                _glcutDll_entrypoint_6(0xD6, 0x25);
                _capod_entrypoint_13(arg0->unk0, NULL, 3, 0x830);
                _subaddieDll_entrypoint_4(arg0, 1);
            }
            return event_sendToActorsOfType(0x30C, msg, arg2);

        case 0xB:
            _glcutDll_entrypoint_17();
            if (flag_getValue(FLAG_091_UNK)) {
                _glcutDll_entrypoint_6(0xCA, 0x16);
                return 3;
            }
            _capod_entrypoint_14();
            return 4;
    }
    return 0;
}

void func_80800140_chflysaucerdoor(Actor *arg0)
{
    _chswitch_entrypoint_14(arg0,FLAG0_008_UNK);
}

