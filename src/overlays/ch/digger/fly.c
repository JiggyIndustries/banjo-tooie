#include "ch/digger/fly.h"
#include "core2/actorrespawn.h"

extern void _sucoasterfly_entrypoint_6(Actor *, GraphicsBuffers *);
extern void _sucoasterfly_entrypoint_2(Actor *);
extern CallbackTable *_sucoasterfly_entrypoint_0(void);
extern s32 _sucoasterfly_eventHandler(Actor *, s32, s32);

void func_80800018_chdiggerfly(Actor* arg0);

ActorAnimation D_80800070_chdiggerfly[17] = {
    {0.0f, 0, 0},
    {0.4f, ASSET_190_ANIM_GRUNTYDACTYL_FLY, 1},
    {0.4f, ASSET_190_ANIM_GRUNTYDACTYL_FLY, 1},
    {0.54f, ASSET_190_ANIM_GRUNTYDACTYL_FLY, 1},
    {0.4f, ASSET_190_ANIM_GRUNTYDACTYL_FLY, 1},
    {0.45f, ASSET_528_ANIM_GRUNTYDACTYL_ATTACK_ENTER, 2},
    {0.36f, ASSET_529_ANIM_GRUNTYDACTYL_ATTACK, 1},
    {0.4f, ASSET_190_ANIM_GRUNTYDACTYL_FLY, 1},
    {0.54f, ASSET_190_ANIM_GRUNTYDACTYL_FLY, 1},
    {0.54f, ASSET_190_ANIM_GRUNTYDACTYL_FLY, 1},
    {0.58f, ASSET_52A_ANIM_GRUNTYDACTYL_HIT, 2},
    {0.33f, ASSET_52B_ANIM_GRUNTYDACTYL_FALL_SHARED, 257},
    {0.38f, ASSET_52C_ANIM_GRUNTYDACTYL_DIE, 2},
    {0.38f, ASSET_52C_ANIM_GRUNTYDACTYL_DIE, 132},
    {0.54f, 0, 0},
    {0.54f, ASSET_190_ANIM_GRUNTYDACTYL_FLY, 1},
    {0.54f, ASSET_190_ANIM_GRUNTYDACTYL_FLY, 1},
};
ActorData D_808000F8_chdiggerfly = {MARKER_1A4_GRUNTYDACTYL_1, PROP_133_GRUNTYDACTYL_1, ASSET_65E_MODEL_GRUNTYDACTYL, 1, D_80800070_chdiggerfly, _sucoasterfly_entrypoint_3, func_80105834,
    _sucoasterfly_entrypoint_6, 0x9C4, 0, 2.0f, 0, 0, {{805, 809}}, _sucoasterfly_entrypoint_2,
    _sucoasterfly_entrypoint_0, 0, 0, func_80800018_chdiggerfly, actor_new, {{-32718,
    16413}}, _sucoasterfly_eventHandler, D_80124564};
ActorData D_80800140_chdiggerfly = {MARKER_1A5_GRUNTYDACTYL_2, PROP_134_GRUNTYDACTYL_2, ASSET_65E_MODEL_GRUNTYDACTYL, 1, D_80800070_chdiggerfly, _sucoasterfly_entrypoint_3, func_80105834,
    _sucoasterfly_entrypoint_6, 0x9C4, 0, 2.0f, 0, 0, {{805, 809}}, _sucoasterfly_entrypoint_2,
    _sucoasterfly_entrypoint_0, 0, 0, func_80800018_chdiggerfly, actor_new, {{-32750,
    16405}}, _sucoasterfly_eventHandler, D_80124564};

ActorData* chdiggerfly_entrypoint_0(void)
{
    return &D_808000F8_chdiggerfly;
}
ActorData* chdiggerfly_entrypoint_1(void)
{
    return &D_80800140_chdiggerfly;
}

void func_80800018_chdiggerfly(Actor* arg0)
{
    _sucoasterfly_entrypoint_1(arg0, 0);
    func_80102FDC(arg0, arg0->scale * 0.75f);
    func_8010A3E8(arg0, 0.75f);
}
