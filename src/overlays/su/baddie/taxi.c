#include "common.h"
#include "core2/float_asm.h"
#include "core2/actoranctrl.h"
#include "core2/actorlist.h"
#include "ba/activeplayer.h"
#include "core2/particle/particle.h"
#include "core2/collision/dispatch.h"
#include "core2/taxi.h"
#include "core2/time.h"
#include "core2/anim/bonetransformlist.h"
#include "core2/nc/camera_motor2.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actoranim.h"
#include "core2/baddiemem.h"
#include "core2/actorfloor.h"
#include "core2/actorrespawn.h"
#include "core2/actorspawn.h"
#include "core2/actormove.h"
#include "core2/actorplayer.h"
#include "fx/sparkle.h"
#include "su/baddieDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddiefade.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ u8 pad8[8];
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
} BaddieTaxiData;

#define BADDIETAXI_DATA(a) ((BaddieTaxiData *) (a)->actorData)

extern s32 func_800905C4(Unk80132ED0 *, s32);

typedef union {
    f32 as_f32;
    s32 as_s32;
} TaxiCallbackFloatWord1001;
extern void _subaddietaxi_entrypoint_6(BoneTransformList *, s32);
typedef struct {
    s32 unk_0;
    s32 passenger_id;
    f32 unk_8;
    f32 pos[3];
} TaxiSpawn62;
s32 func_80800CF0_subaddietaxi(s32 index);
void func_80800C00_subaddietaxi(Actor *actor);

s16 D_80800D50_subaddietaxi[6] = {19, SFX_417_HITTING_AN_ENEMY_3, 22, 18000, 0, 0};
s16 D_80800D5C_subaddietaxi[6] = {19, SFX_4ED_APPEAR, 1, 1000, 5000, 0};
s16 D_80800D68_subaddietaxi[6] = {19, SFX_4EE_DISAPPEAR, 1, 1000, 5000, 0};
s16 D_80800D74_subaddietaxi[32] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 43, 204, 256, 34, 128, 153, 204, 256, 21, 0, 38, 25, 0, 7, 45, 150, 200, 30, 30, 30,
    32, -32640, -32576, 11, 20, 50, 5, 0, 0, 0
};
s16 D_80800DB4_subaddietaxi[22] = {-0x1,  PROP_142_GROGGY, PROP_291_SCRAT_SICK, PROP_28C_GI_BATTERY, PROP_28C_GI_BATTERY, PROP_28C_GI_BATTERY, PROP_28C_GI_BATTERY, PROP_3D6_TERRY_BABY,
                                   PROP_3D6_TERRY_BABY, PROP_3D6_TERRY_BABY, PROP_3D6_TERRY_BABY, PROP_346_SABREMAN, PROP_291_SCRAT_SICK, PROP_486_FLOATY, PROP_486_FLOATY, PROP_486_FLOATY,
                                   0x0,   0x0,   0x0,   0x0,   0x0,   0x0};

// Init flight data: start[3], target[3], saved scale, timer. Actor shrinks to 0.05.
void subaddietaxi_entrypoint_0(Actor *actor, s32 unk_1, f32 *target, s32 unk_3)
{
    TaxiFlight *flight;

    flight = func_8010410C();
    if (unk_3 >= 0) {
        func_80102424(actor, unk_3);
    }
    ml_vec3f_copy(flight->start, actor->position);
    ml_vec3f_copy(flight->target, target);
    flight->scale = actor->scale;
    actor->scale = 0.05f;
    flight->timer = 0.5f;
}

// Per-frame flight along an arc with scale change and sparkles; returns 1 when done.
s32 subaddietaxi_entrypoint_1(Actor *actor, s32 slot)
{
    TaxiFlight *flight;
    s32 events;
    f32 t;
    flight = func_8010410C();
    events = func_800CB518(slot);
    func_800CB698(slot, 6);
    if (flight->timer == 0.0f) {
        return 1;
    }
    if (events & 1) {
        _fxsparkle_entrypoint_1(actor->position, 0xB);
    }
    timer_reachedZero(&flight->timer);
    t = ml_map_f(flight->timer, 0.0f, 0.5f, 0, 1.0f);
    actor->scale = ml_mapNormal_f(t, flight->scale, 0.05f);
    ml_vec3f_interpolate(actor->position, flight->target, flight->start, t);
    actor->position[1] += ml_sin_rad(t * 3.1415927f) * 200.0f;
    func_80104580(actor);
    if (flight->timer == 0.0f) {
        flight->scale = flight->timer;
        ml_vec3f_clear(flight->start);
        ml_vec3f_clear(flight->target);
        if (events & 4) {
            func_800E1610(0, 20.0f, 0.9f, actor->position);
        }
        if (events & 2) {
            func_80800C00_subaddietaxi(actor);
        }
        return 1;
    }
    return 0;
}

// Whether the player faces the actor within a window of max_angle degrees.
s32 func_80800220_subaddietaxi(Actor *actor, f32 max_angle)
{
    f32 player_pos[3];
    f32 facing;
    f32 angle_to_actor;

    func_8010D254(player_pos);
    angle_to_actor = func_800F1DF4(player_pos, actor->position);
    facing = activePlayer_getYaw();
    return mlAbsF(mlDiffDegF(facing, angle_to_actor)) < max_angle;
}

// Pickup test: slot state 1 or 5, player faces actor, actor visible, taxi state 0x13.
int subaddietaxi_entrypoint_2(Actor *actor, s32 slot)
{
    s32 state;
    state = func_800CB3E0(slot);
    if ((state != 1) && (state != 5)) {
        return 0;
    }
    if (func_80800220_subaddietaxi(actor, 9e+01f) == 0) {
        return 0;
    }
    if (_subaddiefade_entrypoint_0(actor) < 0x78) {
        return 0;
    }
    return func_8008FCC8(actor->unk0) == 0x13 && func_800905C4(actor->unk0, slot) != 0;
}

void subaddietaxi_entrypoint_3(void) {
}

// Map start: re-place stored passengers in the registry whose stored map is the current map.
void subaddietaxi_entrypoint_4(void)
{
    f32 pos[3];
    f32 rotation;
    s32 map;
    s32 slot;
    s32 stored_map;

    map = map_getCurrent();
    for (slot = 1; slot != 16; slot++) {
        switch (func_800CB3E0(slot)) {
            case 0:
            case 2:
            case 3:
            case 4:
                break;
            case 1:
                rotation = func_800CB3FC(slot, pos, &stored_map);
                if (stored_map == map) {
                    func_800CB534(slot, pos, rotation);
                }
                break;
            case 5:
                func_800CB70C(slot);
                func_800CB698(slot, 1);
                rotation = func_800CB3FC(slot, pos, &stored_map);
                if (stored_map == map) {
                    func_800CB534(slot, pos, rotation);
                }
                break;
            case 6:
                rotation = func_800CB3FC(slot, pos, &stored_map);
                if (stored_map == map) {
                    func_800CB534(slot, pos, rotation);
                }
            default:
                break;
        }
    }
}

// Restore a passenger at its stored position if it is on the current map; returns 1 if placed.
s32 subaddietaxi_entrypoint_5(Actor *actor, s32 slot)
{
    s32 stored_map;
    s32 unk_1;
    f32 pos[3];
    f32 rotation;
    s32 placed;

    placed = 0;
    rotation = func_800CB45C(slot, pos, &stored_map, &unk_1);
    if (map_getCurrent() == stored_map) {
        actor->rotation[1] = rotation;
        ml_vec3f_copy(actor->position, pos);
        actor->unk74_7 = unk_1;
        placed = 1;
        _subaddiefade_entrypoint_2(actor);
        _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80800D5C_subaddietaxi);
    } else
        actor_mark_delete(actor);
    func_800CB698(slot, 1);
    func_800CB70C(slot);
    return placed;
}

void subaddietaxi_entrypoint_6(BoneTransformList *actor, TaxiCallbackFloatWord1001 scale)
{
    f32 vec[3];
    // Matching: empty block needed for the match.
    if (1) {
    }
    ml_vec3f_assign_value(vec, scale.as_f32, scale.as_f32, scale.as_f32);
    boneTransformList_setBoneScale(actor, 0x12, vec);
}

void subaddietaxi_entrypoint_7(Unk80132ED0 *ref)
{
    Actor *actor;
    TaxiFlight *flight;
    AnimCtrl *anctrl;
    TaxiCallbackFloatWord1001 scale;
    actor = actorList_getFromMarker(ref);
    flight = func_8010410C();
    anctrl = func_80104248(actor);
    ml_vec3f_copy(flight->start, actor->position);
    flight->scale = actor->scale;
    func_8008AEE4(anctrl, _subaddietaxi_entrypoint_6);
    scale.as_f32 = 1.0f;
    func_8008AF04(anctrl, scale.as_s32);
    _subaddiefade_entrypoint_1(actor, 0xFF);
}

void subaddietaxi_entrypoint_8(Unk80132ED0 *ref, f32 *target, f32 t, f32 progress,
                               s32 slot)
{
    Actor *actor;
    TaxiFlight *flight;
    s32 pad;
    TaxiCallbackFloatWord1001 scale;

    actor = actorList_getFromMarker(ref);
    flight = func_8010410C();
    if (func_800CB518(slot) & 1) {
        _fxsparkle_entrypoint_1(actor->position, 11);
    }
    ml_vec3f_interpolate(actor->position, target, flight->start, t);
    actor->scale = ml_map_f(progress, 0.0f, 1.0f, 0.01f, flight->scale);
    if (0.45f < progress) {
        scale.as_f32 = 1 / progress;
    } else {
        scale.as_f32 = ml_map_f(progress, 0.0f, 0.45f, 0.01f, 1.0f / progress);
    }
    func_8008AF04(func_80104248(actor), scale.as_s32);
}

// Store the passenger's position in its registry slot unless flagged.
void subaddietaxi_entrypoint_9(Actor *actor, s32 slot)
{
    if (!actor->unk64_17) {
        func_800CB6B4(slot, actor->position, actor->rotation[1], map_getCurrent());
    }
}

void subaddietaxi_entrypoint_10(Actor *actor, s32 unk_1, s32 unk_2)
{
    TaxiFlight *data;
    data = func_8010410C();
    if (unk_2 >= 0) {
        func_80102424(actor, unk_2);
    }
    BADDIETAXI_DATA(actor)->unk1C = -6800.0f;
    ml_vec3f_getVecFromYaw(BADDIETAXI_DATA(actor)->unk10, actor->rotation[1],
                  300.0f);
    BADDIETAXI_DATA(actor)->unk10[1] = 1800.0f;
    BADDIETAXI_DATA(actor)->unk0 = 8.0f;
    BADDIETAXI_DATA(actor)->unk4 = actor->scale;
    actor->scale = 0.05f;
    _subaddieDll_entrypoint_4(actor, 1);
    data->unk20 = 0;
}

// Drop-off flight: passenger falls out of the backpack and lands on the floor.
s32 subaddietaxi_entrypoint_11(Actor *actor, s32 slot)
{
    TaxiFlight *data;
    s32 alpha;
    s32 events;
    s32 hit;
    s32 landed;
    f32 hit_dir[3];
    f32 hit_angle;
    f32 *pos;
    f32 floor_y;

    data = func_8010410C();
    func_800CB698(slot, 5);
    timer_reachedZero(&BADDIETAXI_DATA(actor)->unk0);
    if (BADDIETAXI_DATA(actor)->unk1C != 0.0f) {
        events = func_800CB518(slot);
        if (events & 1) {
            _fxsparkle_entrypoint_1(actor->position, 0xB);
        }
        hit = func_8010B990(actor, 0x204024);
        if (hit & 0x28) {
            landed = hit & 8;
            if (hit & 0x20) {
                func_8010AA54(hit_dir);
                if (func_800F1884(hit_dir, &hit_angle)) {
                    if (func_800F2094(hit_angle, 90.0f) < 45.0f) {
                        landed = (hit & 8) + 1;
                    }
                } else if (hit_dir[1] > 0.0f) {
                    landed = (hit & 8) + 1;
                }
            }
            if (landed) {
                pos = actor->position;
                ml_vec3f_clear(BADDIETAXI_DATA(actor)->unk10);
                BADDIETAXI_DATA(actor)->unk1C = 0.0f;
                if (func_800C696C(pos, 50.0f, -50.0f, actor->unk14, &floor_y) &&
                    actor->position[1] < floor_y) {
                    actor->position[1] = floor_y;
                }
                if (events & 4) {
                    func_800E1610(0, 20.0f, 0.9f, pos);
                }
                if (events & 2) {
                    func_80800C00_subaddietaxi(actor);
                }
            }
        }
    }
    alpha = _subaddiefade_entrypoint_0(actor);
    _subaddiefade_entrypoint_1(
        actor, (s32) ml_map_f(BADDIETAXI_DATA(actor)->unk0, 0, 1.0f, 0.0f, 255.0f));
    actor->scale = ml_map_f(BADDIETAXI_DATA(actor)->unk0, 7.7f, 8.0f,
                                 BADDIETAXI_DATA(actor)->unk4, 0.05f);
    if (alpha == 255 && _subaddiefade_entrypoint_0(actor) != 255) {
        _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80800D68_subaddietaxi);
    }
    if (_subaddiefade_entrypoint_0(actor) != 255) {
        func_801078DC(actor, &data->unk20);
    }
    if (BADDIETAXI_DATA(actor)->unk0 == 0.0f || actor->position[1] < -30000.0f) {
        _subaddieDll_entrypoint_4(actor, 0);
        return 1;
    }
    return 0;
}

int subaddietaxi_entrypoint_12(struct Actor *actor, s32 unk_1)
{
    return BADDIETAXI_DATA(actor)->unk1C == 0.0f;
}

// Claim a registry slot for the passenger and store its map and position.
int subaddietaxi_entrypoint_13(Actor *actor, s32 slot, struct TaxiCallbacks *(*unk_2)(void), s32 unk_3)
{
    s32 claimed;
    s32 map;
    claimed = func_800CB4D0(slot, unk_2, unk_3);
    if (claimed != 0) {
        map = map_getCurrent();
        func_800CB764(slot, actor->position, actor->rotation[1], map,
                               actor->unk74_7);
        func_800CB70C(slot);
    }
    actor->unk14 = 0x420021;
    return claimed;
}

void subaddietaxi_entrypoint_14(Actor *actor, s32 unk_1)
{
    func_8010410C()->unk20 = 0;
    _subaddieDll_entrypoint_4(actor, 1);
}

s32 subaddietaxi_entrypoint_15(Actor *actor, s32 unk_1)
{
    unsigned long alpha;
    func_801078DC(actor, &func_8010410C()->unk20);
    alpha = _subaddiefade_entrypoint_0(actor);
    if (alpha == 0xFF) {
        _subaddieDll_entrypoint_4(actor, 0);
        return 1;
    }
    return 0;
}

void func_80800C00_subaddietaxi(Actor *actor)
{
    func_800BBCB8(actor->position, actor->position, 1.0f, 6, D_80800D74_subaddietaxi);
    _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80800D50_subaddietaxi);
}

// Spawn a passenger actor.
void subaddietaxi_entrypoint_16(s32 passenger_id, Vec3f pos, f32 unk_4, s32 unk_5)
{
    Actor *actor;
    TaxiSpawn62 spawn;

    spawn.passenger_id = passenger_id;
    spawn.pos[0] = pos.pos.x;
    spawn.pos[1] = pos.pos.y;
    spawn.pos[2] = pos.pos.z;
    spawn.unk_8 = unk_4;
    spawn.unk_0 = unk_5;
    actor = actor_spawnWithYaw_f32(func_80800CF0_subaddietaxi(spawn.passenger_id), spawn.pos,
                          (s32) spawn.unk_8);
    actor->unk74_7 = spawn.unk_0;
    event_sendToActor(actor, EVENT_44_TAXI_PASSENGER_SPAWNED, spawn.passenger_id);
}

s32 func_80800CF0_subaddietaxi(s32 index)
{
    return D_80800DB4_subaddietaxi[index];
}
