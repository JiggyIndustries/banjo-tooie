#include "ch/platuegrill.h"

extern void _chdoor_entrypoint_0();
extern void _chdoor_entrypoint_1();

void func_80800000_chplatuegrill(Actor* arg0);
void func_808000DC_chplatuegrill(Actor* arg0);
void func_808000A0_chplatuegrill(Actor* arg0);
s32 func_80800148_chplatuegrill(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808001D0_chplatuegrill = {344, 1304, 0x96A, 1, NULL, _chdoor_entrypoint_0, func_80105834, func_80101870, 0,
    0x1F40, 0.0f, 0x3EA, 0, {{0, 3072}}, NULL, func_80108ED0, 0, 0, func_80800000_chplatuegrill,
    func_80107C2C, {{-32768, 9218}}, _chdoor_entrypoint_1, 0, 0};
u32 D_80800218_chplatuegrill[8] = {0x0,        0x0,      0x3ECCCCCD, 0x8E0044,
                                   0x3ECCCCCD, 0x8E0002, 0x3C23D70A, 0x8E0002};
ActorData D_80800238_chplatuegrill = {273, 1305, 0x99B, 1, D_80800218_chplatuegrill, func_808000DC_chplatuegrill, func_80105834,
    func_80101870, 0, 0x1388, 0.0f, 0, 0, {{0, 2088}}, NULL, func_80108ED0, 0, 0,
    func_808000A0_chplatuegrill, func_80107C2C, {{-32766, 9216}}, func_80800148_chplatuegrill,
    0, 0};

void func_80800000_chplatuegrill(Actor* arg0)
{
    _chdoormake_entrypoint_3(arg0, arg0->rotation[1], 90.0f, func_80103EF4(arg0) * 1.1f, 1, FLAG_3EA_PHYSICAL_IoH_PineGroveDoorOpen);
    _chdoormake_entrypoint_5(arg0, 2.0f);
    _chdoormake_entrypoint_6(arg0, 4.0f);
    _chdoormake_entrypoint_8(arg0, 2);
    _chdoormake_entrypoint_9(arg0, 0, 0x10, 0x10);
}

ActorData* chplatuegrill_entrypoint_0()
{
    return &D_808001D0_chplatuegrill;
}

void func_808000A0_chplatuegrill(Actor* arg0)
{
    if (flag_getValue(FLAG_3EA_PHYSICAL_IoH_PineGroveDoorOpen)) {
        arg0->unk58 = 0.0f;
        func_80102424(arg0, 2);
    }
}

void func_808000DC_chplatuegrill(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 3:
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 2);
                event_sendToActorsOfType(0x518, 7, 0);
            }
            break;

        case 2:
            func_80103110(arg0, 0);
            break;
    }
}

s32 func_80800148_chplatuegrill(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == 0x40) {
        if (arg0->unk70_10 == 1) {
            func_80103110(arg0, 1);
            func_80102424(arg0, 3);
            func_800FC660(0xE);
        }
        return TRUE;
    }
    return FALSE;
}

ActorData* chplatuegrill_entrypoint_1()
{
    return &D_80800238_chplatuegrill;
}
