#include "common.h"

#include "core1/mlmtx.h"
#include "core2/actoranctrl.h"
#include "core2/anctrl.h"
#include "core2/rand.h"
#include "AssetStructs.h"
#include "ch/baddiesetup.h"
#include "core1/init.h"
#include "core1/bamotor.h"
#include "core2/anim/animcache.h"
#include "ba/model.h"
#include "core2/anim/anim_defrag.h"
#include "core2/model/modelbin.h"
#include "core2/font/print.h"
#include "core2/particle/particle.h"
#include "core2/sfx/source.h"
#include "core2/time.h"
#include "core2/model/modelRender.h"
#include "core2/nc/camera_motor2.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/mlmtxf.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actormodel.h"
#include "core2/actorlist.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actorlayer.h"
#include "core2/sfxchannel.h"
#include "db/skeleton.h"
#include "su/baddiefade.h"

typedef struct {
    /* 0x00 */ s16 speed_min;
    /* 0x02 */ s16 speed_max;
    /* 0x04 */ s16 spin_min;
    /* 0x06 */ s16 spin_max;
    /* 0x08 */ s16 gravity_min;
    /* 0x0A */ s16 gravity_max;
    /* 0x0C */ s16 radius;
    /* 0x0E */ s16 piece_count;
    /* 0x10 */ s16 max_bounces;
    /* 0x12 */ u8 impact_sound;
    /* 0x13 */ u8 dust_kind;
    /* 0x14 */ u16 unk14;
    /* 0x16 */ u16 unk16;
    /* 0x18 */ u8 unk18[0x3C];
    /* 0x54 */ s16 options;
    /* 0x56 */ u8 sound_played;
    /* 0x57 */ u8 pad57[0x1];
    /* 0x58 */ f32 dust_scale;
    /* 0x5C */ f32 sound_timer;
} ExploderMem;

typedef struct {
    /* 0x00 */ f32 pos[3];
    /* 0x0C */ f32 rest[3];
    /* 0x18 */ f32 vel[3];
    /* 0x24 */ f32 rot[3];
    /* 0x30 */ s16 spin_x;
    /* 0x32 */ s16 spin_z;
    /* 0x34 */ s16 gravity;
    /* 0x36 */ u16 no_collide : 1;
    /* 0x36 */ u16 active : 1;
    /* 0x36 */ u16 can_bounce : 1;
    /* 0x36 */ u16 pad36_0 : 13;
    /* 0x38 */ u8 bounces;
    /* 0x39 */ u8 bone;
    /* 0x3A */ u8 pad3A[0x2];
} ExploderPiece;

typedef struct {
    /* 0x00 */ f32 center[3];
} ExploderData;

#define EXPLODER_DATA(a) ((ExploderData *) (a)->actorData)

typedef struct {
    /* 0x00 */ s16 id;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ s16 z;
    /* 0x08 */ f32 yaw;
    /* 0x0C */ f32 scale;
    /* 0x10 */ s32 flags;
} ExploderSpawn;

typedef struct {
    s16 sound_id;
    s16 volume;
    s16 pitch_min;
    s16 pitch_max;
    s16 pitch_step;
} ExpE;

void _chexploder_entrypoint_1(Unk80132ED0 *, f32, f32, f32, s32);
void _chexploder_entrypoint_2(Unk80132ED0 *, ExploderSpawn);
extern CollisionTri *func_800BF340(f32 *, f32 *, f32 *, s32, f32);
void func_80800154_chexploder(Actor *actor, ModelBin *model_id);
void chexploder_entrypoint_9(Actor *actor, s32 idx, s32 value);
s32 func_808002FC_chexploder(Actor *actor);
void func_8080067C_chexploder(Actor *actor, ExploderPiece *piece, f32 *pos);
void func_80800834_chexploder(Actor *actor, ExploderPiece *piece, f32 *pos);

void func_80800014_chexploder(Actor *actor);
void func_80800078_chexploder(Actor *actor);
void func_8080000C_chexploder(Actor *actor);
s32 func_808000C0_chexploder(Actor *actor, s32 msg, s32 data);

ActorData D_80801AE0_chexploder = {MARKER_158_GENERIC, PROP_1FF_EXPLODER, 0xFFFF, 1, NULL, func_80800014_chexploder, func_80102EC0, actor_drawWithPreDrawEvent,
    0, 0x752F, 0.0f, 0, 0, {{0, 1056}}, func_80800078_chexploder, NULL, 0x60, 0,
    func_8080000C_chexploder, actor_new, {{-32640, 9218}}, func_808000C0_chexploder,
    NULL};
ExpE D_80801B28_chexploder[12] = {
    SFX_4A0_METAL_BREAK,  0x61A8, 0x100,  0x100,  0x6,    SFX_415_HITTING_AN_ENEMY_1,  0x61A8, 0x100,  0x100, 0x6,    SFX_416_HITTING_AN_ENEMY_2,  0x61A8,
    0x100,  0x100,  0x6,    SFX_417_HITTING_AN_ENEMY_3,  0x61A8, 0x100,  0x100,  0x6,    SFX_629_GOLD_BULLION_TALKING, 0x4650, 0xB3,   0xB3,
    0x6,    SFX_417_HITTING_AN_ENEMY_3,  0x4650, 0x100,  0x100,  0x19,   SFX_5C1_METAL_CLANK_1,  0x4650, 0x100, 0x100,  0x6,    SFX_5C1_METAL_CLANK_1,
    0x2EE0, 0x100,  0x100,  0x19,   SFX_459_DEAF_THUD,  0x61A8, 0x100,  0x100,  0x19,  SFX_698_TINTOP_PIECE_BOUNCE,  0x61A8, 0xF3,
    0x10C,  0x0,    SFX_514_MUMBO_ERGHHH,  0x6D60, 0xB3,   0xB3,   0x0,    0x0,    0x0,   0x0,    0x0,    0x0};
s16 D_80801BA0_chexploder[8] = {33, 1, 1250, 2500, 29, 30, 0, 0};
s16 D_80801BB0_chexploder[20] = {29, ASSET_9DD_SPRITE_SMOKE_1, 22, 512, 14, 10, 20, 34, 243, 268, 115, 140, 21, 25, 179, 43, 128, 153, 0, 0};
s16 D_80801BD8_chexploder[6] = {31, -8537, 28928, 282, 0, 0};
s16 D_80801BE4_chexploder[6] = {32, -16192, -16192, 282, 0, 0};
s16 D_80801BF0_chexploder[8] = {32, 16639, 16576, 282, 21, 25, 128, 0};
s16 D_80801C00_chexploder[8] = {32, 16448, 16576, 282, 0, 0, 0, 0};

ActorData* chexploder_entrypoint_0(void)
{
    return &D_80801AE0_chexploder;
}
void func_8080000C_chexploder(Actor *actor)
{
}
void func_80800014_chexploder(Actor *actor)
{
    if (actor->unk70_10 == 1 && !func_808002FC_chexploder(actor)) {
        func_80101FDC(actor, 2);
        _subaddiefade_entrypoint_3(actor);
        func_8010A800(actor, 2);
    }
}

void func_80800078_chexploder(Actor *actor)
{
    if (actor->unk0->unk10 != 0) {
        func_800ADFE0(actor->unk0->unk10);
        actor->unk0->unk10 = 0;
    }
}

s32 func_808000C0_chexploder(Actor *actor, s32 msg, s32 data)
{
    ExploderMem *anim;

    switch (msg) {
        case EVENT_AB_DRAW:
            actor_drawWithPreDrawEvent(actor, event_getPointer());
            break;
        case EVENT_1F_ACTOR_PRE_DRAW:
            func_80800154_chexploder(actor, *(ModelBin **) &data);
            break;
        case EVENT_95_ACTOR_SPAWNED:
            anim = actor_getAdditionalMem(actor, 0);
            func_80103140(actor, anim->unk14, anim->unk16);
            break;
        default:
            return 0;
    }
    return 1;
}

// Builds the piece pose matrices on the model for the given skeleton.
void func_80800154_chexploder(Actor *actor, ModelBin *model_id)
{
    f32 inv_scale;
    MtxF mtx;
    DbSkeleton *skeleton;
    AnimMtxList *model;
    s32 i;
    ExploderPiece *piece;
    ExploderMem *head;
    skeleton = modelbin_getSkeleton(model_id);
    piece = actor_getAdditionalMem(actor, 1);
    head = actor_getAdditionalMem(actor, 0);
    actor_predrawMethod(actor);
    func_800ADD80(actor->unk0->unk10, skeleton);
    model = func_800AE080(actor->unk0->unk10);
    inv_scale = 1.0f / actor->scale;
    for (i = 0; i < head->piece_count; i++, piece++) {
        mlMtxIdent();
        mlMtxTranslate(piece->rest[0], piece->rest[1],
                       piece->rest[2]);
        mlMtxTranslate(piece->pos[0] * inv_scale, piece->pos[1] * inv_scale,
                       piece->pos[2] * inv_scale);
        mlMtxRotatePYR(piece->rot[0], piece->rot[1],
                       piece->rot[2]);
        mlMtxTranslate(-piece->rest[0], -piece->rest[1],
                       -piece->rest[2]);
        mlMtxGet(&mtx);
        func_800ADEC4(model, skeleton, piece->bone, &mtx);
    }
    func_800DF72C(model);
    for (i = 1; i <= head->unk18[0]; i++) {
        modelRender_setAppendageVisibility(i, head->unk18[i]);
    }
}

// Per-frame piece physics; returns the number of pieces still active.
s32 func_808002FC_chexploder(Actor *actor)
{
    ExploderMem *head;
    ExploderPiece *piece;
    f32 dt;
    s32 alive;
    f32 normal[3];
    f32 speed;
    CollisionTri *hit;
    s32 frame_parity;
    f32 world[3];
    f32 lookahead[3];
    f32 step[3];
    f32 ray_from[3];
    f32 ray_to[3];
    s32 i;

    head = actor_getAdditionalMem(actor, 0);
    piece = actor_getAdditionalMem(actor, 1);
    alive = 0;
    dt = time_getDelta();
    frame_parity = globalTimer_getTimeMasked(1);
    head->sound_timer += dt;
    for (i = 0; i < head->piece_count; i++, piece++) {
        if (!piece->active) {
            continue;
        }
        piece->rot[0] += piece->spin_x * dt;
        piece->rot[2] += piece->spin_z * dt;
        piece->vel[1] += dt * piece->gravity;
        ml_getScaledVec3f(lookahead, piece->vel, 2.0f * dt);
        ml_getScaledVec3f(step, piece->vel, dt);
        ml_getScaledVec3f(world, piece->rest, actor->scale);
        ml_vec3f_add(world, piece->pos);
        ml_vec3f_add(world, actor->position);
        ml_vec3f_copy(ray_from, world);
        ml_vec3f_copy(ray_to, world);
        ml_vec3f_add(ray_to, lookahead);
        if (ml_vec3f_distance_sq(ray_to, actor->position) > 12250000.0f) {
            piece->active = 0;
            continue;
        }
        if (!piece->no_collide) {
            if (frame_parity == (i & 1)) {
                hit = func_800BF340(ray_from, ray_to, normal, actor->unk14, head->radius);
            } else {
                hit = NULL;
            }
            if (hit) {
                if (piece->can_bounce) {
                    speed = ml_vec3f_magnitude(piece->vel);
                    func_800EFDE8(piece->vel, piece->vel, normal);
                    ml_vec3f_set_length(piece->vel, speed * 0.35f);
                    piece->spin_x = piece->spin_x * 0.35f;
                    piece->spin_z = piece->spin_z * 0.35f;
                    piece->bounces++;
                    if (head->max_bounces < piece->bounces || 2.0f * (dt * speed) < 10.0f) {
                        piece->active = 0;
                        continue;
                    }
                    func_8080067C_chexploder(actor, piece, ray_to);
                }
            } else if (!piece->can_bounce) {
                piece->can_bounce = 1;
            }
        }
        ml_vec3f_add(piece->pos, step);
        func_80800834_chexploder(actor, piece, ray_to);
        alive++;
    }
    return alive;
}

// Plays the impact sound for a bounce.
void func_8080067C_chexploder(Actor *actor, ExploderPiece *piece, f32 *pos)
{
    ExploderMem *head;
    s32 idx;
    s32 sound_id;
    s32 volume;
    f32 pitch;
    f32 pitch_step;

    head = actor_getAdditionalMem(actor, 0);
    if (!(head->sound_timer < 0.1f)) {
        if (head->impact_sound != 0 && head->sound_played == 0) {
            idx = head->impact_sound - 1;
            sound_id = D_80801B28_chexploder[idx].sound_id;
            volume = D_80801B28_chexploder[idx].volume;
            pitch = rand_fBounded(D_80801B28_chexploder[idx].pitch_min * 0.00390625f,
                                    D_80801B28_chexploder[idx].pitch_max * 0.00390625f);
            pitch_step = D_80801B28_chexploder[idx].pitch_step * 0.00390625f;
            func_800C4B7C(sound_id);
            func_800C4B64(pitch - ((f32) (u32) piece->bounces - 1.0f) * pitch_step);
            func_800C4B70(volume - piece->bounces * 4000 + 4000);
            func_8010D930(7, actor->unk70_0, pos, D_80801BA0_chexploder);
            if (head->options & 0x100) {
                head->sound_played = 1;
            }
        }
        head->sound_timer = 0.0f;
    }
}

// Spawns dust particles for a piece, by dust kind.
void func_80800834_chexploder(Actor *actor, ExploderPiece *piece, f32 *pos)
{
    ExploderMem *head;
    Emitter *emitter_1;
    Emitter *emitter_2;
    Emitter *emitter_3;
    Emitter *emitter_4;

    head = actor_getAdditionalMem(actor, 0);
    if (piece->bounces < 3 && !(ml_vec3f_magnitude_sq(piece->vel) < 90000.0f)) {
        switch (head->dust_kind) {
            case 1:
                emitter_1 = func_800B5BE4(0x18);
                func_800BABB8(emitter_1, pos, NULL, head->dust_scale,
                              D_80801BB0_chexploder);
                func_800BABB8(emitter_1, pos, NULL, head->dust_scale,
                              D_80801BD8_chexploder);
                break;
            case 2:
                emitter_2 = func_800B5BE4(0x18);
                func_800BABB8(emitter_2, pos, NULL, head->dust_scale,
                              D_80801BB0_chexploder);
                func_800BABB8(emitter_2, pos, NULL, head->dust_scale,
                              D_80801BE4_chexploder);
                break;
            case 3:
                emitter_3 = func_800B5BE4(0x18);
                func_800BABB8(emitter_3, pos, NULL, head->dust_scale,
                              D_80801BB0_chexploder);
                func_800BABB8(emitter_3, pos, NULL, head->dust_scale,
                              D_80801BF0_chexploder);
                break;
            case 4:
                emitter_4 = func_800B5BE4(0x18);
                func_800BABB8(emitter_4, pos, NULL, head->dust_scale,
                              D_80801BB0_chexploder);
                func_800BABB8(emitter_4, pos, NULL, head->dust_scale,
                              D_80801C00_chexploder);
        }
    }
}

void func_80800A18_chexploder(Actor *actor)
{
    ExploderMem *head;

    head = actor_getAdditionalMem(actor, 0);
    head->speed_min = 0x320;
    head->speed_max = 0x3E8;
    head->spin_min = 0xC8;
    head->spin_max = 0x12C;
    head->gravity_min = -0x41A;
    head->gravity_max = -0x3B6;
    head->radius = actor->scale * 30.0f;
    head->max_bounces = 4;
    head->unk18[0] = 0;
    head->impact_sound = 0;
    head->dust_kind = 0;
    head->dust_scale = 1.0f;
    chexploder_entrypoint_9(actor, 1, 0);
    chexploder_entrypoint_9(actor, 2, 1);
}

// Creates pieces from the source's animated pose, one per bone.
void func_80800AC8_chexploder(Actor *actor, Actor *source, f32 *center, s32 options)
{
    f32 *rotation;
    ExploderMem *head;
    DbSkeleton *skeleton;
    AnimCtrl *anim;
    AnimMtxList *model;
    ExploderPiece *piece;
    s32 i;
    f32 angles[2];
    f32 world_pos[3];

    head = actor_getAdditionalMem(actor, 0);
    skeleton = modelbin_getSkeleton(actor_getModel(actor->unk0));
    anim = func_80104248(source);
    func_8008C238(actor->unk0->unk10, skeleton, func_8008AEDC(anim));
    head->piece_count = func_800AE124(actor->unk0->unk10);
    piece = actor_reallocAdditionalMem(actor, 1, head->piece_count * sizeof(ExploderPiece));
    model = func_800AE080(actor->unk0->unk10);
    for (i = 0; i < head->piece_count; i++, piece++) {
        piece->bone = _dbskeleton_entrypoint_4(skeleton, i);
        func_800F2C1C(func_800ADE50(model, skeleton, piece->bone), piece->rot);
    }
    piece = actor_getAdditionalMem(actor, 1);
    func_8008C200(actor->unk0->unk10, skeleton, func_8008AEDC(anim));
    model = func_800AE080(actor->unk0->unk10);
    rotation = actor->rotation;
    for (i = 0; i < head->piece_count; i++, piece++) {
        func_800AE630(model, skeleton, piece->bone, piece->rest);
        func_800EF5A0(world_pos, rotation, piece->rest[0], piece->rest[1],
                      piece->rest[2]);
        ml_vec3f_apply_scale(world_pos, actor->scale);
        ml_vec3f_add(world_pos, actor->position);
        func_800F18FC(center, world_pos, angles);
        ml_vec3f_clear(piece->pos);
        func_800EEBF0(piece->vel, angles, 1000.0f);
        if (options & 0x10) {
            piece->no_collide = 1;
        }
        switch (piece->bone) {
            case 3:
                if (options & 0x20) {
                    piece->active = 1;
                } else {
                    piece->active = 0;
                }
                break;
            default:
                piece->active = 1;
        }
    }
    head->sound_timer = 1e10f;
    ml_vec3f_clear(actor->rotation);
    actor_getAdditionalMem(actor, 1);
}

// Creates pieces from the skeleton's rest pose, one per bone.
void func_80800D7C_chexploder(Actor *actor, Actor *source, f32 *center, s32 options)
{
    ExploderMem *head;
    DbSkeleton *skeleton;
    s32 i;
    ExploderPiece *piece;
    f32 angles[3];
    f32 world_pos[3];

    head = actor_getAdditionalMem(actor, 0);
    skeleton = modelbin_getSkeleton(actor_getModel(actor->unk0));
    head->piece_count = _dbskeleton_entrypoint_0(skeleton);
    piece = actor_reallocAdditionalMem(actor, 1, head->piece_count * sizeof(ExploderPiece));
    for (i = 0; i < head->piece_count; i++, piece++) {
        piece->bone = _dbskeleton_entrypoint_4(skeleton, i);
        _dbskeleton_entrypoint_2(skeleton, piece->bone, piece->rest);
        ml_vec3f_clear(piece->pos);
        ml_vec3f_sum(world_pos, piece->rest, actor->position);
        func_800F18FC(center, world_pos, angles);
        func_800EEBF0(piece->vel, angles, 1000.0f);
        piece->rot[0] = 0.0f;
        piece->rot[1] = actor->rotation[1];
        piece->rot[2] = 0.0f;
        if (options & 0x10) {
            piece->no_collide = 1;
        }
        switch (piece->bone) {
            case 3:
                if (options & 0x20) {
                    piece->active = 1;
                } else {
                    piece->active = 0;
                }
                break;
            default:
                piece->active = 1;
        }
    }
    head->sound_timer = 1e10f;
    ml_vec3f_clear(actor->rotation);
}

// Gives each active piece a random speed, spin and gravity.
void func_80800F74_chexploder(Actor *actor, Actor *source)
{
    ExploderMem *cfg;
    ExploderPiece *piece;
    s32 i;
    f32 speed;
    f32 gravity;
    f32 spin_x;
    f32 spin_z;

    cfg = actor_getAdditionalMem(actor, 0);
    piece = actor_getAdditionalMem(actor, 1);
    for (i = 0; i < cfg->piece_count; i++, piece++) {
        if (piece->active) {
            speed = rand_fBounded(cfg->speed_min, cfg->speed_max);
            gravity = rand_fBounded(cfg->gravity_min, cfg->gravity_max);
            spin_x = rand_fBounded(cfg->spin_min, cfg->spin_max);
            spin_z = rand_fBounded(cfg->spin_min, cfg->spin_max);
            ml_vec3f_set_length(piece->vel, speed);
            ml_vec3f_set_length(piece->vel, speed);
            piece->gravity = (s16) gravity;
            piece->spin_x = (s16) spin_x;
            piece->spin_z = (s16) spin_z;
        }
    }
}

// Option bits: 1 rumble, 2 camera shake, 8 delete source, 0x40 clear flag.
void func_808010E0_chexploder(Actor *actor, Actor *source, u32 options)
{
    if (options & 2) {
        func_800E1610(0, 30.0f, 0.9f, actor->position);
    }
    if (options & 1) {
        func_80018820(0, 3.0f, 0.25f);
    }
    if ((source != 0) && (options & 8)) {
        actor_mark_delete(source);
    }
    if (options & 0x40) {
        actor->unk64_16 = 0;
    }
}

void func_80801188_chexploder(Actor *actor, ModelBin *model_id, Actor *source)
{
    if (func_800B26F0(model_id)) {
        actor->unk70_24 = 1;
        actor->unk70_21 = 0;
    }
}

void chexploder_entrypoint_1(Unk80132ED0 *marker, f32 x, f32 y, f32 z, s32 options)
{
    s32 unk_0;
    Actor *source;
    ExploderMem *head;
    Actor *actor;

    // Matching: empty test forces marker to be stored to its home slot.
    if (&marker) {
    }
    source = actorList_getFromMarker(marker);
    actor = spawn_child_actor(PROP_1FF_EXPLODER, &source);
    head = actor_getAdditionalMem(actor, 0);
    EXPLODER_DATA(actor)->center[0] = x;
    EXPLODER_DATA(actor)->center[1] = y;
    EXPLODER_DATA(actor)->center[2] = z;
    ml_vec3f_copy(actor->rotation, source->rotation);
    actor->scale = source->scale;

    if (actor->unk0->unk10 == 0) {
        actor->unk0->unk10 = func_800AE020();
    }

    head->unk14 = source->unk0->unk14;
    head->unk16 = source->unk0->unk16;
    head->options = options;
    source->unk64_16 = 0;
    func_80108944(actor, source);
    func_80801188_chexploder(actor, actor_getModel(source->unk0), source);
    actor->unk74_25 = 0;
    func_80103140(actor, head->unk14, head->unk16);
    func_80800A18_chexploder(actor);

    if (func_80104248(source) != 0) {
        func_80800AC8_chexploder(actor, source, EXPLODER_DATA(actor)->center, options);
    } else {
        func_80800D7C_chexploder(actor, source, EXPLODER_DATA(actor)->center, options);
    }
    event_setPointer(actor->unk0);
    event_sendToActor(source, EVENT_90_EXPLODER_CREATED, head->unk14);
    func_80800F74_chexploder(actor, source);
    func_808010E0_chexploder(actor, source, options);
}

void chexploder_entrypoint_2(Unk80132ED0 *marker, ExploderSpawn args)
{
    f32 pos[3];
    Actor *actor;
    Actor *source;
    ExploderSpawn *spawn;
    f32 yaw;
    s32 id;
    f32 scale;
    ExploderMem *head;

    source = (Actor *) marker;
    spawn = &args;
    id = spawn->id;
    yaw = spawn->yaw;
    pos[0] = spawn->x;
    pos[1] = spawn->y;
    pos[2] = spawn->z;
    scale = spawn->scale;
    actor = actor_spawnWithYaw_f32(PROP_1FF_EXPLODER, pos, yaw);
    // Matching: empty test forces marker to be stored to its home slot.
    if (&marker) {
    }
    head = actor_getAdditionalMem(actor, 0);
    if (source) {
        source = actorList_getFromMarker((Unk80132ED0 *) source);
    } else {
        source = NULL;
    }
    actor->scale = scale;
    ml_vec3f_copy(EXPLODER_DATA(actor)->center, actor->position);
    if (source) {
        event_setPointer(actor->unk0);

        if (event_sendToActor(source, EVENT_8D_GET_EXPLOSION_CENTER, id) > 0) {
            event_getVec3(EXPLODER_DATA(actor)->center);
        }
    }
    head->unk14 = id;
    head->unk16 = 0;
    head->options = args.flags;
    if (source) {
        func_80108944(actor, source);
        actor->unk74_25 = 0;
    }
    func_80103140(actor, head->unk14, head->unk16);
    func_80801188_chexploder(actor, actor_getModel(actor->unk0), source);
    func_80800A18_chexploder(actor);
    if (source && (args.flags & 0x80) && func_80104248(source)) {
        func_80800AC8_chexploder(actor, source, EXPLODER_DATA(actor)->center, args.flags);
    } else {
        func_80800D7C_chexploder(actor, NULL, EXPLODER_DATA(actor)->center, args.flags);
    }
    if (source) {
        event_setPointer(actor->unk0);
        event_sendToActor(source, EVENT_90_EXPLODER_CREATED, head->unk14);
    }
    func_80800F74_chexploder(actor, source);
    func_808010E0_chexploder(actor, source, args.flags);
}

void chexploder_entrypoint_3(Actor *source, f32 *position, s32 options)
{
    f32 pos[3];

    if (position != 0) {
        ml_vec3f_copy(pos, position);
    } else {
        func_80103DFC(source, pos);
    }
    if (options & 4) {
        actor_disableCollision(source);
    }
    _chbaddiesetup_entrypoint_5((void (*)()) _chexploder_entrypoint_1, (s32) source->unk0, *(s32 *) &pos[0], *(s32 *) &pos[1],
                                *(s32 *) &pos[2], options);
}

void chexploder_entrypoint_4(Actor *source, s16 *param_1, s32 options)
{
    f32 pos[3];

    ml_vec3s_to_vec3f(pos, param_1);
    chexploder_entrypoint_3(source, pos, options);
}

void chexploder_entrypoint_5(Actor *source, s32 id, f32 *pos, f32 yaw, f32 scale,
                             s32 options)
{
    s16 id_x[2];
    s16 y_z[2];
    Unk80132ED0 *marker[1];

    marker[0] = (source != NULL) ? source->unk0 : NULL;
    id_x[0] = id;
    id_x[1] = pos[0];
    y_z[0] = pos[1];
    y_z[1] = pos[2];
    if (options & 4) {
        actor_disableCollision(source);
    }
    _chbaddiesetup_entrypoint_6(_chexploder_entrypoint_2, (s32) marker[0], *(s32 *) id_x, *(s32 *) y_z,
                                *(s32 *) &yaw, *(s32 *) &scale, options);
}

void chexploder_entrypoint_6(Actor *actor, f32 speed_min, f32 speed_max)
{
    ExploderMem *cfg;
    cfg = actor_getAdditionalMem(actor, 0);
    cfg->speed_min = speed_min;
    cfg->speed_max = speed_max;
}

void chexploder_entrypoint_7(Actor *actor, f32 gravity_min, f32 gravity_max)
{
    ExploderMem *head;
    head = actor_getAdditionalMem(actor, 0);
    head->gravity_min = (s16) gravity_min;
    head->gravity_max = (s16) gravity_max;
}

void chexploder_entrypoint_8(Actor *actor, f32 spin_min, f32 spin_max)
{
    ExploderMem *cfg;
    cfg = actor_getAdditionalMem(actor, 0);
    cfg->spin_min = (s16) (s32) spin_min;
    cfg->spin_max = spin_max;
}

void chexploder_entrypoint_9(Actor *actor, s32 idx, s32 value)
{
    ExploderMem *head = actor_getAdditionalMem(actor, 0);
    head->unk18[idx] = value;
    if (head->unk18[0] < idx) {
        head->unk18[0] = idx;
    }
}

void chexploder_entrypoint_10(Actor *actor, s16 *ids)
{
    ExploderMem *head;
    ExploderPiece *piece;
    s32 i;
    s32 j;
    s32 found;

    head = actor_getAdditionalMem(actor, 0);
    piece = actor_getAdditionalMem(actor, 1);
    for (i = 0; i < head->piece_count; i++) {
        found = 0;
        for (j = 0; ids[j] != -1; j++) {
            if (piece->bone == ids[j]) {
                found = 1;
                break;
            }
        }
        piece->active = found;
        piece++;
    }
}

void chexploder_entrypoint_11(Actor *actor, s16 *ids)
{
    ExploderMem *head;
    ExploderPiece *piece;
    s32 i;
    s16 *entry;

    head = actor_getAdditionalMem(actor, 0);
    piece = actor_getAdditionalMem(actor, 1);
    for (i = 0; i < head->piece_count; i++, piece++) {
        if (*ids != -1) {
            entry = ids;
            do {
                if (piece->bone == *entry) {
                    piece->active = 0;
                    break;
                }
                entry++;
            } while (*entry != -1);
        }
    }
}

void chexploder_entrypoint_12(Actor *actor, s32 radius)
{
    ExploderMem *head;
    head = actor_getAdditionalMem(actor, 0);
    head->radius = actor->scale * radius;
}

void chexploder_entrypoint_13(Actor *actor, s32 sound)
{
    ExploderMem *head;
    head = actor_getAdditionalMem(actor, 0);
    head->impact_sound = sound;
}

void chexploder_entrypoint_14(Actor *actor, s32 max_bounces)
{
    ((ExploderMem *) actor_getAdditionalMem(actor, 0))->max_bounces = max_bounces;
}

void chexploder_entrypoint_15(Actor *actor, s32 dust_kind, f32 dust_scale)
{
    ExploderMem *head;

    head = actor_getAdditionalMem(actor, 0);
    head->dust_kind = dust_kind;
    head->dust_scale = dust_scale;
}

void chexploder_entrypoint_16(Actor *actor, s32 value)
{
    ExploderMem *anim;

    anim = actor_getAdditionalMem(actor, 0);
    anim->unk14 = value;
    func_80103140(actor, anim->unk14, anim->unk16);
}
