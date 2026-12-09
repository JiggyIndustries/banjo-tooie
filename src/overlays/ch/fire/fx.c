#include "common.h"
#include "ch/hot/waterpoolbits.h"
#include "ch/light/fader.h"
#include "core2/sfx/source.h"
#include "core2/vtx/gclights.h"
#include "core2/asset.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/sprite/render.h"
#include "core2/viewport.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/mlmtxf.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/1EDC7B0.h"
#include "core2/actorplayer.h"
#include "core2/rand.h"
#include "memory.h"
#include "su/baddieaudioloop.h"
#include "su/baddiefind.h"
#include "su/baddielink.h"
#include "su/baddiezone.h"

typedef struct {
    /* 0x00 */ f32 frame;
    /* 0x04 */ s16 rise_speed;
    /* 0x06 */ s16 flip;
    /* 0x08 */ s16 pos[3];
    /* 0x0E */ s16 unk_E;
    /* 0x10 */ f32 scale;
} FireParticle;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ f32 scale;
    /* 0x08 */ s16 count;
    /* 0x0A */ s16 limit;
    /* 0x0C */ s16 capacity;
    /* 0x0E */ s16 slow_spawn;
    /* 0x10 */ u16 flags;
    /* 0x12 */ s16 size;
    /* 0x14 */ u16 sound_near;
    /* 0x16 */ u16 sound_far;
    /* 0x18 */ BaddieLink link;
    /* 0x20 */ FireParticle parts[1];
} FireFxMem;

// Sound limiter (actor 0x289).
typedef struct {
    /* 0x00 */ s32 max_audible;
    /* 0x04 */ s32 count;
    /* 0x08 */ BaddieLink links[16];
} FireFxLimiterMem;
void func_8080116C_chfirefx(Actor *limiter, Actor *fire);
void chfirefx_entrypoint_2(Actor *param_0, f32 param_1, f32 param_2, s32 param_3, s32 param_4);
s32 func_80800884_chfirefx(Actor *actor);
void func_80800C18_chfirefx(Actor *actor);
void func_80800E9C_chfirefx(Actor *actor);
extern void _chfirefx_entrypoint_3(Actor *);
extern void _chfirefx_entrypoint_4(Actor *, GraphicsBuffers *);
extern s32 _chfirefx_entrypoint_5(Actor *, s32, s32);

void func_80800018_chfirefx(Actor *actor);
void func_80800F7C_chfirefx(Actor *actor);
void func_80800F00_chfirefx(Actor *actor);

ActorData D_80801200_chfirefx = {
    MARKER_314_FIRE_FX, PROP_3AC_FIRE_FX, 0xFFFF, 2, NULL, _chfirefx_entrypoint_3, func_80105834, _chfirefx_entrypoint_4, 0xED8,
    0, 0.0f, 0, 0, {{2, 0}}, NULL, NULL, 0, 0, func_80800018_chfirefx, actor_new, {{-0x8000,
    25602}}, _chfirefx_entrypoint_5, NULL
};
ActorData D_80801248_chfirefx = {MARKER_158_GENERIC, PROP_289_FIRE_FX_SOUND_LIMITER, 0, 1, NULL, func_80800F7C_chfirefx, func_80102EC0, func_8010A730, 0, 0,
    0.0f, 0, 0, {{0, 0}}, NULL, NULL, 0x88, 0, func_80800F00_chfirefx, actor_new,
    {{-32768, 11778}}, NULL, NULL};
s16 D_80801290_chfirefx[12] = {0x13, SFX_483_FIRE_CRACKING, 0x206, 0x7,   0x16, 0x1F40,
                               0xE,  0x133, 0x170, 0x180, 0x3,  0x0};
s32 D_808012A8_chfirefx[6] = {255, 192, 64, 0, 0, 0};

ActorData* chfirefx_entrypoint_0(void)
{
    return &D_80801200_chfirefx;
}
ActorData* chfirefx_entrypoint_1(void)
{
    return &D_80801248_chfirefx;
}
// Spawn entrypoint: reads the spawn parameters off the actor.
void func_80800018_chfirefx(Actor *actor)
{
    s32 flags;
    flags = 0xD;
    if (actor->unk74_6) {
        flags = 0x2D;
    }
    actor->unk74_6 = 0;
    chfirefx_entrypoint_2(actor, actor->scale, (f32) actor->unk74_7,
                          (s32) actor->rotation[1], flags);
}

// Init: allocates the particle pool and links this fire to the sound limiter.
void chfirefx_entrypoint_2(Actor *actor, f32 scale, f32 size, s32 capacity, s32 flags)
{
    FireFxMem *data;
    Actor *limiter;

    data = actor_reallocAdditionalMem(actor, 0, capacity * 0x14 + 0x20);
    data->capacity = capacity;
    data->count = 0;
    data->limit = data->count;
    data->slow_spawn = 0;
    data->scale = scale;
    data->flags = flags;
    data->size = (s32) size;
    data->sound_near = (u32) (scale * 150.0f);
    data->sound_far = (u32) (scale * 850.0f);
    if ((flags & 8) && size <= 70.0f) {
        data->slow_spawn = 1;
    }
    if (flags & 0x10) {
        data->slow_spawn = 1;
    }
    limiter = _subaddiefind_entrypoint_2(PROP_289_FIRE_FX_SOUND_LIMITER, 0);
    _subaddielink_entrypoint_1(&data->link, limiter != NULL ? limiter->unk0 : NULL);
    actor->unk64_20 = map_getCurrent() == MAP_ED_JRL_JOLLYS;
}

// Update: ramps the particle limit, spawns/ages/moves particles, updates light and sound.
void chfirefx_entrypoint_3(Actor *actor)
{
    s32 i;
    FireFxMem *data;
    s32 player;
    f32 dt;
    f32 rates[2];
    FireParticle *part;
    f32 scaled_dt;
    FireParticle *parts;
    // Matching: the u32 holder keeps 2 in s1; s32 or a literal is worse.
    u32 k0 = 2;
    // BUG: pos is written as three floats, two past the end.
#ifdef AVOID_UB
    f32 pos[3];
#else
    f32 pos[1]; // three floats: the last two lie over k0 and parts, which are only in registers
#endif
    f32 push[3];

    data = actor_getAdditionalMem(actor, 0);
    player = character_getActiveIndex();
    timer_reachedZero(&actor->unk58);
    switch (actor->unk70_10) {
        case 2:
            data->limit += 2;
            if (data->limit >= data->capacity) {
                data->limit = data->capacity;
            }
            if ((data->flags & 4) && func_800F6438(player) && !func_800F6AA4(player) &&
                func_800F6478(player) && func_8010CEF8(actor, data->size) &&
                k0 == func_800F7B9C(player, 0x51)) {
                _chhotwaterpoolbits_entrypoint_5(actor, 0.75f);
            }
            break;
        case 1:
            data->limit -= 2;
            if (data->limit < 0) {
                data->limit = 0;
            }
    }
    if (func_80800884_chfirefx(actor)) {
        dt = time_getDelta();
        scaled_dt = data->scale * dt;
        rates[1] = scaled_dt * 50.0f;
        rates[0] = scaled_dt * 400.0f;
        part = parts = data->parts;
        for (i = 0; i < data->count;) {
            part->frame += dt * 15.0f;
            if ((s32) part->frame >= 9) {
                data->count--;
                if (data->count > 0) {
                    rare_memcpy(part, &parts[data->count], 0x14);
                }
                continue;
            } else {
                part->rise_speed += rates[0];
                part->pos[1] += dt * part->rise_speed;
                ml_vec3s_to_vec3f(pos, part->pos);
                ml_vec3f_add(pos, actor->position);
                if ((0.4f * data->size) * (0.4f * data->size) <
                    ml_vec3f_horizontal_distance_squared_zero_likely(pos, actor->position)) {
                    ml_getdiff_vec3f(push, actor->position, pos);
                    push[1] = 0.0f;
                    ml_vec3f_set_length(push, rates[1]);
                    part->pos[0] += push[0];
                    part->pos[2] += push[2];
                }
                part++;
                i++;
            }
        }
    }
    if (data->flags & 1) {
        func_80800C18_chfirefx(actor);
    }
    func_80800E9C_chfirefx(actor);
}

// Draw: culls by view, then draws every particle as a sprite.
void chfirefx_entrypoint_4(Actor *actor, GraphicsBuffers *gfx)
{
    f32 size;
    FireFxMem *data;
    FireParticle *part;
    f32 *pos;
    f32 part_pos[3];
    f32 part_scale[3];
    s32 i;
    ImageStruct *sprite;
    data = actor_getAdditionalMem(actor, 0);
    pos = actor->position;
    if (!func_800E3E8C(pos, (ml_max_f(75.0f, data->size) * 2.5f) * 0.6f)) {
        return;
    }
    actor->unk7C_12 = 1;
    if (data->count) {
        part = data->parts;
        sprite = asset_load(ASSET_9CE_SPRITE_FIRE);
        func_800E2588(1);
        func_800E2594(gfx, sprite);
        func_800E24D8(1);
        for (i = 0; i < data->count; i++, part++) {
            size = (part->scale * data->scale) * 0.5f;
            ml_vec3s_to_vec3f(part_pos, part->pos);
            ml_vec3f_add(part_pos, pos);
            ml_vec3f_assign_value(part_scale, size, size, size);
            func_800E2720(gfx, (s32) part->frame, part->flip, part_pos,
                          part_scale, 0xC0);
        }
        func_800E2A14(gfx);
    }
}

s32 chfirefx_entrypoint_5(Actor *actor, s32 msg, s32 unk_2)
{
    FireFxMem *data;

    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            data = actor_getAdditionalMem(actor, 0);
            _subaddielink_entrypoint_3(&data->link);
            data->unk0 = 0;
            if (data->flags & 1) {
                func_80800C18_chfirefx(actor);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

// Sets the radii used for the fire sound.
void chfirefx_entrypoint_6(Actor *actor, s16 sound_near, s16 sound_far)
{
    FireFxMem *data = actor_getAdditionalMem(actor, 0);
    data->sound_near = sound_near;
    data->sound_far = sound_far;
}

// Spawns up to 2 new particles per call while below the current limit.
s32 func_80800884_chfirefx(Actor *actor)
{
    FireFxMem *data;
    FireParticle *particle;
    f32 cam_pos[3];
    f32 offset[3];
    s32 spawned;
    f32 angle;
    f32 angle_jitter;

    data = actor_getAdditionalMem(actor, 0);
    spawned = 0;

    if (data->count >= data->limit) {
        return 1;
    }

    if (data->slow_spawn == 1) {
        if (actor->unk58 != 0.0f) {
            return 1;
        }
        actor->unk58 = 0.06f;
    }

    viewport_getPosition_vec3f(cam_pos);

    while (data->count < data->limit && spawned < 2) {
        particle = &data->parts[data->count];
        particle->frame = 0.0f;
        particle->rise_speed = (s32) (data->scale * rand_iBounded(30, 40));
        particle->scale = rand_fBounded(0.8f, 1.2f);
        particle->flip = rand_percentChance(0.5f);
        angle = func_800F1DF4(actor->position, cam_pos);
        angle_jitter = rand_fBounded(-90.0f, 90.0f);
        ml_vec3f_getVecFromYaw(offset, angle_jitter + angle,
                      rand_fBounded(data->size * 0.25f, data->size));
        ml_vec3f_to_vec3s(particle->pos, offset);
        data->count++;
        spawned++;
    }

    return 1;
}

// Starts or stops the looping fire sound depending on state and distance to the camera.
void func_80800AA8_chfirefx(Actor *actor)
{
    FireFxMem *data;
    f32 cam_pos[3];
    s32 audible;

    data = actor_getAdditionalMem(actor, 0);
    audible = (actor->unk70_10 == 2);

    if (actor->unk64_20) {
        audible &= (flag_getValue(JRL_JOLLYS_SPECIFIC_FLAG_0_JUKEBOX_PLAYING) == 0);
    }

    func_8010D640(cam_pos);

    if (audible &&
        (f32) (data->sound_far * data->sound_far) < ml_vec3f_distance_sq(cam_pos, actor->position)) {
        audible = 0;
    }

    if (audible) {
        if (actor->unk5F == 0) {
            actor->unk5F = sfxsource_runCommandList(actor->unk5F, actor->position, D_80801290_chfirefx);
        }
        if (actor->unk5F) {
            sfxsource_runCommandList(actor->unk5F, actor->position, NULL);
            sfxsource_set_fade_distances(actor->unk5F, (f32) (u32) data->sound_near, (f32) (u32) data->sound_far);
            func_800C3BDC(actor->unk5F);
        }
    } else {
        _subaddieaudioloop_entrypoint_2(actor);
    }
}

// Creates, moves, colors and fades the flickering point light.
void func_80800C18_chfirefx(Actor *actor)
{
    FireFxMem *data;
    f32 light_pos[3];
    s32 created;
    s32 visible;
    s32 light_type;
    s32 color[3];

    data = actor_getAdditionalMem(actor, 0);
    created = 0;
    if (data->count == 0) {
        if (data->unk0) {
            data->unk0 = _chlightfader_entrypoint_1(data->unk0, 1.6f, 1);
        }

    } else {
        if (data->unk0 == 0) {
            light_type = 9;
            data->unk0 = light_createNew();
            if (!(data->flags & 0x20)) {
                light_type = 11;
            }
            func_800C8F64(data->unk0, light_type);
            func_800C8E54(data->unk0, ml_max_f(75.0f, data->size) * 2.5f,
                          (ml_max_f(75.0f, data->size) * 2.5f) * 3.0f);
            ml_vec3f_copy(light_pos, actor->position);
            light_pos[1] += data->size * 0.4f;
            light_setPosition(data->unk0, light_pos);
            created = 1;
        }

        visible =
            actor->unk7C_12 ||
            func_8010CAC0(actor->position,
                          (s32) ((ml_max_f(75.0f, data->size) * 2.5f) * 3.0f));

        if (actor->unk78) {
            if (!_subaddiezone_entrypoint_1(actor)) {
                visible = 0;
            }
        }

        if (created || visible) {
            if (!actor->unk74_5) {
                ml_vec3f_copy(light_pos, actor->position);
                light_pos[1] += data->size * 0.4f;
                light_setPosition(data->unk0, light_pos);
            }
            func_800F2F60(color, D_808012A8_chfirefx, rand_fBounded(0.8f, 1.0f));
            light_setColors(data->unk0, color);
        }
    }
}

// Registers with the sound limiter if one is linked, otherwise handles sound itself.
void func_80800E9C_chfirefx(Actor *actor)
{
    Actor *limiter;

    limiter = _subaddielink_entrypoint_4(&((FireFxMem *) actor_getAdditionalMem(actor, 0))->link);
    if (limiter == NULL || actor->unk70_10 != 2) {
        func_80800AA8_chfirefx(actor);
    } else {
        func_8080116C_chfirefx(limiter, actor);
    }
}

void func_80800F00_chfirefx(Actor *actor)
{
    FireFxLimiterMem *data;
    s32 i;
    data = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < 16; i++) {
        _subaddielink_entrypoint_0(&data->links[i]);
    }
    data->count = 0;
    data->max_audible = (s32) actor->rotation[1];
}

// Sound limiter: only the nearest max_audible linked fires get to play their sound.
void func_80800F7C_chfirefx(Actor *actor)
{
    Actor *fires[16];
    s32 i;
    s32 j;
    s32 num;
    f32 dist[16];
    f32 cam_pos[3];
    FireFxLimiterMem *data;
    f32 tmp_dist;
    Actor *tmp_actor;

    data = actor_getAdditionalMem(actor, 0);
    for (i = 0, num = 0; i < data->count; i++) {
        fires[num] = _subaddielink_entrypoint_4(&data->links[i]);

        if (fires[num] != NULL) {
            num++;
        }
    }
    func_80103110(actor, 0);
    data->count = 0;
    if (num == 0) {
        return;
    }
    if (data->max_audible >= num) {
        for (i = 0; i < num; i++) {
            func_80800AA8_chfirefx(fires[i]);
        }
        return;
    }
    func_8010D254(cam_pos);
    for (i = 0; i < num; i++) {
        dist[i] = ml_vec3f_distance_sq(cam_pos, fires[i]->position);
    }
    for (j = 1; j < num; j++) {
        i = j;
        while (i > 0 && dist[i] < dist[i - 1]) {
            tmp_dist = dist[i];
            dist[i] = dist[i - 1];
            dist[i - 1] = tmp_dist;
            tmp_actor = fires[i];
            fires[i] = fires[i - 1];
            fires[i - 1] = tmp_actor;
            i--;
        }
    }
    for (i = 0; i < data->max_audible; i++) {
        func_80800AA8_chfirefx(fires[i]);
    }
}

// Adds a fire to the limiter's link list for this frame.
void func_8080116C_chfirefx(Actor *limiter, Actor *fire)
{
    FireFxLimiterMem *data;

    data = actor_getAdditionalMem(limiter, 0);
    _subaddielink_entrypoint_1(&data->links[data->count++], fire->unk0);
    func_80103110(limiter, 1);
}
