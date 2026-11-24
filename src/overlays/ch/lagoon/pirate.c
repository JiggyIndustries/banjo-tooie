#include "ch/lagoon/pirate.h"

extern void _sucoaster_entrypoint_1();
extern void _sucoasterhit_entrypoint_0();

void func_8080000C_chlagoonpirate(Actor* arg0);

u32 D_80800060_chlagoonpirate[38] = {
    0x0,        0x0,       0x40533333, 0x3500001, 0x40533333, 0x3500001, 0x3F99999A, 0x3390001,
    0x3F19999A, 0x33A0001, 0x3F99999A, 0x3390001, 0x3F99999A, 0x3390001, 0x3F99999A, 0x33B0002,
    0x3F19999A, 0x33A0001, 0x3F4CCCCD, 0x33C0002, 0x3F19999A, 0x33A0001, 0x3ECCCCCD, 0x34F0002,
    0x3FE66666, 0x33D0002, 0x3FE66666, 0x33D0084, 0x40533333, 0x3500001, 0x3F99999A, 0x3390020,
    0x0,        0x0,       0x40533333, 0x3500001, 0x3F19999A, 0x33A0001};
ActorData D_808000F8_chlagoonpirate = {811, 969, 0x7FE, 1, D_80800060_chlagoonpirate, _sucoaster_entrypoint_2, func_80105834,
    _sucoaster_entrypoint_20, 0xBB8, 0, 0.8f, 0, 0, {{17157, 809}}, _sucoaster_entrypoint_1,
    _sucoasterhit_entrypoint_0, 0, 0, func_8080000C_chlagoonpirate, func_80107C2C,
    {{-31694, 20509}}, _sucoaster_entrypoint_21, -32750, 17744};

ActorData* chlagoonpirate_entrypoint_0()
{
    return &D_808000F8_chlagoonpirate;
}

void func_8080000C_chlagoonpirate(Actor* arg0)
{
    _sucoaster_entrypoint_0(arg0, 0);
    func_80102FDC(arg0, arg0->scale * 1.5f);
    func_8010A3E8(arg0, 0.8f);
}
