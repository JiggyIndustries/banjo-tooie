#include "ch/lagoon/pirate.h"
#include "core2/1EE06E0.h"

extern void _sucoaster_entrypoint_1(Actor *);
extern CallbackTable *_sucoasterhit_entrypoint_0(void);

void func_8080000C_chlagoonpirate(Actor* arg0);

ActorAnimation D_80800060_chlagoonpirate[19] = {
    {0.0f, 0, 0},
    {3.3f, 848, 1},
    {3.3f, 848, 1},
    {1.2f, 825, 1},
    {0.6f, 826, 1},
    {1.2f, 825, 1},
    {1.2f, 825, 1},
    {1.2f, 827, 2},
    {0.6f, 826, 1},
    {0.8f, 828, 2},
    {0.6f, 826, 1},
    {0.4f, 847, 2},
    {1.8f, 829, 2},
    {1.8f, 829, 132},
    {3.3f, 848, 1},
    {1.2f, 825, 32},
    {0.0f, 0, 0},
    {3.3f, 848, 1},
    {0.6f, 826, 1},
};
ActorData D_808000F8_chlagoonpirate = {811, 969, 0x7FE, 1, D_80800060_chlagoonpirate, _sucoaster_entrypoint_2, func_80105834,
    _sucoaster_entrypoint_20, 0xBB8, 0, 0.8f, 0, 0, {{17157, 809}}, _sucoaster_entrypoint_1,
    _sucoasterhit_entrypoint_0, 0, 0, func_8080000C_chlagoonpirate, func_80107C2C,
    {{-31694, 20509}}, _sucoaster_entrypoint_21, D_80124550};

ActorData* chlagoonpirate_entrypoint_0(void)
{
    return &D_808000F8_chlagoonpirate;
}

void func_8080000C_chlagoonpirate(Actor* arg0)
{
    _sucoaster_entrypoint_0(arg0, 0);
    func_80102FDC(arg0, arg0->scale * 1.5f);
    func_8010A3E8(arg0, 0.8f);
}
