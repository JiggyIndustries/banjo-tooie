#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1ED4E30.h"
#include "core2/rand.h"
#include "core2/1E93280.h"
#include "core2/1EA1DA0.h"
#include "core2/1EAF950.h"
#include "core2/1EB2840.h"
#include "core2/1EBB4F0.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECBCC0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EE5DF0.h"
#include "su/mumbofx.h"

typedef struct {
    /* 0x00 */ s32 rgb[3];
} MumboColor;
int sumumbofx_entrypoint_13(MumboFx *fx);
void sumumbofx_entrypoint_20(MumboFx *fx, f32 duration);
f32 sumumbofx_entrypoint_26(MumboFx *fx);

// TU-NOTE: .data of this overlay is defined here in C; values are taken from the ROM.
Vec3f D_808014D0_sumumbofx = {{0.0f, 0.0f, 0.0f}};
MumboColor D_808014DC_sumumbofx = {{0, 0, 0}};

// The component lives in an actor slot: a 0x64-byte header followed by `count` sparkles of 0x2C bytes.
void sumumbofx_entrypoint_0(Actor *actor, u32 slot, s32 count, s16 sound)
{
    MumboFx *fx;
    func_80100074(actor, slot, count * 44 + 0x64);
    fx = actor_getAdditionalMem(actor, slot);
    fx->sprite = sound;
    fx->count = count;
    ml_vec3f_copy(fx->position, actor->position);
    fx->distance_fade = 0;
}

// Frees the component and stops its music and light.
void sumumbofx_entrypoint_1(Actor *actor, u32 slot)
{
    MumboFx *fx;
    fx = actor_getAdditionalMem(actor, slot);
    if (fx->light_id) {
        sumumbofx_entrypoint_13(fx);
    }
    switch (fx->music_mode) {
        case 1:
            break;
        case 2:
            func_800FCAE0(0x1C, 0, 0x4E20);
            func_800FCA90(0x1C);
    }
    func_80100074(actor, slot, 0);
}

// Resets the component state and randomises all sparkles.
void sumumbofx_entrypoint_2(MumboFx *fx)
{
    s32 i;
    MumboSpark *spark;

    fx->spawned = 0;
    fx->unk5C = 0;
    fx->mode = 0;
    fx->light_id = 0;
    fx->drawn = 0;
    fx->music_mode = 2;
    fx->tint_strength = -1;
    fx->time_left = 0.0f;
    fx->duration = 0.0f;
    fx->spawn_timer = 0.0f;
    fx->intensity = 0.0f;
    fx->scale = 1.0f;
    for (i = 0, spark = fx->sparks; i < fx->count;
         i++, spark++) {
        spark->scale = 0.0f;
        spark->period = rand_fBounded(0.4f, 0.8f);
        spark->phase = rand_fBounded(0, spark->period);
        spark->angle = rand_fBounded(0.0f, 359.0f);
        spark->height = 0.0f;
        spark->spin_speed = rand_fBounded(8.0f, 16.0f);
        spark->rise_speed = rand_fBounded(8.0f, 16.0f);
    }
}

// Randomises all sparkles; offset is picked in [0, max_offset].
void sumumbofx_entrypoint_3(MumboFx *fx, f32 max_offset)
{
    s32 i;
    MumboSpark *spark = fx->sparks;
    for (i = 0; i < fx->count; i++, spark++) {
        spark->period = rand_fBounded(0.4f, 0.8f);
        spark->phase = rand_fBounded(0, spark->period);
        spark->angle = rand_fBounded(0.0f, 359.0f);
        spark->height = rand_fBounded(0.0f, max_offset);
        spark->spin_speed = rand_fBounded(8.0f, 16.0f);
        spark->rise_speed = rand_fBounded(8.0f, 16.0f);
    }
}

// Sets every sparkle and the whole effect to full intensity.
void sumumbofx_entrypoint_4(MumboFx *fx)
{
    s32 i;
    MumboSpark *spark;
    spark = fx->sparks;
    i = 0;
    fx->fade_total = 0.0f;
    if (fx->count > 0) {
        do {
            spark->fade = 1.0f;
            i += 1;
            spark++;
            fx->fade_total = (f32) (fx->fade_total + 1.0f);
        } while (i < fx->count);
    }
    if (fx->intensity != 1.0f) {
        fx->intensity = 1.0f;
        fx->dirty = 1;
    }
}

// Blends a sparkle's position towards a point around the player, weighted by its fade value.
void func_808003E4_sumumbofx(MumboSpark *spark, f32 max_height, f32 radius)
{
    f32 point[3];
    f32 player_pos[3];

    func_8010D254(player_pos);
    ml_vec3f_getVecFromYaw(point, spark->angle, radius);
    point[1] = spark->height * 0.75f;
    if (max_height < point[1]) {
        do {
            point[1] -= max_height;
        } while (max_height < point[1]);
    }
    ml_vec3f_add(point, player_pos);
    ml_vec3f_apply_scale(point, 1.0f - spark->fade);
    ml_vec3f_apply_scale(spark->pos, spark->fade);
    ml_vec3f_add(spark->pos, point);
}

// Fades sparkles in one by one; returns 1 when all are fully faded in.
s32 sumumbofx_entrypoint_5(MumboFx *fx, f32 spawn_time)
{
    s32 i;
    s32 done_count = 0;
    MumboSpark *spark;
    f32 fade;
    f32 raw_step;
    f32 step;
    spark = fx->sparks;
    fx->fade_total = 0.0f;
    for (i = 0; i < fx->count; i++, spark++) {
        if (fx->spawned >= i) {
            fade = spark->fade;
            if (fade < 0.98f) {
                raw_step = (1.0f - fade) * 0.075f;
                step = raw_step < 0.02f ? 0.02f : raw_step;
                spark->fade = fade + step;
            } else {
                spark->fade = 1.0f;
                done_count++;
            }
        }
        fx->fade_total += spark->fade;
    }
    fx->spawned = ml_map_f(fx->spawn_timer, 0.0f, spawn_time, 0.0f,
                                         (f32) fx->count);
    fx->spawn_timer += time_getDelta();
    if (done_count < fx->count)
        return 0;
    return 1;
}

// Advances a sparkle's phase and sets its scale from the effect mode and progress.
void func_8080060C_sumumbofx(MumboFx *fx, MumboSpark *spark, f32 progress)
{
    f32 scale;
    scale = (1.0f - spark->fade) * 0.25f + spark->fade * fx->scale;
    spark->phase += time_getDelta();
    if (spark->phase >= spark->period)
        spark->phase -= spark->period;
    switch (fx->mode) {
        case 2:
            progress = 1.0f - progress;
        case 1:
            spark->scale =
                (func_80013970(ml_map_f(spark->phase, 0.0f,
                                             spark->period, 0.0f, 180.0f)) *
                     0.7f +
                 0.3f) *
                (progress * scale);
            break;
        case 0:
            spark->fade += 0.02f;
            if (spark->fade > 1.0f)
                spark->fade = 1.0f;
        case 3:
            spark->scale =
                (func_80013970(ml_map_f(spark->phase, 0.0f,
                                             spark->period, 0.0f, 180.0f)) *
                     0.7f +
                 0.3f) *
                scale;
    }
}

// Updates sparkles first..last-1 as a column rising around the center.
void sumumbofx_entrypoint_6(MumboFx *fx, f32 max_height, f32 radius, s32 first, s32 last,
                            f32 *center, f32 *offset, f32 *unk_0)
{
    f32 progress;
    MumboSpark *spark;
    f32 *point;
    s32 i;
    u32 mode;
    // Matching: constant kept in a local so it becomes the left operand of beql.
    s32 k = 1;

    progress = sumumbofx_entrypoint_26(fx);
    spark = &fx->sparks[first];
    for (i = first; i < last; i++, spark++) {
        func_8080060C_sumumbofx(fx, spark, progress);
        point = spark->pos;
        spark->height += spark->rise_speed;
        if (max_height < spark->height) {
            spark->height = 0.0f;
            mode = fx->mode;
            if (k != mode && mode != 2) {
                spark->scale = 0.25f;
            }
        }
        spark->angle += spark->spin_speed;
        if (spark->angle > 359.0f) {
            spark->angle = 0.0f;
        }
        ml_vec3f_getVecFromYaw(point, spark->angle, radius);
        spark->pos[1] = spark->height;
        ml_vec3f_add(point, center);
        if (unk_0 != NULL) {
            func_800EF5A0(point, unk_0, spark->pos[0], spark->pos[1],
                          spark->pos[2]);
        }
        if (offset != NULL) {
            ml_vec3f_add(point, offset);
        }
        if (spark->fade < 1.0f) {
            func_808003E4_sumumbofx(spark, 125.0f, 40.0f);
        }
    }
    if (offset != NULL) {
        ml_vec3f_copy(fx->position, offset);
    }
}

// Updates sparkles first..last-1 as points swirling on a sphere around the center.
void sumumbofx_entrypoint_7(MumboFx *fx, f32 radius, s32 first, s32 last, f32 *center,
                            f32 *offset, f32 *unk_0)
{
    f32 progress;
    s32 i;
    MumboSpark *spark;
    f32 *point;

    progress = sumumbofx_entrypoint_26(fx);
    spark = &fx->sparks[first];
    for (i = first; i < last; i++) {
        func_8080060C_sumumbofx(fx, spark, progress);
        point = spark->pos;
        spark->height += spark->rise_speed * 0.15f;
        if (spark->height > 359.0f) {
            while (spark->height > 359.0f) {
                spark->height -= 360.0f;
            }
            if (fx->mode != 1 &&
                fx->mode != 2) {
                spark->scale = 0.25f;
            }
        }
        spark->angle += spark->spin_speed * 0.3f;
        if (spark->angle > 359.0f) {
            spark->angle = 0.0f;
        }
        func_800EF4E4(point, spark->height, spark->angle, 0.0f, 0.0f, radius);
        ml_vec3f_add(point, center);
        if (unk_0) {
            func_800EF5A0(point, unk_0, spark->pos[0], spark->pos[1],
                          spark->pos[2]);
        }
        if (offset) {
            ml_vec3f_add(point, offset);
        }
        if (spark->fade < 1.0f) {
            func_808003E4_sumumbofx(spark, 125.0f, 40.0f);
        }
        spark++;
    }
    if (offset) {
        ml_vec3f_copy(fx->position, offset);
    }
}

// Draws the sparkles.
void sumumbofx_entrypoint_8(MumboFx *fx, GraphicsBuffers *gfx)
{
    // Matching: unused local needed for the match.
    Vec3f unk_0 = *&D_808014D0_sumumbofx;
    f32 scale_vec[3];
    MumboSpark *spark;
    void *sprite;
    s32 i;
    f32 size;
    fx->drawn = 1;
    sprite = (void *) asset_load(fx->sprite);
    func_800E2588(2);
    func_800E2594(gfx, sprite);
    func_800E24D8(1);
    spark = fx->sparks;
    for (i = 0; i < fx->count; i++, spark++) {
        size = spark->scale;
        if (size > 0.005f) {
            ml_vec3f_assign_value(scale_vec, size, size, size);
            func_800E2720(gfx, 0, 0, spark->pos, scale_vec,
                          (s32) (fx->intensity * 127.0f + 128.0f));
        }
    }
    func_800E2A14(gfx);
}

// Applies the screen tint, scaled by the effect mode and the camera distance.
void sumumbofx_entrypoint_9(MumboFx *fx, GraphicsBuffers *unk_0)
{
    f32 factor;
    f32 cam_pos[3];
    f32 dist_sq;

    if (fx->tint_strength == -1) {
        return;
    }
    switch (fx->mode) {
        case 1:
            factor = ml_map_f(fx->time_left, fx->duration, 0.0f, 0.0f, 1.0f);
            break;
        case 0:
        case 3:
            factor = 1.0f;
            break;
        case 2:
            factor = ml_map_f(fx->time_left, fx->duration, 0.0f, 1.0f, 0.0f);
    }
    if (fx->distance_fade) {
        character_getCoords(character_getActiveIndex(), cam_pos);
        dist_sq = ml_vec3f_distance_sq(fx->center, cam_pos);
        if (!(dist_sq < fx->near_sq)) {
            if (fx->far_sq < dist_sq) {
                factor = 0.0f;
            } else {
                factor *= ml_map_f(dist_sq, fx->near_sq, fx->far_sq, 1.0f, 0.0f);
            }
        }
    } else { // Matching: the empty else block is needed for the match.
    }
    func_800B99CC(unk_0, fx->tint_strength * factor, fx->tint_color);
}

s32 sumumbofx_entrypoint_10(MumboFx *fx)
{
    return (s32) (255.0f - ((fx->intensity *
                             (fx->fade_total / (f32) fx->count)) *
                            255.0f));
}

int sumumbofx_entrypoint_11(MumboFx *fx, f32 *position)
{
    s16 light_id;
    light_id = fx->light_id;
    func_800C8CB8(light_id, position);
}

// Updates the point light colour from the effect intensity.
void func_80800F8C_sumumbofx(MumboFx *fx)
{
    s32 light_color[3];
    MumboColor black = D_808014DC_sumumbofx;

    func_800F3214(light_color, black.rgb,fx->light_color, fx->intensity);
    func_800C8E84(fx->light_id, light_color);
}

// Creates the point light.
void sumumbofx_entrypoint_12(MumboFx *fx, f32 *unk_0, f32 *unk_1, s32 *color)
{
    ml_vec3i_copy(fx->light_color, color);
    fx->light_id = func_800C8A98();
    func_80800F8C_sumumbofx(fx);
    sumumbofx_entrypoint_11(fx, unk_0);
    func_800C8D4C(fx->light_id, unk_1);
}

int sumumbofx_entrypoint_13(MumboFx *fx)
{
    s16 light_id;
    light_id = fx->light_id;
    func_800C8B84(light_id);
}

// Per-frame update: intensity, music volume, timer and light.
void sumumbofx_entrypoint_14(MumboFx *fx)
{
    // Matching: unused padding local needed for the match.
    f32 pad[2];
    f32 cam_pos[4];
    f32 tmp;
    f32 volume_scale;

    switch (fx->mode) {
        case 2:
            tmp = sumumbofx_entrypoint_26(fx);
            tmp = 1.0f - tmp;
            fx->dirty = tmp != fx->intensity;
            fx->intensity = tmp;
            break;
        case 1:
            tmp = sumumbofx_entrypoint_26(fx);
            fx->dirty = tmp != fx->intensity;
            fx->intensity = tmp;
    }
    if (fx->drawn && fx->intensity > 0.1f && fx->music_mode == 2) {
        if (fx->distance_fade) {
            character_getCoords(character_getActiveIndex(), cam_pos);
            tmp = ml_vec3f_distance_sq(fx->center, cam_pos);
            if (tmp < fx->near_sq) {
                volume_scale = 1.0f;
            } else if (fx->far_sq < tmp) {
                volume_scale = 0.0f;
            } else {
                volume_scale = ml_map_f(tmp, fx->near_sq,
                                             fx->far_sq, 1.0f, 0.0f);
            }
        } else {
            volume_scale = 1.0f;
        }
        func_800FCAE0(0x1C, (s32) (fx->intensity * 20000.0f * volume_scale), 500);
    }
    fx->drawn = 0;
    timer_reachedZero(&fx->time_left);
    if (fx->dirty) {
        fx->dirty = 0;
        if (fx->light_id) {
            func_80800F8C_sumumbofx(fx);
        }
    }
}

// Entrypoints 15 to 18 set the effect mode and the duration.
void sumumbofx_entrypoint_15(MumboFx *fx, f32 duration)
{
    fx->mode = 1;
    sumumbofx_entrypoint_20(fx, duration);
}

void sumumbofx_entrypoint_16(MumboFx *fx, f32 duration)
{
    fx->mode = 2;
    sumumbofx_entrypoint_20(fx, duration);
}

void sumumbofx_entrypoint_17(MumboFx *fx, f32 duration)
{
    fx->mode = 0;
    sumumbofx_entrypoint_20(fx, duration);
}

void sumumbofx_entrypoint_18(MumboFx *fx, f32 duration)
{
    fx->mode = 3;
    sumumbofx_entrypoint_20(fx, duration);
}

void sumumbofx_entrypoint_19(MumboFx *fx, unsigned int music_mode)
{
    fx->music_mode = music_mode;
}

void sumumbofx_entrypoint_20(MumboFx *fx, f32 duration)
{
    fx->time_left = duration;
    fx->duration = duration;
}

f32 sumumbofx_entrypoint_21(MumboFx *fx)
{
    return fx->time_left;
}

f32 sumumbofx_entrypoint_22(MumboFx *fx)
{
    return fx->intensity;
}

void sumumbofx_entrypoint_23(MumboFx *fx, f32 intensity)
{
    fx->intensity = intensity;
}

void sumumbofx_entrypoint_24(MumboFx *fx, float scale)
{
    fx->scale = scale;
}

void sumumbofx_entrypoint_25(MumboFx *fx, s32 strength, s32 *color)
{
    fx->tint_strength = strength;
    ml_vec3i_copy(fx->tint_color, color);
}

f32 sumumbofx_entrypoint_26(MumboFx *fx)
{
    return 1.0f - fx->time_left / fx->duration;
}

s32 sumumbofx_entrypoint_27(MumboFx *fx)
{
    return sumumbofx_entrypoint_21(fx) <= 0.0f;
}

// Enables fading with distance from the center: full inside near_dist, zero beyond far_dist.
int sumumbofx_entrypoint_28(MumboFx *fx, f32 *center, f32 near_dist, f32 far_dist)
{
    fx->distance_fade = 1;
    ml_vec3f_copy(fx->center, center);
    fx->near_sq = near_dist * near_dist;
    fx->far_sq = far_dist * far_dist;
}
