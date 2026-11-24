#include "ch/bigfoot.h"

extern void func_80105834();
extern void _sucoaster_entrypoint_1();
extern void _sucoasterhit_entrypoint_0();
extern void func_80107C2C();

void func_8080000C_chbigfoot(Actor* arg0);

u32 D_80800030_chbigfoot[38] = {
    0x0,        0x0,       0x410E8F5C, 0x3810001, 0x410E8F5C, 0x3810001, 0x3FEA3D71, 0x3830001,
    0x3F800000, 0x3840001, 0x3FEA3D71, 0x3830001, 0x3FEA3D71, 0x3830001, 0x3F9AE148, 0x3820002,
    0x3F800000, 0x3840001, 0x3F666666, 0x3860002, 0x3F800000, 0x3840001, 0x3F4CCCCD, 0x3850002,
    0x3FA00000, 0x3870002, 0x3FA00000, 0x3870084, 0x410E8F5C, 0x3810001, 0x3FEA3D71, 0x3830020,
    0x0,        0x0,       0x410E8F5C, 0x3810001, 0x3F800000, 0x3840001};
ActorData D_808000C8_chbigfoot = {170, 997, 0x81C, 1, D_80800030_chbigfoot, _sucoaster_entrypoint_2, func_80105834,
    _sucoaster_entrypoint_20, 0xBB8, 0, 1.5f, 0, 0, {{17157, 801}}, _sucoaster_entrypoint_1,
    _sucoasterhit_entrypoint_0, 0, 0, func_8080000C_chbigfoot, func_80107C2C, {{-31694,
    20509}}, _sucoaster_entrypoint_21, -32750, 17744};

ActorData* chbigfoot_entrypoint_0()
{
    return &D_808000C8_chbigfoot;
}

void func_8080000C_chbigfoot(Actor* arg0)
{
    _sucoaster_entrypoint_0(arg0, 0);
}
