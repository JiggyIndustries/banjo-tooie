#include "ch/newfreezy.h"
#include "core1/mlmtx.h"
#include "core2/time.h"
#include "core2/quaternion.h"
#include "core2/anim/bonetransformlist.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/mlmtxf.h"
#include "core2/actoranctrl.h"
#include "core2/actorlist.h"
#include "core2/anctrl.h"
#include "core2/rand.h"
#include "db/skeleton.h"
#include "su/deflect.h"
#include "ba/model.h"
#include "core2/anim/anim_defrag.h"
#include "core2/map/mapModel.h"
#include "core2/asset.h"
#include "core2/model/modelRender.h"
#include "core2/viewport.h"
#include "core2/actor_cubepropsystem.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actormodel.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actorlayer.h"
#include "core2/actorplayer.h"
#include "fx/twinkle.h"
#include "su/baddiefade.h"
#include "su/baddielink.h"
#include "su/freezy.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
} NewfreezyData;

#define NEWFREEZY_DATA(a) ((NewfreezyData *) (a)->actorData)

// The additional memory of actor 767 is an array of these, one per bone.
typedef struct {
    /* 0x00 */ f32 pos[3];
    /* 0x0C */ f32 rotation[3];
    /* 0x18 */ f32 vel[3];
    /* 0x24 */ f32 origin[3];
    /* 0x30 */ f32 angular_vel[3];
    /* 0x3C */ f32 draw_pos[3];
    /* 0x48 */ f32 full_scale;
    /* 0x4C */ f32 scale;
    /* 0x50 */ f32 progress;
    /* 0x54 */ f32 grow_start;
    /* 0x58 */ f32 grow_end;
    /* 0x5C */ s8 state;
    /* 0x5D */ s8 model;
    /* 0x5E */ s8 parent;
    /* 0x5F */ u8 pad5F[1];
} FreezyPart;
void func_800D9470(f32[4], f32[4], f32[4]);
typedef struct {
    f32 q[4];
} FreezyQuaternion;

void func_808002C0_chnewfreezy(Actor *actor);
void func_808016B4_chnewfreezy(Actor *actor, GraphicsBuffers *unk_0);
void func_80800020_chnewfreezy(Actor *actor);
void func_80800000_chnewfreezy(Actor *actor);
s32 func_808017FC_chnewfreezy(Actor *actor, s32 msg, s32 arg);

Vec3f D_80801950_chnewfreezy = {0.577f, 0.577f, 0.577f};
FreezyQuaternion D_8080195C_chnewfreezy = {{0.0f, 0.0f, 0.0f, 0.0f}};
Vec3f D_8080196C_chnewfreezy = {{0.0f, 0.0f, 0.0f}};
ActorData D_80801978_chnewfreezy = {MARKER_2F6_FREEZY, PROP_2FF_NEW_FREEZY, ASSET_75D_MODEL_FREEZY_ICE, 1, NULL, func_808002C0_chnewfreezy, func_80105834, func_808016B4_chnewfreezy,
    0, 0, 0.0f, 0, 0, {{18, 32}}, func_80800020_chnewfreezy, func_80108ED0, 0, 8,
    func_80800000_chnewfreezy, actor_new, {{-32768, 8192}}, func_808017FC_chnewfreezy,
    NULL};

void func_80800000_chnewfreezy(Actor *actor)
{
    _sufreezy_entrypoint_1(actor);
}

void func_80800020_chnewfreezy(Actor *actor)
{
    if (actor->unk0->unk10 != 0) {
        func_800ADFE0(actor->unk0->unk10);
        actor->unk0->unk10 = 0;
    }
}

// Restores the frozen actor's saved state.
void func_80800068_chnewfreezy(Actor *actor)
{
    func_8010A828(_subaddielink_entrypoint_4(actor_getAdditionalMem(actor, 1)),
                  actor->unk79_4);
}

void func_808000AC_chnewfreezy(Actor *arg0)
{
    _sufreezy_entrypoint_2(arg0);
    actor_disableCollision(arg0);
}
// Shatters the ice: every chunk flies off with random velocity and spin.
void func_808000D4_chnewfreezy(Actor *actor)
{
    f32 unk_0[5];
    FreezyPart *chunk;
    u32 i;
    f32 unk_1;
    f32 unk_2;
    f32 unk_3;
    f32 unk_4;
    f32 unk_5;

    chunk = actor_getAdditionalMem(actor, 0);
    if (actor->unk64_20) {
        return;
    }
    actor->unk64_20 = 1;
    actor->unk54 = 0.0f;
    func_8010D254(unk_0);
    unk_4 = 20.0f;
    unk_5 = 65.0f;
    for (i = 0; i < actor->unk6C_0; i++) {
        if (chunk->state == 3) {
            chunk++;
        } else {
            unk_1 = func_800F1DF4(chunk->pos, unk_0);
            unk_2 = rand_fBounded(-unk_4, unk_4);
            unk_3 = rand_fBounded(-unk_5, unk_5);
            func_800EEC30(chunk->vel, unk_2 + 130.0f, unk_3 + unk_1,
                          rand_fBounded(800.0f, 1000.0f));
            chunk->angular_vel[0] = rand_fBounded(-25.0f, 25.0f);
            chunk->angular_vel[1] = rand_fBounded(-25.0f, 25.0f);
            chunk->angular_vel[2] = rand_fBounded(-25.0f, 25.0f);
            chunk->state = 4;
            chunk->scale *= 0.6f;
            chunk++;
        }
    }
    _sufreezy_entrypoint_4(actor->unk0, 8);
}

// Per frame: grows the ice chunks, sparkles, moves shattered chunks, and fades out when none are left.
void func_808002C0_chnewfreezy(Actor *actor)
{
    // Matching: unused locals, needed for the match.
    s32 fill0;
    s32 fill1;
    u32 sparkle_index;
    s32 remaining;
    u32 i;
    f32 sparkle_pos[3];
    f32 unk_0[3];
    f32 unk_1[2];
    FreezyPart *chunk;
    f32 offset[3];
    f32 step[3];
    f32 old_pos[3];
    f32 new_pos[3];
    f32 normal[3];
    s32 j;
    f32 speed;
    f32 unk_2;
    f32 unk_3;
    Actor *link;

    chunk = actor_getAdditionalMem(actor, 0);
    remaining = actor->unk6C_0;
    if (actor->unk64_20) {
        if (actor->unk54 < 5.0f) {
            actor->unk54 += time_getDelta();
        } else {
            _subaddiefade_entrypoint_3(actor);
        }
    }
    link = _subaddielink_entrypoint_4(actor_getAdditionalMem(actor, 1));
    if (link) {
        if (!link->unk78_2) {
            func_80800068_chnewfreezy(actor);
            func_808000AC_chnewfreezy(actor);
        } else {
            _sudeflect_entrypoint_0(actor->position, 0.0f, actor->unk74_7 * 0.75f, 2);
            if (timer_reachedZero(&actor->unk58)) {
                func_80800068_chnewfreezy(actor);
                func_808000D4_chnewfreezy(actor);
                func_808000AC_chnewfreezy(actor);
            }
        }
    }
    sparkle_index = rand_iBounded(0, actor->unk6C_0 * 5);
    for (i = 0; i < actor->unk6C_0; i++, chunk++) {
        // Matching: needed for the match.
        if (1) {
        }
        switch (chunk->state) {
            case 2:
                if (i == sparkle_index) {
                    viewport_getPosition_vec3f(unk_0);
                    func_800F18FC(chunk->pos, unk_0, unk_1);
                    for (j = 0; j < 2; j++) {
                        unk_1[1] += rand_fBounded(0.0f, 160.0f) - 80.0f;
                    }
                    func_800EEBF0(sparkle_pos, unk_1, chunk->scale * 25.0f);
                    ml_vec3f_add(sparkle_pos, chunk->pos);
                    _fxtwinkle_entrypoint_1(sparkle_pos, ASSET_9E5_SPRITE_LIGHT_BLUE_SPARKLE);
                }
                break;
            case 1:
                chunk->progress = ml_map_f(NEWFREEZY_DATA(actor)->unkC, chunk->grow_start,
                                               chunk->grow_end, 0, 1.0f);
                if (1.0f <= chunk->progress) {
                    chunk->state = 2;
                }
                chunk->scale = chunk->full_scale * chunk->progress;
                ml_getdiff_vec3f(offset, chunk->pos, chunk->origin);
                ml_vec3f_apply_scale(offset, chunk->progress);
                ml_vec3f_sum(chunk->draw_pos, chunk->origin, offset);
                break;
            case 4:
                ml_getScaledVec3f(step, chunk->vel, time_getDelta());
                ml_vec3f_copy(old_pos, chunk->draw_pos);
                ml_vec3f_sum(new_pos, old_pos, step);
                ml_vec3f_add(new_pos, step);
                if (mapModel_intersectLine(old_pos, new_pos, normal, 0x20020)) {
                    speed = ml_vec3f_magnitude(chunk->vel);
                    unk_2 = ml_vec3f_magnitude(step) * 2;
                    unk_3 = ml_vec3f_distance(old_pos, new_pos);
                    if (unk_3 < unk_2) {
                        ml_vec3f_apply_scale(step, unk_3 / unk_2 * 0.9f);
                    }
                    func_800EFDE8(chunk->vel, chunk->vel, normal);
                    ml_vec3f_set_length(chunk->vel, speed * 0.35f);
                    ml_vec3f_apply_scale(chunk->angular_vel, 0.35f);
                    if (speed < 250.0f) {
                        chunk->state = 5;
                    }
                } else {
                    chunk->vel[0] *= 0.95f;
                    chunk->vel[2] *= 0.95f;
                    chunk->vel[1] -= 50.0f;
                    ml_vec3f_add(chunk->rotation, chunk->angular_vel);
                    ml_vec3f_apply_scale(chunk->angular_vel, 0.99f);
                }
                ml_vec3f_add(chunk->draw_pos, step);
                break;
            case 3:
                remaining--;
                break;
            case 5:
                remaining--;
        }
    }
    if (remaining == 0) {
        _subaddiefade_entrypoint_3(actor);
    } else {
        NEWFREEZY_DATA(actor)->unkC +=
            (time_getDelta() * 450.0f) * NEWFREEZY_DATA(actor)->unk1C;
    }
    actor->unk50 += time_getDelta();
}

// Spreads the growth wave from the seed chunk along the skeleton.
void func_80800824_chnewfreezy(Actor *actor, DbSkeleton *skeleton, s32 count, s32 seed)
{
    FreezyPart *chunks;
    DbSkeletonBone *bones;
    DbSkeletonBone *seed_bone;
    DbSkeletonBone *bone;
    FreezyPart *chunk;
    FreezyPart *seed_chunk;
    s32 i;

    chunks = actor_getAdditionalMem(actor, 0);
    i = 0;
    if (count > 0) {
        bones = (DbSkeletonBone *) (((intptr_t) skeleton + 8) ^ 0); // Matching: ^ 0 needed for the match.
        seed_bone = &bones[seed];
        do {
            bone = &bones[i];
            // Matching: empty test steers IDO's register priority.
            if (i == 0x60) {
            }
            if (seed_bone != bone) {
                chunk = chunks + i;
                if (chunk->grow_end == -1.0f && (seed == bone->parent || i == seed_bone->parent)) {
                    seed_chunk = chunks + seed;
                    chunk->grow_start = seed_chunk->grow_end;
                    chunk->grow_end = seed_chunk->grow_end + ml_vec3f_distance(chunk->pos, seed_chunk->pos);
                    ml_vec3f_copy(chunk->origin, seed_chunk->pos);
                    func_80800824_chnewfreezy(actor, skeleton, count, i);
                }
            }
            i++;
        } while (i != count);
        // Matching: empty tests lower the priority of seed_bone.
        if (seed_bone) {
        }
        if (seed_bone) {
        }
        if (seed_bone) {
        }
    }
}

// Reads each chunk's rotation from the bone matrices.
void func_80800974_chnewfreezy(Actor *actor, DbSkeleton *skeleton)
{
    f32 unk_0;
    AnimMtxList *anim_data;
    u32 i;
    FreezyPart *chunk;
    MtxF matrix;

    chunk = actor_getAdditionalMem(actor, 0);
    func_800AE290(actor->unk0->unk10, skeleton, modelRender_getBoneTransformList());
    anim_data = func_800AE080(actor->unk0->unk10);
    for (i = 0; i < actor->unk6C_0; i++) {
        mlMtxSet(func_800ADE50(anim_data, skeleton, _dbskeleton_entrypoint_4(skeleton, i)));
        mlMtxRotatePYR(actor->rotation[0], actor->rotation[1], actor->rotation[2]);
        mlMtxGet(&matrix);
        func_800F2C1C(&matrix,chunk->rotation);
        chunk->rotation[1] = chunk->rotation[1] - 90.0f;
        chunk->rotation[2] = -chunk->rotation[0];
        chunk->rotation[0] = 0.0f;
        chunk++;
    }
}

// Sets each chunk's size from the bone matrix.
void func_80800AA4_chnewfreezy(Actor *actor, DbSkeleton *skeleton)
{
    AnimMtxList *anim_data;
    u32 i;
    FreezyPart *chunk = actor_getAdditionalMem(actor, 0);
    s32 bone;
    MtxF matrix;
    Vec3f unit;
    f32 extent[3];

    func_800AE40C(actor->unk0->unk10, skeleton, modelRender_getBoneTransformList());
    anim_data = func_800AE080(actor->unk0->unk10);
    for (i = 0; i < actor->unk6C_0; i++, chunk++) {
        bone = _dbskeleton_entrypoint_4(skeleton, i);
        unit = D_80801950_chnewfreezy;
        mlMtxSet(func_800ADE50(anim_data, skeleton, bone));
        mlMtxGet(&matrix);
        func_800F23D0(&matrix,extent, unit.f);
        chunk->full_scale =
            sqrtf(extent[0] * extent[0] + extent[1] * extent[1] + extent[2] * extent[2]);
    }
}

// Sets each chunk's position from the bone pose.
void func_80800BFC_chnewfreezy(Actor *actor, DbSkeleton *skeleton)
{
    AnimMtxList *anim_data;
    u32 i;
    FreezyPart *chunk;

    chunk = actor_getAdditionalMem(actor, 0);
    func_800AE1E8(actor->unk0->unk10, skeleton, modelRender_getBoneTransformList());
    anim_data = func_800AE080(actor->unk0->unk10);
    for (i = 0; i < actor->unk6C_0; i++) {
        func_800AE630(anim_data, skeleton, _dbskeleton_entrypoint_4(skeleton, i), chunk->pos);
        ml_vec3f_apply_scale(chunk->pos, NEWFREEZY_DATA(actor)->unk1C);
        func_800EF5A0(chunk->pos, actor->rotation, chunk->pos[0],
                      chunk->pos[1], chunk->pos[2]);
        ml_vec3f_add(chunk->pos, actor->position);
        chunk->scale = 0.0f;
        ml_vec3f_copy(chunk->origin, chunk->pos);
        chunk++;
    }
}

// Picks the chunk nearest the point in actorData[0..2] as the growth seed.
void func_80800D28_chnewfreezy(Actor *actor, DbSkeleton *skeleton)
{
    FreezyPart *chunk;
    f32 max_dist;
    f32 min_dist;
    f32 dist;
    u32 i;
    s32 seed;
    chunk = actor_getAdditionalMem(actor, 0);
    max_dist = 0.0f;
    min_dist = 0.0f;
    seed = -1;
    for (i = 0; i < actor->unk6C_0;
         i++, chunk++) {
        dist = ml_vec3f_distance(NEWFREEZY_DATA(actor)->unk0, chunk->pos);
        if (!i || max_dist < dist)
            max_dist = dist;
        if (!i || dist < min_dist) {
            min_dist = dist;
            seed = i;
        }
        chunk->grow_end = -1.0f;
    }
    if (seed != -1) {
        chunk = (FreezyPart *) actor_getAdditionalMem(actor, 0) + seed;
        chunk->grow_end = 100.0f;
        chunk->grow_start = 0.0f;
        func_80800824_chnewfreezy(actor, skeleton, actor->unk6C_0,
                                  seed);
    }
}

// Applies the per-kind config table: model, scale and parent of each chunk.
void func_80800E74_chnewfreezy(Actor *actor, DbSkeleton *skeleton, FreezyConfig *configs, s32 config_count)
{
    FreezyPart *chunk;
    s32 bone;
    u32 i;
    s32 j;
    FreezyConfig *config;
    u32 k;

    chunk = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < actor->unk6C_0; i++, chunk++) {
        bone = _dbskeleton_entrypoint_4(skeleton, i);
        chunk->state = 3;
        if (chunk->grow_end == -1.0f) {
            chunk->grow_end = 100.0f;
        }
        for (j = 0; j < config_count; j++) {
            config = &configs[j];
            if (bone == config->bone) {
                chunk->full_scale *= config->scale_mul;
                chunk->state = 1;
                chunk->model = config->model;
                chunk->parent = config->parent;
                if (chunk->parent >= 0) {
                    for (k = 0; k < actor->unk6C_0; k++) {
                        if (_dbskeleton_entrypoint_4(skeleton, k) == chunk->parent) {
                            func_800F18FC(
                                chunk->pos,
                                ((FreezyPart *) actor_getAdditionalMem(actor, 0))[k].pos,
                                chunk->rotation);
                            chunk->rotation[2] = chunk->rotation[0];
                            chunk->rotation[0] = 0.0f;
                            chunk->rotation[1] -= 90.0f;
                        }
                    }
                } else {
                    switch (chunk->parent) {
                        case -4:
                            ml_translateAngleDist_3D(chunk->pos, chunk->rotation[0] + 45.0f,
                                          actor->rotation[1], chunk->full_scale * 25.0f);
                            break;
                        case -5:
                            ml_translateAngleDist_3D(chunk->pos, chunk->rotation[0] + 45.0f,
                                          chunk->rotation[1] + 90.0f, chunk->full_scale * 25.0f);
                            break;
                        case -3:
                            ml_translateAngleDist_3D(chunk->pos, chunk->rotation[0] + 90.0f,
                                          chunk->rotation[1] + 90.0f, chunk->full_scale * 25.0f);
                            break;
                        case -2:
                            ml_translateAngleDist_3D(chunk->pos, chunk->rotation[0] - 90.0f,
                                          chunk->rotation[1] + 90.0f, chunk->full_scale * 25.0f);
                    }
                }
            }
        }
        chunk->full_scale *= NEWFREEZY_DATA(actor)->unk1C;
    }
}

void func_808011A8_chnewfreezy(f32 angle_y, f32 angle_x)
{
    FreezyQuaternion rot = *&D_8080195C_chnewfreezy;
    Vec3f euler = *&D_8080196C_chnewfreezy;
    f32 orig_a[4];
    f32 orig_b[4];
    BoneTransformList *anim;
    anim = modelRender_getBoneTransformList();
    boneTransformList_getBoneRotation(anim, 0x12, orig_a);
    euler.f[1] = angle_y * 0.75f;
    euler.f[0] = -angle_x * 0.9f;
    func_800D93A0(rot.q, euler.f);
    func_800D9470(rot.q, rot.q, orig_a);
    boneTransformList_setBoneRotation(anim, 0x12, rot.q);
    boneTransformList_getBoneRotation(anim, 1, orig_b);
    euler.f[1] = angle_y * 0.25f;
    euler.f[0] = -angle_x * 0.1f;
    func_800D93A0(rot.q, euler.f);
    func_800D9470(rot.q, rot.q, orig_b);
    boneTransformList_setBoneRotation(anim, 1, rot.q);
}

// Returns the largest distance from actorData[4..6] to a chunk edge.
f32 func_808012F8_chnewfreezy(Actor *actor)
{
    f32 radius;
    FreezyPart *chunk;
    u32 i;
    f32 reach;

    chunk = actor_getAdditionalMem(actor, 0);
    radius = 0.0f;
    for (i = 0; i < actor->unk6C_0; i++, chunk++) {
        if (chunk->state != 3) {
            reach = ml_vec3f_distance(NEWFREEZY_DATA(actor)->unk10, chunk->pos) +
                      25.0f * chunk->full_scale;
            if (radius < reach)
                radius = reach;
        }
    }
    return radius;
}

// Spawns the skeleton ice for a frozen actor; returns NULL if it has no freeze config.
Actor *chnewfreezy_entrypoint_0(Unk80132ED0 *frozen_handle, s32 x, s32 y, s32 z)
{
    Actor *frozen;
    Actor *ice;
    DbSkeleton *skeleton;
    FreezyConfig *configs;
    s32 config_count;
    s32 has_angles = 0;
    f32 angle_x;
    f32 angle_y;
    Vec3f angles;

    frozen = actorList_getFromMarker(frozen_handle);
    config_count = event_sendToActor(frozen, EVENT_38_GET_FREEZY_CONFIG, 0);
    if (config_count <= 0) {
        return NULL;
    }
    configs = event_getPointer();
    ice = spawn_child_actor(PROP_2FF_NEW_FREEZY, &frozen);
    NEWFREEZY_DATA(ice)->unk0[0] = x;
    NEWFREEZY_DATA(ice)->unk0[1] = y;
    NEWFREEZY_DATA(ice)->unk0[2] = z;
    ice->rotation[0] = frozen->rotation[0];
    ice->rotation[1] = frozen->rotation[1];
    ice->rotation[2] = frozen->rotation[2];
    NEWFREEZY_DATA(ice)->unk1C = frozen->scale;
    ice->unk50 = 0.0f;
    func_80103DFC(frozen, NEWFREEZY_DATA(ice)->unk10);
    skeleton = modelbin_getSkeleton(actor_getModel(frozen->unk0));
    ice->unk6C_0 = _dbskeleton_entrypoint_0(skeleton);
    actor_reallocAdditionalMem(ice, 0, ice->unk6C_0 * sizeof(FreezyPart));
    if (ice->unk0->unk10 == 0) {
        ice->unk0->unk10 = func_800AE020();
    }
    modelRender_setBoneTransformList(func_8008B4D4(func_80104248(frozen)));
    if (event_sendToActor(frozen, EVENT_94_FREEZE_GET_EXPRESSION, 0) > 0) {
        event_getVec3(angles.f);
        has_angles = 1;
        angle_x = angles.pos.x;
        angle_y = angles.pos.y;
    }
    if (has_angles) {
        func_808011A8_chnewfreezy(angle_y, angle_x);
    }
    func_80800974_chnewfreezy(ice, skeleton);
    func_80800AA4_chnewfreezy(ice, skeleton);
    func_80800BFC_chnewfreezy(ice, skeleton);
    func_80800D28_chnewfreezy(ice, skeleton);
    func_80800E74_chnewfreezy(ice, skeleton, configs, config_count);
    ice->unk74_7 = func_808012F8_chnewfreezy(ice);
    ice->scale = (f32) ice->unk74_7 / func_800EC708(ice->unk0);
    _sufreezy_entrypoint_3(ice);
    return ice;
}

// Draws one ice model per chunk.
void func_808016B4_chnewfreezy(Actor *actor, GraphicsBuffers *unk_0)
{
    FreezyPart *part;
    void *models[3];
    u32 i;
    if (func_800E3E8C(NEWFREEZY_DATA(actor)->unk10, (f32) actor->unk74_7)) {
        part = actor_getAdditionalMem(actor, 0);
        models[0] = asset_load(ASSET_74C_MODEL_FREEZY_ICE_CHUNK_1);
        models[1] = asset_load(ASSET_74D_MODEL_FREEZY_ICE_CHUNK_2);
        models[2] = asset_load(ASSET_74E_MODEL_FREEZY_ICE_CHUNK_3);
        for (i = 0; i < actor->unk6C_0; i++, part++) {
            if (part->state != 3) {
                if (_subaddiefade_entrypoint_0(actor) < 255)
                    modelRender_setAlpha(_subaddiefade_entrypoint_0(actor));
                modelRender_setDepthMode(2);
                func_800DE448(part->draw_pos, part->rotation, part->scale, NULL,
                              models[part->model]);
            }
        }
    }
}

s32 func_808017FC_chnewfreezy(Actor *actor, s32 msg, s32 arg)
{
    switch (msg) {
        case EVENT_3E_ACTOR_TOUCHED:
            if (actor->unk50 > 0.75f) {
                func_80800068_chnewfreezy(actor);
                _sufreezy_entrypoint_5(actor->unk0, *(Unk80132ED0 **) &arg);
                func_808000D4_chnewfreezy(actor);
                func_808000AC_chnewfreezy(actor);
            }
            break;
        case EVENT_3F_ACTOR_HIT:
            _sufreezy_entrypoint_6(actor->unk0, arg);
            return 1;
        case EVENT_40_ACTOR_KILLED:
            func_80800068_chnewfreezy(actor);
            _sufreezy_entrypoint_7(actor->unk0, arg);
            func_808000D4_chnewfreezy(actor);
            func_808000AC_chnewfreezy(actor);
            return 1;
        case EVENT_95_ACTOR_SPAWNED:
            if (!_subaddielink_entrypoint_3(actor_getAdditionalMem(actor, 1)))
                actor_mark_delete(actor);
            break;
        default:
            return 0;
    }
    return 1;
}

ActorData* chnewfreezy_entrypoint_1(void)
{
    return &D_80801978_chnewfreezy;
}
