#include "ch/factory/liftdoor.h"

extern void _chdoor_entrypoint_0();
extern void _chdoor_entrypoint_1();
extern void _bsbtrot_entrypoint_10();

void func_80800018_chfactoryliftdoor(Actor* arg0);
void func_8080008C_chfactoryliftdoor(Actor* arg0);
s32 func_808000F0_chfactoryliftdoor(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800140_chfactoryliftdoor = {172, 952, 0x748, 1, NULL, _chdoor_entrypoint_0, func_80105834, func_80101870, 0,
    0, 0.0f, 0, 0, {{16384, 2048}}, NULL, NULL, 0, 0, func_80800018_chfactoryliftdoor,
    func_80107C2C, {{-32760, 11346}}, _chdoor_entrypoint_1, 0, 0};
int D_80800188_chfactoryliftdoor[18] = {0xA903B9,
                                        0x7490001,
                                        -0x7FEE5D68,
                                        (u32) _chswitch_entrypoint_13,
                                        (u32) func_80105834,
                                        (u32) func_80101870,
                                        0x0,
                                        0x0,
                                        0x0,
                                        0x808,
                                        0x0,
                                        (u32) _chswitch_entrypoint_0,
                                        0x0,
                                        (u32) func_8080008C_chfactoryliftdoor,
                                        (u32) func_80107C2C,
                                        (u32) _bsbtrot_entrypoint_10,
                                        (u32) func_808000F0_chfactoryliftdoor,
                                        0x0};

ActorData* chfactoryliftdoor_entrypoint_0()
{
    return &D_80800140_chfactoryliftdoor;
}
ActorData* chfactoryliftdoor_entrypoint_1()
{
    return &D_80800188_chfactoryliftdoor;
}

void func_80800018_chfactoryliftdoor(Actor* arg0)
{
    s32 flag;

    flag = arg0->unk74_7 + 0xC;
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 300.0f, 1, flag)) {
        _chdoormake_entrypoint_5(arg0, 1.5f);
        _chdoormake_entrypoint_8(arg0, 4);
    }
    func_8010A800(arg0, 0);
}

void func_8080008C_chfactoryliftdoor(Actor* arg0)
{
    s32 flag;

    flag = arg0->unk74_7 + 0xC;
    _chswitch_entrypoint_14(arg0, flag);
    func_80109EEC(arg0, 0x40);
    func_80105010(arg0);
    if (flag_getValue(flag)) {
        actor_disableCollision(arg0);
    }
}

s32 func_808000F0_chfactoryliftdoor(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case 7:
            event_sendToActorsOfType(0x3B8, msg, 0);
            actor_disableCollision(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}
