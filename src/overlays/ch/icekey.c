#include "ch/icekey.h"

s32 func_80800000_chicekey(Actor* arg0, s32 arg1, s32 arg2);

s16 D_808000A0_chicekey[38] = {
    29, ASSET_9E0_SPRITE_BLUE_SPARKLE, 27, -800, -600, 45, 200, 350, 14, 0, 80, 22, 4098, 39, 0, 300, 0, 500, 34, 76, 76,
    89, 128, 21, 0, 204, 43, 384, 768, 4, 153, 7, 4, 49, -75, -50, 0, 0
};
ActorData D_808000EC_chicekey = {MARKER_158_GENERIC, PROP_513_ICE_KEY, ASSET_63B_MODEL_ICE_KEY, 1, NULL, NULL, func_80105834, actor_draw, 0, 0, 0.0f, 0, 0,
    {{0, 0}}, NULL, func_80108ED0, 0, 0, NULL, actor_new, {{-32768, 1024}}, func_80800000_chicekey,
    NULL};

s32 func_80800000_chicekey(Actor* arg0, s32 arg1, s32 arg2)
{

    if (arg1 == EVENT_3E_ACTOR_TOUCHED)
    {
        func_800BBCB8(arg0->position, arg0->position, 1.0f, 0x14, D_808000A0_chicekey);
        inventory_incrementValue(ITEM_53_ICE_KEY);
        _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1550_DIALOG_JAMJARS_ICE_KEY_MEET, 4U, arg0->position, ZOOMBOX_SPRITE_6F_JAMJARS);
        func_800FC660(0xE);
        actorMarker_mark_delete(arg0->unk0);
        return 1;
    }
    return 0;
}

ActorData* chicekey_entrypoint_0(void)
{
    return &D_808000EC_chicekey;
}
