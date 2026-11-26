#include "ch/digger/fly.h"
#include "core2/1EE06E0.h"

extern void _sucoasterfly_entrypoint_6(Actor *, GraphicsBuffers *);
extern void _sucoasterfly_entrypoint_2(Actor *);
extern CallbackTable *_sucoasterfly_entrypoint_0(void);
extern s32 _sucoasterfly_entrypoint_4(Actor *, s32, s32);

void func_80800018_chdiggerfly(Actor* arg0);

ActorAnimation D_80800070_chdiggerfly[17] = {
    {0.0f, 0, 0},
    {0.4f, 400, 1},
    {0.4f, 400, 1},
    {0.54f, 400, 1},
    {0.4f, 400, 1},
    {0.45f, 0x528, 2},
    {0.36f, 0x529, 1},
    {0.4f, 400, 1},
    {0.54f, 400, 1},
    {0.54f, 400, 1},
    {0.58f, 0x52A, 2},
    {0.33f, 0x52B, 257},
    {0.38f, 0x52C, 2},
    {0.38f, 0x52C, 132},
    {0.54f, 0, 0},
    {0.54f, 400, 1},
    {0.54f, 400, 1},
};
ActorData D_808000F8_chdiggerfly = {420, 307, 0x65E, 1, D_80800070_chdiggerfly, _sucoasterfly_entrypoint_3, func_80105834,
    _sucoasterfly_entrypoint_6, 0x9C4, 0, 2.0f, 0, 0, {{805, 809}}, _sucoasterfly_entrypoint_2,
    _sucoasterfly_entrypoint_0, 0, 0, func_80800018_chdiggerfly, func_80107C2C, {{-32718,
    16413}}, _sucoasterfly_entrypoint_4, D_80124564};
ActorData D_80800140_chdiggerfly = {421, 308, 0x65E, 1, D_80800070_chdiggerfly, _sucoasterfly_entrypoint_3, func_80105834,
    _sucoasterfly_entrypoint_6, 0x9C4, 0, 2.0f, 0, 0, {{805, 809}}, _sucoasterfly_entrypoint_2,
    _sucoasterfly_entrypoint_0, 0, 0, func_80800018_chdiggerfly, func_80107C2C, {{-32750,
    16405}}, _sucoasterfly_entrypoint_4, D_80124564};

ActorData* chdiggerfly_entrypoint_0(void)
{
    return &D_808000F8_chdiggerfly;
}
ActorData* chdiggerfly_entrypoint_1(void)
{
    return &D_80800140_chdiggerfly;
}

void func_80800018_chdiggerfly(Actor* arg0)
{
    _sucoasterfly_entrypoint_1(arg0, 0);
    func_80102FDC(arg0, arg0->scale * 0.75f);
    func_8010A3E8(arg0, 0.75f);
}
