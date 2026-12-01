#include "ch/bigfoot.h"
#include "core2/actorrespawn.h"

extern void func_80105834(Actor *);
extern void _sucoaster_entrypoint_1(Actor *);
extern CallbackTable *_sucoasterhit_entrypoint_0(void);

void func_8080000C_chbigfoot(Actor* arg0);

ActorAnimation D_80800030_chbigfoot[19] = {
    {0.0f, 0, 0},
    {8.91f, ASSET_381_ANIM_BIGFOOT_IDLE, 1},
    {8.91f, ASSET_381_ANIM_BIGFOOT_IDLE, 1},
    {1.83f, ASSET_383_ANIM_BIGFOOT_WALK, 1},
    {1.0f, ASSET_384_ANIM_BIGFOOT_RUN, 1},
    {1.83f, ASSET_383_ANIM_BIGFOOT_WALK, 1},
    {1.83f, ASSET_383_ANIM_BIGFOOT_WALK, 1},
    {1.21f, ASSET_382_ANIM_BIGFOOT_ALERT, 2},
    {1.0f, ASSET_384_ANIM_BIGFOOT_RUN, 1},
    {0.9f, ASSET_386_ANIM_BIGFOOT_ATTACK, 2},
    {1.0f, ASSET_384_ANIM_BIGFOOT_RUN, 1},
    {0.8f, ASSET_385_ANIM_BIGFOOT_OW, 2},
    {1.25f, ASSET_387_ANIM_BIGFOOT_DIE, 2},
    {1.25f, ASSET_387_ANIM_BIGFOOT_DIE, 132},
    {8.91f, ASSET_381_ANIM_BIGFOOT_IDLE, 1},
    {1.83f, ASSET_383_ANIM_BIGFOOT_WALK, 32},
    {0.0f, 0, 0},
    {8.91f, ASSET_381_ANIM_BIGFOOT_IDLE, 1},
    {1.0f, ASSET_384_ANIM_BIGFOOT_RUN, 1},
};
ActorData D_808000C8_chbigfoot = {MARKER_0AA_BIGFOOT, PROP_3E5_BIGFOOT, ASSET_81C_MODEL_BIGFOOT, 1, D_80800030_chbigfoot, _sucoaster_update, func_80105834,
    _sucoaster_entrypoint_20, 0xBB8, 0, 1.5f, 0, 0, {{17157, 801}}, _sucoaster_entrypoint_1,
    _sucoasterhit_entrypoint_0, 0, 0, func_8080000C_chbigfoot, actor_new, {{-31694,
    20509}}, _sucoaster_eventHandler, D_80124550};

ActorData* chbigfoot_entrypoint_0(void)
{
    return &D_808000C8_chbigfoot;
}

void func_8080000C_chbigfoot(Actor* arg0)
{
    _sucoaster_entrypoint_0(arg0, 0);
}
