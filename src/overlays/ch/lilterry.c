#include "ch/lilterry.h"

extern void _sucoasterfly_entrypoint_6();
extern void _sucoasterfly_entrypoint_2();
extern void _sucoasterfly_entrypoint_0();
extern void _sucoasterfly_entrypoint_4();

void func_8080000C_chlilterry(Actor* arg0);

u32 D_80800040_chlilterry[34] = {
    0x0,        0x0,        0x3F147AE1, 0x1680001,  0x3F147AE1, 0x1680001,  0x3F147AE1,
    0x1680001,  0x3F147AE1, 0x1680001,  0x3F19999A, 0x1670002,  0x3EE66666, 0x1660001,
    0x3EE66666, 0x1660001,  0x3F147AE1, 0x1680001,  0x3F147AE1, 0x1680001,  0x3F000000,
    0x1650002,  0x3EA8F5C3, 0x52B0101,  0x3F8CCCCD, 0x1640002,  0x3F570A3D, 0x1640084,
    0x3F147AE1, 0x1680001,  0x3F147AE1, 0x1680001,  0x3F147AE1, 0x1680001};
ActorData D_808000C8_chlilterry = {765, 922, 0x6D7, 1, D_80800040_chlilterry, _sucoasterfly_entrypoint_3, func_80105834,
    _sucoasterfly_entrypoint_6, 0x9C4, 0, 2.0f, 0, 0, {{805, 809}}, _sucoasterfly_entrypoint_2,
    _sucoasterfly_entrypoint_0, 0, 0, func_8080000C_chlilterry, func_80107C2C, {{-32718,
    16413}}, _sucoasterfly_entrypoint_4, -32750, 17764};

ActorData* chlilterry_entrypoint_0()
{
    return &D_808000C8_chlilterry;
}

void func_8080000C_chlilterry(Actor* arg0)
{
    _sucoasterfly_entrypoint_1(arg0, 0);
    func_8010A3E8(arg0, 0.5f);
}
