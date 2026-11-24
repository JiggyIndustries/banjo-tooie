#include "ch/digger/fly.h"

extern void _sucoasterfly_entrypoint_6();
extern void _sucoasterfly_entrypoint_2();
extern void _sucoasterfly_entrypoint_0();
extern void _sucoasterfly_entrypoint_4();

void func_80800018_chdiggerfly(Actor* arg0);

u32 D_80800070_chdiggerfly[34] = {
    0x0,        0x0,        0x3ECCCCCD, 0x1900001,  0x3ECCCCCD, 0x1900001,  0x3F0A3D71,
    0x1900001,  0x3ECCCCCD, 0x1900001,  0x3EE66666, 0x5280002,  0x3EB851EC, 0x5290001,
    0x3ECCCCCD, 0x1900001,  0x3F0A3D71, 0x1900001,  0x3F0A3D71, 0x1900001,  0x3F147AE1,
    0x52A0002,  0x3EA8F5C3, 0x52B0101,  0x3EC28F5C, 0x52C0002,  0x3EC28F5C, 0x52C0084,
    0x3F0A3D71, 0x0,        0x3F0A3D71, 0x1900001,  0x3F0A3D71, 0x1900001};
ActorData D_808000F8_chdiggerfly = {420, 307, 0x65E, 1, D_80800070_chdiggerfly, _sucoasterfly_entrypoint_3, func_80105834,
    _sucoasterfly_entrypoint_6, 0x9C4, 0, 2.0f, 0, 0, {{805, 809}}, _sucoasterfly_entrypoint_2,
    _sucoasterfly_entrypoint_0, 0, 0, func_80800018_chdiggerfly, func_80107C2C, {{-32718,
    16413}}, _sucoasterfly_entrypoint_4, -32750, 17764};
ActorData D_80800140_chdiggerfly = {421, 308, 0x65E, 1, D_80800070_chdiggerfly, _sucoasterfly_entrypoint_3, func_80105834,
    _sucoasterfly_entrypoint_6, 0x9C4, 0, 2.0f, 0, 0, {{805, 809}}, _sucoasterfly_entrypoint_2,
    _sucoasterfly_entrypoint_0, 0, 0, func_80800018_chdiggerfly, func_80107C2C, {{-32750,
    16405}}, _sucoasterfly_entrypoint_4, -32750, 17764};

ActorData* chdiggerfly_entrypoint_0()
{
    return &D_808000F8_chdiggerfly;
}
ActorData* chdiggerfly_entrypoint_1()
{
    return &D_80800140_chdiggerfly;
}

void func_80800018_chdiggerfly(Actor* arg0)
{
    _sucoasterfly_entrypoint_1(arg0, 0);
    func_80102FDC(arg0, arg0->scale * 0.75f);
    func_8010A3E8(arg0, 0.75f);
}
