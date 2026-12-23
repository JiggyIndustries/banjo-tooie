#include "common.h"
#include "ba/activeplayer.h"
#include "core2/particle/particle.h"
#include "core2/map/mapModel.h"
#include "core2/sfx/source.h"
#include "core2/asset.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/timescore.h"
#include "core2/model/modelRender.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/actor_array.h"
#include "core2/actoranim.h"
#include "core2/actormodel.h"
#include "core2/actorlist.h"
#include "core2/actorplayer.h"
#include "core2/rand.h"
#include "su/baddiefind.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
} PiranhaData;

#define PIRANHA_DATA(a) ((PiranhaData *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 pos[3];
    /* 0x0C */ f32 velocity[3];
    /* 0x18 */ f32 target[3];
    /* 0x24 */ f32 rotation[2];
    /* 0x2C */ f32 speed;
} PiranhaFish;
typedef struct {
    /* 0x00 */ u8 unk_0;
    /* 0x01 */ u8 drawn;
    /* 0x02 */ u8 saved_state;
    /* 0x03 */ u8 pad3;
    /* 0x04 */ f32 target[3];
    /* 0x10 */ f32 floor_y;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u32 unk_18;
    /* 0x1C */ PiranhaFish fish[1];
} PiranhaMem;
void func_80801420_chpiranha(Actor *actor);
void func_8080154C_chpiranha(Actor *actor);
s32 func_80801638_chpiranha(Actor *actor);
void func_80801508_chpiranha(Actor *this);
void func_80801250_chpiranha(f32 *param_0, f32 *param_1, f32 *param_2, f32 param_3, f32 param_4,
                             f32 *param_5, f32 *param_6);
void func_80800EFC_chpiranha(Actor *param_0, f32 *param_1, f32 param_2);
f32 func_80800CAC_chpiranha(void);

void func_808002A0_chpiranha(Actor *actor);
void func_8080003C_chpiranha(Actor *actor, GraphicsBuffers *param_1);
void func_80800000_chpiranha(Actor *actor);
void func_80800280_chpiranha(Actor *actor);
s32 func_8080182C_chpiranha(Actor *actor, s32 event, s32 param_2);

s16 D_80801B10_chpiranha[40] = {29, ASSET_63A_MODEL_BEE, 22, 2, 4, 128, 7, 3, 8, 204, 256, 3, SFX_417_HITTING_AN_ENEMY_3, 10000, 42, 0, 2, 512, 640, 21, 0, 166, 27, -1800, -1800, 35, 64, 39, -600, -600, 600, 600, 44, -300, 750, -300, 300, 900, 300, 0};
ActorData D_80801B60_chpiranha = {MARKER_2C1_PIRANHA_1, PROP_2FC_PIRANHA_1, ASSET_73F_MODEL_FISH_1, 1, NULL, func_808002A0_chpiranha, NULL, func_8080003C_chpiranha,
    0xFA0, 0, 1.0f, 0, 0, {{0, 1}}, func_80800000_chpiranha, NULL, 0, 0, func_80800280_chpiranha,
    actor_new, {{-32768, 2}}, func_8080182C_chpiranha, NULL};
ActorData D_80801BA8_chpiranha = {MARKER_2C2_PIRANHA_2, PROP_2FD_PIRANHA_2, ASSET_73F_MODEL_FISH_1, 7, NULL, func_808002A0_chpiranha, NULL, func_8080003C_chpiranha,
    0xFA0, 0, 1.0f, 0, 0, {{0, 1}}, func_80800000_chpiranha, NULL, 0, 0, func_80800280_chpiranha,
    actor_new, {{-32768, 2}}, func_8080182C_chpiranha, NULL};
ActorData D_80801BF0_chpiranha = {MARKER_2C3_PIRANHA_3, PROP_2FE_PIRANHA_3, ASSET_73F_MODEL_FISH_1, 7, NULL, func_808002A0_chpiranha, NULL, func_8080003C_chpiranha,
    0xFA0, 0, 1.0f, 0, 0, {{0, 1}}, func_80800000_chpiranha, NULL, 0, 0, func_80800280_chpiranha,
    actor_new, {{-32768, 2}}, func_8080182C_chpiranha, NULL};

void func_80801690_chpiranha(Actor *actor, f32 *pos);

void func_80800000_chpiranha(Actor *actor)
{
    actor_reallocAdditionalMem(actor, 0, 0);
    actor->unk3C = 0;
    flag_setValue(FLAG2_6A8_PIRANHA_UNKNOWN, 0);
}

// Draws every fish; the first 10 also get a shadow model.
void func_8080003C_chpiranha(Actor *actor, GraphicsBuffers *param_1)
{
    PiranhaMem *school;
    ModelBin *model;
    s32 i;
    f32 pos[3];
    f32 rot[3];
    PiranhaFish *fish;
    ModelBin *shadow_model;

    school = actor_getAdditionalMem(actor, 0);
    model = actor_getModel(actor->unk0);
    for (i = 0, fish = school->fish; i < actor->unk6C_0;
         i++, fish++) {
        ml_vec3f_assign_value(rot, 0.0, fish->rotation[1] - 90.0f, 0.0f);
        ml_vec3f_sum(pos, actor->position, fish->pos);
        modelRender_setDepthMode(2);
        modelRender_setAlpha(255);
        func_800DE448(pos, rot, 0.075f, 0, model);
        school->drawn |= func_800DF350();
        if (i < 10) {
            shadow_model = asset_load(ASSET_637_MODEL_SHADOW_1);
            if (shadow_model) {
                pos[1] = school->floor_y + 6.0f;
                modelRender_setAlpha(192);
                modelRender_setDepthMode(2);
                func_800DE448(pos, rot, 0.1f, 0, shadow_model);
                school->drawn |= func_800DF350();
            }
        }
    }
}

void func_80800218_chpiranha(Actor *actor, s32 state)
{
    if (actor->unk70_10 == 7) {
        actor->unk64_16 = 1;
    }
    func_80101FDC(actor, state);
    if (state == 7) {
        actor->unk64_16 = 0;
    }
}

void func_80800280_chpiranha(Actor *actor)
{
    actor->unk6C_0 = actor->unk74_7;
}

// Per-frame update: wall bounce, guard following and the state machine (7 = guarding,
// 3/4 = chase and bite the player).
void func_808002A0_chpiranha(Actor *actor)
{
    f32 accel[3];
    f32 old_pos[3];
    f32 next_pos[3];
    f32 normal[3];
    PiranhaMem *school;
    f32 player_pos[3];
    f32 dt;
    f32 dist_sq;
    f32 dot;

    school = actor_getAdditionalMem(actor, 0);
    dt = time_getDelta();

    if (!func_8010C9B0(actor->position, 0x5DC)) {
        if (actor->unk5F != 0) {
            sfxsource_freeSfxsourceByIndex(actor->unk5F);
            actor->unk5F = 0;
            flag_setValue(FLAG2_6A8_PIRANHA_UNKNOWN, 0);
        }
    }

    if (actor->unk3C != 0) {
        Actor *guard;
        if (actor->unk3C->unk24_22 == MARKER_22F_BAD_BEEHIVE) {
            guard = actorList_getFromMarker(actor->unk3C);
            ml_vec3f_copy(school->target, guard->position);
            school->target[1] += 250.0f;
        }
    }

    ml_vec3f_copy(old_pos, actor->position);

    ml_getScaledVec3f(next_pos, PIRANHA_DATA(actor)->unk10, dt);

    ml_vec3f_add(next_pos, actor->position);

    if (mapModel_intersectMovingSphere(old_pos, next_pos, 75.0f, normal, 3, 0)) {
        ml_vec3f_normalizeMagnitude(normal);

        dot = ml_vec3f_dot_product(PIRANHA_DATA(actor)->unk10, normal);

        // Reflect the velocity off the hit surface.
        ml_getScaledVec3f(PIRANHA_DATA(actor)->unk10, normal, dot * -1.5f);

        ml_getScaledVec3f(PIRANHA_DATA(actor)->unk0, normal, 37.5f);

        ml_vec3f_add(PIRANHA_DATA(actor)->unk0, actor->position);

        if (actor->unk70_10 != 6) {
            school->saved_state = actor->unk70_10;
            func_80800218_chpiranha(actor, 6);
        }
    }

    func_80801250_chpiranha(PIRANHA_DATA(actor)->unk0, actor->position, PIRANHA_DATA(actor)->unk10,
                            PIRANHA_DATA(actor)->unkC, 100.0f, 0, accel);

    func_8008FE94(5, player_pos);

    dist_sq = ml_vec3f_horizontal_distance_squared_zero_likely(actor->position, PIRANHA_DATA(actor)->unk0);

    switch (actor->unk70_10) {
        case 7: {
            Actor *guard;
            if (actor->unk3C != 0) {
                guard = actorList_getFromMarker(actor->unk3C);

                if (actor->unk3C->unk24_22 == MARKER_22F_BAD_BEEHIVE) {
                    ml_vec3f_copy(PIRANHA_DATA(actor)->unk0, school->target);

                    ml_vec3f_copy(actor->position, school->target);
                }

                if (guard->unk70_10 != 2) {
                    break;
                }

                school->target[1] += 150.0f;

                func_80800EFC_chpiranha(actor, school->target, 100.0f);

                func_80800218_chpiranha(actor, 2);

                actor->unk3C = 0;
                actor->unk58 = 0.0f;
            } else {
                school->target[1] += 150.0f;
                func_80800218_chpiranha(actor, 3);
            }
            break;
        }

        case 1:
            if (func_80801638_chpiranha(actor)) {
                func_80800218_chpiranha(actor, 2);
            }

            if (actor->unk3C != 0) {
                if (actor->unk3C->unk24_22 == MARKER_22F_BAD_BEEHIVE) {
                    ml_vec3f_copy(PIRANHA_DATA(actor)->unk0, school->target);

                    ml_vec3f_copy(actor->position, school->target);
                }
            }

            if (dist_sq < 2500.0f) {
                func_80800EFC_chpiranha(actor, school->target, 100.0f);
            }
            break;

        case 2:
            if (dist_sq < 2500.0f) {
                func_80800EFC_chpiranha(actor, school->target, 100.0f);
            }

            func_80801508_chpiranha(actor);
            break;

        case 3:
            ml_vec3f_copy(PIRANHA_DATA(actor)->unk0, player_pos);

            PIRANHA_DATA(actor)->unk0[1] += 50.0f;

            if (actor->unk0->unk24_22 == MARKER_2C2_PIRANHA_2) {
                actor->unk58 += dt;

                if (dist_sq < 2500.0f && actor->unk58 > 0.5f && (actor->unk6C_0 > 0.0f) &&
                    func_8010D284() != 3 && func_80800CAC_chpiranha() > 5000.0f) {
                    // Bite: damage the player.
                    func_80090434(0xD);
                    actor->unk58 -= 0.5f;
                }

                if (dist_sq > 2500.0f) {
                    f32 offset[3];
                    offset[1] = 0.0f;
                    func_800EFCD8(offset, activePlayer_getYaw(), 100.0f);
                    ml_vec3f_add(PIRANHA_DATA(actor)->unk0, offset);

                    if (PIRANHA_DATA(actor)->unkC < 250.0f) {
                        PIRANHA_DATA(actor)->unkC *= 1.1f;
                    }
                }

                if (dist_sq > 7500.0f) {
                    if (PIRANHA_DATA(actor)->unkC < 250.0f) {
                        PIRANHA_DATA(actor)->unkC *= 1.1f;
                    } else if (PIRANHA_DATA(actor)->unkC > 100.0f) {
                        PIRANHA_DATA(actor)->unkC *= 0.9f;
                    }
                }

                if (dist_sq < 2750.0f) {
                    func_80800EFC_chpiranha(actor, player_pos, 50.0f);

                    func_80800218_chpiranha(actor, 4);
                }
            } else {
                if (PIRANHA_DATA(actor)->unkC < 100.0f) {
                    PIRANHA_DATA(actor)->unkC += 5.0f;
                } else if (PIRANHA_DATA(actor)->unkC > 100.0f) {
                    PIRANHA_DATA(actor)->unkC -= 5.0f;
                }

                if (dist_sq < 2500.0f) {
                    func_80800EFC_chpiranha(actor, player_pos, 50.0f);

                    func_80800218_chpiranha(actor, 4);
                }
            }

            func_8080154C_chpiranha(actor);
            break;

        case 4:
            player_pos[1] += 50.0f;

            actor->unk58 += dt;

            if (actor->unk0->unk24_22 == MARKER_2C2_PIRANHA_2) {
                if (actor->unk58 > 0.5f && (actor->unk6C_0 > 0.0f) && func_8010D284() != 3 &&
                    func_80800CAC_chpiranha() > 5000.0f) {
                    func_80090434(0xD);
                    actor->unk58 -= 0.5f;
                }
            } else {
                if (actor->unk58 > 0.5f && (actor->unk6C_0 > 0.0f) && func_8010D284() != 3) {
                    func_80090434(0xD);
                    actor->unk58 -= 0.5f;
                }
            }

            // Player mode 3: lose one fish every 0.2 s.
            if (actor->unk58 > 0.2f && func_8010D284() == 3) {
                f32 fish_pos[3];
                if (actor->unk6C_0-- > 0) {
                    ml_vec3f_sum(fish_pos,
                                  school->fish[actor->unk6C_0].pos,
                                  actor->position);

                    func_80801690_chpiranha(actor, fish_pos);

                    actor->unk58 -= 0.2f;
                }
            }

            if (actor->unk6C_0 == 0) {
                actorMarker_mark_delete(actor->unk0);
            }

            if (dist_sq < 2500.0f) {
                func_80800EFC_chpiranha(actor, player_pos, 50.0f);
            }

            if (dist_sq > 2500.0f || func_80800CAC_chpiranha() > 0.0f) {
                func_80800218_chpiranha(actor, 3);
            } else {
                func_8080154C_chpiranha(actor);
            }
            break;

        case 5:
            ml_vec3f_copy(PIRANHA_DATA(actor)->unk0, school->target);

            if (actor->unk0->unk24_22 != MARKER_2C2_PIRANHA_2) {
                if (dist_sq < 2500.0f) {
                    func_80800218_chpiranha(actor, 2);
                }

                func_80801508_chpiranha(actor);
            } else {
                if (func_80800CAC_chpiranha() > 7500.0f && dist_sq < 2500.0f) {
                    func_80800218_chpiranha(actor, 2);
                }
            }
            break;

        case 6:
            if (dist_sq < 2500.0f) {
                func_80800218_chpiranha(actor, school->saved_state);
            }
    }

    if (school->drawn != 0 && actor->unk70_10 != 7) {
        func_80801420_chpiranha(actor);
    }

    school->drawn = 0;
}

// Returns the squared player speed.
f32 func_80800CAC_chpiranha(void)
{
    f32 velocity[3];

    f32 speed_sq;

    activePlayer_get_velocity_vec3f(velocity);
    // Matching: y goes through the result local so it lands in f2.
    speed_sq = velocity[1];
    speed_sq = velocity[0] * velocity[0] + speed_sq * speed_sq + velocity[2] * velocity[2];
    return speed_sq;
}

void func_80800CEC_chpiranha(f32 *origin, f32 *target, f32 radius, f32 *speed, f32 speed_min,
                             f32 speed_max)
{
    s32 i;

    i = 0;
    do {
        ml_vec3f_assign_value(target, rand_fBounded(-radius, radius), rand_fBounded(-radius, radius),
                      rand_fBounded(-radius, radius));
        i++;
    } while (i < 10 && ml_vec3f_horizontal_distance_squared_zero_likely(origin, target) < radius * radius);
    *speed = rand_fBounded(speed_min, speed_max);
}

void func_80800DD0_chpiranha(Actor *actor, PiranhaFish *fish)
{
    f32 radius;
    f32 speed_min;
    f32 speed_max;

    if (actor->unk70_10 != 7) {
        radius = actor->unk70_10 == 4 ? (actor->unk0->unk24_22 == MARKER_2C2_PIRANHA_2 ? 150.0f : 50.0f)
                                         : (actor->unk70_10 == 3 ? 100.0f : 150.0f);
        speed_min = actor->unk70_10 == 1 ? 20.0f : 40.0f;
        speed_max = actor->unk70_10 == 1 ? 40.0f : 80.0f;
        func_80800CEC_chpiranha(fish->pos, fish->target, radius, &fish->speed, speed_min, speed_max);
    } else {
        func_80800CEC_chpiranha(fish->pos, fish->target, 5.0f, &fish->speed, 5.0f, 5.0f);
    }
}

void func_80800EFC_chpiranha(Actor *actor, f32 *anchor, f32 radius)
{
    f32 delta[3];
    f32 *target;
    f32 speed_min;
    f32 speed_max;
    f32 unk_0;

    target = PIRANHA_DATA(actor)->unk0;
    ml_getdiff_vec3f(delta, actor->position, anchor);
    // Matching: the empty blocks are needed for the match.
    if (1) {
    }
    if (1) {
    }
    if (actor->unk70_10 != 7) {
        if (actor->unk0->unk24_22 != MARKER_2C2_PIRANHA_2) {
            if (actor->unk70_10 == 5) {
                speed_min = 20.0f;
            } else {
                speed_min = 25.0f;
            }
            if (actor->unk70_10 == 5) {
                speed_max = 20.0f;
            } else {
                speed_max = 30.0f;
            }
            func_80800CEC_chpiranha(delta, target, radius, &PIRANHA_DATA(actor)->unkC, speed_min, speed_max);
        } else {
            if (actor->unk70_10 == 5) {
                speed_min = 20.0f;
            } else {
                speed_min = 25.0f;
            }
            if (actor->unk70_10 == 5) {
                speed_max = 20.0f;
            } else {
                speed_max = 30.0f;
            }
            func_80800CEC_chpiranha(delta, target, radius, &PIRANHA_DATA(actor)->unkC, speed_min, speed_max);
        }
    } else {
        func_80800CEC_chpiranha(delta, target, 5.0f, &PIRANHA_DATA(actor)->unkC, 5.0f, 5.0f);
    }
    ml_vec3f_add(target, anchor);
}

// Allocates the fish data and gives every fish a start position and first target.
void func_8080106C_chpiranha(Actor *actor)
{
    u32 i;
    PiranhaMem *school;
    PiranhaFish *fish;
    f32 x;
    f32 y;
    actor_reallocAdditionalMem(actor, 0, actor->unk6C_0 * 0x30 + 0x1C);
    school = actor_getAdditionalMem(actor, 0);
    i = 0;
    fish = school->fish;
    for (; i < actor->unk6C_0; i++, fish++) {
        if (actor->unk0->unk24_22 == MARKER_2C1_PIRANHA_1) {
            // Matching: x and y are separate temporaries for the match.
            x = rand_fBounded(-150.0f, 150.0f);
            y = rand_fBounded(-150.0f, 150.0f);
            ml_vec3f_assign_value(fish->pos, x, y, rand_fBounded(-150.0f, 150.0f));
        } else {
            ml_vec3f_assign_value(fish->pos, 0.0f, -50.0f, 0.0f);
        }
        ml_vec3f_clear(fish->velocity);
        ml_vec3f_clear(fish->rotation);
        func_80800DD0_chpiranha(actor, fish);
    }
    ml_vec3f_assign_value(PIRANHA_DATA(actor)->unk10, 0.0f, 1.0f, 0.0f);
    func_80800EFC_chpiranha(actor, school->target, 100.0f);
}

// Rescales vec to new_length.
void func_80801210_chpiranha(f32 *vec, f32 length, f32 new_length)
{
    if (length != 0.0f) {
        ml_vec3f_apply_scale(vec, new_length / length);
    }
}

// Spring steering: accelerate pos toward target, integrate velocity, clamp to max_speed.
void func_80801250_chpiranha(f32 *target, f32 *pos, f32 *velocity, f32 max_speed, f32 near_dist,
                             f32 *rotation, f32 *accel)
{
    f32 dt;
    f32 len;
    f32 zero[3];

    dt = time_getDelta();
    ml_getdiff_vec3f(accel, target, pos);
    len = ml_vec3f_magnitude(accel);
    if (len < near_dist + near_dist) {
        func_80801210_chpiranha(accel, len, 8.0f * max_speed);
    } else {
        func_80801210_chpiranha(accel, len, max_speed + max_speed);
    }
    pos[0] += velocity[0] * dt + (accel[0] * dt) * dt;
    pos[1] += velocity[1] * dt + (accel[1] * dt) * dt;
    pos[2] += velocity[2] * dt + (accel[2] * dt) * dt;
    velocity[0] += accel[0] * dt;
    velocity[1] += accel[1] * dt;
    velocity[2] += accel[2] * dt;
    len = ml_vec3f_magnitude(velocity);
    if (max_speed < len) {
        func_80801210_chpiranha(velocity, len, max_speed);
    }
    if (rotation != NULL) {
        ml_vec3f_clear(zero);
        func_800F18FC(velocity, zero, rotation);
    }
}

// Steers every fish and picks a new target for those that reached theirs.
void func_80801420_chpiranha(Actor *actor)
{
    PiranhaFish *fish;
    f32 *target;
    u32 i;
    f32 accel[3];

    fish = actor_getAdditionalMem(actor, 0);
    i = 0;
    fish = ((PiranhaMem *) fish)->fish;
    for (; i < actor->unk6C_0; i++, fish++) {
        target = fish->target;
        func_80801250_chpiranha(target, fish->pos, fish->velocity,
                                fish->speed, 150.0f, fish->rotation,
                                accel);
        if (ml_vec3f_horizontal_distance_squared_zero_likely(fish->pos, target) < 2500.0f) {
            func_80800DD0_chpiranha(actor, fish);
        }
    }
}

void func_80801508_chpiranha(Actor *this)
{
    if (func_8010C500(this) && func_8010C9B0(this->position, 0x384)) {
        func_80800218_chpiranha(this, 3);
    }
}

void func_8080154C_chpiranha(Actor *actor)
{
    s32 give_up = 0;

    if (!func_8010C500(actor)) {
        give_up = 1;
    }
    if (actor->unk0->unk24_22 != MARKER_2C2_PIRANHA_2) {
        if (!func_8010C9B0(actor->position, 900)) {
            give_up = 1;
        }
    } else if (func_80800CAC_chpiranha() < 2500.0f &&
               (f32) rand_iBounded(25, 75) < actor->unk58) {
        give_up = 1;
        actor->unk58 = 0.0f;
    }
    if (give_up) {
        func_80800218_chpiranha(actor, 5);
        func_80800EFC_chpiranha(actor, ((PiranhaMem *) actor_getAdditionalMem(actor, 0))->target, 100.0f);
    }
}

s32 func_80801638_chpiranha(Actor *actor)
{
    return (actor->unk3C != NULL)
               ? actor->unk3C->unk12_1 !=
                     ((PiranhaMem *) actor_getAdditionalMem(actor, 0))->unk_18
               : 1;
}

void func_80801690_chpiranha(Actor *actor, f32 *pos)
{
    func_800BBCB8(pos, NULL, 1.0f, 1, D_80801B10_chpiranha);
}

// Picks the nearest of actors 0x211/0x199/0x19A within 500 units as guard target.
Actor *func_808016D0_chpiranha(Actor *actor)
{
    Actor *found;
    Actor *nearest;
    f32 nearest_dist;
    f32 found_dist;
    s32 pad;

    nearest = _subaddiefind_entrypoint_0(actor->position, PROP_211_BEEHIVE, -1, &nearest_dist);
    found = _subaddiefind_entrypoint_0(actor->position, PROP_199_PIRANHA_GUARD_TARGET_UNKNOWN, -1, &found_dist);
    if (found && !nearest)
        nearest = found;
    if (found && nearest && (found_dist < nearest_dist || nearest_dist > 500.0f)) {
        nearest = found;
        nearest_dist = found_dist;
    }
    found = _subaddiefind_entrypoint_0(actor->position, PROP_19A_BAD_BEEHIVE, -1, &found_dist);
    if (found && !nearest)
        nearest = found;
    if (found && nearest && (found_dist < nearest_dist || nearest_dist > 500.0f)) {
        nearest = found;
        nearest_dist = found_dist;
    }
    if (nearest)
        actor->unk3C = nearest->unk0;
    else
        actor->unk3C = NULL;
    if (nearest_dist > 500.0f)
        actor->unk3C = NULL;
    return nearest;
}

// Event 0x95: set up the fish and the guard target.
s32 func_8080182C_chpiranha(Actor *actor, s32 event, s32 param_2)
{
    f32 ray_start[3];
    f32 ray_end[3];
    f32 hit[3];
    PiranhaMem *school;
    Actor *guard;
    if (event == EVENT_95_ACTOR_SPAWNED) {
        func_8080106C_chpiranha(actor);
        school = actor_getAdditionalMem(actor, 0);
        guard = func_808016D0_chpiranha(actor);
        school->floor_y = actor->position[1];
        ml_vec3f_copy(school->target, actor->unk3C ? guard->position : actor->position);
        if (actor->unk0->unk24_22 == MARKER_2C1_PIRANHA_1)
            school->target[1] += 250.0f;
        else
            school->target[1] += 100.0f;
        ml_vec3f_copy(actor->position, school->target);
        ml_vec3f_copy(PIRANHA_DATA(actor)->unk0, actor->position);
        ml_vec3f_copy(ray_start, actor->position);
        ml_vec3f_copy(ray_end, actor->position);
        ray_start[1] += 50.0f;
        ray_end[1] -= 500.0f;
        if (mapModel_intersectLine(ray_start, ray_end, hit, actor->unk14))
            school->floor_y = ray_end[1];
        if (actor->unk3C)
            school->unk_18 = actor->unk3C->unk12_1;
        else
            school->unk_18 = 0;
        school->drawn = 1;
        if (actor->unk3C)
            flag_setValue(FLAG_034_PIRANHA_GUARD_UNUSED, 1);
        if (actor->unk0->unk24_22 == MARKER_2C1_PIRANHA_1)
            func_80800218_chpiranha(actor, actor->unk3C ? 1 : 2);
        else
            func_80800218_chpiranha(actor, actor->unk3C ? 7 : 2);
        actor->unk58 = 0.0f;
        actor->unk64_20 = func_800DB9B0() | flag_getValue(FLAG2_650_CREDITS_STARTING);
    } else {
        return 0;
    }
    return 1;
}

ActorData* chpiranha_entrypoint_0(void)
{
    return &D_80801B60_chpiranha;
}
ActorData* chpiranha_entrypoint_1(void)
{
    return &D_80801BA8_chpiranha;
}
ActorData* chpiranha_entrypoint_2(void)
{
    return &D_80801BF0_chpiranha;
}
