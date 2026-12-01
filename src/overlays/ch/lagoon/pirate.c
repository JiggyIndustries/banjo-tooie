#include "ch/lagoon/pirate.h"
#include "core2/actorrespawn.h"

extern void _sucoaster_entrypoint_1(Actor *);
extern CallbackTable *_sucoasterhit_entrypoint_0(void);

void func_8080000C_chlagoonpirate(Actor* arg0);

ActorAnimation D_80800060_chlagoonpirate[19] = {
    {0.0f, 0, 0},
    {3.3f, ASSET_350_ANIM_PIRATE_IDLE, 1},
    {3.3f, ASSET_350_ANIM_PIRATE_IDLE, 1},
    {1.2f, ASSET_339_ANIM_PIRATE_WALK, 1},
    {0.6f, ASSET_33A_ANIM_PIRATE_RUN, 1},
    {1.2f, ASSET_339_ANIM_PIRATE_WALK, 1},
    {1.2f, ASSET_339_ANIM_PIRATE_WALK, 1},
    {1.2f, ASSET_33B_ANIM_PIRATE_ALERT, 2},
    {0.6f, ASSET_33A_ANIM_PIRATE_RUN, 1},
    {0.8f, ASSET_33C_ANIM_PIRATE_ATTACK, 2},
    {0.6f, ASSET_33A_ANIM_PIRATE_RUN, 1},
    {0.4f, ASSET_34F_ANIM_PIRATE_OW, 2},
    {1.8f, ASSET_33D_ANIM_PIRATE_DIE, 2},
    {1.8f, ASSET_33D_ANIM_PIRATE_DIE, 132},
    {3.3f, ASSET_350_ANIM_PIRATE_IDLE, 1},
    {1.2f, ASSET_339_ANIM_PIRATE_WALK, 32},
    {0.0f, 0, 0},
    {3.3f, ASSET_350_ANIM_PIRATE_IDLE, 1},
    {0.6f, ASSET_33A_ANIM_PIRATE_RUN, 1},
};
ActorData D_808000F8_chlagoonpirate = {MARKER_32B_JRL_PIRATE, PROP_3C9_JRL_PIRATE, ASSET_7FE_MODEL_PIRATE, 1, D_80800060_chlagoonpirate, _sucoaster_update, func_80105834,
    _sucoaster_entrypoint_20, 0xBB8, 0, 0.8f, 0, 0, {{17157, 809}}, _sucoaster_entrypoint_1,
    _sucoasterhit_entrypoint_0, 0, 0, func_8080000C_chlagoonpirate, actor_new,
    {{-31694, 20509}}, _sucoaster_eventHandler, D_80124550};

ActorData* chlagoonpirate_entrypoint_0(void)
{
    return &D_808000F8_chlagoonpirate;
}

void func_8080000C_chlagoonpirate(Actor* arg0)
{
    _sucoaster_entrypoint_0(arg0, 0);
    func_80102FDC(arg0, arg0->scale * 1.5f);
    func_8010A3E8(arg0, 0.8f);
}
