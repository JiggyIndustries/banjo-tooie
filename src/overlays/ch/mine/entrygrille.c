#include "ch/mineentrygrill.h"

void func_808000C4_chmineentrygrille(Actor *arg0);
s32 func_80800000_chmineentrygrille(Actor* arg0, s32 arg1, s32 arg2);

s16 D_80800140_chmineentrygrille[32] = {
    1552, 29, ASSET_9DD_SPRITE_SMOKE_1, 43, 512, 768, 34, 384, 512, 1152, 1536, 21, 0, 38, 25, 0, 7, 45, 50, 100, 32,
    -8537, 29120, 10, -100, 25, -100, 100, 75, 100, 1562, 0
};
s16 D_80800180_chmineentrygrille[10] = {19, SFX_413_EXPLOSION_1, 10, 230, 22, 28000, 1, 6500, 6500, 0};
ActorData D_80800194_chmineentrygrille = {MARKER_0AC_DOOR, PROP_393_GGM_ENTRY_GRILLE, ASSET_969_MODEL_IOH_GGM_GRILL_ENTRANCE, 1, NULL, NULL, func_80105834, actor_draw, 0, 0, 0.0f, FLAG_393_GGM_OPEN,
    0, {{2, 3072}}, NULL, NULL, 0, 0, func_808000C4_chmineentrygrille, actor_new,
    {{-32768, 10242}}, func_80800000_chmineentrygrille, NULL};

s32 func_80800000_chmineentrygrille(Actor* arg0, s32 arg1, s32 arg2) 
{
    Actor* temp_v0;

    switch (arg1) 
    {
    case EVENT_07_ACTIVATE:
        _chexploder_entrypoint_3(arg0, arg0->position, 8);
        //Set Flag True
        flag_setValueTrue(FLAG_393_GGM_OPEN);
        return 1;
    case EVENT_90_EXPLODER_CREATED:
        temp_v0 = actorList_getFromMarker(event_getPointer());
        _chexploder_entrypoint_13(temp_v0, 6);
        _chexploder_entrypoint_15(temp_v0, 2, 1.0f);

        func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_80800140_chmineentrygrille);
        sfx_playCommandList(arg0->position, D_80800180_chmineentrygrille); 
        return 1;
    default:
        return 0;
    }
}

void func_808000C4_chmineentrygrille(Actor *arg0) 
{
    if (_sujiggy_entrypoint_20(1) != 0)
    {
        flag_setValueTrue(FLAG_393_GGM_OPEN);
        actor_mark_delete(arg0);
        return;
    }
    //Check if the cheat is not active and something about cutscenes
    if ((cheat_isActive(0xB) != 0) && (_glcutDll_entrypoint_19(0x7B) == 0))
    {
        actor_mark_delete(arg0);
    }
}

ActorData* chmineentrygrille_entrypoint_0(void) {
    return &D_80800194_chmineentrygrille;
}
