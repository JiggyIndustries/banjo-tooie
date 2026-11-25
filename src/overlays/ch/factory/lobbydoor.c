#include "ch/factory/lobbydoor.h"

void func_808000D0_chfactorylobbydoor(Actor* arg0);

void func_808000A8_chfactorylobbydoor(Actor* arg0);
void func_8080000C_chfactorylobbydoor(Actor* arg0);
s32 func_80800108_chfactorylobbydoor(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800160_chfactorylobbydoor = {172, 706, 0x84F, 4, NULL, func_808000A8_chfactorylobbydoor, func_80105834, func_80101870,
    0, 0, 0.0f, 0, 0, {{16384, 2048}}, NULL, NULL, 0, 0, func_8080000C_chfactorylobbydoor,
    func_80107C2C, {{-32760, 9234}}, func_80800108_chfactorylobbydoor, NULL};
s32 D_808001A8_chfactorylobbydoor = 400;
s32 D_808001AC_chfactorylobbydoor[9] = {0x13701370, 0x100, 0x12230000, 0xA30000,
    0xA4000, 0, 0, 0, 0};

ActorData* chfactorylobbydoor_entrypoint_0()
{
    return &D_80800160_chfactorylobbydoor;
}

void func_8080000C_chfactorylobbydoor(Actor* arg0)
{
    if (func_800EA090() == 1 && (!collectable_isSpawned(0x35, TYPE_1_JIGGY) || func_8009E958() != 1)) {
        func_80101FDC(arg0, 1);
    }
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 200.0f, 8, -1)) {
        _chdoormake_entrypoint_5(arg0, 1.5f);
        _chdoormake_entrypoint_8(arg0, 5);
    }
}

void func_808000A8_chfactorylobbydoor(Actor* arg0)
{
    func_808000D0_chfactorylobbydoor(arg0);
    _chdoor_entrypoint_0(arg0);
}

void func_808000D0_chfactorylobbydoor(Actor* arg0)
{
    if (_subaddiedialog_entrypoint_7(arg0, (s32)arg0->position, &D_808001A8_chfactorylobbydoor)) {
        _chmrtannoy_entrypoint_0();
    }
}

s32 func_80800108_chfactorylobbydoor(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case 0x2E:
            if (*(s16*)&arg2 == 0x1370) {
                event_sendToActor(arg0, 7, 0);
            }
            return TRUE;
    }
    return _chdoor_entrypoint_1(arg0, msg, arg2);
}
