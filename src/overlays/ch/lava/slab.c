#include "ch/lava/slab.h"

extern void _chdoor_entrypoint_0(Actor *);
extern s32 _chdoor_entrypoint_1(Actor *, s32, s32);

void func_80800000_chlavaslab(Actor* arg0);

ActorData D_808000A0_chlavaslab = {812, 592, 0x8D4, 1, NULL, _chdoor_entrypoint_0, func_80105834, func_80101870, 0,
    0, 0.0f, 0, 0, {{0, 2048}}, NULL, NULL, 0, 0, func_80800000_chlavaslab, func_80107C2C,
    {{-32768, 11266}}, _chdoor_entrypoint_1, NULL};

void func_80800000_chlavaslab(Actor* arg0)
{
    if (_chdoormake_entrypoint_3(arg0, arg0->rotation[1] + 90.0f, 0.0f, arg0->scale * 430.0f, 0, FLAG_38F_UNK)) {
        if (arg0->unk74_7 == 0x33) {
            _chdoormake_entrypoint_6(arg0, 6.0f);
        }
        _chdoormake_entrypoint_8(arg0, 0xA);
    }
}

ActorData* chlavaslab_entrypoint_0(void)
{
    return &D_808000A0_chlavaslab;
}
