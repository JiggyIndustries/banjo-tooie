#include "ch/lilterry.h"
#include "core2/1EE06E0.h"

extern void _sucoasterfly_entrypoint_6(Actor *, GraphicsBuffers *);
extern void _sucoasterfly_entrypoint_2(Actor *);
extern CallbackTable *_sucoasterfly_entrypoint_0(void);
extern s32 _sucoasterfly_entrypoint_4(Actor *, s32, s32);

void func_8080000C_chlilterry(Actor* arg0);

ActorAnimation D_80800040_chlilterry[17] = {
    {0.0f, 0, 0},
    {0.58f, 360, 1},
    {0.58f, 360, 1},
    {0.58f, 360, 1},
    {0.58f, 360, 1},
    {0.6f, 359, 2},
    {0.45f, 358, 1},
    {0.45f, 358, 1},
    {0.58f, 360, 1},
    {0.58f, 360, 1},
    {0.5f, 357, 2},
    {0.33f, 0x52B, 257},
    {1.1f, 356, 2},
    {0.84f, 356, 132},
    {0.58f, 360, 1},
    {0.58f, 360, 1},
    {0.58f, 360, 1},
};
ActorData D_808000C8_chlilterry = {765, 922, 0x6D7, 1, D_80800040_chlilterry, _sucoasterfly_entrypoint_3, func_80105834,
    _sucoasterfly_entrypoint_6, 0x9C4, 0, 2.0f, 0, 0, {{805, 809}}, _sucoasterfly_entrypoint_2,
    _sucoasterfly_entrypoint_0, 0, 0, func_8080000C_chlilterry, func_80107C2C, {{-32718,
    16413}}, _sucoasterfly_entrypoint_4, D_80124564};

ActorData* chlilterry_entrypoint_0(void)
{
    return &D_808000C8_chlilterry;
}

void func_8080000C_chlilterry(Actor* arg0)
{
    _sucoasterfly_entrypoint_1(arg0, 0);
    func_8010A3E8(arg0, 0.5f);
}
