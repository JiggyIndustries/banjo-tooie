#include "common.h"
#include "ch/light/fader.h"
#include "core1/trig.h"
#include "core2/particle/particle.h"
#include "core2/map/mapModel.h"
#include "core2/collision/dispatch.h"
#include "core2/vtx/gclights.h"
#include "core2/asset.h"
#include "core2/time.h"
#include "core2/sprite/render.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/float_asm.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actoranim.h"
#include "core2/actormodel.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actormove.h"
#include "core2/rand.h"
#include "memory.h"
#include "su/baddieaudioquick.h"
#include "su/baddiefind.h"
#include "su/baddieskeleton.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
} KlungoPhialData;

#define KLUNGOPHIAL_DATA(a) ((KlungoPhialData *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ f32 unk10;
} KlungoPhialMem;

// Trail/splash sprite record (0x24 bytes) kept by the helper actor 0x423.
typedef struct {
    /* 0x00 */ f32 pos[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 frame;
    /* 0x14 */ f32 delay;
    /* 0x18 */ f32 scale;
    /* 0x1C */ f32 speed;
    /* 0x20 */ f32 rotation;
} PhialRecord;
typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ PhialRecord entries[50];
} KlungoPhialTrailMem;
extern void func_8010D12C(s32, f32 *, f32, s32);
void func_808003C8_chklungophial(Actor *actor, s32 impact);
s32 func_808006B4_chklungophial(Actor *actor, f32 *out_pos, f32 *out_rot);
s32 func_80800AEC_chklungophial(Actor *param_0, f32 *param_1, f32 param_2);

void func_80800204_chklungophial(Actor *actor);
void func_80800018_chklungophial(Actor *actor);
s32 func_8080038C_chklungophial(Actor *actor, s32 msg, s32 unused);
void func_80800828_chklungophial(Actor *actor);
void func_808009BC_chklungophial(Actor *actor, GraphicsBuffers *gfx);
void func_80800820_chklungophial(Actor *arg0);
s32 func_80800980_chklungophial(Actor *actor, s32 msg, s32 unused);

ActorData D_80800C30_chklungophial = {MARKER_332_KLUNGO_POTION, PROP_422_KLUNGO_POTION, ASSET_708_MODEL_KLUNGO_POTION, 1, NULL, func_80800204_chklungophial, func_80105834, actor_draw,
    0, 0, 1.0f, 0, 0, {{0, 68}}, NULL, func_80108ED0, 0x14, 0, func_80800018_chklungophial,
    actor_new, {{0, 0}}, func_8080038C_chklungophial, NULL};
ActorData D_80800C78_chklungophial = {MARKER_333_KLUNGO_PHIAL_TRAIL, PROP_423_KLUNGO_PHIAL_TRAIL, 0xFFFF, 1, NULL, func_80800828_chklungophial, func_80105834, func_808009BC_chklungophial,
    0, 0, 0.0f, 0, 0, {{2, 1028}}, NULL, NULL, 0x70C, 0, func_80800820_chklungophial,
    actor_new, {{-32768, 8194}}, func_80800980_chklungophial, NULL};
s32 D_80800CC0_chklungophial[3] = {255, 255, 128};
s16 D_80800CCC_chklungophial[8] = {19, SFX_601_UNKNOWN, 13, 243, 268, 2, 0, 0};
s16 D_80800CDC_chklungophial[30] = {
    29, ASSET_7B0_MODEL_KLUNGO_POTION_SHARD, 22, 1414, 43, 307, 409, 39, 200, 200, 400, 400, 45, 500, 600, 27, -1000, -800, 34,
    256, 307, 128, 153, 21, 0, 204, 14, 30, 50, 0
};
s16 D_80800D18_chklungophial[8] = {19, SFX_48D_GLASS_BREAKING_7, 24, 13, 345, 371, 0, 0};
s16 D_80800D28_chklungophial[20] = {29, ASSET_9DD_SPRITE_SMOKE_1, 34, 384, 512, 512, 640, 21, 0, 153, 25, 0, 7, 43, 307, 358, 32, -1, 16608, 0};
s16 D_80800D50_chklungophial[14] = {19, SFX_4DC_SIZZLING_NOISE, 13, 256, 281, 21, 38, 128, 102, 1, 800, 3500, 0, 0};
s16 D_80800D6C_chklungophial[18] = {272, 29, ASSET_821_MODEL_PARTICLE_UNKNOWN, 43, 512, 640, 34, 384, 512, 1152, 1280, 21, 0, 128, 51, 3, 0, 0};
s16 D_80800D90_chklungophial[30] = {
    1040, 29, ASSET_9DD_SPRITE_SMOKE_1, 27, 150, 175, 11, 20, 40, 0, 0, 32, -1, -16288, 34, 102, 128, 153, 179, 21, 0,
    153, 42, 0, 10, 256, 384, 15, 0, 0
};
s16 D_80800DCC_chklungophial[10] = {19, SFX_41F_ORANGE_SPLAT, 24, 13, 166, 192, 0, 0, 0, 0};

ActorData* chklungophial_entrypoint_0(void)
{
    return &D_80800C30_chklungophial;
}
ActorData* chklungophial_entrypoint_1(void)
{
    return &D_80800C78_chklungophial;
}
// Throw the phial at the player's predicted position and attach a light.
void func_80800018_chklungophial(Actor *actor)
{
    s32 i;
    f32 target[3];
    KlungoPhialMem *data;
    f32 trail_pos[3];

    data = actor_getAdditionalMem(actor, 0);
    func_8010D12C(character_getActiveIndex(), target, actor->unk58, 5);
    for (i = 0; i < 3; i++) {
        KLUNGOPHIAL_DATA(actor)->unk10[i] =
            (target[i] - actor->position[i]) / KLUNGOPHIAL_DATA(actor)->unkC;
    }
    KLUNGOPHIAL_DATA(actor)->unk10[1] += 400.0f * KLUNGOPHIAL_DATA(actor)->unkC;
    actor->unk50 = (rand_percentChance(0.5f) ? -1.0f : 1.0f) * rand_fBounded(250.0f, 350.0f);
    actor->unk54 = (rand_percentChance(0.5f) ? -1.0f : 1.0f) * rand_fBounded(150.0f, 250.0f);
    ml_vec3f_copy(data->unk0, actor->position);
    data->unk10 = 0.15f;
    data->unkC = light_createNew();
    light_setColors(data->unkC, D_80800CC0_chklungophial);
    func_800C8E54(data->unkC, 250.0f, 600.0f);
    light_setPosition(data->unkC, actor->position);
    // Spawn the trail actor if none exists yet.
    if (!_subaddiefind_entrypoint_2(PROP_423_KLUNGO_PHIAL_TRAIL, 0)) {
        ml_vec3f_clear(trail_pos);
        func_80108A30(0x423, trail_pos, 0.0f, 0x32);
    }
}

void func_80800204_chklungophial(Actor *actor)
{
    KlungoPhialMem *data;
    f32 dt;
    Actor *trail;
    f32 bone_pos[3];
    data = actor_getAdditionalMem(actor, 0);
    if (timer_reachedZero(&data->unk10))
        _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80800CCC_chklungophial);
    if (actor->unk70_10 == 1) {
        dt = time_getDelta();
        trail = _subaddiefind_entrypoint_2(PROP_423_KLUNGO_PHIAL_TRAIL, 0);
        actor->rotation[1] =
            ml_normalizeAngle_f(dt * actor->unk50 + actor->rotation[1]);
        actor->rotation[0] =
            ml_normalizeAngle_f(dt * actor->unk54 + actor->rotation[0]);
        KLUNGOPHIAL_DATA(actor)->unk10[1] -= 800.0f * dt;
        if (func_8010B990(actor, 0x400007) & 0x20)
            func_808003C8_chklungophial(actor, 1);
        if (rand_percentChance(0.6f) && trail) {
            _subaddieskeleton_entrypoint_3(actor->unk0, 4, bone_pos);
            func_80800AEC_chklungophial(trail, bone_pos, 0.0f);
        }
    }
    // Out of map bounds: delete the stray phial and its light.
    if (!func_800BFA1C(actor->position)) {
        actor_mark_delete(actor);
        if (data->unkC) {
            func_800C8B84(data->unkC);
            data->unkC = 0;
        }
    }
    if (data->unkC)
        light_setPosition(data->unkC, actor->position);
}

s32 func_8080038C_chklungophial(Actor *actor, s32 msg, s32 unused)
{
    if (msg == EVENT_40_ACTOR_KILLED) {
        func_808003C8_chklungophial(actor, 0);
    } else {
        return 0;
    }
    return 1;
}

// Break the phial: particles, sounds, light fade, then remove it.
// impact == 1: hit by locomotion (splash and trail sprites); otherwise a small puff.
void func_808003C8_chklungophial(Actor *actor, s32 impact)
{
    f32 pos[3];
    Vec3f unk_0;
    Actor *trail;
    KlungoPhialMem *data;
    Vec3f rot;
    Emitter *particle;
    s32 i;
    f32 delay;
    f32 angle;
    f32 splash_pos[3];
    f32 radius;
    f32 delay_step;

    data = actor_getAdditionalMem(actor, 0);
    func_80103DFC(actor, pos);
    ml_vec3f_copy(unk_0.f, pos);
    ml_translateAngleDist(unk_0.f, func_800F1DF4(actor->position, data->unk0),
                  actor->scale * 60.0f);
    unk_0.pos.y -= actor->scale * 40.0f;
    func_800BBCB8(pos, unk_0.f, actor->scale, 10, D_80800CDC_chklungophial);
    _subaddieaudioquick_entrypoint_2(actor, pos, D_80800D18_chklungophial);
    _subaddieaudioquick_entrypoint_2(actor, pos, D_80800D50_chklungophial);
    if (impact == 1) {
        trail = _subaddiefind_entrypoint_2(PROP_423_KLUNGO_PHIAL_TRAIL, 0);
        if (func_808006B4_chklungophial(actor, pos, rot.f)) {
            particle =
                func_800BABB8(0, pos, NULL, actor->scale * 0.25f, D_80800D6C_chklungophial);
            func_800BA77C(particle, (s16) rot.pos.x, (s16) rot.pos.y, (s16) rot.pos.z);
            func_800BA22C(particle, 1);
        }
        func_800BABB8(0, pos, NULL, actor->scale, D_80800D90_chklungophial);
        _subaddieaudioquick_entrypoint_2(actor, pos, D_80800DCC_chklungophial);
        if (trail != NULL) {
            delay = 0.35f;
            for (i = 0; i < 6; i++) {
                angle = rand_fBounded(0.0f, 359.0f);
                radius = rand_fBounded(5.0f, 80.0f);
                ml_vec3f_getVecFromYaw(splash_pos, angle, radius);
                ml_vec3f_add(splash_pos, pos);
                func_80800AEC_chklungophial(trail, splash_pos, delay);
                delay_step = rand_fBounded(0.1f, 0.2f);
                delay += delay_step;
            }
        }
    } else {
        func_800BBCB8(pos, pos, 1.0f, 2, D_80800D28_chklungophial);
    }
    if (data->unkC != 0) {
        data->unkC = _chlightfader_entrypoint_1(data->unkC, 1.5f, 2);
    }
    actor_mark_delete(actor);
    actor_disableCollision(actor);
}

// Trace from behind to ahead of the phial; on a hit fill out_pos and out_rot.
s32 func_808006B4_chklungophial(Actor *actor, f32 *out_pos, f32 *out_rot)
{
    f32 from[3];
    f32 to[3];
    f32 normal[3];
    f32 step;
    f32 *pos;
    pos = actor->position;
    ml_vec3f_copy(from, pos);
    step = time_getDelta() * -6.0f;
    ml_vec3f_translate_scale(from, KLUNGOPHIAL_DATA(actor)->unk10, step);
    ml_vec3f_copy(to, pos);
    step = time_getDelta() * 3.0f;
    ml_vec3f_translate_scale(to, KLUNGOPHIAL_DATA(actor)->unk10, step);
    if (func_800C6A7C(from, to, normal, actor->unk14)) {
        if (func_800F1988(normal, out_rot, out_rot + 1)) {
            out_rot[2] = 0.0f;
            ml_vec3f_copy(out_pos, to);
            return 1;
        }
        if (mlAbsF(normal[0]) < 0.0001f && mlAbsF(normal[2]) < 0.0001f &&
            mlAbsF(normal[1]) > 0.9999f) {
            ml_vec3f_clear(out_rot);
            ml_vec3f_copy(out_pos, to);
            return 1;
        }
    }
    return 0;
}

void func_80800820_chklungophial(Actor *arg0) 
{
}
// Trail actor: ages the sprite records and removes finished ones.
void func_80800828_chklungophial(Actor *actor)
{
    s32 count;
    f32 dt = time_getDelta();
    KlungoPhialTrailMem *list = actor_getAdditionalMem(actor, 0);
    PhialRecord *entry = list->entries;
    s32 i = 0;

    while (i < list->count) {
        if (timer_reachedZero_dupe(&entry->delay)) {
            if (timer_reachedZero_dupe(&entry->unkC))
                entry->frame += dt * 15.0f;
            if (entry->frame > 11.0f) {
                // Remove by copying the last record over this one.
                rare_memcpy(entry, &list->entries[list->count - 1], 0x24);
                list->count--;
                continue;
            }
            entry->pos[1] += dt * entry->speed;
        }
        entry++;
        i++;
    }
    if (actor->unk70_10 == 2) {
        count = list->count;
        switch (count) {
            case 0:
                actor_mark_delete(actor);
        }
    }
}

s32 func_80800980_chklungophial(Actor *actor, s32 msg, s32 unused)
{
    if (msg == EVENT_4F_FINISHED) {
        func_80101FDC(actor, 2);
    } else {
        return 0;
    }
    return 1;
}

void func_808009BC_chklungophial(Actor *actor, GraphicsBuffers *gfx)
{
    KlungoPhialTrailMem *data;
    s32 i;
    PhialRecord *entry;
    ImageStruct *sprite;
    f32 scale[3];
    s32 unk_0;

    data = actor_getAdditionalMem(actor, 0);
    entry = data->entries;
    actor->unk7C_12 = 1;
    if (data->count) {
        sprite = asset_load(ASSET_9CF_SPRITE_KLUNGO_PHIAL_TRAIL);
        func_800E2588(1);
        func_800E2594(gfx, sprite);
        func_800E24D8(1);
        for (i = 0; i < data->count; i++, entry++) {
            if (entry->delay == 0.0f) {
                ml_vec3f_assign_value(scale, entry->scale, entry->scale,
                              entry->scale);
                func_800E2530(entry->rotation);
                func_800E2720(gfx, (s32) entry->frame, 0, entry->pos, scale, 255);
            }
        }
        func_800E2A14(gfx);
    }
}

// Add a sprite record at pos with the given start delay; 0 when the list is full.
s32 func_80800AEC_chklungophial(Actor *actor, f32 *pos, f32 delay)
{
    PhialRecord *entry;
    KlungoPhialTrailMem *list;

    list = actor_getAdditionalMem(actor, 0);
    if (list->count == 50) {
        return 0;
    }
    entry = &list->entries[list->count];
    bzero(entry, 0x24);
    ml_vec3f_copy(entry->pos, pos);
    entry->unkC = rand_fBounded(0.55f, 1.25f);
    entry->frame = 0.0f;
    entry->delay = delay;
    entry->scale = rand_fBounded(0.85f, 1.15f);
    entry->speed = rand_fBounded(40.0f, 80.0f);
    entry->rotation = rand_fBounded(0.0f, 359.0f);
    list->count++;
    return 1;
}
