#include "ch/crackarchwall.h"

s32 func_80800000_chcrackarchwall(Actor* arg0, s32 msg, s32 arg2);

s16 D_808000F0_chcrackarchwall[32] = {
    2320, 29, ASSET_9DD_SPRITE_SMOKE_1, 43, 512, 768, 34, 384, 512, 1152, 1536, 21, 0, 38, 25, 0, 7, 45, 50, 100, 32,
    -8537, 29120, 10, -100, 25, -100, 100, 75, 100, 2330, 0
};
s16 D_80800130_chcrackarchwall[10] = {19, SFX_413_EXPLOSION_1, 10, 230, 22, 28000, 1, 1250, 2500, 0};
ActorData D_80800144_chcrackarchwall = {MARKER_0AC_DOOR, PROP_12B_CRACK_ARCH_WALL, ASSET_8F9_MODEL_HFP_CRACK_ARCH_WALL, 1, NULL, func_80102EC0, func_80105834, actor_draw, 0, 0, 0.0f,
    0, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, NULL, actor_new, {{-32768,
    11264}}, func_80800000_chcrackarchwall, NULL};

s32 func_80800000_chcrackarchwall(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            if (flag_getValue(arg0->unk74_7)) {
                actor_mark_delete(arg0);
            }
            break;

        case EVENT_40_ACTOR_KILLED:
            flag_setValueTrue(arg0->unk74_7);
            _chexploder_entrypoint_3(arg0, arg0->position, 0xC);
            break;

        case EVENT_90_EXPLODER_CREATED:
            func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_808000F0_chcrackarchwall);
            sfx_playCommandList(arg0->position, D_80800130_chcrackarchwall);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

ActorData* chcrackarchwall_entrypoint_0(void)
{
    return &D_80800144_chcrackarchwall;
}
