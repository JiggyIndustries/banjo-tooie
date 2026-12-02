#include "ch/factory/entrydoors.h"

typedef struct {
    u8 pad0[0x1C];
    f32 unk1C;
} EntryDoorsData;

#define ENTRYDOORS_DATA(a) ((EntryDoorsData*)(a)->actorData)

void func_80800000_chfactoryentrydoors(Actor* arg0);
s32 func_808000CC_chfactoryentrydoors(Actor* arg0, s32 msg, s32 arg2);
void func_808001A0_chfactoryentrydoors(Actor* arg0);
void func_8080014C_chfactoryentrydoors(Actor* arg0);
s32 func_808001F0_chfactoryentrydoors(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808002B0_chfactoryentrydoors = {MARKER_0AC_DOOR, PROP_48B_GI_ENTRY_DOORS, ASSET_971_MODEL_IOH_GI_DOOR_ENTRANCE_1, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{0, 3072}}, NULL, NULL, 0, 0, func_80800000_chfactoryentrydoors,
    actor_new, {{-32768, 9218}}, func_808000CC_chfactoryentrydoors, NULL};
s16 D_808002F8_chfactoryentrydoors[76] = {
    1296, 29, ASSET_9DD_SPRITE_SMOKE_1, 43, 512, 768, 34, 384, 512, 1152, 1536, 21, 0, 38, 25, 0, 7, 45, 50, 100, 32,
    -22617, -22592, 10, -100, 25, -100, 100, 75, 100, 1306, 272, 29, ASSET_973_MODEL_NO_ENTRY_SIGN, 27, -800, -700, 46, 215,
    300, 800, 245, 330, 1000, 22, 2, 33, 230, 0, 0, 39, 300, 300, 300, 300, 37, 256, 256, 21, 0,
    230, 43, 2560, 2560, 4, 166, 7, 6, 3, SFX_417_HITTING_AN_ENEMY_3, 15000, 8, 230, 256, 282, 0
};
s16 D_80800390_chfactoryentrydoors[8] = {19, SFX_413_EXPLOSION_1, 10, 230, 22, 28000, 2, 0};
ActorData D_808003A0_chfactoryentrydoors = {MARKER_158_GENERIC, PROP_4DB_NO_ENTRY_SIGN, ASSET_973_MODEL_NO_ENTRY_SIGN, 1, NULL, func_808001A0_chfactoryentrydoors, func_80105834, actor_draw,
    0, 0, 0.0f, FLAG_397_GI_OPEN, 0, {{0, 0}}, NULL, NULL, 0, 0, func_8080014C_chfactoryentrydoors,
    actor_new, {{-32768, 11266}}, func_808001F0_chfactoryentrydoors, NULL};

void func_80800000_chfactoryentrydoors(Actor* arg0)
{
    f32 var_f0;
    s32 var_a3;

    if (_sujiggy_entrypoint_20(5)) {
        flag_setValueTrue(FLAG_397_GI_OPEN);
    }
    if (cheat_isActive(0xB) && !_glcutDll_entrypoint_19(0x7F)) {
        var_a3 = -1;
        func_80101FDC(arg0, 4);
    } else {
        var_a3 = FLAG_397_GI_OPEN;
    }
    if (arg0->unk74_7 == 0x33) {
        var_f0 = -75.0f;
    } else {
        var_f0 = 75.0f;
    }
    _chdoormake_entrypoint_0(arg0, var_f0, 0, var_a3);
    _chdoormake_entrypoint_8(arg0, 1);
    _chdoormake_entrypoint_5(arg0, 0.0f);
}

s32 func_808000CC_chfactoryentrydoors(Actor* arg0, s32 msg, s32 arg2)
{
    s32 id;

    if (msg == EVENT_95_ACTOR_SPAWNED) {
        id = (arg0->unk74_7 == 0x33) ? ASSET_971_MODEL_IOH_GI_DOOR_ENTRANCE_1 : ASSET_972_MODEL_IOH_GI_DOOR_ENTRANCE_2;
        func_80103140(arg0, (u16)id, arg0->unk0->unk16);
    }
    return _chdoor_eventHandler(arg0, msg, arg2);
}

ActorData* chfactoryentrydoors_entrypoint_0(void)
{
    return &D_808002B0_chfactoryentrydoors;
}
void func_8080014C_chfactoryentrydoors(Actor* arg0)
{
    if ((flag_getValue(FLAG_397_GI_OPEN) || cheat_isActive(0xB)) && !_glcutDll_entrypoint_19(0x7F)) {
        actor_mark_delete(arg0);
    }
}

void func_808001A0_chfactoryentrydoors(Actor* arg0)
{
    if (timer_reachedZero_dupe(&arg0->unk58)) {
        event_sendToActorsOfType(PROP_48B_GI_ENTRY_DOORS, EVENT_07_ACTIVATE, ENTRYDOORS_DATA(arg0)->unk1C);
        actor_mark_delete(arg0);
    }
}

s32 func_808001F0_chfactoryentrydoors(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_07_ACTIVATE) {
        func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_808002F8_chfactoryentrydoors);
        sfx_playCommandList(arg0->position, D_80800390_chfactoryentrydoors);
        arg0->unk64_16 = FALSE;
        arg0->unk58 = 2.0f;
        func_80103110(arg0, 1);
        ENTRYDOORS_DATA(arg0)->unk1C = arg2;
        return TRUE;
    }
    return FALSE;
}

ActorData* chfactoryentrydoors_entrypoint_1(void)
{
    return &D_808003A0_chfactoryentrydoors;
}
