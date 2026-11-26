#include "ch/warriorbaddy.h"
#include "core2/1EE06E0.h"

extern void _sucoaster_entrypoint_1(Actor *);
extern CallbackTable *_sucoasterhit_entrypoint_0(void);

void func_8080000C_chwarriorbaddy(Actor* arg0);

ActorAnimation D_80800090_chwarriorbaddy[19] = {
    {0.0f, 0, 0},
    {6.53f, 423, 1},
    {6.53f, 423, 1},
    {1.4f, 424, 1},
    {1.0f, 426, 1},
    {1.4f, 424, 1},
    {1.4f, 424, 1},
    {0.83f, 428, 2},
    {1.0f, 426, 1},
    {1.0f, 931, 2},
    {1.0f, 426, 1},
    {0.8f, 0x4A4, 2},
    {1.32f, 425, 2},
    {1.32f, 425, 132},
    {6.53f, 423, 1},
    {1.4f, 424, 32},
    {0.0f, 0, 0},
    {6.53f, 423, 1},
    {1.0f, 426, 1},
};
ActorData D_80800128_chwarriorbaddy = {346, 274, 0x667, 1, D_80800090_chwarriorbaddy, _sucoaster_entrypoint_2, func_80105834,
    _sucoaster_entrypoint_20, 0xBB8, 0, 0.8f, 0, 0, {{17285, 801}}, _sucoaster_entrypoint_1,
    _sucoasterhit_entrypoint_0, 0, 0, func_8080000C_chwarriorbaddy, func_80107C2C,
    {{-31694, 20509}}, _sucoaster_entrypoint_21, D_80124550};

ActorData* chwarriorbaddy_entrypoint_0(void)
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
