#include "ch/lava/slab.h"

extern void _chdoor_update(Actor *);
extern s32 _chdoor_eventHandler(Actor *, s32, s32);

void func_80800000_chlavaslab(Actor* arg0);

ActorData D_808000A0_chlavaslab = {MARKER_32C_HFP_LAVA_SLAB, PROP_250_HFP_LAVA_SLAB, ASSET_8D4_MODEL_HFP_LAVA_SIDE_SLAB, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{0, 2048}}, NULL, NULL, 0, 0, func_80800000_chlavaslab, actor_new,
    {{-32768, 11266}}, _chdoor_eventHandler, NULL};

void func_80800000_chlavaslab(Actor* arg0)
{
    if (_chdoormake_entrypoint_3(arg0, arg0->rotation[1] + 90.0f, 0.0f, arg0->scale * 430.0f, 0, FLAG_38F_HFP_LAVA_SIDE_SLABS_OPEN)) {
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
