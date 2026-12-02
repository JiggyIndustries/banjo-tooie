#include "ch/factory/linkgrill.h"
#include "ch/switch.h"

extern void _bsbtrot_entrypoint_10(PlayerState *);
extern void _chdoor_update(Actor *);
extern s32 _chdoor_eventHandler(Actor *, s32, s32);

void func_80800000_chfactorylinkgrill(Actor* arg0);
s32 func_8080006C_chfactorylinkgrill(Actor* arg0, s32 msg, s32 arg2);
void func_80800124_chfactorylinkgrill(Actor* arg0);
s32 func_80800150_chfactorylinkgrill(Actor* arg0, s32 msg, s32 arg2);
void func_808001B0_chfactorylinkgrill(Actor* arg0);

s16 D_80800200_chfactorylinkgrill[34] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 43, 1536, 2048, 34, 512, 640, 1536, 2048, 21, 0, 38, 25, 0, 7, 44, -20, 20, -20, 20,
    40, 20, 32, 24672, 24704, 10, -20, -50, -20, 20, 50, 20, 0
};
s16 D_80800244_chfactorylinkgrill[6] = {19, SFX_4A0_METAL_BREAK, 22, 28000, 0, 0};
ActorData D_80800250_chfactorylinkgrill = {
    MARKER_11C_GI_LINK_GRILL, PROP_3E8_GI_LINK_GRILL, ASSET_881_MODEL_GRILL_2, 1, NULL, NULL, func_80105834, actor_draw, 0, 0, 0.0f, 0, 0, {{16384,
    3072}}, NULL, func_80108ED0, 0, 0, func_80800000_chfactorylinkgrill, actor_new, {{-32760,
    11280}}, func_8080006C_chfactorylinkgrill, NULL
};
ActorData D_80800298_chfactorylinkgrill = {MARKER_343_SWITCH, PROP_3F1_GI_LINK_GRILL_SWITCH, ASSET_889_MODEL_GI_DOOR_SWITCH, 1, D_8011A220, _chswitch_update, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{16384, 2056}}, NULL, func_80108ED0, 0, 0,
    func_80800124_chfactorylinkgrill, actor_new, {{-32760, 11282}}, func_80800150_chfactorylinkgrill,
    NULL};
ActorData D_808002E0_chfactorylinkgrill = {MARKER_0AC_DOOR, PROP_3FA_GI_LINK_GRILL_DOOR, ASSET_887_MODEL_GI_DOOR, 1, D_8011A220, _chdoor_update, func_80105834, actor_draw,
    0x9C4, 0, 0.0f, 0, 0, {{16384, 3072}}, NULL, NULL, 0, 0, func_808001B0_chfactorylinkgrill,
    actor_new, {{-32760, 9234}}, _chdoor_eventHandler, NULL};

void func_80800000_chfactorylinkgrill(Actor* arg0)
{
    arg0->unk79_4 = _gccubesearch_entrypoint_10(PROP_3E8_GI_LINK_GRILL, arg0->unk6C_21);
    if (flag_getValue(arg0->unk79_4 + FLAG_1C0_GI_FLOOR_2_GRATE_1_BLOWN_OPEN)) {
        actor_mark_delete(arg0);
    }
}

s32 func_8080006C_chfactorylinkgrill(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            flag_setValueTrue(arg0->unk79_4 + FLAG_1C0_GI_FLOOR_2_GRATE_1_BLOWN_OPEN);
            _chskeletonexplode_entrypoint_7(arg0, arg0->position);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800244_chfactorylinkgrill);
            func_800BBCB8(arg0->position, arg0->position, 1.0f, 5, D_80800200_chfactorylinkgrill);
            return TRUE;

        case EVENT_0F_SKELETON_EXPLODE_CREATED:
            actor_mark_delete(arg0);
            return TRUE;
    }
    return FALSE;
}

ActorData* chfactorylinkgrill_entrypoint_0(void)
{
    return &D_80800250_chfactorylinkgrill;
}
void func_80800124_chfactorylinkgrill(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG_1D9_GI_FLOOR_2_DOOR_SWITCH_PRESSED);
    _chswitch_entrypoint_9(arg0);
}

s32 func_80800150_chfactorylinkgrill(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_07_ACTIVATE) {
        event_sendToActorsOfType(PROP_3FA_GI_LINK_GRILL_DOOR, EVENT_07_ACTIVATE, 0);
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}

ActorData* chfactorylinkgrill_entrypoint_1(void)
{
    return &D_80800298_chfactorylinkgrill;
}

void func_808001B0_chfactorylinkgrill(Actor* arg0)
{
    _chdoormake_entrypoint_0(arg0, -90.0f, 0, FLAG_1D9_GI_FLOOR_2_DOOR_SWITCH_PRESSED);
    _chdoormake_entrypoint_5(arg0, 1.5f);
    _chdoormake_entrypoint_8(arg0, 2);
}

ActorData* chfactorylinkgrill_entrypoint_2(void)
{
    return &D_808002E0_chfactorylinkgrill;
}
