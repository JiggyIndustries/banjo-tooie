#include "su/coasterfly.h"
#include "core2/1EA5180.h"
#include "core2/1EDFED0.h"
#include "core2/rand.h"
#include "su/baddierouteDll.h"
#include "su/coasterflydata.h"
#include "su/expression.h"
#include "ch/baddiesetup.h"
#include "ch/flamer.h"
#include "core2/1E691A0.h"
#include "core2/1E97EF0.h"
#include "core2/1E9A960.h"
#include "core2/1EB2840.h"
#include "core2/1EC4CC0.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC070.h"
#include "core2/1EDDC40.h"
#include "core2/1EE06E0.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4270.h"
#include "core2/1EE5DF0.h"
#include "core2/1EE7080.h"
#include "gl/hittabledll.h"
#include "su/baddieDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddiefade.h"
#include "su/baddiejoy.h"
#include "su/chase.h"
#include "su/eggmisc.h"
#include "ch/freezy.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
} CoasterFlyData_;

#define COASTERFLY_DATA(a) ((CoasterFlyData_ *) (a)->actorData)

// The route module's target and flags, then the flyer's state; the caller's data follows.
typedef struct {
    /* 0x00 */ s16 unk0[3];
    /* 0x06 */ u16 unk6;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11_4 : 4;
    /* 0x11 */ u8 unk11_3 : 1;
    /* 0x11 */ u8 pad11_0 : 3;
    /* 0x12 */ s16 unk12[3];
    /* 0x18 */ s16 unk18;
    /* 0x1A */ u8 pad1A[0x2];
} CoasterFlyMem;

typedef struct {
    /* 0x00 */ s16 sound;
    /* 0x02 */ s16 volume;
    /* 0x04 */ s16 pitch;
    /* 0x06 */ s16 time;
} CoasterFlyKindSound;

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ CoasterFlyKindSound unk4[4];
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 unk26;
} CoasterFlyKindData;

f32 func_80801E5C_sucoasterfly(Actor *actor);
s32 func_80801FE4_sucoasterfly(Actor *param_0, f32 *param_1, f32 param_2, f32 param_3);
void func_80802080_sucoasterfly(Actor *actor);
extern void func_808014AC_sucoasterfly(Actor *, s32);
extern void func_8080181C_sucoasterfly(Actor *);
void func_80801CD0_sucoasterfly(Actor *actor, s32 slot);
int func_80801DD0_sucoasterfly(Actor *actor);
extern s32 func_8080215C_sucoasterfly(Actor *);
extern void func_80801C44_sucoasterfly(Actor *, s32);
extern s32 func_80801B90_sucoasterfly(Actor *);
extern s32 func_80801AB0_sucoasterfly(Actor *);
extern s32 func_80801A80_sucoasterfly(Actor *);
extern void func_808019A0_sucoasterfly(Actor *);

void func_80800F44_sucoasterfly(Unk80132ED0 *handle, Unk80132ED0 *hitter);
void func_80800FA8_sucoasterfly(Unk80132ED0 *handle, Unk80132ED0 *hitter);
void func_80801108_sucoasterfly(Unk80132ED0 *handle, Unk80132ED0 *hitter, s32 hit);

// TU-NOTE: the .data of this overlay is defined here in C (values from the ROM). The tables point to
// functions of this file; IDO's assembler schedules some of them differently unless the tables are
// defined in the same unit.
CallbackTable D_80802280_sucoasterfly = {NULL, func_80800F44_sucoasterfly, func_80800FA8_sucoasterfly,
                                         func_80801108_sucoasterfly, NULL};
s16 D_80802294_sucoasterfly[12] = {19, 1047, 13, 268, 294, 22, 26000, 1, 800, 5000, 0, 0};
s16 D_808022AC_sucoasterfly[8] = {19, 1055, 13, 192, 217, 22, 28000, 0};
s16 D_808022BC_sucoasterfly[10] = {33, 29, 30, 1, 1500, 3000, 0, 0, 0, 0};

CallbackTable *sucoasterfly_entrypoint_0()
{
    return &D_80802280_sucoasterfly;
}

// Init: sets up the local data and route following.
s32 sucoasterfly_entrypoint_1(Actor *actor, s32 extra_size)
{
    CoasterFlyMem *fly;
    f32 floor_y;

    fly = func_80100074(actor, 0, extra_size + sizeof(CoasterFlyMem));
    fly->unk11_4 = _sucoasterflydata_entrypoint_0(actor);
    _subaddierouteDll_entrypoint_3(actor, fly, actor->position);
    fly->unkC = 0.0f;
    floor_y = actor->position[1] - 400.0f;
    func_80801FE4_sucoasterfly(actor, &floor_y, 50.0f, -1500.0f);
    fly->unk18 = (s32) (actor->position[1] - floor_y);
    return 1;
}

void sucoasterfly_entrypoint_2(Actor* arg0)
{
    func_80802128_sucoasterfly(arg0);
}

// Update: runs the current state, then smooths the bank toward the turn rate.
void sucoasterfly_entrypoint_3(Actor *actor)
{
    CoasterFlyMem *fly;
    f32 prev_heading;
    f32 dt;
    f32 heading_delta;
    ExpressionState *expression;

    fly = actor_getAdditionalMem(actor, 0);
    dt = time_getDelta();

    if (actor->unk78_2) {
        return;
    }

    timer_reachedZero(&actor->unk58);

    prev_heading = actor->rotation[1];

    if (actor_getAdditionalMem(actor, 1) != 0) {
        expression = actor_getAdditionalMem(actor, 1);
        _suexpression_entrypoint_10(expression, actor->unk0, 0);
    }

    switch (actor->unk70_10) {
        case 1: {
            f32 stick;

            func_80801C44_sucoasterfly(actor, 0);

            if (actor->unk64_29) {
                stick = _subaddiejoy_entrypoint_9(actor, &actor->unk54, 3);

                if (0.2f < stick) {
                    func_808014AC_sucoasterfly(actor, 3);
                }

                func_80801DD0_sucoasterfly(actor);
            } else {
                if (!func_80801AB0_sucoasterfly(actor) &&
                    actor->unk58 <= 0.0f && rand_percentChance(0.02f)) {
                    func_808014AC_sucoasterfly(actor, 3);
                }

                func_80102D98(actor, 0x3F, 0, 0.3f, 20.0f, 40.0f);
            }

            func_80102BF8(actor, 0.1f, 4.0f, 150.0f);
            func_808019A0_sucoasterfly(actor);
            break;
        }

        case 2:
            func_80801C44_sucoasterfly(actor, 0);
            func_80102BF8(actor, 0.1f, 4.0f, 150.0f);

            if (func_80102CF4(actor, 6.0f)) {
                func_808014AC_sucoasterfly(actor, 3);
            }
            break;

        case 3: {
            f32 value;

            func_80801C44_sucoasterfly(actor, 0);

            if (actor->unk64_29) {
                value = _subaddiejoy_entrypoint_9(actor, &actor->unk54, 3);

                func_80102BF8(actor, 0.1f, 4.0f, 150.0f);

                if (value == 0.0f) {
                    func_808014AC_sucoasterfly(actor, 1);
                }

                func_80801DD0_sucoasterfly(actor);
            } else {
                if (_subaddierouteDll_entrypoint_4(actor)) {
                    value = func_80107C00();

                    _subaddierouteDll_entrypoint_7(
                        actor, fly, actor->rotation[1],
                        actor->unk54, value * 300.0f, 0x4802);

                    fly->unk10 = fly->unk6;
                }

                if (!func_80801AB0_sucoasterfly(actor) &&
                    actor->unk58 <= 0.0f && rand_percentChance(0.02f)) {
                    func_808014AC_sucoasterfly(actor, 1);
                }

                _subaddierouteDll_entrypoint_5(actor, fly, fly->unk10, 0.1f,
                                               4.0f, 150.0f);
            }

            func_808019A0_sucoasterfly(actor);
            break;
        }

        case 4: {
            f32 rand;

            func_80801C44_sucoasterfly(actor, 0);

            if (_subaddierouteDll_entrypoint_4(actor)) {
                actor->unk54 = func_8010CD28(actor);

                rand = func_80107C00();

                _subaddierouteDll_entrypoint_7(actor, fly, actor->rotation[1],
                                               actor->unk54, rand * 300.0f,
                                               0x4802);

                fly->unk10 = fly->unk6;
            }

            _subaddierouteDll_entrypoint_5(actor, fly, fly->unk10, 0.1f, 4.0f,
                                           180.0f);

            func_808019A0_sucoasterfly(actor);

            if (actor->unk64_29) {
                func_808014AC_sucoasterfly(actor, 1);
                break;
            }

            if (func_80801B90_sucoasterfly(actor)) {
                break;
            }

            if (!func_80102CF4(actor, 20.0f)) {
                break;
            }

            if (func_801021BC(actor, 5)) {
                func_808014AC_sucoasterfly(actor, 5);
            } else {
                func_808014AC_sucoasterfly(actor, 6);
            }
            break;
        }

        case 5: {
            f32 rand;

            func_80801C44_sucoasterfly(actor, 1);

            if (_subaddierouteDll_entrypoint_4(actor)) {
                actor->unk54 = func_8010CD28(actor);

                rand = func_80107C00();

                _subaddierouteDll_entrypoint_7(actor, fly, actor->rotation[1],
                                               actor->unk54, rand * 300.0f,
                                               0x4802);

                fly->unk10 = fly->unk6;
            }

            _subaddierouteDll_entrypoint_5(actor, fly, fly->unk10, 0.1f, 4.0f,
                                           180.0f);

            func_808019A0_sucoasterfly(actor);

            if (func_80801B90_sucoasterfly(actor)) {
                break;
            }

            if (func_80101DDC(actor)) {
                func_808014AC_sucoasterfly(actor, 6);
            }
            break;
        }

        case 6: {
            f32 anchor_pos[3];
            f32 value;
            f32 heading_diff;
            f32 delta[3];
            s32 tmp;
            s32 move_flags;

            tmp = character_getActiveIndex();
            value = func_800F5BF0(tmp, anchor_pos);

            func_80801C44_sucoasterfly(actor, 0);

            if (!func_800F0008((f32 *) actor->position, 300.0f, anchor_pos, value)) {
                func_80801A80_sucoasterfly(actor);
            }

            if (actor->unk64_29) {
                value = _subaddiejoy_entrypoint_3(actor);

                if (0.0f < value) {
                    heading_diff = func_800F1DCC(actor->unk54,
                                            actor->rotation[1]);

                    if (heading_diff < -30.0f) {
                        actor->unk54 =
                            actor->rotation[1] - 30.0f;
                    } else if (30.0f < heading_diff) {
                        actor->unk54 =
                            actor->rotation[1] + 30.0f;
                    }
                }
            } else {
                actor->unk54 =
                    func_80102D78(actor, COASTERFLY_DATA(actor)->unk0);
            }

            func_80102BF8(actor, 0.1f, 4.0f, 180.0f);

            if (func_80801B90_sucoasterfly(actor)) {
                break;
            }

            move_flags = actor->unk64_29 ? 0x00604027 : 0x00600307;

            func_8080181C_sucoasterfly(actor);

            ml_getdiff_vec3f(delta, COASTERFLY_DATA(actor)->unk0, actor->position);

            ml_vec3f_set_length(delta, COASTERFLY_DATA(actor)->unkC);

            value = ml_vec2f_magnitude(delta);

            func_800EFCD8(COASTERFLY_DATA(actor)->unk10, actor->rotation[1], value);

            COASTERFLY_DATA(actor)->unk10[1] = delta[1];

            tmp = func_8010B990(actor, move_flags);

            if (tmp & 0x24) {
                func_808014AC_sucoasterfly(actor, 8);
                break;
            }

            value = func_80102D78(actor, COASTERFLY_DATA(actor)->unk0);

            if (func_800F20BC(actor->rotation[1], value, 100.0f)) {
                break;
            }

            func_808014AC_sucoasterfly(actor, 7);
            break;
        }

        case 7: {
            s32 hit_flags;
            s32 move_flags;

            if (actor->unk64_29) {
                move_flags = 0x00604027;
            } else {
                move_flags = 0x00600307;
            }

            func_80801C44_sucoasterfly(actor, 0);
            func_80102BF8(actor, 0.1f, 4.0f, 150.0f);
            func_8080181C_sucoasterfly(actor);

            if (30.0f < COASTERFLY_DATA(actor)->unkC) {
                ml_vec3f_set_length(COASTERFLY_DATA(actor)->unk10, COASTERFLY_DATA(actor)->unkC);

                hit_flags = func_8010B990(actor, move_flags);

                if ((hit_flags & 0x24) != 0 || COASTERFLY_DATA(actor)->unkC == 0.0f) {
                    func_808014AC_sucoasterfly(actor, 8);
                }
            } else {
                if (actor->unk64_24) {
                    func_808014AC_sucoasterfly(actor, 3);
                } else {
                    func_808014AC_sucoasterfly(actor, 8);
                }
            }
            break;
        }

        // Return to the home point.
        case 8: {
            f32 home_pos[3];
            f32 arrive_dist;
            f32 rand;
            f32 home_target[3];

            arrive_dist = time_getDelta();
            arrive_dist *= 10.0f * fly->unkC;

            func_80801C44_sucoasterfly(actor, 0);

            if (_subaddierouteDll_entrypoint_4(actor)) {
                ml_vec3s_to_vec3f(home_target, fly->unk12);

                actor->unk54 = func_80102D78(actor, home_target);

                rand = func_80107C00();

                _subaddierouteDll_entrypoint_7(actor, fly, actor->rotation[1],
                                               actor->unk54, rand * 300.0f,
                                               0x4802);

                fly->unk10 = fly->unk6;
            }

            _subaddierouteDll_entrypoint_5(actor, fly, fly->unk10, 0.1f, 4.0f,
                                           150.0f);

            func_808019A0_sucoasterfly(actor);

            ml_vec3s_to_vec3f(home_pos, fly->unk12);

            if (func_80102CF4(actor, 6.0f) ||
                ml_vec3f_distance_sq((f32 *) actor->position, home_pos) < arrive_dist * arrive_dist) {
                func_808014AC_sucoasterfly(actor, 9);
            }
            break;
        }

        case 9: {
            f32 home_pos[3];
            f32 arrive_dist;

            arrive_dist = time_getDelta();
            arrive_dist *= 10.0f * fly->unkC;

            func_80801C44_sucoasterfly(actor, 0);
            func_80102BF8(actor, 0.1f, 4.0f, 150.0f);

            ml_vec3s_to_vec3f(home_pos, fly->unk12);

            if (ml_vec3f_distance_sq(actor->position, home_pos) < arrive_dist * arrive_dist) {
                actor->unk64_24 = 1;
                func_808014AC_sucoasterfly(actor, 3);
            } else {
                func_8080181C_sucoasterfly(actor);

                ml_getdiff_vec3f(COASTERFLY_DATA(actor)->unk10, home_pos, actor->position);

                ml_vec3f_set_length(COASTERFLY_DATA(actor)->unk10, COASTERFLY_DATA(actor)->unkC);

                func_8010B990(actor, 0x4027);
            }
            break;
        }

        case 10:
            func_8080215C_sucoasterfly(actor);
            func_80801C44_sucoasterfly(actor, 2);

            if (func_80101DDC(actor)) {
                if (fly->unk11_3) {
                    func_808014AC_sucoasterfly(actor, 8);
                } else {
                    func_808014AC_sucoasterfly(actor, 3);
                }

                func_80101D7C(actor);
            }
            break;

        // Knocked down: falls with gravity until it hits the ground.
        case 11: {
            f32 step;
            s32 hit_flags;

            step = time_getDelta();

            func_8080215C_sucoasterfly(actor);

            COASTERFLY_DATA(actor)->unk1C += step * -9800.0f;

            COASTERFLY_DATA(actor)->unk10[1] += step * COASTERFLY_DATA(actor)->unk1C;

            if (COASTERFLY_DATA(actor)->unk10[1] < -1500.0f) {
                COASTERFLY_DATA(actor)->unk10[1] = -1500.0f;
            }

            hit_flags = func_8010B990(actor, 0x00204007);

            if (hit_flags & 0x28) {
                func_808014AC_sucoasterfly(actor, 12);
            }
            break;
        }

        // Dying: after the animation, fade out.
        case 12:
            func_8080215C_sucoasterfly(actor);
            func_80801C44_sucoasterfly(actor, 3);

            if (func_80101DDC(actor)) {
                _subaddieDll_entrypoint_4(actor, 0);

                if (!func_80107070(actor, 2)) {
                    func_808014AC_sucoasterfly(actor, 13);
                    _subaddiefade_entrypoint_3(actor);
                }
            }
            break;

        case 13:
        case 14:
        case 15:
        case 16:
            func_8080215C_sucoasterfly(actor);
    }

    heading_delta = func_800F1DCC(prev_heading, actor->rotation[1]);

    {
        f32 inv_dt;
        f32 target_bank;
        inv_dt = 1.0f / dt;
        target_bank = ml_map_f(heading_delta * inv_dt, -60.0f, 60.0f, -12.0f, 12.0f);

        actor->rotation[2] = func_800F1FF0(
            actor->rotation[2], target_bank, 0.1f, 4.0f * dt, 120.0f * dt);
    }

    if (!func_801072A8(actor) || func_801072E4(actor)) {
        func_8010D690(actor);
    }
}

// Message handler.
s32 sucoasterfly_entrypoint_4(Actor *actor, s32 msg, s32 arg)
{
    f32 v[3];
    s32 ret;

    switch (msg) {
        case 1:
            func_808014AC_sucoasterfly(actor, 1);
            break;
        case 2:
            if (actor->unk70_10 == 0xB) {
                break;
            }
            if (!_subaddieDll_entrypoint_3(actor) && !func_80107070(actor, 1)) {
                _subaddiefade_entrypoint_3(actor);
                func_808014AC_sucoasterfly(actor, 0xF);
                actor->unk64_24 = 0;
            }
            break;
        case 0x8F:
            if (arg == 0) {
                actor->unk64_25 = 1;
                actor->unk74_0 = 1;
                func_808014AC_sucoasterfly(actor, 3);
            }
            break;
        case 0x29:
            func_80802080_sucoasterfly(actor);
            break;
        case 0x2A:
            func_80802128_sucoasterfly(actor);
            break;
        case 0x4D:
            _subaddieDll_entrypoint_4(actor, 0);
            if (!func_80107070(actor, 3)) {
                return 0;
            }
            break;
        case 0x94:
            if (!actor_getAdditionalMem(actor, 1)) {
                return 0;
            }
            v[2] = 0.0f;
            _suexpression_entrypoint_13(actor_getAdditionalMem(actor, 1), &v[1], &v[0]);
            func_80101010(v);
            break;
        case 0x95:
            _subaddierouteDll_entrypoint_1(actor);
            break;
        case 0x38:
            func_80101074(_sucoasterflydata_entrypoint_2(
                ((CoasterFlyMem *) actor_getAdditionalMem(actor, 0))->unk11_4, &ret));
            return ret;
        default:
            return 0;
    }
    return 1;
}

// Hit handlers 800EF0/800F44/800FA8 are called from func_80801108 by hit type 0/1/2.
void func_80800EF0_sucoasterfly(Unk80132ED0 *handle, Unk80132ED0 *hitter)
{
    Actor *actor = func_80106790(handle);
    if (hitter->unk24_22 == 0 && actor->unk70_10 == 6) {
        func_808014AC_sucoasterfly(actor, 7);
    }
}

void func_80800F44_sucoasterfly(Unk80132ED0 *handle, Unk80132ED0 *hitter)
{
    Actor *actor;
    actor = func_80106790(handle);
    if (actor->unk70_10 != 0xA) {
        if (!actor->unk78_2) {
            if (func_801021BC(actor, 0xA)) {
                func_808014AC_sucoasterfly(actor, 0xA);
            }
        }
    }
}

// Knock-down: sets the knock-back velocity from the hit, then enters state 11.
void func_80800FA8_sucoasterfly(Unk80132ED0 *handle, Unk80132ED0 *hitter)
{
    Actor *actor = func_80106790(handle);
    f32 velocity[3];
    f32 inv_dt;
    f32 source_pos[3];

    if (_sueggmisc_entrypoint_0(hitter)) {
        _suegg_entrypoint_19(func_80106790(hitter), velocity);
        inv_dt = 1.0f / time_getDelta();
        ml_vec3f_apply_scale(velocity, inv_dt);
        if (ml_vec3f_magnitude(velocity) > 400.0f)
            ml_vec3f_set_length(velocity, 400.0f);
    } else if (!hitter->unk24_22) {
        func_800F5D70(hitter->unk18_5, velocity);
        if (ml_vec3f_magnitude_sq(velocity) < 100.0f) {
            character_getCoords(hitter->unk18_5, source_pos);
            ml_getdiff_vec3f(velocity, actor->position, source_pos);
            ml_vec3f_set_length(velocity, 200.0f);
            velocity[1] += 150.0f;
        }
    } else {
        ml_vec3f_clear(velocity);
    }
    func_808014AC_sucoasterfly(actor, 11);
    ml_vec3f_add(COASTERFLY_DATA(actor)->unk10, velocity);
}

void func_80801108_sucoasterfly(Unk80132ED0 *handle, Unk80132ED0 *hitter, s32 hit)
{
    Actor *actor;
    s32 unk_0;
    s32 damage;
    s32 type;
    s32 killed;
    // Matching: unused locals, needed for the match.
    s32 unused48;
    s32 unused44;
    s32 tmp;
    s16 freeze_data[3];
    f32 unk_1;
    f32 spawn_y;

    actor = func_80106790(handle);
    unk_0 = _glhittableDll_entrypoint_10(hit);
    damage = _glhittableDll_entrypoint_9(hit);
    type = _glhittableDll_entrypoint_6(hit);
    tmp = !hitter->unk24_22;
    if (tmp) {
        tmp = hitter->unk18_5;
        if (!func_800F70EC(tmp) || !func_800F6C1C(tmp)) {
            if (_glhittableDll_entrypoint_8(hit)) {
                return;
            }
        }
    }
    if (type == 0) {
        if (damage == 0 && hitter->unk24_22 != 0) {
            return;
        }
        if (damage <= 0) {
            damage = 1;
        }
    }
    actor->unk5C[type] = ml_max_i(0, actor->unk5C[type] - 100 / damage);
    killed = type == 2 && !actor->unk5C[type];
    if (damage != 0) {
        switch (type) {
            case 2:
                func_80109600(actor, hitter);
                if (hitter->unk24_22 == 0x26D) {
                    // Matching: ^ 0 makes the argument a fresh value for uopt.
                    _chflamer_entrypoint_1(actor, (Unk80132ED0 *) ((s32) hitter ^ 0));
                }
                break;
            case 1:
                func_80109600(actor, hitter);
                if (hitter->unk24_22 == 0x26E) {
                    // Matching: ^ 0 makes the argument a fresh value for uopt.
                    func_800EC370((Unk80132ED0 *) ((s32) hitter ^ 0), freeze_data);
                    _chfreezy_entrypoint_1(actor, freeze_data);
                }
                break;
        }
    }
    if (actor->unk5C[type] == 0 || type != 0) {
        if (actor->unk5C[type] != 0) {
            type--;
        }
        if (type != 2) {
            actor->unk5C[type] = 99;
        }
        if (type == 2 && unk_0 && func_8010A430(actor)) {
            unk_1 = func_800F5F24(character_getActiveIndex());
            func_800EB860(func_80108EF4, actor);
            spawn_y = actor->position[1] + func_800EC708(handle);
            _chbaddiesetup_entrypoint_5(_chbaddiesetup_entrypoint_10, unk_0 + 2,
                                        *(s32 *) &actor->position[0], *(s32 *) &spawn_y,
                                        *(s32 *) &actor->position[2], *(s32 *) &unk_1);
            func_800EB874();
        }
        switch (type) {
            case 0:
                func_80800EF0_sucoasterfly(actor->unk0, hitter);
                break;
            case 1:
                func_80800F44_sucoasterfly(actor->unk0, hitter);
                break;
            case 2:
                func_80800FA8_sucoasterfly(actor->unk0, hitter);
        }
    }
    if (killed) {
        func_8010D930(1, actor->unk70_0, actor->position, D_80802294_sucoasterfly);
        _subaddiejoy_entrypoint_10(actor, 1.0f, 0.25f);
    }
}

// Enters a state: per-state setup.
void func_808014AC_sucoasterfly(param_0, state) Actor *param_0;
s32 state;
{
    CoasterFlyMem *fly;
    CoasterFlyKindData *info;
    s32 prev_state;
    f32 home_pos[3];

    fly = actor_getAdditionalMem(param_0, 0);
    info = _sucoasterflydata_entrypoint_1(fly->unk11_4);
    prev_state = param_0->unk70_10;
    func_80102424(param_0, state);
    switch (state) {
        case 1:
            param_0->unk58 = info->unk24;
            fly->unkC = 0.0f;
            break;
        case 2:
            COASTERFLY_DATA(param_0)->unkC = fly->unkC = 0.0f;
            break;
        case 3:
            param_0->unk58 = info->unk26;
            fly->unkC =
                func_80107C00() * rand_iBounded(_sucoasterflydata_entrypoint_3(fly->unk11_4),
                                                _sucoasterflydata_entrypoint_4(fly->unk11_4));
            break;
        case 4:
            param_0->unk54 = func_8010CD28(param_0);
            fly->unkC = func_80107C00() * _sucoasterflydata_entrypoint_3(fly->unk11_4);
            COASTERFLY_DATA(param_0)->unkC = 0.0f;
            break;
        case 5:
            ml_vec3f_to_vec3s(fly->unk12, param_0->position);
            break;
        case 6:
            if (prev_state != 5) {
                ml_vec3f_to_vec3s(fly->unk12, param_0->position);
            }
            func_80801A80_sucoasterfly(param_0);
            param_0->unk54 = func_80102D78(param_0, COASTERFLY_DATA(param_0)->unk0);
            fly->unk11_3 = 1;
            COASTERFLY_DATA(param_0)->unkC = fly->unkC =
                func_80107C00() * _sucoasterflydata_entrypoint_5(fly->unk11_4);
            break;
        case 7:
            fly->unkC = 0.0f;
            break;
        case 8:
            ml_vec3s_to_vec3f(home_pos, fly->unk12);
            param_0->unk54 = func_80102D78(param_0, home_pos);
            fly->unk11_3 = 0;
            fly->unkC = func_80107C00() * _sucoasterflydata_entrypoint_3(fly->unk11_4);
            COASTERFLY_DATA(param_0)->unkC = 0.0f;
            break;
        case 9:
            fly->unkC =
                (func_80107C00() * 1.2f) * _sucoasterflydata_entrypoint_4(fly->unk11_4);
            break;
        case 11:
            COASTERFLY_DATA(param_0)->unk1C = 0.0f;
            _subaddieDll_entrypoint_4(param_0, 1);
            param_0->unk64_25 = 0;
            param_0->unk64_24 = 0;
            param_0->unk70_4 = 0;
            param_0->unk70_25 = param_0->unk70_4;
            param_0->unk64_30 = 0;
            param_0->unk64_31 = param_0->unk64_30;
            param_0->unk14 &= ~0x80000;
            param_0->unk74_0 = 2;
            actor_disableCollision(param_0);
            func_80801CD0_sucoasterfly(param_0, 2);
            break;
        case 12:
            _subaddieaudioquick_entrypoint_2(param_0, param_0->position, D_808022AC_sucoasterfly);
    }
}

// Ramps the actor-data speed toward the base speed.
void func_8080181C_sucoasterfly(actor) Actor *actor;
{
    CoasterFlyMem *fly;
    f32 rate;

    fly = actor_getAdditionalMem(actor, 0);
    rate = (fly->unkC < COASTERFLY_DATA(actor)->unkC
                   ? ml_max_f(COASTERFLY_DATA(actor)->unkC, 10.0f)
                   : fly->unkC) *
              0.1f;
    COASTERFLY_DATA(actor)->unkC =
        func_800F15F8(COASTERFLY_DATA(actor)->unkC, fly->unkC, func_80107C00() * rate);
}

// Same ramp, scaled by the stick input when joystick-driven.
void func_808018BC_sucoasterfly(actor) Actor *actor;
{
    CoasterFlyMem *fly;
    f32 rate;
    f32 stick;

    fly = actor_getAdditionalMem(actor, 0);
    if (actor->unk64_29)
        stick = _subaddiejoy_entrypoint_9(actor, 0, 0);
    else
        stick = 1.0f;
    rate = (fly->unkC < COASTERFLY_DATA(actor)->unkC
                   ? ml_max_f(COASTERFLY_DATA(actor)->unkC, 10.0f)
                   : fly->unkC) *
              0.1f;
    COASTERFLY_DATA(actor)->unkC =
        func_800F15F8(COASTERFLY_DATA(actor)->unkC, fly->unkC * stick,
                      func_80107C00() * rate);
}

// Applies speed and target height; on a collision (not joystick-driven) turns around into state 2.
void func_808019A0_sucoasterfly(Actor *actor)
{
    f32 target_y;
    s32 move_flags;

    target_y = func_80801E5C_sucoasterfly(actor);
    move_flags = actor->unk64_29 ? 0x404027 : 0x504327;
    func_808018BC_sucoasterfly(actor);
    ml_vec3f_getVecFromYaw(COASTERFLY_DATA(actor)->unk10, actor->rotation[1],
                  COASTERFLY_DATA(actor)->unkC);
    COASTERFLY_DATA(actor)->unk10[1] =
        ml_clamp_f(target_y - actor->position[1], -300.0f, 300.0f);
    if ((func_8010B990(actor, move_flags) & 0x24) &&
        !actor->unk64_29) {
        func_80102924(actor, actor->rotation[1] + 180.0f);
        func_808014AC_sucoasterfly(actor, 2);
    }
}

s32 func_80801A80_sucoasterfly(Actor *actor)
{
    func_800F5BF0(character_getActiveIndex(), COASTERFLY_DATA(actor)->unk0);
}

// Returns 1 and enters state 4 once the player is noticed.
s32 func_80801AB0_sucoasterfly(Actor *actor)
{
    if (!actor->unk64_30)
        return 0;
    if (actor->unk64_29)
        return 1;
    if (func_801072A8(actor) || actor->unk78_3)
        return 0;
    if (!_subaddierouteDll_entrypoint_4(actor))
        return 0;
    if (!func_8010C9B0(actor->position, 0x578))
        return 0;
    if (!func_8010C500(actor))
        return 0;
    if (!_suchase_entrypoint_1(actor))
        return 0;
    func_808014AC_sucoasterfly(actor, 4);
    return 1;
}

// Returns 1 and leaves the chase (state 7 or 1) when the player is lost.
s32 func_80801B90_sucoasterfly(Actor *actor)
{
    s32 lost;
    CoasterFlyMem *fly;

    lost = 0;
    if (actor->unk64_29) {
        return 0;
    }
    if (!func_8010C500(actor)) {
        lost = 1;
    }
    if (!lost) {
        if (!_suchase_entrypoint_1(actor)) {
            lost++;
        }
    }
    if (lost) {
        fly = actor_getAdditionalMem(actor, 0);
        func_808014AC_sucoasterfly(actor, fly->unk11_3 ? 7 : 1);
    }
    return lost;
}

void func_80801C44_sucoasterfly(Actor *actor, s32 slot)
{
    CoasterFlyKindData *info;

    info = _sucoasterflydata_entrypoint_1(
        ((CoasterFlyMem *) actor_getAdditionalMem(actor, 0))->unk11_4);
    if (info->unk4[slot].sound != 0 &&
        func_80101E14(actor, info->unk4[slot].time * 0.00390625f)) {
        func_80801CD0_sucoasterfly(actor, slot);
    }
}

void func_80801CD0_sucoasterfly(actor, slot) Actor *actor;
s32 slot;
{
    f32 pitch;
    CoasterFlyKindData *info;
    CoasterFlyMem *fly;
    f32 ref_pos[3];

    fly = actor_getAdditionalMem(actor, 0);
    info = _sucoasterflydata_entrypoint_1(fly->unk11_4);
    if (info->unk4[slot].sound) {
        func_8010D640(ref_pos);
        if (ml_vec3f_distance_sq(ref_pos, actor->position) >= 9000000.0f) {
            return;
        }
        pitch = rand_fBounded(-0.05f, 0.05f);
        pitch += info->unk4[slot].pitch * 0.00390625f;
        func_800C4B64(pitch);
        func_800C4B7C(info->unk4[slot].sound);
        func_800C4B70(info->unk4[slot].volume);
        _subaddieaudioquick_entrypoint_2(actor, actor->position, D_808022BC_sucoasterfly);
    }
}

int func_80801DD0_sucoasterfly(Actor *actor)
{
    if (func_800F20BC(actor->rotation[1], func_8010CD28(actor), 20.0f)) {
        if (_subaddiejoy_entrypoint_6(actor, 1) == 1) {
            if (func_801021BC(actor, 5))
                func_808014AC_sucoasterfly(actor, 5);
            else
                func_808014AC_sucoasterfly(actor, 6);
            return 1;
        }
    }
    return 0;
}

// Returns the target flight height (floor-relative); falls back to the current y.
f32 func_80801E5C_sucoasterfly(actor)
Actor *actor;
{
    CoasterFlyMem *clearance;
    f32 probe_pos[3];
    f32 target_y;
    f32 floor_y;

    clearance = actor_getAdditionalMem(actor, 0);
    if (actor->unk64_29) {
        func_8008FE94(5, probe_pos);
        return probe_pos[1] + 100.0f;
    }
    if (func_80104544(actor)) {
        target_y = func_8010473C(actor, 0) + clearance->unk18;
        ml_vec3f_copy(probe_pos, actor->position);
        probe_pos[1] = target_y;
        if (func_800CC338(probe_pos, actor->unk70_25 - 1,
                          actor->unk70_4 - 1) != -1)
            return target_y;
    } else {
        if (func_80801FE4_sucoasterfly(actor, &floor_y, 50.0f, -(clearance->unk18 + 400.0f))) {
            ml_vec3f_copy(probe_pos, actor->position);
            probe_pos[1] = clearance->unk18 + floor_y;
            if (func_800CC338(probe_pos, actor->unk70_25 - 1,
                              actor->unk70_4 - 1) != -1)
                return clearance->unk18 + floor_y;
        }
    }
    return actor->position[1];
}

// Floor raycast below the actor; returns 1 on a hit.
s32 func_80801FE4_sucoasterfly(Actor *actor, f32 *floor_y, f32 start_dy, f32 end_dy)
{
    f32 ray_start[3];
    f32 ray_end[3];
    f32 hit_pos[3];

    ml_vec3f_copy(ray_start, actor->position);
    ml_vec3f_copy(ray_end, actor->position);
    ray_start[1] += start_dy;
    ray_end[1] += end_dy;
    if (func_800BEF00(ray_start, ray_end, hit_pos, actor->unk14) != 0) {
        *floor_y = ray_end[1];
        return 1;
    }
    return 0;
}

// Creates the face expression when there is none yet.
void func_80802080_sucoasterfly(actor) Actor *actor;
{
    CoasterFlyMem *fly;
    CoasterFlyKindData *info;

    fly = actor_getAdditionalMem(actor, 0);
    info = _sucoasterflydata_entrypoint_1(fly->unk11_4);

if ((actor_getAdditionalMem(actor, 1) == NULL) &&
    (_suexpression_entrypoint_1(info->unk2) != 0)) {
    _suexpression_entrypoint_7(actor, 1, info->unk2);
    _suexpression_entrypoint_12(actor_getAdditionalMem(actor, 1), 50.0f, 40.0f);
    _suexpression_entrypoint_17(actor_getAdditionalMem(actor, 1), 0x7D0);
}

}

void func_80802128_sucoasterfly(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
s32 func_8080215C_sucoasterfly(Actor *actor)
{
if (actor_getAdditionalMem(actor, 1)) {
    _suexpression_entrypoint_18(actor_getAdditionalMem(actor, 1), 1);
}

}

// Local-data getter: the caller's extra data after the 0x1C flyer bytes.
void *sucoasterfly_entrypoint_5(Actor *actor)
{
    return (CoasterFlyMem *) actor_getAdditionalMem(actor, 0) + 1;
}

void sucoasterfly_entrypoint_6(Actor *actor, GraphicsBuffers *gfx)
{
    func_80101870(actor, gfx);
}

