#include "ch/factory/goblin.h"
#include "core2/actorrespawn.h"

void func_8080007C_chfactorygoblin(Actor* arg0);

extern void _sucoaster_entrypoint_1(Actor *);
extern CallbackTable *_sucoasterhit_entrypoint_0(void);

void func_8080000C_chfactorygoblin(Actor* arg0);
s32 chfactorygoblin_eventHandler(Actor* arg0, s32 msg, s32 arg2);

ActorAnimation D_80800200_chfactorygoblin[19] = {
    {0.0f, 0, 0},
    {3.5f, ASSET_34E_ANIM_GI_GOBLIN_IDLE, 1},
    {3.5f, ASSET_34E_ANIM_GI_GOBLIN_IDLE, 1},
    {1.3f, ASSET_348_ANIM_GI_GOBLIN_WALK, 1},
    {0.8f, ASSET_349_ANIM_GI_GOBLIN_RUN, 1},
    {1.3f, ASSET_348_ANIM_GI_GOBLIN_WALK, 1},
    {1.3f, ASSET_348_ANIM_GI_GOBLIN_WALK, 1},
    {1.0f, ASSET_34A_ANIM_GI_GOBLIN_ALERT, 2},
    {0.8f, ASSET_349_ANIM_GI_GOBLIN_RUN, 1},
    {1.0f, ASSET_34B_ANIM_GI_GOBLIN_ATTACK, 2},
    {0.8f, ASSET_349_ANIM_GI_GOBLIN_RUN, 1},
    {0.4f, ASSET_34D_ANIM_GI_GOBLIN_OW, 2},
    {1.5f, ASSET_34C_ANIM_GI_GOBLIN_DIE, 2},
    {1.5f, ASSET_34C_ANIM_GI_GOBLIN_DIE, 132},
    {3.5f, ASSET_34E_ANIM_GI_GOBLIN_IDLE, 1},
    {3.5f, ASSET_34E_ANIM_GI_GOBLIN_IDLE, 32},
    {0.0f, 0, 0},
    {3.5f, ASSET_34E_ANIM_GI_GOBLIN_IDLE, 1},
    {0.8f, ASSET_349_ANIM_GI_GOBLIN_RUN, 1},
};
ActorData D_80800298_chfactorygoblin = {MARKER_326_GI_GOBLIN, PROP_3C3_GI_GOBLIN, ASSET_7FF_MODEL_GOBLIN, 1, D_80800200_chfactorygoblin, _sucoaster_update, func_80105834,
    _sucoaster_entrypoint_20, 0xBB8, 0, 1.6f, 0, 0, {{17157, 809}}, _sucoaster_entrypoint_1,
    _sucoasterhit_entrypoint_0, 0, 0, func_8080000C_chfactorygoblin, actor_new,
    {{-31694, 20509}}, chfactorygoblin_eventHandler, D_80124550};
s16 D_808002E0_chfactorygoblin[32] = {
    29, ASSET_9E2_SPRITE_GOLD_SPARKLE, 22, 770, 21, 0, 192, 43, 153, 204, 34, 76, 89, 38, 51, 45, 450, 550, 11, 20, 30, 10,
    0, 27, -800, -600, 282, 0, 0, 0, 0, 0
};

ActorData* chfactorygoblin_entrypoint_0(void)
{
    return &D_80800298_chfactorygoblin;
}

void func_8080000C_chfactorygoblin(Actor* arg0)
{
    _sucoaster_entrypoint_0(arg0, 0);
    func_8010A3E8(arg0, 0.75f);
}

// func_8080003C_chfactorygoblin
s32 chfactorygoblin_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == EVENT_B6_STOMP) {
        func_8080007C_chfactorygoblin(arg0);
    }
    return _sucoaster_eventHandler(arg0, msg, arg2);
}

void func_8080007C_chfactorygoblin(Actor* arg0)
{
    f32 center[3];
    f32 target[3];
    f32 pos[3];
    s32 count;
    s32 i;
    Emitter *temp;

    count = rand_iBounded(6, 8);
    ml_vec3f_copy(center, arg0->position);
    ml_translateAngleDist(center, arg0->rotation[1], arg0->scale * 200.0f);
    ml_vec3f_copy(target, center);
    target[1] -= 5.0f;
    temp = func_800B53A4(count);
    for (i = 0; i < count; i++) {
        ml_vec3f_getVecFromYaw(pos, i * (360.0f / count), 20.0f);
        ml_vec3f_add(pos, center);
        func_800BABB8(temp, pos, target, arg0->scale * 0.5f, D_808002E0_chfactorygoblin);
    }
}
