#include "ch/bigfoot.h"
#include "core2/1EE06E0.h"

extern void func_80105834(Actor *);
extern void _sucoaster_entrypoint_1(Actor *);
extern CallbackTable *_sucoasterhit_entrypoint_0(void);

void func_8080000C_chbigfoot(Actor* arg0);

ActorAnimation D_80800030_chbigfoot[19] = {
    {0.0f, 0, 0},
    {8.91f, 897, 1},
    {8.91f, 897, 1},
    {1.83f, 899, 1},
    {1.0f, 900, 1},
    {1.83f, 899, 1},
    {1.83f, 899, 1},
    {1.21f, 898, 2},
    {1.0f, 900, 1},
    {0.9f, 902, 2},
    {1.0f, 900, 1},
    {0.8f, 901, 2},
    {1.25f, 903, 2},
    {1.25f, 903, 132},
    {8.91f, 897, 1},
    {1.83f, 899, 32},
    {0.0f, 0, 0},
    {8.91f, 897, 1},
    {1.0f, 900, 1},
};
ActorData D_808000C8_chbigfoot = {170, 997, 0x81C, 1, D_80800030_chbigfoot, _sucoaster_entrypoint_2, func_80105834,
    _sucoaster_entrypoint_20, 0xBB8, 0, 1.5f, 0, 0, {{17157, 801}}, _sucoaster_entrypoint_1,
    _sucoasterhit_entrypoint_0, 0, 0, func_8080000C_chbigfoot, func_80107C2C, {{-31694,
    20509}}, _sucoaster_entrypoint_21, D_80124550};

ActorData* chbigfoot_entrypoint_0(void)
{
    return &D_808000C8_chbigfoot;
}

void func_8080000C_chbigfoot(Actor* arg0)
{
    _sucoaster_entrypoint_0(arg0, 0);
}
