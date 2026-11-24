#include "ch/warriorbaddy.h"

extern void _sucoaster_entrypoint_1();
extern void _sucoasterhit_entrypoint_0();

void func_8080000C_chwarriorbaddy(Actor* arg0);

u32 D_80800090_chwarriorbaddy[38] = {
    0x0,        0x0,       0x40D0F5C3, 0x1A70001, 0x40D0F5C3, 0x1A70001, 0x3FB33333, 0x1A80001,
    0x3F800000, 0x1AA0001, 0x3FB33333, 0x1A80001, 0x3FB33333, 0x1A80001, 0x3F547AE1, 0x1AC0002,
    0x3F800000, 0x1AA0001, 0x3F800000, 0x3A30002, 0x3F800000, 0x1AA0001, 0x3F4CCCCD, 0x4A40002,
    0x3FA8F5C3, 0x1A90002, 0x3FA8F5C3, 0x1A90084, 0x40D0F5C3, 0x1A70001, 0x3FB33333, 0x1A80020,
    0x0,        0x0,       0x40D0F5C3, 0x1A70001, 0x3F800000, 0x1AA0001};
ActorData D_80800128_chwarriorbaddy = {346, 274, 0x667, 1, D_80800090_chwarriorbaddy, _sucoaster_entrypoint_2, func_80105834,
    _sucoaster_entrypoint_20, 0xBB8, 0, 0.8f, 0, 0, {{17285, 801}}, _sucoaster_entrypoint_1,
    _sucoasterhit_entrypoint_0, 0, 0, func_8080000C_chwarriorbaddy, func_80107C2C,
    {{-31694, 20509}}, _sucoaster_entrypoint_21, -32750, 17744};

ActorData* chwarriorbaddy_entrypoint_0()
{
    return &D_80800128_chwarriorbaddy;
}

void func_8080000C_chwarriorbaddy(Actor* arg0)
{
    if (_sucoaster_entrypoint_0(arg0, 0)) {
        func_80102FDC(arg0, arg0->scale * 1.5f);
        func_8010A3E8(arg0, 0.4f);
        if (!arg0->unk7A_5) {
            _sucoaster_entrypoint_10(arg0, 2);
        }
    }
}
