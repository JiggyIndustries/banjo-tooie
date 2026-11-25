#include "common.h"
#include "core2/1EA5130.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1ECA640.h"
#include "ch/light/fader.h"
#include "core2/1E82660.h"
#include "core2/1E88E90.h"
#include "core2/1E9E480.h"
#include "core2/1EA1DA0.h"
#include "core2/1EA6B20.h"
#include "core2/1EAD6C0.h"
#include "core2/1EBCFC0.h"
#include "core2/1EC3810.h"
#include "core2/1EC4CC0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDFED0.h"
#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"
#include "core2/1EE5DF0.h"
#include "core2/1EE7080.h"
#include "gc/egg.h"
#include "gl/hittabledll.h"
#include "su/eggmisc.h"
#include "su/missilehome.h"

// The additional memory of an egg.
typedef struct {
    /* 0x00 */ f32 speed;
    /* 0x04 */ f32 time;
    /* 0x08 */ s32 frame_count;
    /* 0x0C */ u8 padC[0x8];
    /* 0x14 */ MissileHome homing;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ u8 pad2C[0x4];
    /* 0x30 */ f32 timer;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ u8 mode;
    /* 0x39 */ u32 hit : 1;
    /* 0x39 */ u32 unk39_6 : 1;
    /* 0x39 */ u32 unk39_5 : 1;
    /* 0x39 */ u32 pad39_0 : 5;
    /* 0x3A */ s16 owner;
    /* 0x3C */ s32 light;
    /* 0x40 */ f32 last_pos[3];
} EggMem;

typedef struct {
    /* 0x00 */ f32 last_pos[3];
} EggData;

extern void _fxegg_entrypoint_0(s32, f32 *, f32);
s32 suegg_entrypoint_18();
void suegg_entrypoint_22();
s32 func_80800DC0_suegg();
// TU-NOTE: the overlay .data is defined here in C; its tables point to functions of this file, and IDO
// schedules some of them differently unless the tables are in the same unit. Values are from the ROM.
extern void _suegg_entrypoint_10();

void suegg_entrypoint_4(Actor *actor, s32 explode);
int suegg_entrypoint_9(Actor *actor, s32 param_1);
void suegg_entrypoint_3(Actor *arg0);
void suegg_entrypoint_15(Actor *arg0);
CallbackTable *suegg_entrypoint_0();
void func_8080000C_suegg(Actor *actor);
void func_80800064_suegg(Actor *actor);
void suegg_entrypoint_1(Actor *actor, f32 speed);
void suegg_entrypoint_2(Actor *actor);
void suegg_entrypoint_5(Actor *actor);
s16 suegg_entrypoint_6(Unk80132ED0 *hitbox, f32 *out_delta, s32 *out_type);
s16 suegg_entrypoint_7(Unk80132ED0 *hitbox);
s32 func_80800390_suegg(Actor *actor);
int suegg_entrypoint_10(Unk80132ED0 *hitbox, s32 param_1, s32 other);
Actor *suegg_entrypoint_11(s32 param_0, f32 *param_1, s32 owner);
int suegg_entrypoint_12(Actor *actor);
int suegg_entrypoint_13(Actor *actor);
int suegg_entrypoint_14(Actor *actor);
void suegg_entrypoint_16(Actor *actor);
s32 suegg_entrypoint_17(Actor *actor, s32 msg, s32 player);
s32 suegg_entrypoint_19(Actor *actor, f32 *out);
s32 suegg_entrypoint_20(Actor *actor, f32 *out);
void suegg_entrypoint_21(Actor *actor, u32 *param_1);
void suegg_entrypoint_23(Actor *actor);

CallbackTable D_80800E40_suegg = {NULL, NULL, NULL, _suegg_entrypoint_10, NULL};
s16 D_80800E54_suegg[8] = {19, 1031, 13, 409, 435, 22, 13000, 0};
s16 D_80800E64_suegg[14] = {19, 1048, 13, 243, 268, 22, 12000, 0, 0, 0, 0, 0, 0, 0};

CallbackTable *suegg_entrypoint_0()
{
    return &D_80800E40_suegg;
}

// Init the sprite animation clock.
void func_8080000C_suegg(Actor *actor)
{
    EggMem *state;
    EggMem *data;

    data = actor_getAdditionalMem(actor, 0);
    // Matching: extra copy of the pointer is needed for the match.
    state = data;
    data->time = 0.0f;
    state->frame_count = func_800AF5A0(func_800EC3E8(actor->unk0));
    state->speed = 1.0f;
}

// Advance the sprite animation and set the current frame.
void func_80800064_suegg(Actor *actor)
{
    EggMem *anim;
    f32 step;

    anim = actor_getAdditionalMem(actor, 0);
    step = time_getDelta() * anim->speed;
    step += anim->time;
    anim->time = ml_remainder_f(step, (f32) anim->frame_count);
    actor->unk0->unk0->unkA_11 = (s32) anim->time % anim->frame_count;
}

void suegg_entrypoint_1(Actor *actor, f32 speed)
{
    ((EggMem *) actor_getAdditionalMem(actor, 0))->speed = speed;
}

void suegg_entrypoint_2(Actor *actor)
{
    EggMem *state;
    state = actor_getAdditionalMem(actor, 0);
    if (state->light) {
        if (state->unk39_5) {
            func_800C8B84(state->light);
        } else {
            func_800C8CB8(state->light, actor->position);
            state->light = _chlightfader_entrypoint_1(state->light, 1.0f, 2);
        }
        state->light = 0;
    }
    suegg_entrypoint_15(actor);
}

void suegg_entrypoint_3(Actor *arg0)
{
    suegg_entrypoint_4(arg0,1);
}

// Despawn, optionally with the egg-type explosion effect.
void suegg_entrypoint_4(Actor *actor, s32 explode)
{
    EggMem *state;

    state = actor_getAdditionalMem(actor, 0);
    if (!actor->unk64_17) {
        if (!state->unk39_6) {
            state->hit = 0;
            func_8010D930(0, actor->unk70_0, actor->position,
                          D_80800E54_suegg);
            if (explode) {
                _fxegg_entrypoint_0(_gcegg_entrypoint_1(actor->unk6C_9), actor->position,
                                    actor->scale);
            }
        }
        actor_mark_delete(actor);
    }
}

void suegg_entrypoint_5(Actor *actor)
{
    if (!func_80800DC0_suegg(actor, ((EggMem *) actor_getAdditionalMem(actor, 0))->owner)) {
        actor->unk0->unk28_10 = 1;
    }
}

s16 suegg_entrypoint_6(Unk80132ED0 *hitbox, f32 *out_delta, s32 *out_type)
{
    Actor *actor_addr;
    EggMem *state;
    Actor *actor;

    actor = func_80106790(hitbox);
    // Matching: extra copy of the actor pointer is needed for the match.
    actor_addr = actor;
    state = actor_getAdditionalMem(actor, 0);
    ml_getdiff_vec3f(out_delta, actor_addr->position, ((EggData *) actor_addr->actorData)->last_pos);
    *out_type = _gcegg_entrypoint_0(hitbox->unk24_22);
    return state->owner;
}

s16 suegg_entrypoint_7(Unk80132ED0 *hitbox)
{
    return ((EggMem *) actor_getAdditionalMem(func_80106790(hitbox), 0))->owner;
}

// Returns the index of the closest player the egg's path hits, or -1.
s32 func_80800390_suegg(Actor *actor)
{
    EggMem *state;
    f32 dist;
    f32 best_dist;
    s32 firstp;
    f32 delta[3];
    f32 pos[3];
    f32 hit_point[3];
    f32 unk_5[2];
    s32 i;
    f32 player_pos[3];
    f32 radius;
    f32 height;
    s32 result;

    state = actor_getAdditionalMem(actor, 0);
    result = -1;
    if (func_800EA068(0x4000)) {
        suegg_entrypoint_18(actor, delta);
        ml_vec3f_copy(pos, actor->position);
        best_dist = 0.0f;
        firstp = func_800EA068(8);
        for (i = 0; i < character_getMaxCharacters(); i++) {
            if (func_800F6438(i) && i != state->owner) {
                character_getCoords(i, player_pos);
                dist = ml_vec3f_distance_sq(player_pos, delta);
                if (result < 0 || dist < best_dist) {
                    if (firstp) {
                        actor = character_getPlayerState(i);
                        _bsfirstp_entrypoint_7(actor, &radius, &height);
                    } else {
                        func_800F551C(i, &radius, unk_5, &height);
                    }
                    if (func_800F0734(delta, pos, player_pos, radius, height, hit_point,
                                      hit_point)) {
                        result = i;
                        best_dist = dist;
                    }
                }
            }
        }
    }
    return result;
}

void suegg_entrypoint_8(Actor *arg0)
{
    suegg_entrypoint_9(arg0,1);
}

// Hit detection against props and players.
int suegg_entrypoint_9(Actor *actor, s32 param_1)
{
    EggMem *state;
    Unk80132ED0 *prop_hit;
    Unk80132ED0 *hitbox;
    f32 delta[3];
    s32 player;
    Actor *prop;
    f32 prop_dist;
    f32 player_pos[3];

    state = actor_getAdditionalMem(actor, 0);
    hitbox = actor->unk0;
    player = func_80800390_suegg(actor);
    func_800CB840(3, actor);
    hitbox->unk20s = 0;
    suegg_entrypoint_18(actor, delta);
    actor_enableCollision(actor);
    prop_hit = func_800CD820(hitbox, delta, actor->position, 38.0f);
    // Whichever of prop and player is closer wins.
    if (prop_hit && player >= 0) {
        prop = func_80106790(prop_hit);
        prop_dist = ml_vec3f_distance_sq(delta, prop->position);
        character_getCoords(player, player_pos);
        if (ml_vec3f_distance_sq(delta, player_pos) < prop_dist)
            prop_hit = NULL;
        else
            player = -1;
    }
    if (prop_hit) {
        if (param_1)
            _glhittableDll_entrypoint_1(hitbox, prop_hit);
        else
            (state)->hit = 1;
    }
    if (player >= 0) {
        func_800F7BC8(player, 0x47, hitbox);
        (state)->hit = 1;
    }
    func_800CB870();
    actor_disableCollision(actor);
    return (state)->hit;
}

int suegg_entrypoint_10(Unk80132ED0 *hitbox, s32 param_1, s32 other)
{
    Actor *actor;
    EggMem *state;

    if (_glhittableDll_entrypoint_6(other) && _glhittableDll_entrypoint_9(other)) {
        actor = func_80106790(hitbox);
        state = actor_getAdditionalMem(actor, 0);
        state->hit = 1;
    }
}

// Spawn an egg; the HOMING cheat (flag 0xA31 clear) sets up homing.
Actor *suegg_entrypoint_11(s32 param_0, f32 *param_1, s32 owner)
{
    Actor *actor;
    EggMem *state;
    MissileHome *homing;

    actor = func_80108474(param_0, param_1, 0);
    state = actor_getAdditionalMem(actor, 0);
    // Matching: the two empty if (1) blocks are needed for the match.
    if (1) {
    }
    if (1) {
    }
    func_8080000C_suegg(actor);
    state->owner = owner;
    state->unk34 = 0;
    state->mode = 1;
    state->unk28 = 0.0f;
    state->timer = 0.0f;
    if (cheat_isActive(0xC) && !flag_getValue(0xA31)) {
        homing = &state->homing;
        _sumissilehome_entrypoint_0(actor, homing);
        _sumissilehome_entrypoint_3(actor, homing, state->owner);
        _sumissilehome_entrypoint_1(actor, homing, -1);
        _sumissilehome_entrypoint_2(actor, homing, 6000.0f);
        state->mode = 2;
    }
    _sueggmove_entrypoint_4(actor);
    actor_disableCollision(actor);
    if (func_800F693C(owner)) {
        actor->unk74_20 = 0;
    } else if (func_800F690C(owner)) {
        actor->unk74_20 = 0;
    }
    return actor;
}

int suegg_entrypoint_12(Actor *actor)
{
    EggMem *state;
    f32 center[3];
    f32 delta[3];

    state = actor_getAdditionalMem(actor, 0);
    if (func_800D3948()) {
        return 0;
    }
    if (state->timer < 0.6f) {
        return 0;
    }
    func_8010D254(center);
    ml_getdiff_vec3f(delta, center, actor->position);
    return center[1] < actor->position[1] && actor->position[1] < center[1] + 100.0f &&
           delta[0] * delta[0] + delta[2] * delta[2] < 4900.0f;
}

int suegg_entrypoint_13(Actor *actor)
{
    EggMem *state;
    state = actor_getAdditionalMem(actor, 0);
    return state->timer > 2.8f && (_sueggmove_entrypoint_3(actor) || state->timer > 3.5f);
}

int suegg_entrypoint_14(Actor *actor)
{
    EggMem *state;
    f32 limit;
    state = actor_getAdditionalMem(actor, 0);
    limit = func_800C5190(func_800A940C(state->owner));
    if (limit > 2.0f)
        limit = 2.0f;
    return state->timer > limit + limit || !flag_getValue(0x662);
}

void suegg_entrypoint_15(Actor *arg0) 
{
}
// Per-frame update: homing, movement, sprite animation, light.
void suegg_entrypoint_16(Actor *actor)
{
    EggMem *state;
    state = actor_getAdditionalMem(actor, 0);
    if (state->mode != 1) {
        if (state->mode == 2) {
            state->mode = 3;
            _sumissilehome_entrypoint_5(actor, &state->homing, 4500.0f, 1400.0f);
        }
        _sumissilehome_entrypoint_6(actor, &state->homing);
    }
    _sueggmove_entrypoint_9(actor);
    func_80800064_suegg(actor);
    suegg_entrypoint_22(actor);
    state->timer += time_getDelta();
}

// Message handler.
s32 suegg_entrypoint_17(Actor *actor, s32 msg, s32 player)
{
    EggMem *state;

    state = actor_getAdditionalMem(actor, 0);
    switch (msg) {
        case 5: // deflect
            state->hit = 1;
            actor_disableCollision(actor);
            return 1;
        case 0x2C: // destroy
            state->unk39_6 = 1;
            actor_disableCollision(actor);
            actor_mark_delete(actor);
            return 1;
        case 0x92:
            state->unk39_5 = 1;
            break;
        case 0x98:
            state->unk39_6 = 1;
            break;
        case 0x9F:
            func_80800DC0_suegg(actor, player);
            return 1;
        default:
            return 0;
    }
    return 1;
}

s32 suegg_entrypoint_18(actor, out)
Actor *actor;
f32 *out;
{
    ml_getdiff_vec3f(out, (s32) actor + 4, (s32) actor + 0x18);
}

// Matching: the unused copy of the output pointer and the base copy are needed for the match.
s32 suegg_entrypoint_19(Actor *actor, f32 *out)
{
    f32 *unused = out;
    Actor *base = actor;
    ml_vec3f_copy(out, (u32) base + 0x18);
}

// Matching: the unused copy of the output pointer and the base copy are needed for the match.
s32 suegg_entrypoint_20(Actor *actor, f32 *out)
{
    f32 *unused = out;
    Actor *base = actor;
    ml_vec3f_copy(out, (s32) base + 0x28);
}

// Create the attached point light.
void suegg_entrypoint_21(Actor *actor, u32 *param_1)
{
    EggMem *state;

    state = actor_getAdditionalMem(actor, 0);

if (func_800BF8E4() > 0) {
    state->light = func_800C8A98();
    func_800C8CB8(state->light, actor->position);
    func_800C8E84(state->light, param_1);
    func_800C8E54(state->light, 80.0f, 450.0f);
    ml_vec3f_copy(state->last_pos, actor->position);
}

}

void suegg_entrypoint_22(actor) Actor *actor;
{
    EggMem *state;

    state = actor_getAdditionalMem(actor, 0);

if (state->light != 0) {
    if (func_800E3E8C(actor->position, 450.0f) || func_800E3E8C(state->last_pos, 450.0f)) {
        func_800C8CB8(state->light, actor->position);
        ml_vec3f_copy(state->last_pos, actor->position);
    }
}

}

void suegg_entrypoint_23(Actor *actor)
{
    func_8010D930(8, 0, (s32) actor + 4, D_80800E64_suegg);
}

s32 func_80800DC0_suegg(actor, player)
Actor *actor;
s32 player;
{
    EggMem *state;

if ((func_800D3948() == 0) && (func_800F6CC8(player) != (0 * 0))) {
    state = actor_getAdditionalMem(actor, 0);
    state->unk39_6 = 1;
    suegg_entrypoint_3(actor);
    return 1;
}

return 0;
}
