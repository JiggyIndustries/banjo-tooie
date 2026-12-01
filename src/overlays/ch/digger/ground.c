#include "ch/digger/ground.h"
#include "core2/actorrespawn.h"

void func_808000C4_chdiggerground(Actor* arg0);
void func_80800214_chdiggerground(Actor* arg0);

extern void _sucoaster_entrypoint_1(Actor *);
extern CallbackTable *_sucoasterhit_entrypoint_0(void);

void func_8080000C_chdiggerground(Actor* arg0);
void func_808001C8_chdiggerground(Actor* arg0, GraphicsBuffers* arg1);
void func_80800070_chdiggerground(Actor* arg0);
s32 func_80800168_chdiggerground(Actor* arg0, s32 msg, s32 arg2);

ActorAnimation D_80800370_chdiggerground[19] = {
    {0.0f, 0, 0},
    {5.5f, ASSET_1E7_ANIM_DIGGER_GROUND_IDLE, 1},
    {5.5f, ASSET_1E7_ANIM_DIGGER_GROUND_IDLE, 1},
    {1.5f, ASSET_1E6_ANIM_DIGGER_GROUND_WALK, 1},
    {1.0f, ASSET_1E8_ANIM_DIGGER_GROUND_RUN, 1},
    {1.5f, ASSET_1E6_ANIM_DIGGER_GROUND_WALK, 1},
    {1.5f, ASSET_1E6_ANIM_DIGGER_GROUND_WALK, 1},
    {1.0f, ASSET_1E9_ANIM_DIGGER_GROUND_ALERT, 2},
    {1.0f, ASSET_1E8_ANIM_DIGGER_GROUND_RUN, 1},
    {1.0f, ASSET_3DF_ANIM_DIGGER_GROUND_ATTACK, 2},
    {1.0f, ASSET_1E8_ANIM_DIGGER_GROUND_RUN, 1},
    {0.5f, ASSET_3E0_ANIM_DIGGER_GROUND_OW, 2},
    {1.1f, ASSET_1EA_ANIM_DIGGER_GROUND_DIE_SHARED, 2},
    {1.1f, ASSET_1EA_ANIM_DIGGER_GROUND_DIE_SHARED, 132},
    {5.5f, ASSET_1E7_ANIM_DIGGER_GROUND_IDLE, 1},
    {1.5f, ASSET_1E6_ANIM_DIGGER_GROUND_WALK, 32},
    {0.0f, 0, 0},
    {5.5f, ASSET_1E7_ANIM_DIGGER_GROUND_IDLE, 1},
    {1.0f, ASSET_1E8_ANIM_DIGGER_GROUND_RUN, 1},
};
ActorData D_80800408_chdiggerground = {MARKER_1A2_DIGGER_GROUND, PROP_131_DIGGER_GROUND, ASSET_671_MODEL_DIGGER_GROUND, 4, D_80800370_chdiggerground, func_8080000C_chdiggerground, func_80105834,
    func_808001C8_chdiggerground, 0xBB8, 0, 1.0f, 0, 0, {{17157, 800}}, _sucoaster_entrypoint_1,
    _sucoasterhit_entrypoint_0, 0, 0, func_80800070_chdiggerground, actor_new,
    {{-31694, 20511}}, func_80800168_chdiggerground, D_80124550};
s16 D_80800450_chdiggerground[24] = {
    29, ASSET_9E8_SPRITE_DARK_GREEN_SPARKLE, 43, 153, 204, 34, 76, 102, 25, 38, 21, 0, 128, 39, -100, -100, 100, 100, 45, 225, 300,
    282, 0, 0
};

ActorData* chdiggerground_entrypoint_0(void)
{
    return &D_80800408_chdiggerground;
}

void func_8080000C_chdiggerground(Actor* arg0)
{
    if (arg0->unk64_20) {
        if (actor_getAdditionalMem(arg0, 0) == NULL) {
            func_808000C4_chdiggerground(arg0);
            event_sendToActor(arg0, EVENT_95_ACTOR_SPAWNED, 0);
        }
        _sucoaster_update(arg0);
    }
}

void func_80800070_chdiggerground(Actor* arg0)
{
    if (arg0->unk6C_21) {
        func_80101FDC(arg0, 1);
        func_808000C4_chdiggerground(arg0);
        arg0->unk64_20 = 1;
    }
    func_8010A3E8(arg0, 0.75f);
}

void func_808000C4_chdiggerground(Actor* arg0)
{
    _subaddieDll_entrypoint_1(arg0);
    if (_sucoaster_entrypoint_0(arg0, 0)) {
        _sucoaster_entrypoint_10(arg0, rand_percentChance(0.65f) ? 3 : 2);
        if (!arg0->unk6C_21) {
            arg0->unk6C_0 = time_secondsToFrames(1.5f);
        }
        arg0->unk64_24 = 1;
        actor_enableCollision(arg0);
    }
}

s32 func_80800168_chdiggerground(Actor* arg0, s32 msg, s32 arg2)
{
    if (actor_getAdditionalMem(arg0, 0) == NULL) {
        return FALSE;
    }
    if (msg == EVENT_B6_STOMP) {
        func_80800214_chdiggerground(arg0);
    }
    return _sucoaster_eventHandler(arg0, msg, arg2);
}

void func_808001C8_chdiggerground(Actor* arg0, GraphicsBuffers* arg1)
{
    if (actor_getAdditionalMem(arg0, 0) == NULL) {
        actor_draw(arg0, arg1);
    } else {
        _sucoaster_entrypoint_20(arg0, arg1);
    }
}

void func_80800214_chdiggerground(Actor* arg0)
{
    s32 i;
    f32 pos[3];
    f32 center[3];
    f32 target[3];
    Emitter *particles;

    ml_vec3f_copy(center, arg0->position);
    ml_translateAngleDist(center, arg0->rotation[1], arg0->scale * 80.0f);
    ml_vec3f_copy(target, center);
    target[1] -= 10.0f;
    particles = func_800B53A4(8);
    for (i = 0; i < 8; i++) {
        ml_vec3f_getVecFromYaw(pos, i * 45.0f, 20.0f);
        ml_vec3f_add(pos, center);
        func_800BABB8(particles, pos, target, 1.0f, D_80800450_chdiggerground);
    }
}
