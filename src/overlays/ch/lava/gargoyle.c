#include "common.h"
#include "core1/trig.h"
#include "core2/time.h"
#include "core2/anim/boneoverride.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/actorlist.h"
#include "core2/rand.h"
#include "ch/light/fader.h"
#include "ch/skeletonexplode.h"
#include "core1/init.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particle.h"
#include "core2/sfx/source.h"
#include "core2/vtx/gclights.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actoranim.h"
#include "core2/actormodel.h"
#include "core2/actorfloor.h"
#include "core2/actorrespawn.h"
#include "core2/actorspawn.h"
#include "core2/actorplayer.h"
#include "su/baddieaudioloop.h"
#include "su/baddiejoy.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
} LavaGargoyleData;

#define LAVAGARGOYLE_DATA(a) ((LavaGargoyleData *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 unk0[3];
} LavaGargoyleData2;

#define LAVAGARGOYLE2_DATA(a) ((LavaGargoyleData2 *) (a)->actorData)

extern void _chlavagargoyle_entrypoint_1(Emitter *, f32 *);
extern void func_8010D12C(s32, f32 *, f32, s32);
extern CollisionTri *func_800BF340(f32 *, f32 *, f32 *, s32, f32);
void func_80800B8C_chlavagargoyle(Actor *actor, f32 *pos, f32 *target);
s32 func_8080064C_chlavagargoyle(Actor *actor);
void func_8080099C_chlavagargoyle(Actor *actor, f32 *pos);

void func_80800054_chlavagargoyle(Actor *actor);
void func_80800000_chlavagargoyle(Actor *actor);
s32 func_80800394_chlavagargoyle(Actor *actor, s32 msg, s32 arg);
void func_808006EC_chlavagargoyle(Actor *actor);
s32 func_80800A2C_chlavagargoyle(Actor *actor, s32 msg, s32 arg);

ActorAnimation D_80800CF0_chlavagargoyle[5] = {{0.0f, 0, 0}, {1.0f, ASSET_434_ANIM_HFP_GARGOYLE_ATTACK, 68}, {1.0f, ASSET_434_ANIM_HFP_GARGOYLE_ATTACK, 10}, {1.0f, ASSET_434_ANIM_HFP_GARGOYLE_ATTACK, 68}, {1.0f, ASSET_434_ANIM_HFP_GARGOYLE_ATTACK, 68}};
Unk80107388Entry D_80800D18_chlavagargoyle[5] = {{2, 0}, {3, 0}, {3, 3}, {4, 0}, {1, 0}};
s16 D_80800D2C_chlavagargoyle[8] = {19, SFX_3F1_RUBBING, 22, 25000, 10, 256, 0, 0};
s16 D_80800D3C_chlavagargoyle[32] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 43, 256, 640, 22, 4096, 34, 384, 512, 1152, 1536, 21, 0, 38, 25, 0, 7, 45, 50, 100,
    32, -30841, -30816, 10, -100, 25, -100, 100, 75, 100, 0
};
ActorData D_80800D7C_chlavagargoyle = {
    MARKER_10D_GARGOYLE, PROP_401_GARGOYLE, ASSET_900_MODEL_GARGOYLE, 1, D_80800CF0_chlavagargoyle, func_80800054_chlavagargoyle, func_80105834,
    actor_draw, 0x1F40, 0, 0.0f, 0, 0, {{128, 544}}, NULL, func_80108ED0, 0, 0,
    func_80800000_chlavagargoyle, actor_new, {{-32734, 17425}}, func_80800394_chlavagargoyle,
    D_80800D18_chlavagargoyle
};
s16 D_80800DC4_chlavagargoyle[6] = {19, SFX_483_FIRE_CRACKING, 10, 256, 0, 0};
s16 D_80800DD0_chlavagargoyle[28] = {
    29, ASSET_9CE_SPRITE_FIRE, 22, 4608, 50, 2, 21, 0, 153, 34, 409, 512, 307, 409, 43, 166, 166, 27, 300, 300, 24,
    0, 0, 6400, 6400, 23, 128, 0
};
s16 D_80800E08_chlavagargoyle[30] = {
    29, ASSET_9CA_SPRITE_SMOKE_3, 22, 4096, 50, 2, 21, 25, 243, 34, 128, 256, 0, 0, 43, 256, 256, 27, 500, 500, 24, 0,
    11, 3840, 3840, 31, -24416, -24576, 0, 0
};

void func_80800000_chlavagargoyle(Actor *actor)
{
    actor->unk64_24 = 1;
    actor->unk58 = rand_fBounded(5.0f, 8.0f);
    func_80105010(actor);
    actor->unk54 = actor->rotation[1];
}

void func_80800054_chlavagargoyle(Actor *actor)
{
    Unkfunc_800E0960_1 *head_bone;
    f32 anim_progress;
    f32 player_pos[3];
    func_8010C908(actor, actor->position);
    if (!actor->unk78_2) {
        switch (actor->unk70_10) {
            case 1:
                if (actor->unk64_29) {
                    if (func_8080064C_chlavagargoyle(actor) &&
                        _subaddiejoy_entrypoint_6(actor, 1)) {
                        func_80102424(actor, 2);
                    }
                } else if (timer_reachedZero_dupe(&actor->unk58) &&
                           func_8080064C_chlavagargoyle(actor)) {
                    func_80102424(actor, 2);
                }
                break;
            case 2:
                anim_progress = func_80101F24(actor);
                if (func_80101DDC(actor)) {
                    if (actor->unk64_29) {
                        actor->unk58 = 4.0f;
                    } else {
                        actor->unk58 = rand_fBounded(5.0f, 8.0f);
                    }
                    func_80102424(actor, 1);
                    _subaddieaudioloop_entrypoint_2(actor);
                } else if (anim_progress <= 0.35f) {
                    _subaddieaudioloop_entrypoint_5(actor, actor->position, 1, 2500,
                                                    D_80800D2C_chlavagargoyle);
                    _subaddieaudioloop_entrypoint_0(
                        actor, ml_map_f(anim_progress, 0.0f, 0.35f, 0.8f, 0.9f));
                } else if (anim_progress >= 0.65f) {
                    _subaddieaudioloop_entrypoint_5(actor, actor->position, 1, 2500,
                                                    D_80800D2C_chlavagargoyle);
                    _subaddieaudioloop_entrypoint_0(
                        actor, ml_map_f(anim_progress, 0.65f, 1.0f, 0.9f, 0.8f));
                } else {
                    _subaddieaudioloop_entrypoint_2(actor);
                }
                if (func_80101E14(actor, 0.18f) && func_8080064C_chlavagargoyle(actor)) {
                    actor_queueSpawnCall(actor, 0);
                    sfx_playFadeShorthand(0xA63B5800 + SFX_5D1_UNKNOWN, actor->position, 0xFA000FA);
                }
            case 3:
                break;
        }
    }
    head_bone = func_8010262C(actor->unk0, 2);
    // Turn the head bone toward the player.
    if (head_bone) {
        character_getCoords(character_getActiveIndex(), player_pos);
        actor->unk54 =
            ml_absNormalizeAngle_f(func_800F1DF4(actor->position, player_pos) - actor->rotation[1]);
        actor->unk54 = ml_normalizeAngle_f(
            ml_clamp_f(actor->unk54, ml_absNormalizeAngle_f(-75.0f), ml_absNormalizeAngle_f(75.0f)));
        actor->unk50 = func_800F1FF0(actor->unk50, actor->unk54, 0.5f, 1.0f, 7.0f);
        func_800E0AFC(head_bone, 0x12, -1.0f, 0.0f, actor->unk50, 0.0f);
    }
}

s32 func_80800394_chlavagargoyle(Actor *actor, s32 msg, s32 arg)
{
    Actor *fireball;
    f32 dir[2];
    f32 player_pos[3];
    f32 *fireball_pos;
    f32 offset[3];
    f32 push[3];
    f32 len;

    switch (msg) {
        // Fire: spawn the fireball (actor 0x402) aimed at the player.
        case EVENT_3D_SPAWN_QUEUE_CALL:
            fireball = func_80108528(PROP_402_GARGOYLE_FIREBALL, actor->position, 0, &actor);
            character_getCoords(character_getActiveIndex(), player_pos);
            fireball_pos = fireball->position;
            fireball->unk58 = ml_vec3f_distance(fireball_pos, player_pos) / 1100.0f;
            func_8010D12C(character_getActiveIndex(), player_pos, fireball->unk58, 0);
            len = ml_vec3f_distance(fireball_pos, player_pos);
            fireball->unk58 = len / 1100.0f;
            LAVAGARGOYLE_DATA(fireball)->unk1C =
                ml_map_f(len, 300.0f, 3000.0f, 100.0f, 600.0f);
            func_800F18FC(fireball_pos, player_pos, dir);
            func_800EEBF0(LAVAGARGOYLE_DATA(fireball)->unk10, dir, 1100.0f);
            return 1;
        // Hit by egg: gargoyle is destroyed via skeletonexplode.
        case EVENT_40_ACTOR_KILLED:
            ml_vec3f_getVecFromYaw(offset, actor->rotation[1] - 180.0f, 400.0f);
            ml_vec3f_add(offset, actor->position);
            _chskeletonexplode_entrypoint_6(actor, offset, 0x902, actor->unk0->unk16);
            func_80107070(actor, 2);
            func_80102424(actor, 3);
            return 1;
        case EVENT_01_EVIL_SPIRIT_POSSESS:
            actor->unk58 = 4.0f;
            func_80102424(actor, 1);
            return 1;
        case EVENT_02_EVIL_SPIRIT_RELEASE:
            func_80102424(actor, 1);
            return 1;
        case EVENT_97_EVIL_SPIRIT_ATTACH_POINT:
            len = func_80103EAC(actor);
            ml_vec3f_getVecFromYaw(push, actor->rotation[1], len);
            push[1] += 2.0f * len;
            event_setVec3(push);
            return 1;
        case EVENT_0F_SKELETON_EXPLODE_CREATED:
            _chskeletonexplode_entrypoint_4(actorList_getFromMarker(event_getPointer()), 2);
            func_800BBCB8(actor->position, LAVAGARGOYLE2_DATA(actor)->unk0, 1.0f, 2,
                          D_80800D3C_chlavagargoyle);
            sfx_playFadeShorthand(0x7FFB5800 + SFX_413_EXPLOSION_1, actor->position, 0x04B000FA);
            sfx_playFadeShorthand(0x7FFB5800 + SFX_417_HITTING_AN_ENEMY_3, actor->position, 0x04B000FA);
            return 1;
        default:
            return 0;
    }
}

// Returns nonzero when the player is in firing range.
s32 func_8080064C_chlavagargoyle(Actor *actor)
{
    f32 range;

    range = (f32) func_8010C710(actor);

    if (func_8010CD88(actor, 45.0f, 75.0f) == 0) {
        return 0;
    }

    if (range >= 9000000.0f || range < 90000.0f) {
        return 0;
    }

    return func_800F6478(character_getActiveIndex());
}

ActorData* chlavagargoyle_entrypoint_0(void)
{
    return &D_80800D7C_chlavagargoyle;
}
void func_808006EC_chlavagargoyle(Actor *actor)
{
    s32 dist;
    f32 prev_pos[3];
    f32 hit_normal[3];

    dist = func_8010C754(actor);

    if (timer_reachedValueInc(&LAVAGARGOYLE_DATA(actor)->unkC, 3.0f)) {
        func_80800B8C_chlavagargoyle(actor, actor->position, actor->position);
        return;
    }

    ml_vec3f_copy(prev_pos, actor->position);

    if (LAVAGARGOYLE_DATA(actor)->unkC <= actor->unk58) {
        ml_vec3f_translate_scale(LAVAGARGOYLE_DATA(actor)->unk0, LAVAGARGOYLE_DATA(actor)->unk10, time_getDelta());
        ml_vec3f_assign_value(actor->position, LAVAGARGOYLE_DATA(actor)->unk0[0],
                              LAVAGARGOYLE_DATA(actor)->unk0[1] +
                                  LAVAGARGOYLE_DATA(actor)->unk1C *
                                      ml_sin_deg(ml_map_f(LAVAGARGOYLE_DATA(actor)->unkC, 0.0f,
                                                             actor->unk58, 0.0f, 180.0f)),
                              LAVAGARGOYLE_DATA(actor)->unk0[2]);
    } else {
        LAVAGARGOYLE_DATA(actor)->unk10[1] += -2000.0f * time_getDelta();
        ml_vec3f_translate_scale(actor->position, LAVAGARGOYLE_DATA(actor)->unk10, time_getDelta());
    }
    func_8080099C_chlavagargoyle(actor, actor->position);
    _subaddieaudioloop_entrypoint_4(actor, actor->position, dist < 1000,
                                    D_80800DC4_chlavagargoyle);
    _subaddieaudioloop_entrypoint_0(actor, ml_map_f((f32) dist, 1000.0f, 0.0f, 0.8f, 1.1f));
    if (globalTimer_getTimeMasked(1)) {
        func_800BBCB8(actor->position, NULL, actor->scale, 1, D_80800DD0_chlavagargoyle);
        func_800BBCB8(actor->position, NULL, actor->scale, 1, D_80800E08_chlavagargoyle);
    }
    if (func_800BF340(prev_pos, actor->position, hit_normal, 0x20020, func_80103EAC(actor))) {
        ml_vec3f_assign_value(LAVAGARGOYLE_DATA(actor)->unk0, actor->position[0], actor->position[1] + 50.0f,
                              actor->position[2]);
        light_setPosition(actor->unk14, LAVAGARGOYLE_DATA(actor)->unk0);
        ml_getdiff_vec3f(LAVAGARGOYLE_DATA(actor)->unk0, actor->position, prev_pos);
        func_800EFDE8(LAVAGARGOYLE_DATA(actor)->unk0, LAVAGARGOYLE_DATA(actor)->unk0, hit_normal);
        ml_getdiff_vec3f(LAVAGARGOYLE_DATA(actor)->unk0, actor->position, LAVAGARGOYLE_DATA(actor)->unk0);
        func_80800B8C_chlavagargoyle(actor, actor->position,
                                     LAVAGARGOYLE_DATA(actor)->unk0);
    }
    actor->rotation[1] += actor->unk54 * time_getDelta();
    actor->rotation[0] += actor->unk50 * time_getDelta();
}

void func_8080099C_chlavagargoyle(Actor *actor, f32 *pos)
{
    s32 flicker;
    s32 color[3] = {0xFF, 0x78, 0x32};
    flicker = rand_iBounded(0, 10);
    light_setPosition(actor->unk14, pos);
    color[0] -= flicker;
    color[1] -= flicker;
    light_setColors(actor->unk14, color);
}

s16 D_80800E50_chlavagargoyle[36] = {
    29, ASSET_890_MODEL_HFP_GARGOYLE_FIREBALL, 7, 2, 4, 128, 22, 5510, 43, 512, 640, 45, 250, 500, 27, -1000, -800, 35, 115, 39,
    -400, -400, 400, 400, 21, 0, 204, 14, 1, 10, 49, -10, 0, 51, 1, 0
};
s16 D_80800E98_chlavagargoyle[32] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 43, 512, 640, 22, 4096, 34, 128, 256, 1152, 1536, 21, 89, 89, 25, 0, 7, 44, -100, 100,
    -100, 100, 200, 100, 32, -28291, 25770, 14, 1, 10, 0
};
s16 D_80800ED8_chlavagargoyle[36] = {
    29, ASSET_9CE_SPRITE_FIRE, 22, 4608, 50, 2, 21, 76, 230, 34, 102, 102, 25, 25, 43, 192, 192, 27, 400, 400, 24, 0,
    0, 3840, 3840, 23, 128, 44, 0, 100, 0, 0, 200, 0, 0, 0
};
ActorData D_80800F20_chlavagargoyle = {MARKER_10A_GARGOYLE_FIREBALL, PROP_402_GARGOYLE_FIREBALL, ASSET_890_MODEL_HFP_GARGOYLE_FIREBALL, 1, NULL, func_808006EC_chlavagargoyle, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, func_80108ED0, 0, 0, NULL, actor_new, {{0,
    0}}, func_80800A2C_chlavagargoyle, NULL};

s32 func_80800A2C_chlavagargoyle(Actor *actor, s32 msg, s32 arg)
{
    f32 light_size[2];
    f32 *pos;

    switch (msg) {
        case EVENT_3E_ACTOR_TOUCHED:
            pos = LAVAGARGOYLE_DATA(actor)->unk0;
            character_getCoords(character_getActiveIndex(), pos);
            func_80800B8C_chlavagargoyle(actor, actor->position, pos);
            return 1;
        case EVENT_40_ACTOR_KILLED:
            func_80800B8C_chlavagargoyle(actor, actor->position, LAVAGARGOYLE_DATA(actor)->unk0);
            return 1;
        case EVENT_95_ACTOR_SPAWNED:
            actor->scale = 0.5f;
            actor->unk54 = rand_fBounded(180.0f, 360.0f);
            actor->unk50 = rand_fBounded(180.0f, 360.0f);
            pos = actor->position;
            ml_vec3f_copy(LAVAGARGOYLE_DATA(actor)->unk0, pos);
            LAVAGARGOYLE_DATA(actor)->unkC = 0.0f;
            light_size[0] = func_80103EAC(actor) * 10.0f;
            light_size[1] = func_80103EAC(actor) * 15.0f;
            actor->unk14 = light_createNew();
            func_800C8F64(actor->unk14, 3);
            func_800C8D4C(actor->unk14, light_size);
            func_800C8FE0(actor->unk14, 1);
            light_setPosition(actor->unk14, pos);
            return 1;
    }
    return 0;
}

void func_80800B8C_chlavagargoyle(Actor *actor, f32 *pos, f32 *target)
{
    Emitter *emitter;

    emitter = func_800B53A4(6);
    func_800BA544(emitter, _chlavagargoyle_entrypoint_1);
    func_800BABB8(emitter, pos, pos, actor->scale,
                  D_80800E50_chlavagargoyle);
    func_800BA22C(emitter, 6);
    func_800BBCB8(pos, pos, actor->scale, 2,
                  D_80800E98_chlavagargoyle);
    sfx_playFadeShorthand(0x7FFB5800 + SFX_413_EXPLOSION_1, actor->position, 0x04B000FA);
    sfx_playFadeShorthand(0x7FFB5800 + SFX_417_HITTING_AN_ENEMY_3, actor->position, 0x04B000FA);
    _subaddieaudioloop_entrypoint_2(actor);
    _chlightfader_entrypoint_1(actor->unk14, 1.5f, 5);
    actorMarker_mark_delete(actor->unk0);
}

void chlavagargoyle_entrypoint_1(Emitter *unk_0, f32 *pos)
{
    func_800BBCB8(pos, 0, 1.0f, 1, D_80800ED8_chlavagargoyle);
}

ActorData* chlavagargoyle_entrypoint_2(void)
{
    return &D_80800F20_chlavagargoyle;
}
