#include "ch/perspexbox.h"

s32 func_80800000_chperspexbox(Actor* arg0, s32 arg1, s32 arg2);

s16 D_80800090_chperspexbox[74] = {
    1040, 29, ASSET_9DD_SPRITE_SMOKE_1, 43, 512, 768, 34, 384, 512, 1152, 1536, 21, 0, 38, 25, 0, 7, 45, 50, 100, 32,
    29150, -22592, 10, -100, 25, -100, 100, 75, 100, 1050, 1808, 29, ASSET_8F3_MODEL_GI_PERSPEX_BOX_PIECE_1, 20, 45, 400, 600, 27,
    -800, -600, 34, 230, 256, 230, 230, 30, 50, 50, 13, 75, 1818, 1808, 29, ASSET_8F7_MODEL_GI_PERSPEX_BOX_PIECE_2, 20, 45, 400, 600,
    27, -800, -600, 34, 230, 256, 230, 230, 30, 50, 50, 13, 75, 1818, 0
};
s16 D_80800124_chperspexbox[10] = {19, SFX_48D_GLASS_BREAKING_7, 10, 230, 22, 28000, 1, 1250, 2500, 0};
ActorData D_80800138_chperspexbox = {MARKER_158_GENERIC, PROP_4C0_PERSPEX_BOX, ASSET_8F2_MODEL_GI_PERSPEX_BOX, 1, NULL, NULL, func_80105834, actor_draw, 0, 0, 0.0f, FLAG_43A_GI_WASTE_DISPOSAL_BOX_BROKEN,
    0, {{2, 3072}}, NULL, func_80108ED0, 0, 0, NULL, actor_new, {{-32760, 9218}},
    func_80800000_chperspexbox, NULL};

s32 func_80800000_chperspexbox(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == EVENT_07_ACTIVATE)
    {
        func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_80800090_chperspexbox);
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800124_chperspexbox);
        comusic_playTrack(0x18);
        actor_mark_delete(arg0);
        return TRUE;
    }
    return FALSE;
}

ActorData* chperspexbox_entrypoint_0(void)
{
    return &D_80800138_chperspexbox;
}
