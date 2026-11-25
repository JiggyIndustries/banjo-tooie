#include "core2/1EE4270.h"
#include "ch/flamer.h"

extern f32 D_80136F20[3];
extern f32 D_80136F30[3];
extern f32 D_80136F40[3];

// The first part of ba_unknown_94_s.
typedef struct {
    /* 0x00 */ UNKfunc_800C68A0_ARG0 *unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ void (*unkC)(s32 arg0, void *arg1);
    /* 0x10 */ void (*unk10)(void *arg0);
    /* 0x14 */ s32 unk14;
    /* 0x18 */ u8 unk18[4];
    /* 0x1C */ void *unk1C;
    /* 0x20 */ f32 unk20[3][3];
    /* 0x44 */ f32 unk44[3];
    /* 0x50 */ Unk80132ED0 *unk50;
    /* 0x54 */ u8 unk54;
    /* 0x55 */ u8 unk55;
    /* 0x56 */ u8 unk56;
    /* 0x57 */ u8 unk57;
} CollisionAAC0;

// What the movement steps keep in the actorData of an actor.
typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 velocity[3];
    /* 0x1C */ f32 unk1C;
} ActorMotion;

// Unk80132ED0_2 with the type of its first member.
typedef struct {
    /* 0x00 */ Unk80132ED0 *marker;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ u16 unkA_1 : 15;
    /* 0x0A */ u16 unkA_0 : 1;
} CubeMarker;

// A triangle of a collision list.
typedef struct {
    /* 0x00 */ u16 vertex[3];
    /* 0x06 */ u8 pad6[0x2];
    /* 0x08 */ u32 flags;
} Hit10B1F4;

extern void func_800D4584(CollisionAAC0 *, f32 *, f32 *, f32 *);
extern s32 func_800BF340(f32 *, f32 *, f32 *, s32, f32);
extern f32 func_800BED50(f32 *);
f32 func_8010C4AC();
typedef s32 (*LocalCallback)(Actor *, f32 *, s32, s32);
s32 func_8010C2D8(Actor *param_0, f32 *param_1, f32 param_2, Actor *param_3);
s32 func_8010C3E8();
f32 func_8010C460();
// TU-NOTE: the .data of this file (formerly asm/data/core2/1EE4270.data.s) is defined here in C.
// Its tables hold pointers to functions of this file; IDO's assembler schedules some of these
// functions differently unless the tables are defined in the same unit. Values come from the ROM.
// D_80124714 is the step table used by func_8010B990: six groups, indexed by a 4-bit selector.
extern s32 _subaddierouteDll_entrypoint_8(Actor *, f32 *, s32, s32);
extern s32 _subaddierouteDll_entrypoint_9(Actor *, f32 *, s32, s32);

int func_8010A980(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask);
s32 func_8010AAC0(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask);
int func_8010ACE0(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask);
s32 func_8010AD4C(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask);
int func_8010AE30(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask);
s32 func_8010AE9C(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask);
int func_8010AF8C(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask);
s32 func_8010AFF8(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask);
s32 func_8010B040(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask);
s32 func_8010B088(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask);
s32 func_8010B0E0(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask);
s32 func_8010B13C(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask);
s32 func_8010B190(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask);
s32 func_8010B1F4(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask);
s32 func_8010B330(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask);
s32 func_8010B410(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask);
s32 func_8010B514(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask);
s32 func_8010B69C(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask);
int func_8010B71C(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask);
int func_8010B800(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask);
s32 func_8010B8A4(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask);
s32 func_8010BAEC(Actor *actor, s32 move_word, s32 mask);
s32 func_8010BB5C(Actor *actor, f32 *pos, f32 *base, f32 height, f32 margin, f32 radius);
s32 func_8010BCC8(Actor *actor, f32 *pos, Actor *other);
s32 func_8010BDB0(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask);
s32 func_8010BFA4(f32 *pos, f32 *prev_pos, f32 *obstacle, f32 radius);
s32 func_8010C100(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask);
s32 func_8010B910(Actor* arg0, f32* arg1, s32 arg2, s32 arg3);
s32 func_8010B94C(Actor* arg0, f32* arg1, s32 arg2, s32 arg3);

u32 func_8010A698_noarg();
LocalCallback D_80124690[10] = {
    NULL, func_8010B040, func_8010AFF8, func_8010B910, func_8010B8A4, func_8010B088, func_8010B0E0,
    func_8010B94C, func_8010B13C, func_8010B190
};
LocalCallback D_801246B8[5] = {NULL, func_8010B800, NULL, _subaddierouteDll_entrypoint_8, _subaddierouteDll_entrypoint_9};
LocalCallback D_801246CC[3] = {NULL, func_8010BDB0, func_8010C100};
LocalCallback D_801246D8[7] = {NULL, func_8010B1F4, func_8010B69C, func_8010B71C, func_8010B410, func_8010B514, func_8010B330};
LocalCallback D_801246F4[8] = {
    NULL, func_8010A980, func_8010AAC0, func_8010ACE0, func_8010AD4C, func_8010AE30, func_8010AE9C,
    func_8010AF8C
};
LocalCallback *D_80124714[6] = {
    D_80124690, D_801246CC, D_801246B8, D_801246D8, NULL,
    D_801246F4};

// Wall sweep: ray from the previous to the current position, both raised by 4.
int func_8010A980(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask)
{
    f32 from_pos[3];
    f32 to_pos[3];
    u32 saved_state;
    int hit;
    saved_state = func_8010A698(actor);
    func_8010A624(actor);
    from_pos[0] = *prev_pos;
    from_pos[1] = prev_pos[1] + 4.0f;
    from_pos[2] = prev_pos[2];
    to_pos[0] = actor->position[0];
    to_pos[1] = actor->position[1] + 4.0f;
    to_pos[2] = actor->position[2];
    hit =
        func_800C6A7C(from_pos, to_pos, D_80136F30, actor->unk14);
    ml_vec3f_copy(D_80136F20, to_pos);
    func_8010A654(actor, saved_state);
    return (hit != 0) ? 1 : 0;
}

void func_8010AA54(f32* arg0) {
    ml_vec3f_copy(arg0, D_80136F30);
}

void func_8010AA78(f32* arg0) {
    ml_vec3f_copy(arg0, D_80136F20);
}

void func_8010AA9C(f32* arg0) {
    ml_vec3f_copy(arg0, D_80136F40);
}

// Sphere sweep from the previous to the current position against level geometry.
s32 func_8010AAC0(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask)
{
    CollisionAAC0 query;
    f32 move_delta[3];
    s32 saved_state;
    s32 hit;
    s32 unk_0;
    s32 unk_1;
    f32 move_dir[3];
    s32 unk_2;
    saved_state = func_8010A698_noarg();
    func_8010A624(actor);
    query.unk8 = func_800EC708(actor->unk0);
    unk_0 = 0;
    switch (move_word & 0xF000) {
        case 0x1000:
        case 0x3000:
        case 0x5000:
        case 0x6000:
            unk_0 = 1;
            break;
    }
    if (unk_0) {
        query.unk8 *= 0.6f * func_8010A40C(actor);
        query.unk4 = query.unk8 * 1.25f < actor->unk0->unk20s
                              ? actor->unk0->unk20s
                              : query.unk8 * 1.25f;
    } else {
        query.unk8 *= 0.5f * func_8010A40C(actor);
        query.unk4 = query.unk8 * 1.25f < actor->unk0->unk20s
                              ? actor->unk0->unk20s
                              : query.unk8 * 1.25f;
    }
    query.unk0 = NULL;
    query.unkC = NULL;
    query.unk10 = NULL;
    query.unk14 = actor->unk14;
    query.unk18[0] = 0;
    query.unk1C = NULL;
    query.unk50 = NULL;
    query.unk54 = 0;
    query.unk55 = 0;
    query.unk56 = 0;
    ml_getdiff_vec3f(move_delta, actor->position, prev_pos);
    func_800D4584(&query, prev_pos, actor->position, move_delta);
    hit = query.unk55;
    if (hit) {
        ml_vec3f_copy(D_80136F30, query.unk44);
        if (!query.unk54) {
            ml_vec3f_getNormalized(move_dir, move_delta);
            // Ignore hits whose normal does not face against the movement (cos 20 deg).
            if (ml_vec3f_dot_product(query.unk44, move_dir) > -0.9396926f)
                hit = 0;
        }
    }
    func_8010A654(actor, saved_state);
    return hit ? 1 : 0;
}

// Like func_8010AAC0, but returns 0 when func_800CC6CC rejects the spline id/node packed at +0x70.
int func_8010ACE0(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask)
{
    if (actor->unk70_25 != 0) {
        if (func_800CC6CC(actor->unk70_25 - 1, actor->unk70_4 - 1) == 0) {
            return 0;
        }
    }
    return func_8010AAC0(actor, prev_pos, move_word, result_mask);
}

// Sweep with both positions raised by lift; the raise is undone afterwards.
s32 func_8010AD4C(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask)
{
    f32 lift;
    s32 hit;
    f32 marker_size;
    marker_size = func_800EC708(actor->unk0);
    lift = func_8010A40C(actor) * (marker_size * 0.666f);
    prev_pos[1] += lift;
    actor->position[1] += lift;
    hit =
        func_800BF340(prev_pos, actor->position, D_80136F30, actor->unk14, lift);
    ml_vec3f_copy(D_80136F20, actor->position);
    prev_pos[1] -= lift;
    actor->position[1] -= lift;
    return hit ? 1 : 0;
}

// Like func_8010AD4C, but returns 0 when func_800CC6CC rejects the spline id/node packed at +0x70.
int func_8010AE30(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask)
{
    if (actor->unk70_25 != 0) {
        if (func_800CC6CC(actor->unk70_25 - 1, actor->unk70_4 - 1) == 0) {
            return 0;
        }
    }
    return func_8010AD4C(actor, prev_pos, move_word, result_mask);
}

// Same as func_8010AD4C, with func_800BF0E0 as the test.
s32 func_8010AE9C(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask)
{
    f32 lift;
    s32 hit;
    f32 marker_size;
    marker_size = func_800EC708(actor->unk0);
    lift = func_8010A40C(actor) * (marker_size * 0.666f);
    prev_pos[1] += lift;
    actor->position[1] += lift;
    hit = func_800BF0E0(prev_pos, actor->position, lift, D_80136F30, 3,
                            actor->unk14);
    ml_vec3f_copy(D_80136F20, actor->position);
    prev_pos[1] -= lift;
    actor->position[1] -= lift;
    return hit ? 1 : 0;
}

// Like func_8010AE9C, but returns 0 when func_800CC6CC rejects the spline id/node packed at +0x70.
int func_8010AF8C(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask)
{
    if (actor->unk70_25 != 0) {
        if (func_800CC6CC(actor->unk70_25 - 1, actor->unk70_4 - 1) == 0) {
            return 0;
        }
    }
    return func_8010AE9C(actor, prev_pos, move_word, result_mask);
}

// Movement steps: advance the position by the actor speed (func_8010C4AC).
// Some scale the speed by the frame delta time (time_getDelta), some negate the angle at +0x44.
s32 func_8010AFF8(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask)
{
    f32 speed;
    speed = func_8010C4AC(actor);
    ml_translateAngleDist_3D(actor->position, actor->rotation[0],
                  actor->rotation[1], speed);
    return 0;
}

s32 func_8010B040(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask)
{
    ml_translateAngleDist(actor->position, actor->rotation[1], func_8010C4AC(actor));
    return 0;
}

s32 func_8010B088(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask)
{
    f32 speed;
    f32 speed_copy;
    speed = func_8010C4AC(actor);
    // Matching: the extra copy of speed is needed for the match.
    speed_copy = speed;
    ml_translateAngleDist(actor->position, actor->rotation[1], time_getDelta() * speed_copy);
    return 0;
}

s32 func_8010B0E0(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask)
{
    ml_translateAngleDist_3D(actor->position, actor->rotation[0], actor->rotation[1],
                  func_8010C4AC(actor) * time_getDelta());
    return 0;
}

s32 func_8010B13C(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask)
{
    f32 speed = func_8010C4AC(actor);
    ml_translateAngleDist_3D(actor->position, -actor->rotation[0], actor->rotation[1], speed);
    return 0;
}

s32 func_8010B190(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask)
{
    f32 delta_time;
    f32 speed;

    speed = func_8010C4AC(actor);
    delta_time = time_getDelta();
    ml_translateAngleDist_3D(actor->position, -actor->rotation[0], actor->rotation[1],
                  delta_time * speed);
    return 0;
}

// Fall step: ray from above the actor to its next position (fall speed clamped to -200).
// On a hit it snaps to the floor and stops; otherwise gravity -1200/s applies.
s32 func_8010B1F4(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask)
{
    f32 ray_start[3];
    f32 ray_end[3];
    f32 probe_height;
    f32 delta_time;
    Hit10B1F4 *hit;
    probe_height = func_8010C460(actor);
    delta_time = time_getDelta();
    ml_vec3f_copy(ray_start, actor->position);
    ray_start[1] += probe_height;
    ml_vec3f_copy(ray_end, actor->position);
    ray_end[1] += ml_min_f(((ActorMotion *) actor->actorData)->unk1C * delta_time, -200.0f);
    hit = func_800BEF00(ray_start, ray_end, D_80136F40, actor->unk14);
    if (hit) {
        ((ActorMotion *) actor->actorData)->unk1C = 0.0f;
        ml_vec3f_copy(actor->position, ray_end);
        if (actor->unk8E)
            func_801045AC(actor, D_80136F40, ray_end, hit->flags);
        return 1;
    } else {
        ((ActorMotion *) actor->actorData)->unk1C -= 1200.0f * delta_time;
        actor->position[1] += ((ActorMotion *) actor->actorData)->unk1C;
        if (func_8010C3E8(actor))
            return -1;
    }
    return 0;
}

// Floor snap: ray from above the actor down 100 units.
s32 func_8010B330(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask)
{
    f32 ray_start[3];
    f32 ray_end[3];
    f32 probe_height;
    Hit10B1F4 *hit;
    probe_height = func_8010C460(actor);
    ml_vec3f_copy(ray_start, actor->position);
    ray_start[1] += probe_height;
    ml_vec3f_copy(ray_end, actor->position);
    ray_end[1] -= 100.0f;
    hit = func_800C6A7C(ray_start, ray_end, D_80136F40, actor->unk14);
    if (hit) {
        ((ActorMotion *) actor->actorData)->unk1C = 0.0f;
        ml_vec3f_copy(actor->position, ray_end);
        if (actor->unk8E)
            func_801045AC(actor, D_80136F40, ray_end, hit->flags);
        return 1;
    }
    return 0;
}

// Floor ray down 200 units; lifts the actor just above the floor if it sank below.
s32 func_8010B410(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask)
{
    f32 ray_start[3];
    f32 ray_end[3];
    f32 probe_height;
    Hit10B1F4 *hit;
    probe_height = func_8010C460(actor);
    ml_vec3f_copy(ray_start, actor->position);
    ray_start[1] += probe_height;
    ml_vec3f_copy(ray_end, actor->position);
    ray_end[1] -= 200.0f;
    hit = func_800BEF00(ray_start, ray_end, D_80136F40, actor->unk14);
    if (hit) {
        if (actor->unk8E)
            func_801045AC(actor, D_80136F40, ray_end, hit->flags);
        if (actor->position[1] < ray_end[1]) {
            actor->position[1] = ray_end[1] + 1.0f;
            return 1;
        }
    }
    if (func_8010C3E8(actor))
        return -1;
    return 0;
}

// Like func_8010B1F4, with gravity -300/s and a bounce speed of -50 when the actor sank below the floor.
s32 func_8010B514(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask)
{
    f32 ray_start[3];
    f32 ray_end[3];
    f32 probe_height;
    f32 delta_time;
    Hit10B1F4 *hit;
    probe_height = func_8010C460(actor);
    delta_time = time_getDelta();
    ml_vec3f_copy(ray_start, actor->position);
    ray_start[1] += probe_height;
    ml_vec3f_copy(ray_end, actor->position);
    ray_end[1] += ml_min_f(((ActorMotion *) actor->actorData)->unk1C * delta_time, -200.0f);
    ((ActorMotion *) actor->actorData)->unk1C -= 300.0f * delta_time;
    hit = func_800BEF00(ray_start, ray_end, D_80136F40, actor->unk14);
    if (hit) {
        actor->position[1] += ((ActorMotion *) actor->actorData)->unk1C;
        if (func_8010C3E8(actor))
            return -1;
        ((ActorMotion *) actor->actorData)->unk1C = 0.0f;
        if (actor->position[1] < ray_end[1]) {
            ((ActorMotion *) actor->actorData)->unk1C = -50.0f;
            actor->position[1] = ray_end[1];
        }
        if (actor->unk8E)
            func_801045AC(actor, D_80136F40, ray_end, hit->flags);
        return 1;
    } else {
        actor->position[1] += ((ActorMotion *) actor->actorData)->unk1C;
        if (func_8010C3E8(actor))
            return -1;
        return 0;
    }
}

// Ceiling clamp: keeps the actor's height 130 units below the ceiling; returns 1 if it was clamped.
s32 func_8010B69C(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask)
{
    f32 height_limit = func_800BED50(actor->position) - 130.0f;
    f32 height = actor->position[1];
    if (height < height_limit) {
        actor->position[1] = height;
    } else {
        actor->position[1] = height_limit;
    }
    return (height_limit == actor->position[1]);
}

// Velocity integration: height += vertical velocity (+0x2C) * dt, with gravity (+0x34).
// A floor hit zeroes both.
int func_8010B71C(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask)
{
    f32 ray_start[3];
    f32 probe_height;
    f32 delta_time;
    Hit10B1F4 *hit;
    probe_height = func_8010C460(actor);
    delta_time = time_getDelta();
    ray_start[0] = actor->position[0];
    ray_start[1] = actor->position[1] + probe_height;
    ray_start[2] = actor->position[2];
    actor->position[1] += ((ActorMotion *) actor->actorData)->velocity[1] * delta_time;
    hit = func_800BEF00(ray_start, actor->position, D_80136F40, actor->unk14);
    if (hit) {
        ((ActorMotion *) actor->actorData)->velocity[1] = 0.0f;
        ((ActorMotion *) actor->actorData)->unk1C = 0.0f;
        if (actor->unk8E)
            func_801045AC(actor, D_80136F40, actor->position, hit->flags);
        return 1;
    }
    ((ActorMotion *) actor->actorData)->velocity[1] -= ((ActorMotion *) actor->actorData)->unk1C * delta_time;
    return 0;
}

// Spline following: advances the node; at the end of the spline moves the actor to prev_pos.
int func_8010B800(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask)
{
    s32 next_node;
    if (actor->unk70_25) {
        next_node = func_800CC338(actor->position, actor->unk70_25 - 1, actor->unk70_4 - 1);
        if (next_node == -1) {
            ml_vec3f_copy(actor->position, prev_pos);
            return 1;
        }
        actor->unk70_4 = next_node + 1;
        return 0;
    }
    return 0;
}

// Integrates velocity: vertical acceleration first, then position += velocity * dt.
s32 func_8010B8A4(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask)
{
    f32 delta_time;
    f32 step[3];
    delta_time = time_getDelta();
    ((ActorMotion *) actor->actorData)->velocity[1] = ((ActorMotion *) actor->actorData)->velocity[1] + (((ActorMotion *) actor->actorData)->unk1C * delta_time);
    ml_getScaledVec3f(step, ((ActorMotion *) actor->actorData)->velocity, delta_time);
    ml_vec3f_add(actor->position, step);
    return 0;
}

s32 func_8010B910(Actor* arg0, f32* arg1, s32 arg2, s32 arg3) {
	ml_vec3f_add(arg0->position, ((ActorMotion*)arg0->actorData)->velocity);
	return 0;
}
s32 func_8010B94C(Actor* arg0, f32* arg1, s32 arg2, s32 arg3) {
    ml_vec3f_translate_scale(arg0->position, ((ActorMotion*)arg0->actorData)->velocity, time_getDelta());
    return 0;
}

// Movement step runner: each of the six nibbles of move_word selects a callback from
// D_80124714[i]. A step returning -1 aborts (result 0); other nonzero results are
// OR'ed into the returned mask, shifted by the step index.
s32 func_8010B990(Actor *actor, s32 move_word)
{
    s32 i;
    s32 result_mask;
    s32 selector;
    f32 start_pos[3];
    s32 result;
    result_mask = 0;
    func_80104580(actor);
    ml_vec3f_copy(start_pos, actor->position);
    for (i = 0; i < 6; i++) {
        selector = ((u32) move_word >> (i << 2)) & 0xF;
        if (selector) {
            result = D_80124714[i][selector](actor, start_pos, move_word, result_mask);
            if (result == -1)
                return 0;
            if (result)
                result_mask |= result << i;
        }
    }
    return result_mask;
}

// Runs the steps; restores the position if any bit of mask is set in the result.
s32 func_8010BA80(Actor* actor, s32 move_word, s32 mask)
{
    s32 result;
    f32 saved_pos[3];

    ml_vec3f_copy(saved_pos, ((s32)actor) + 4);
    result = func_8010B990(((s32)actor), move_word);
    if (result & mask) {
        ml_vec3f_copy(((s32)actor) + 4, saved_pos);
    }
    return result;
}

// Runs the steps; restores the position unless all bits of mask are set in the result.
s32 func_8010BAEC(Actor *actor, s32 move_word, s32 mask)
{
    s32 ret;
    f32 saved_pos[3];

    ml_vec3f_copy(saved_pos, actor->position);
    ret = func_8010B990(actor, move_word);
    if (mask ^ (ret & mask)) {
        ml_vec3f_copy(actor->position, saved_pos);
    }
    return ret;
}

// Cylinder push-out: moves pos horizontally out of the cylinder at base (height, margin, radius).
// Returns 1 if pos was inside.
s32 func_8010BB5C(Actor *actor, f32 *pos, f32 *base, f32 height, f32 margin, f32 radius)
{
    f32 offset[3];
    f32 dist;
    f32 unk_0;
    f32 push;
    if (pos[1] < base[1] + margin)
        return 0;
    if (base[1] + height < pos[1])
        return 0;
    ml_vec3f_assign_value(offset, pos[0] - base[0], 0.0f, pos[2] - base[2]);
    dist = offset[0] * offset[0] + offset[1] * offset[1] + offset[2] * offset[2];
    if (radius * radius < dist)
        return 0;
    dist = sqrtf(dist);
    push = ml_min_f(time_getDelta() * 400.0f, radius - dist);
    if (dist == 0.0f) {
        dist = rand_f();
        ml_vec3f_assign_value(offset, dist, 0.0f, rand_f());
    }
    ml_vec3f_set_length(offset, push);
    ml_vec3f_add(pos, offset);
    return 1;
}

// Pushes pos out of the other actor's bounding cylinder (bottom/top, radius, scale).
s32 func_8010BCC8(Actor *actor, f32 *pos, Actor *other)
{
    f32 base[3];
    f32 height;
    f32 radius;
    if (!other->unk60_0)
        return 0;
    ml_vec3f_copy(base, other->position);
    base[1] += other->scale * actor->unk88;
    height = (actor->unk8A - actor->unk88) * other->scale;
    radius = func_8010A40C(actor);
    radius *= other->unk60_0 * other->scale;
    return func_8010BB5C(actor, pos, base, height, -30.0f, radius);
}

// Actor separation: pushes the actor out of the first overlapping actor found in the nearby
// marker cubes. If exactly one of the two is burning, burn spread is triggered
// (_chflamer_entrypoint_1). Returns 1 on a push.
s32 func_8010BDB0(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask)
{
    s16 **cube;
    CubeMarker *entry;
    CubeMarker *entry_end;
    Unk80132ED0 *other_marker;
    Actor *other;
    f32 *pos;
    pos = actor->position;
    for (cube = func_800BE3F8(pos); *cube; cube++) {
        entry = func_800E9E88(*cube);
        entry_end = func_800E9EB4(*cube);
        for (; entry < entry_end; entry++) {
            if (!entry->unkA_0)
                continue;
            other_marker = entry->marker;
            if (!other_marker->unk18_16 || other_marker == actor->unk0)
                continue;
            other = func_80106790(other_marker);
            if (!other->unk70_16 || !func_8010BCC8(actor, pos, other))
                continue;
            if (other->unk74_24 && !actor->unk74_24 &&
                func_80102F74(actor, 0x80020000)) {
                _chflamer_entrypoint_1(actor, other_marker);
            }
            if (!other->unk74_24 && actor->unk74_24 &&
                func_80102F74(other, 0x80020000)) {
                _chflamer_entrypoint_1(other, actor->unk0);
            }
            return 1;
        }
    }
    return 0;
}

// Sets the actor speed, then runs the movement steps.
s32 func_8010BF4C(Actor* actor, f32* unk_0, f32 speed, s32 unk_1, s32 move_word)
{
    ((ActorMotion *) actor->actorData)->speed = speed;
    func_80102844(actor, (f32) unk_1, -1, unk_0);
    func_8010B990(actor, move_word);
}

// Obstacle avoidance: places pos beside the obstacle (radius), sliding along it
// instead of through it. Returns 1 if it steered.
s32 func_8010BFA4(f32 *pos, f32 *prev_pos, f32 *obstacle, f32 radius)
{
    f32 yaw;
    f32 turn;
    f32 side_diff;
    f32 heading;
    f32 move_delta[3];
    f32 saved_y;
    f32 heading_diff;
    f32 move_len;
    ml_getdiff_vec3f(move_delta, pos, prev_pos);
    if (!func_800F1EA4(move_delta, &heading)) {
        ml_vec3f_copy(pos, prev_pos);
        return 0;
    }
    saved_y = prev_pos[1];
    yaw = func_800F1DF4(prev_pos, obstacle);
    side_diff = func_800F1DCC(heading, yaw);
    ml_vec3f_copy(pos, obstacle);
    ml_translateAngleDist(pos, yaw + 180.0f, radius + 2.0f);
    turn = side_diff > 0.0f ? 90.0f : -90.0f;
    yaw = ml_normalizeAngle_f(yaw + turn);
    move_len = ml_vec3f_magnitude(move_delta);
    heading_diff = func_800F1DCC(heading, yaw);
    turn = func_800138D0(heading_diff);
    ml_translateAngleDist(pos, yaw, turn * move_len);
    pos[1] = saved_y;
    return 1;
}

// Sphere version of func_8010BDB0 (separation done by func_8010C2D8).
s32 func_8010C100(Actor *actor, f32 *prev_pos, s32 move_word, s32 result_mask)
{
    f32 center[3];
    f32 radius;
    CubeMarker *entry, *entry_end;
    Unk80132ED0 *other_marker;
    Actor *other;
    s16 **cube;
    f32 base_radius;
    base_radius = func_80103F38(actor, center);
    radius = func_8010A40C(actor) * (0.7f * base_radius);
    for (cube = func_800BE3F8(actor->position); *cube; cube++) {
        entry = func_800E9E88(*cube);
        entry_end = func_800E9EB4(*cube);
        for (; entry < entry_end; entry++) {
            if (!entry->unkA_0)
                continue;
            other_marker = entry->marker;
            if (!other_marker->unk18_16 || other_marker == actor->unk0)
                continue;
            other = func_80106790(other_marker);
            if (other->unk70_16 && func_8010C2D8(actor, center, radius, other)) {
                if (other->unk74_24 && !actor->unk74_24) {
                    if (func_80102F74(actor, 0x80020000))
                        _chflamer_entrypoint_1(actor, other_marker);
                }
                if (!other->unk74_24 && actor->unk74_24) {
                    if (func_80102F74(other, 0x80020000))
                        _chflamer_entrypoint_1(other, actor->unk0);
                }
                return 1;
            }
        }
    }
    return 0;
}

// Sphere push-out: moves the actor out of other if the spheres overlap. Returns 1 if pushed.
s32 func_8010C2D8(Actor *actor, f32 *center, f32 radius, Actor *other)
{
    f32 other_center[3];
    f32 offset[3];
    f32 other_radius;
    f32 dist_sq;

    other_radius = func_80103F38(other, other_center) * func_8010A40C(other);
    ml_getdiff_vec3f(offset, center, other_center);
    dist_sq = ml_vec3f_magnitude_sq(offset);
    if (dist_sq < ((other_radius + radius) * (other_radius + radius))) {
        ml_vec3f_set_length(offset, ((other_radius + radius) + 4.0f) - sqrtf(dist_sq));
        ml_vec3f_add(actor->position, offset);
        return 1;
    }
    return 0;
}

s32 func_8010C3A8(Actor* arg0, u32 arg1, f32 arg2)
{
    s32 result;
    f32 temp_f0;

    temp_f0 = ((ActorMotion*)arg0->actorData)->speed;
    ((ActorMotion*)arg0->actorData)->speed *= arg2;
    result = func_8010B990(arg0, arg1);
    ((ActorMotion*)arg0->actorData)->speed = temp_f0;
    return result;
}

// Despawns the actor when it falls 1000 units below the floor (func_800BECCC), unless event
// 0x4D is handled. Returns 1 if despawned.
s32 func_8010C3E8(actor)
Actor *actor;
{
    f32 floor_y = func_800BECCC();
    f32 limit = floor_y - 1000.0f;

if (actor->position[1] < limit) {
    actor->position[1] = limit;
    if (event_sendToActor(actor, 0x4D, 1) > 0) {
        return 0;
    }
    actor_mark_delete(actor);
    return 1;
}

return 0;
}

// Probe height for ground rays: the larger of 60 and 0.666 * func_80103F38.
f32 func_8010C460(actor)
Actor *actor;
{
    f32 scaled;
    f32 height;
    scaled = func_80103F38(actor, 0) * 0.666f;
    height = scaled;
    // Matching: reusing the first temporary for the constant is needed for the match.
    scaled = 60.0f;
    if (height < scaled)
        return scaled;
    return height;

}

// Actor speed (+0x24), times 1.5 while cheat_isActive(8) is nonzero.
f32 func_8010C4AC(actor)
Actor *actor;
{
    if (cheat_isActive(8) != 0) {
        return ((ActorMotion *) actor->actorData)->speed * 1.5f;
    }

return (((ActorMotion *) actor->actorData)->speed);
}
