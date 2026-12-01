#include "common.h"
#include "ch/newfreezy.h"
#include "core1/trig.h"
#include "core2/gc/bound.h"
#include "core2/hudtimer.h"
#include "core2/time.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/float_asm.h"
#include "core2/rand.h"
#include "core1/init.h"
#include "core2/particle/particle.h"
#include "core2/map/mapModel.h"
#include "core2/asset.h"
#include "core2/sprite/render.h"
#include "core2/viewport.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actorrotation.h"
#include "core2/actorrespawn.h"
#include "core2/actorcollision.h"
#include "core2/actormove.h"
#include "su/baddieDll.h"
#include "su/baddiefade.h"
#include "su/baddiefind.h"
#include "su/baddiejoy.h"
#include "su/baddieskeleton.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ u8 pad14[8];
    /* 0x1C */ f32 unk1C;
} FactoryToxiccloudData;

#define FACTORYTOXICCLOUD_DATA(a) ((FactoryToxiccloudData *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ u8 pad14[0x10];
} FactoryToxiccloudPuff;

typedef struct {
    /* 0x00 */ FactoryToxiccloudPuff unk0[9];
} FactoryToxiccloudMem;

// The route volume from func_800CC63C.
typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
} FactoryToxiccloudVolume;

typedef struct {
    f32 local_0[9][2];
} CloudOffsets301;

s32 func_80800BF8_chfactorytoxiccloud(Actor *actor, f32 *pos);
void func_80800FCC_chfactorytoxiccloud(Actor *actor, s32 force);
void func_80800A34_chfactorytoxiccloud(Actor *actor, FactoryToxiccloudPuff *particle);
void func_808010B8_chfactorytoxiccloud(Actor *actor);
s32 func_808012C4_chfactorytoxiccloud(Actor *actor);
s32 func_80801164_chfactorytoxiccloud(Actor *actor, s32 flags, s32 mask);
void func_80800AD8_chfactorytoxiccloud(Actor *param_0, f32 *out_pos);

void chfactorytoxiccloud_update(Actor *actor);
void func_80800C7C_chfactorytoxiccloud(Actor *actor, GraphicsBuffers *param_1);
void func_80800000_chfactorytoxiccloud(Actor *actor);
s32 chfactorytoxiccloud_eventHandler(Actor *actor, s32 msg, s32 param_2);

Unk80107388Entry D_80801420_chfactorytoxiccloud[5] = {{2, 0}, {6, 0}, {6, 0}, {0, 0}, {7, 0}};
FreezyConfig D_80801434_chfactorytoxiccloud[2] = {
    {3, 1.5f, 0, 1},
    {1, 1.2f, 2, 3},
};
ActorAnimation D_8080144C_chfactorytoxiccloud[8] = {
    {0.0f, 0, 0},
    {1.0f, ASSET_269_ANIM_GI_TOXIC_CLOUD_IDLE, 1},
    {2.0f, ASSET_269_ANIM_GI_TOXIC_CLOUD_IDLE, 1},
    {1.0f, ASSET_269_ANIM_GI_TOXIC_CLOUD_IDLE, 1},
    {1.0f, ASSET_269_ANIM_GI_TOXIC_CLOUD_IDLE, 1},
    {1.0f, ASSET_269_ANIM_GI_TOXIC_CLOUD_IDLE, 33},
    {1.0f, ASSET_269_ANIM_GI_TOXIC_CLOUD_IDLE, 1},
    {1.0f, ASSET_269_ANIM_GI_TOXIC_CLOUD_IDLE, 1},
};
s16 D_8080148C_chfactorytoxiccloud[34] = {
    29, ASSET_9D0_SPRITE_GI_TOXIC_CLOUD, 22, 8, 24, 0, 15, 0, 35, 14, 0, 50, 43, 192, 256, 34, 102, 128, 384, 512, 21, 115,
    153, 32, 2815, 828, 44, -50, -50, -50, 50, 0, 50, 0
};
CloudOffsets301 D_808014D0_chfactorytoxiccloud = {0.0f,   -9e+01f, 0.0f,    0.0f, 0.0f,   9e+01f,
                                                  45.0f,  -45.0f,  9e+01f,  0.0f, 45.0f,  45.0f,
                                                  -45.0f, -45.0f,  -9e+01f, 0.0f, -45.0f, 45.0f};
s16 D_80801518_chfactorytoxiccloud[34] = {
    29, ASSET_9D0_SPRITE_GI_TOXIC_CLOUD, 22, 8, 24, 0, 15, 0, 35, 14, 0, 50, 43, 245, 396, 34, 51, 192, 563, 640, 21, 89, 153,
    32, 2815, 848, 44, -100, 100, -100, 100, 200, 100, 0
};
f32 D_8080155C_chfactorytoxiccloud[3] = {0.0f, 100.0f, 0.0f};
ActorData D_80801568_chfactorytoxiccloud = {
    MARKER_116_GI_TOXIC_CLOUD, PROP_3FF_GI_TOXIC_CLOUD, ASSET_709_MODEL_GI_TOXIC_CLOUD, 2, D_8080144C_chfactorytoxiccloud, chfactorytoxiccloud_update,
    func_80105834, func_80800C7C_chfactorytoxiccloud, 0xFA0, 0, 0.0f, 0, 0, {{162, 609}}, NULL,
    func_80108ED0, 324, 0, func_80800000_chfactorytoxiccloud, actor_new, {{-32736, 21517}},
    chfactorytoxiccloud_eventHandler, D_80801420_chfactorytoxiccloud
};

// Init: fully visible if flagged, otherwise fade in from nothing; reset the nine puffs.
void func_80800000_chfactorytoxiccloud(Actor *actor)
{
    FactoryToxiccloudMem *mem;
    s32 i;

    mem = actor_getAdditionalMem(actor, 0);
    if (actor->unk7A_5) {
        actor->scale = 1.0f;
        _subaddiefade_entrypoint_1(actor, 255);
        FACTORYTOXICCLOUD_DATA(actor)->unkC = 600.0f;
    } else {
        func_80102424(actor, 1);
        actor->unk58 = 0.0f;
        _subaddiefade_entrypoint_1(actor, 0);
        actor->unk64_16 = 0;
        actor->scale = 0.0f;
        actor_disableCollision(actor);
    }
    actor->unk64_24 = 1;
    func_80800FCC_chfactorytoxiccloud(actor, 1);
    for (i = 0; i < 9; i++) {
        func_80800A34_chfactorytoxiccloud(actor, &mem->unk0[i]);
    }
}

// Returns 1 when the player is inside this cloud's zone and in range.
s32 func_808000F0_chfactorytoxiccloud(Actor *actor, f32 *pos)
{
    if (func_800CC338(pos, actor->unk70_25 - 1, actor->unk70_4 - 1) == -1) {
        return 0;
    }
    if (func_80800BF8_chfactorytoxiccloud(actor, pos) == 0) {
        return 0;
    }
    if (actor->unk70_10 == 5) {
        return 0;
    }
    if (actor->unk70_10 == 1) {
        return 0;
    }
    if (character_includedInTransformMask(character_getActiveIndex(), 0x1601) == 0) {
        return 0;
    }
    return 1;
}

// Update: fade in (state 1), drift in the zone (2), chase the player (3, 4).
// func_808001B8_chfactorytoxiccloud
void chfactorytoxiccloud_update(Actor *actor)
{
    extern s16 D_8080148C_chfactorytoxiccloud[34];

    f32 player_pos[3];
    f32 fade;
    s32 result;
    f32 angle;
    f32 steps;
    f32 delta[3];
    FactoryToxiccloudMem *mem;
    FactoryToxiccloudPuff *particle;
    s32 i;
    f32 dist;

    func_80800AD8_chfactorytoxiccloud(actor, player_pos);

    result = func_808000F0_chfactorytoxiccloud(actor, player_pos);
    if (result) {
        func_80102424(actor, 4);
    } else if (actor->unk64_19) {
        hudtimer_popWaterType();
        actor->unk64_19 = 0;
    }

    if (!actor->unk7A_2) {
        switch (actor->unk70_10) {
            case 1:
                if (timer_reachedValueInc(&actor->unk58, 0.3f)) {
                    _subaddiefade_entrypoint_1(actor, 0xFF);
                    actor->scale = 1.0f;

                    if (actor->unk64_29) {
                        func_80102424(actor, 3);
                    } else {
                        func_80102424(actor, 2);
                    }
                } else {
                    fade =
                        ml_map_f(actor->unk58, 0.0f, 0.3f, 0.0f, 1.0f);

                    _subaddiefade_entrypoint_1(actor, (u16) (u32) (255.0f * fade));

                    actor->scale = fade;
                    actor->unk64_16 = 1;

                    actor_enableCollision(actor);

                    actor->position[1] += 10.0f;
                }
                break;

            case 2:
                if (actor->unk64_29) {
                    func_808010B8_chfactorytoxiccloud(actor);
                } else {
                    FACTORYTOXICCLOUD_DATA(actor)->unkC = func_800F15F8(
                        FACTORYTOXICCLOUD_DATA(actor)->unkC, 150.0f, time_getDelta() * 200.0f);

                    func_80102BAC(actor, 0.5f, 0.05f, 5.0f);

                    result = func_80801164_chfactorytoxiccloud(actor, 0x125, 4);

                    if ((result & 4) != 0 || rand_f() < 0.004f) {
                        angle = rand_f() * 360.0f;

                        for (result = 0; result < 6; result++) {
                            if (_subaddieDll_entrypoint_11(actor, (s32) angle,
                                                           (s32) FACTORYTOXICCLOUD_DATA(actor)->unkC)) {
                                actor->unk54 = angle;
                                break;
                            }

                        }
                    }

                    if (func_800CC338(player_pos, actor->unk70_25 - 1,
                                      actor->unk70_4 - 1) !=
                        -1) {
                        if (func_808012C4_chfactorytoxiccloud(actor)) {
                            func_80102424(actor, 3);
                        }
                    }
                }

                func_80800FCC_chfactorytoxiccloud(actor, 0);

                actor->position[1] = func_800F15F8(
                    actor->position[1], FACTORYTOXICCLOUD_DATA(actor)->unk1C + 120.0f,
                    time_getDelta() * 100.0f);

                if (FACTORYTOXICCLOUD_DATA(actor)->unk10 < actor->position[1]) {
                    actor->position[1] = FACTORYTOXICCLOUD_DATA(actor)->unk10;
                }
                break;

            case 3:
                if (actor->unk64_29) {
                    func_808010B8_chfactorytoxiccloud(actor);
                } else {
                    actor->unk54 =
                        func_800F1DF4(actor->position, player_pos);

                    func_80102BAC(actor, 1.0f, 0.1f, 10.0f);

                    FACTORYTOXICCLOUD_DATA(actor)->unkC = func_800F15F8(
                        FACTORYTOXICCLOUD_DATA(actor)->unkC, 600.0f, time_getDelta() * 500.0f);

                    result = func_80801164_chfactorytoxiccloud(actor, 0x125, 4);

                    if (result & 4) {
                        func_80102424(actor, 2);
                    }

                    if (func_800CC338(player_pos, actor->unk70_25 - 1,
                                      actor->unk70_4 - 1) ==
                            -1 ||
                        !func_808012C4_chfactorytoxiccloud(actor)) {
                        func_80102424(actor, 2);
                    }
                }

                func_80800FCC_chfactorytoxiccloud(actor, 0);

                if (FACTORYTOXICCLOUD_DATA(actor)->unk1C < player_pos[1] &&
                    player_pos[1] < FACTORYTOXICCLOUD_DATA(actor)->unk10) {
                    actor->position[1] = func_800F15F8(
                        actor->position[1], player_pos[1], time_getDelta() * 100.0f);
                } else {
                    actor->position[1] = func_800F15F8(
                        actor->position[1],
                        FACTORYTOXICCLOUD_DATA(actor)->unk1C + 120.0f, time_getDelta() * 100.0f);

                    if (FACTORYTOXICCLOUD_DATA(actor)->unk10 < actor->position[1]) {
                        actor->position[1] = FACTORYTOXICCLOUD_DATA(actor)->unk10;
                    }
                }
                break;

            case 4:
                if (actor->unk64_29) {
                    func_808010B8_chfactorytoxiccloud(actor);
                } else {
                    dist = ml_vec3f_distance(player_pos, actor->position);
                    steps = dist / time_getDelta() / 600.0f;

                    FACTORYTOXICCLOUD_DATA(actor)->unkC =
                        ml_vec3f_horizontal_distance_zero_likely(actor->position, player_pos) / time_getDelta();

                    if (600.0f < FACTORYTOXICCLOUD_DATA(actor)->unkC) {
                        FACTORYTOXICCLOUD_DATA(actor)->unkC = 600.0f;
                    }

                    if (1.0f < steps) {
                        ml_getdiff_vec3f(delta, player_pos, actor->position);

                        ml_vec3f_apply_scale(delta, 1.0f / steps);

                        ml_vec3f_add(actor->position, delta);
                    } else {
                        actor->position[0] = player_pos[0];
                        actor->position[2] = player_pos[2];
                    }

                    actor->unk54 = character_getYaw(character_getActiveIndex());

                    func_80102BAC(actor, 1.0f, 0.1f, 10.0f);
                }

                func_80102424(actor, 3);

                if (!actor->unk64_19) {
                    hudtimer_pushWaterType(4);
                    actor->unk64_19 = 1;
                }

                func_80800FCC_chfactorytoxiccloud(actor, 0);

                if (FACTORYTOXICCLOUD_DATA(actor)->unk1C < player_pos[1] &&
                    player_pos[1] < FACTORYTOXICCLOUD_DATA(actor)->unk10) {
                    actor->position[1] = func_800F15F8(
                        actor->position[1], player_pos[1], time_getDelta() * 100.0f);
                } else {
                    actor->position[1] = func_800F15F8(
                        actor->position[1],
                        FACTORYTOXICCLOUD_DATA(actor)->unk1C + 120.0f, time_getDelta() * 100.0f);

                    if (FACTORYTOXICCLOUD_DATA(actor)->unk10 < actor->position[1]) {
                        actor->position[1] = FACTORYTOXICCLOUD_DATA(actor)->unk10;
                    }
                }
                break;

            case 5:
                if (!actor->unk7A_2) {
                    func_80102424(actor, 2);
                }
        }

        if (actor->unk70_10 != 5 && actor->unk7C_12) {
            mem = actor_getAdditionalMem(actor, 0);
            for (i = 0; i < 9; i++) {
                particle = &mem->unk0[i];
                if (timer_reachedValueInc(&particle->unk4, particle->unk0)) {
                    if (rand_f() < 0.5f) {
                        func_800BBCB8(actor->position, 0, actor->scale, 1,
                                      D_8080148C_chfactorytoxiccloud);
                    }

                    func_80800A34_chfactorytoxiccloud(actor, particle);
                }
            }
        }
    }
}

void func_80800A34_chfactorytoxiccloud(Actor *actor, FactoryToxiccloudPuff *particle)
{
    particle->unk0 = rand_fBounded(0.5f, 1.0f);
    particle->unk4 = 0.0f;
    particle->unkC = rand_fBounded(0.4f, 0.5f) + 0.2f;
    particle->unk10 = rand_fBounded(0.7f, 0.9f) + 0.2f;
    particle->unk8 = rand_iBounded(0, 16);
}

void func_80800AD8_chfactorytoxiccloud(Actor *param_0, f32 *out_pos)
{
    f32 pos_a[3];
    f32 pos_b[3];
    s32 state;
    state = character_getTransform(character_getActiveIndex());
    switch (state) {
        case 1:
        case 10:
        case 11:
            func_800F5A2C(character_getActiveIndex(), 5, pos_a);
            func_800F5A2C(character_getActiveIndex(), 2, pos_b);
            ml_vec3f_interpolate(out_pos, pos_a, pos_b, 0.5f);
            ml_vec3f_getVecFromYaw(pos_a, character_getYaw(character_getActiveIndex()), 20.0f);
            pos_a[1] += 20.0f;
            ml_vec3f_add(out_pos, pos_a);
            break;
        default:
            character_getCoords(character_getActiveIndex(), out_pos);
            ml_translateAngleDist(out_pos, character_getYaw(character_getActiveIndex()), 30.0f);
            out_pos[1] += 140.0f;
    }
}

s32 func_80800BF8_chfactorytoxiccloud(Actor *actor, f32 *pos)
{
    f32 radius;
    f32 radius_scale;

    if (actor->unk64_29) {
        radius_scale = 6.0f;
    } else {
        radius_scale = 2.0f;
    }
    radius = radius_scale * 25.0f;
    return ml_vec3f_distance_sq(pos, FACTORYTOXICCLOUD_DATA(actor)->unk0) < radius * radius;
}

// Matching: the line breaks in this function are needed for the match.
// Draw: nine animated billboard puffs.
void func_80800C7C_chfactorytoxiccloud(Actor *actor, GraphicsBuffers *param_1)
{
    f32 cam_pos[3];
    f32 puff_pos[3];
    f32 base_xy[2];
    f32 progress;
    ImageStruct *sprite;
    f32 scale;
    f32 unk_0;
    f32 size[3];
    s32 alpha;
    s32 i;
    CloudOffsets301 offsets;
    f32 *actor_data;
    FactoryToxiccloudPuff *particles;
    FactoryToxiccloudPuff *particle;

    actor_draw(actor, param_1);
    if (actor->unk7C_12) {
        sprite = asset_load(ASSET_9D0_SPRITE_GI_TOXIC_CLOUD);
        particles = actor_getAdditionalMem(actor, 0);
        actor_data = FACTORYTOXICCLOUD_DATA(actor)->unk0;
        _subaddieskeleton_entrypoint_1(actor, 4, actor_data);
        viewport_getPosition_vec3f(cam_pos);
        func_800F18FC(actor_data, cam_pos, base_xy);
        for (i = 0, particle = particles; i != 9; i++, particle++) {
            if (particle->unk0 != 0.0f) {
                progress = ml_map_f(particle->unk4, 0.0f, particle->unk0, 0.0f, 1.0f);
                offsets = D_808014D0_chfactorytoxiccloud;
                func_800EEC30(cam_pos, base_xy[0] + offsets.local_0[i][0], base_xy[1] + offsets.local_0[i][1], actor->unk64_29 ? 75.0f : 25.0f);
                ml_vec3f_sum(puff_pos, actor_data, cam_pos);
                if (actor->unk64_29) {
                    scale = actor->scale * 3.0f; } else { scale = actor->scale; } size[0] = size[1] = size[2] = ml_mapNormal_f(progress, particle->unkC, particle->unk10) * scale; // Matching: if/else and the call stay on one line (as1 orders the hoisted constants by line number).
                if (progress < 0.2f) {
                    alpha = ml_map_f(progress, 0.0f, 0.2f, 0.0f, 140.0f);
                } else if (progress < 0.9f) {
                    alpha = 140;
                } else {
                    alpha = ml_map_f(progress, 0.9f, 1.0f, 140.0f, 0.0f);
                }
                if (actor->unk7A_2) {
                    alpha >>= 1;
                }
                func_800E24E4(_subaddiedraw25d_entrypoint_0, actor);
                func_800E24F8(10, 255, 4);
                func_800E2440(4, 140, 2);
                func_800E257C(alpha);
                func_800E24B4(0);
                func_800E2588(1);
                func_800E2AA4(param_1, sprite, particle->unk8, 0, puff_pos, size);
            }
        }
    }
}

void func_80800FCC_chfactorytoxiccloud(Actor *actor, s32 force)
{
    FactoryToxiccloudVolume *node;
    f32 top[3];
    f32 bottom[3];
    f32 hit_normal[3];

    if (!globalTimer_getTimeMasked(3) || force) {
        ml_vec3f_copy(top, actor->position);
        top[1] += 400.0f;
        ml_vec3f_copy(bottom, actor->position);
        bottom[1] -= 1000.0f;
        if (mapModel_intersectLine(top, bottom, hit_normal, 0)) {
            FACTORYTOXICCLOUD_DATA(actor)->unk1C = bottom[1];
        } else {
            FACTORYTOXICCLOUD_DATA(actor)->unk1C = actor->position[1];
        }
        node = func_800CC63C(actor->unk70_25 - 1, actor->unk70_4 - 1);
        FACTORYTOXICCLOUD_DATA(actor)->unk10 = node->unk0[1] + node->unkE - 25.0f;
    }
}

void func_808010B8_chfactorytoxiccloud(Actor *actor)
{
    f32 speed;

    speed = _subaddiejoy_entrypoint_3(actor) * 650.0f;
    func_80102BAC(actor, 1.5f, 1.0f, 25.0f);
    if (mlAbsF(ml_absNormalizeAngle_f(actor->unk54 - actor->rotation[1])) < 90.0f) {
        FACTORYTOXICCLOUD_DATA(actor)->unkC = speed;
    } else {
        FACTORYTOXICCLOUD_DATA(actor)->unkC = speed / 10.0f;
    }
    func_8010BA80(actor, 0x200026, 0x20);
}

s32 func_80801164_chfactorytoxiccloud(Actor *actor, s32 flags, s32 mask)
{
    f32 saved;
    s32 result;

    saved = actor->rotation[1];
    actor->rotation[1] = actor->unk54;
    result = func_8010BA80(actor, flags, mask);
    actor->rotation[1] = saved;
    return result;
}

// func_808011A0_chfactorytoxiccloud
s32 chfactorytoxiccloud_eventHandler(Actor *actor, s32 msg, s32 param_2)
{
    switch ((u32) msg) {
        case EVENT_40_ACTOR_KILLED:
            func_800BBCB8(FACTORYTOXICCLOUD_DATA(actor)->unk0, 0, actor->scale, 4,
                          D_80801518_chfactorytoxiccloud);
            actor_mark_delete(actor);
            if (actor->unk64_19) {
                hudtimer_popWaterType();
                actor->unk64_19 = 0;
            }
            return 1;
        case EVENT_01_EVIL_SPIRIT_POSSESS:
            if (actor->unk70_10 != 1) {
                func_80102424(actor, 3);
            }
            return 1;
        case EVENT_02_EVIL_SPIRIT_RELEASE:
            if (!func_80107070(actor, 1)) {
                func_80102424(actor, 6);
                _subaddiefade_entrypoint_3(actor);
            }
            return 1;
        case EVENT_38_GET_FREEZY_CONFIG:
            event_setPointer(D_80801434_chfactorytoxiccloud);
            return 2;
        case EVENT_97_EVIL_SPIRIT_ATTACH_POINT:
            event_setVec3(D_8080155C_chfactorytoxiccloud);
            return 1;
        default:
            return 0;
    }
}

s32 func_808012C4_chfactorytoxiccloud(Actor *actor)
{
    Actor *clouds[10];
    s32 count;
    s32 i;
    s32 is_nearest;
    f32 own_dist;
    f32 player_pos[3];

    count = _subaddiefind_entrypoint_4(PROP_3FF_GI_TOXIC_CLOUD, clouds, 10);
    if (count >= 2) {
        is_nearest = 1;
        character_getCoords(character_getActiveIndex(), player_pos);
        own_dist = ml_vec3f_distance_sq(actor->position, player_pos);
        for (i = 0; i < count; i++) {
            if (!clouds[i]->unk7A_2) {
                if (actor != clouds[i]) {
                    is_nearest &= own_dist < ml_vec3f_distance_sq(clouds[i]->position, player_pos);
                    if (!is_nearest) {
                        return 0;
                    }
                }
            }
        }
        return is_nearest;
    }
    return 1;
}

ActorData* chfactorytoxiccloud_entrypoint_0(void)
{
    return &D_80801568_chfactorytoxiccloud;
}
