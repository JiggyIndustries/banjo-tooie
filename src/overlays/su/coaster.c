#include "common.h"
#include "core1/trig.h"
#include "core2/gc/bound.h"
#include "core2/time.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/rand.h"
#include "su/coasterhit.h"
#include "su/expression.h"
#include "core1/init.h"
#include "core2/sfx/source.h"
#include "core2/timescore.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actorrotation.h"
#include "core2/actormodel.h"
#include "core2/actorfloor.h"
#include "core2/actorrespawn.h"
#include "core2/actorcollision.h"
#include "core2/actormove.h"
#include "core2/actorplayer.h"
#include "su/baddieDll.h"
#include "su/baddiefade.h"
#include "su/baddierouteDll.h"
#include "su/baddiesect.h"
#include "su/chase.h"
#include "su/coasterdata.h"
#include "su/coasterplayer.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
} CoasterData_;

#define COASTER_DATA(a) ((CoasterData_ *) (a)->actorData)

typedef union {
    s32 value;
    struct {
        s16 state_id;
        s8 arg;
    } s;
} CoasterMessage;
extern f32 func_8010203C(Actor *, s32);
s32 sucoaster_entrypoint_9(Actor *actor, s32 state_id, s32 arg);
s32 func_8080202C_sucoaster(Actor *actor, CoasterMem *coaster);
void func_80802130_sucoaster(Actor *actor, CoasterMem *coaster, s16 size);
f32 func_808021A8_sucoaster(Actor *actor, CoasterMem *coaster, u32 flags);
s32 func_80802384_sucoaster(Actor *param_0, CoasterMem *param_1, f32 param_2);
s32 func_80802594_sucoaster(Actor *actor, CoasterMem *state);
void func_80802728_sucoaster(Actor *actor, CoasterMem *unk_1);
s32 func_80802760_sucoaster(CoasterMem *state);
void func_8080027C_sucoaster(Actor *actor, CoasterMem *coaster);
s32 sucoaster_entrypoint_10(Actor *actor, s32 state_id);
void sucoaster_entrypoint_11(Actor *param_0, f32 param_1);
int sucoaster_entrypoint_17(Actor *actor, s32 event);
void sucoaster_update(Actor *param_0);
void sucoaster_entrypoint_22(Actor *actor);
f32 func_8080264C_sucoaster(Actor *actor, CoasterMem *state);
s32 func_80802400_sucoaster(Actor *actor, CoasterMem *coaster);
f32 func_8080230C_sucoaster(Actor *actor, CoasterMem *coaster);
void func_808020B8_sucoaster(Actor *param_0, CoasterMem *param_1, f32 param_2);
void sucoaster_entrypoint_19(Actor *actor);
s32 sucoaster_entrypoint_16(Actor *actor, s32 event);
void sucoaster_entrypoint_15(Actor *actor);
s32 sucoaster_entrypoint_14(Actor *actor);
s32 sucoaster_entrypoint_13(Actor *actor);
void sucoaster_entrypoint_8(Actor *actor);
s32 sucoaster_entrypoint_7(Actor *this, s32 arg1, f32 arg2);
void func_80802260_sucoaster(Actor *actor, CoasterMem *coaster);
void func_80802690_sucoaster(Actor *actor, CoasterMem *state);

void sucoaster_entrypoint_18(Actor* arg0);
s32 sucoaster_entrypoint_0(Actor *actor, s32 unk_1);
void sucoaster_entrypoint_1(Actor *actor);
void *sucoaster_entrypoint_3(Actor *actor);
void sucoaster_entrypoint_4(Actor *actor);
void sucoaster_entrypoint_5(Actor *actor);
void func_80800C68_sucoaster(Actor *actor, CoasterMem *coaster, f32 rate);
void sucoaster_entrypoint_6(Actor *actor, f32 target_speed);
s32 sucoaster_entrypoint_12(Actor *actor);
int func_808015F8_sucoaster(Actor *actor, CoasterMem *coaster);
s32 sucoaster_eventHandler(Actor *actor, s32 msg, s32 arg);
int func_80802550_sucoaster(Actor *actor, CoasterMem *coaster);

void *D_exp_sucoaster_entrypoint_2[] = {(void *) sucoaster_update};
void *D_exp_sucoaster_entrypoint_11[] = {(void *) sucoaster_entrypoint_11};
void *D_exp_sucoaster_entrypoint_17[] = {(void *) sucoaster_entrypoint_17};

s32 sucoaster_entrypoint_0(Actor *actor, s32 unk_1)
{
    CoasterMem *coaster;

    coaster = actor_reallocAdditionalMem(actor, 0, unk_1 + sizeof(CoasterMem));
    coaster->unk18_28 = _sucoasterdata_entrypoint_0(actor);
    coaster->unk17 = _subaddiesect_entrypoint_1(actor);
    _subaddierouteDll_entrypoint_3(actor, &coaster->route, actor->position);
    func_80802130_sucoaster(actor, coaster, 0x190);
    coaster->unk18_23 = 1;
    coaster->unk18_22 = 1;
    coaster->unkC = (s32) (actor->scale * 256.0f);
    func_80107200(actor);
    return 1;
}

void sucoaster_entrypoint_1(Actor *actor)
{
    CoasterMem *coaster = actor_getAdditionalMem(actor, 0);
    func_80802728_sucoaster(actor, coaster);
}

// Per-frame update.
// sucoaster_entrypoint_2
void sucoaster_update(Actor *actor)
{
    CoasterMem *coaster;
    s32 node;
    u8 count;
    u8 count2;
    u32 action_state;
    coaster = actor_getAdditionalMem(actor, 0);
    // Matching: empty block steers IDO's register allocation.
    if (1) {
    }
    if (coaster->unk17 == -1 ||
        _subaddiesect_entrypoint_0(actor, coaster->unk17, 1) != 0) {
        sucoaster_entrypoint_22(actor);
        if (!actor->unk78_2) {
            timer_reachedZero(&actor->unk58);
            count = coaster->unk12;
            if (count > 0) {
                coaster->unk12 = count - 1;
            }
            if (actor->unk74_24) {
                action_state = actor->unk70_10;
                if (action_state != 0xB && action_state != 0xC && action_state != 0xD) {
                    count2 = coaster->unk13;
                    if (count2 > 0) {
                        coaster->unk13 = count2 - 1;
                        if (coaster->unk13 == 0) {
                            sucoaster_entrypoint_17(actor, 2);
                            coaster->unk13 = time_secondsToFrames(1.8f);
                        }
                    }
                }
            }
            node = func_80802760_sucoaster(coaster);
            if (node != -1) {
                character_getCoords(node, COASTER_DATA(actor)->unk0);
            }
            if (actor->unk64_29) {
                _sucoasterplayer_entrypoint_0(actor);
            } else {
                func_8080027C_sucoaster(actor, coaster);
            }
            if (actor_getAdditionalMem(actor, 1) != 0) {
                _suexpression_entrypoint_10(actor_getAdditionalMem(actor, 1), actor->unk0, 0);
            }
        }
    }
}

// Per-frame state machine, one case per state.
void func_8080027C_sucoaster(Actor *actor, CoasterMem *coaster)
{
    CoasterData *kind_data;
    s32 state_id;
    f32 target;
    s32 timer;
    f32 speed;
    f32 turn;
    f32 sign;

    kind_data = _sucoasterdata_entrypoint_1(coaster->unk18_28);

    switch (actor->unk70_10) {
        case 1:
            if (rand_percentChance(0.5f)) {
                state_id = 2;
            } else {
                state_id = 3;
            }

            if (sucoaster_entrypoint_9(actor, state_id, 0) != 0) {
                break;
            }

            sucoaster_entrypoint_9(actor, 3, 0);
            break;

        case 2:
            sucoaster_entrypoint_19(actor);

            if (actor->unk58 <= 0.0f && rand_percentChance(0.03f)) {
                if (coaster->unk18_25) {
                    sucoaster_entrypoint_9(actor, 3, 2);
                    coaster->unk18_25 = 0;
                } else if (sucoaster_entrypoint_9(actor, 3, 0)) {
                    _subaddierouteDll_entrypoint_6(
                        actor, &coaster->route, coaster->unk16, 0, 1.0f, 10, 45);
                }
            }

            sucoaster_entrypoint_13(actor);
            sucoaster_entrypoint_8(actor);
            break;

        case 3:
            _subaddierouteDll_entrypoint_6(actor, &coaster->route, coaster->unk16, 7,
                                           0.6f, 4, 8);

            if ((coaster->unk16 & 7) == 0 &&
                actor->unk58 <= 0.0f && rand_percentChance(0.01f)) {
                if (rand_percentChance(0.3f)) {
                    state_id = 4;
                } else {
                    state_id = 2;
                }
                sucoaster_entrypoint_9(actor, state_id, 0);
            }

            if (sucoaster_entrypoint_7(actor, 0x802, 30.0f)) {
                break;
            }

            sucoaster_entrypoint_13(actor);
            break;

        case 4:
            _subaddierouteDll_entrypoint_6(actor, &coaster->route, coaster->unk16, 7,
                                           0.6f, 4, 8);

            if (actor->unk58 <= 0.0f && rand_percentChance(0.02f)) {
                sucoaster_entrypoint_9(actor, 3, 0);
            }

            if (sucoaster_entrypoint_7(actor, 0x802, 30.0f)) {
                break;
            }

            sucoaster_entrypoint_13(actor);
            break;

        case 5:
            if (sucoaster_entrypoint_14(actor)) {
                if (sucoaster_entrypoint_9(actor, 2, 0)) {
                    timer = time_secondsToFrames(2.0f);

                    actor->unk6C_0 = timer;
                }
            } else {
                target = func_8080264C_sucoaster(actor, coaster);

                if (!_subaddierouteDll_entrypoint_7(
                        actor, &coaster->route, actor->unk54, target,
                        (f32) coaster->unk10, 0x5802)) {
                    if (sucoaster_entrypoint_9(actor, 2, 0)) {
                        timer = time_secondsToFrames(2.0f);

                        actor->unk6C_0 = timer;
                    }
                } else {
                    func_808020B8_sucoaster(actor, coaster, 1.0f);

                    if (func_80102CF4(actor, 15.0f)) {
                        if (coaster->unk12 != 0) {
                            state_id = 8;
                        } else {
                            state_id = 7;
                        }

                        sucoaster_entrypoint_9(actor, state_id, 0);
                    }
                }
            }

            sucoaster_entrypoint_8(actor);
            break;

        case 6:
            func_80102BF8(actor, kind_data->unk4C, (f32) kind_data->unk50,
                          (f32) kind_data->unk52);

            if (func_80102CF4(actor, 20.0f)) {
                if (actor->unk74_24) {
                    sucoaster_entrypoint_9(actor, 0x12, 0);
                    coaster->unk18_25 = 0;
                } else {
                    sucoaster_entrypoint_9(actor, 3, 2);
                    coaster->unk18_25 = 0;
                }
            }

            sucoaster_entrypoint_8(actor);
            break;

        case 7:
            sucoaster_entrypoint_16(actor, 0);

            actor->unk54 = func_8080264C_sucoaster(actor, coaster);

            func_808020B8_sucoaster(actor, coaster, 1.0f);

            if (func_80101DDC(actor)) {
                if (sucoaster_entrypoint_14(actor)) {
                    if (sucoaster_entrypoint_9(actor, 3, 0)) {
                        _subaddierouteDll_entrypoint_6(
                            actor, &coaster->route, coaster->unk16, 0, 1.0f, 40, 70);

                        timer = time_secondsToFrames(2.0f);

                        actor->unk6C_0 = timer;
                    }
                } else {
                    sucoaster_entrypoint_9(actor, 8, 0);
                }
            }

            sucoaster_entrypoint_8(actor);
            break;

        case 8:
            speed = (f32) _sucoasterdata_entrypoint_3(coaster->unk18_28);
            sucoaster_entrypoint_11(actor, speed);

            if (sucoaster_entrypoint_14(actor)) {
                sucoaster_entrypoint_15(actor);
            } else {
                if (coaster->unk18_23 ||
                    _subaddierouteDll_entrypoint_4(actor)) {
                    actor->unk54 = func_8080264C_sucoaster(actor, coaster);
                }

                if (kind_data->unk4A != 0 && func_80102CF4(actor, 80.0f) &&
                    func_80802400_sucoaster(actor, coaster)) {
                    sucoaster_entrypoint_9(actor, 9, 0);
                }
            }

            sucoaster_entrypoint_7(actor, 0x5802, 30.0f);
            break;

        case 9:
            if (coaster->unk18_23 ||
                _subaddierouteDll_entrypoint_4(actor)) {
                actor->unk54 = func_8080264C_sucoaster(actor, coaster);
            }

            sucoaster_entrypoint_7(actor, 0x5802, 30.0f);

            sucoaster_entrypoint_16(actor, 1);
            sucoaster_entrypoint_16(actor, 6);

            if (!coaster->unk18_21) {
                if (sucoaster_entrypoint_16(actor, 5)) {
                    _sucoasterhit_entrypoint_2(actor);
                }
            }

            if (func_80101DDC(actor)) {
                if (sucoaster_entrypoint_13(actor)) {
                    break;
                }

                sucoaster_entrypoint_9(actor, 3, 0);
            }
            break;

        case 10:
            speed = (f32) _sucoasterdata_entrypoint_3(coaster->unk18_28);
            sucoaster_entrypoint_11(actor, speed);

            if (func_80802550_sucoaster(actor, coaster)) {
                sucoaster_entrypoint_15(actor);
            } else if (coaster->unk18_23 ||
                       _subaddierouteDll_entrypoint_4(actor)) {
                actor->unk54 = func_8080230C_sucoaster(actor, coaster);
            }

            sucoaster_entrypoint_7(actor, 0x4802, 30.0f);
            break;

        case 11:
            sucoaster_entrypoint_16(actor, 2);

            if (func_80101DDC(actor) && !actor->unk78_3) {
                if (actor->unk74_24) {
                    sucoaster_entrypoint_9(actor, 0x12, 0);
                } else {
                    sucoaster_entrypoint_9(actor, 3, 0);
                }
            }

            sucoaster_entrypoint_8(actor);
            break;

        case 12:
            sucoaster_entrypoint_19(actor);

            if (func_80101DDC(actor) && !actor->unk78_3) {
                if (!func_80107070(actor, 2)) {
                    sucoaster_entrypoint_10(actor, 0xD);
                    _subaddiefade_entrypoint_3(actor);
                }
            }

            sucoaster_entrypoint_16(actor, 3);
            break;

        case 13:
            sucoaster_entrypoint_19(actor);
            break;

        case 14:
            sucoaster_entrypoint_19(actor);
            break;

        case 15:
            _sucoasterhit_entrypoint_1(actor);
            break;

        case 17:
            sucoaster_entrypoint_19(actor);
            break;

        case 18:
            speed = (f32) _sucoasterdata_entrypoint_3(coaster->unk18_28);
            sucoaster_entrypoint_11(actor, speed);

            state_id = coaster->unk16;
            if (!state_id & 0x1B) {
                if (!globalTimer_getTimeMasked(7)) {
                    if (coaster->unk18_24) {
                        sign = 1.0f;
                    } else {
                        sign = -1.0f;
                    }

                    turn = rand_fBounded(30.0f, 40.0f) * sign;
                    func_80102924(actor, actor->unk54 + turn);
                }
            }

            if (!actor->unk74_24) {
                sucoaster_entrypoint_9(actor, 3, 0);
            } else {
                sucoaster_entrypoint_7(actor, 0x4000, 30.0f);
            }
    }
}

void *sucoaster_entrypoint_3(Actor *actor)
{
    return (CoasterMem *) actor_getAdditionalMem(actor, 0) + 1;
}

void sucoaster_entrypoint_4(Actor *actor)
{
    CoasterMem *coaster;

    coaster = actor_getAdditionalMem(actor, 0);
    if (coaster != NULL) {
        coaster->unk18_22 = 0;
    }
}

void sucoaster_entrypoint_5(Actor *actor)
{
    CoasterMem *coaster;

    coaster = actor_getAdditionalMem(actor, 0);
    if (coaster) {
        coaster->unk18_19 = 1;
    }
}

void func_80800C68_sucoaster(Actor *actor, CoasterMem *coaster, f32 rate)
{
    if (COASTER_DATA(actor)->unkC > 0.6f * coaster->unkE &&
        !func_800F20BC(actor->rotation[1], actor->unk54, 60.0f)) {
        COASTER_DATA(actor)->unkC *= 0.95f;
    } else {
        COASTER_DATA(actor)->unkC = func_800F15F8(
            COASTER_DATA(actor)->unkC, coaster->unkE, func_80107C00() * rate);
    }
}

void sucoaster_entrypoint_6(Actor *actor, f32 target_speed)
{
    CoasterMem *coaster;

    coaster = actor_getAdditionalMem(actor, 0);
    coaster->unkE = (s32) (func_80107C00() * ((f32) coaster->unkC * 0.00390625f) * target_speed);
}

s32 sucoaster_entrypoint_7(Actor *actor, s32 move_flags, f32 rate)
{
    s32 pad;
    RouteResult *route;
    CoasterData *kind_data;
    s32 hit_flags;
    CoasterMem *coaster;
    s32 node;
    f32 pos[3];
    f32 angle;

    route = actor_getAdditionalMem(actor, 0);
    coaster = (CoasterMem *) route;
    kind_data = _sucoasterdata_entrypoint_1(coaster->unk18_28);
    if (!coaster->unk18_19) {
        node = func_80802760_sucoaster(coaster);
        if (node != -1 && character_includedInTransformMask(node, kind_data->unk3C)) {
            move_flags |= 1;
        }
    }
    if (coaster->unk18_23 || _subaddierouteDll_entrypoint_4(actor)) {
        if (!_subaddierouteDll_entrypoint_7(actor, route, actor->rotation[1], actor->unk54,
                                            func_808021A8_sucoaster(actor, coaster, move_flags), move_flags) &&
            !coaster->unk18_25 && sucoaster_entrypoint_9(actor, 6, 1)) {
            func_80802384_sucoaster(actor, coaster, actor->rotation[1] + 180.0f);
        }
        coaster->unk16 = route->flags;
        coaster->unk18_23 = 0;
    }
    _subaddierouteDll_entrypoint_5(actor, route, coaster->unk16, kind_data->unk4C, kind_data->unk50, kind_data->unk52);
    func_80800C68_sucoaster(actor, coaster, rate);
    sucoaster_entrypoint_18(actor);
    hit_flags = func_8010BA80(actor, 0x305425, 0x20);
    if (hit_flags & 0x20) {
        func_8010AA54(pos);
        if (func_800F1EA4(pos, &angle) && sucoaster_entrypoint_9(actor, 6, 1)) {
            func_80802384_sucoaster(actor, coaster, angle);
        }
    } else if ((hit_flags & 4) && sucoaster_entrypoint_9(actor, 6, 1)) {
        actor->unk54 = ml_normalizeAngle_f(actor->rotation[1] + rand_fBounded(140.0f, 2.2e+02f));
    }
    return hit_flags & 0x24;
}

void sucoaster_entrypoint_8(Actor *actor)
{
    func_8010BA80(actor, 0x505410, 0x20);
}

// Requests a state change; returns 1 if accepted.
s32 sucoaster_entrypoint_9(Actor *actor, s32 state_id, s32 arg)
{
    s32 unk_0;
    CoasterMessage msg;

    msg.s.arg = arg;
    msg.s.state_id = state_id;
    if (event_sendToActor(actor, EVENT_42_COASTER_STATE_REQUEST, msg.value) > 0) {
        sucoaster_entrypoint_10(actor, state_id);
        return 1;
    }
    return 0;
}

// Enters a state and sets up its per-state values.
s32 sucoaster_entrypoint_10(Actor *actor, s32 state_id)
{
    s8 padA[8];
    CoasterMem *coaster;
    s32 range;

    coaster = actor_getAdditionalMem(actor, 0);
    func_80102424(actor, state_id);
    coaster->unk18_23 = 1;
    switch (state_id) {
        case 2:
            actor->unk58 = 2.0f;
            if (coaster->unk18_25) {
                actor->unk58 = actor->unk58 * 0.7f;
            }
            sucoaster_entrypoint_6(actor, 0.0f);
            break;
        case 3:
            range = _sucoasterdata_entrypoint_2(coaster->unk18_28);
            sucoaster_entrypoint_6(actor,
                                   rand_fBounded((f32) range, (f32) _sucoasterdata_entrypoint_3(
                                                                 coaster->unk18_28)));
            actor->unk58 = 4.0f;
            sucoaster_entrypoint_11(
                actor, (f32) _sucoasterdata_entrypoint_2(coaster->unk18_28));
            break;
        case 4:
            range = _sucoasterdata_entrypoint_3(coaster->unk18_28);
            sucoaster_entrypoint_6(actor,
                                   rand_fBounded((f32) range, (f32) _sucoasterdata_entrypoint_4(
                                                                 coaster->unk18_28)));
            actor->unk58 = 4.0f;
            sucoaster_entrypoint_11(
                actor, (f32) _sucoasterdata_entrypoint_3(coaster->unk18_28));
            break;
        case 5:
            sucoaster_entrypoint_6(actor, 0.0f);
            actor->unk54 = func_8080264C_sucoaster(actor, coaster);
            break;
        case 6:
            actor->unk6C_0 = time_secondsToFrames(2.0f);
            COASTER_DATA(actor)->unkC = 0.0f;
            coaster->unk18_25 = 1;
            sucoaster_entrypoint_6(actor, 0.0f);
            coaster->unk16 = 0;
            break;
        case 7:
            sucoaster_entrypoint_6(actor, 0.0f);
            break;
        case 8:
            sucoaster_entrypoint_6(
                actor, (f32) _sucoasterdata_entrypoint_4(coaster->unk18_28));
            sucoaster_entrypoint_11(
                actor, (f32) _sucoasterdata_entrypoint_3(coaster->unk18_28));
            if (!actor->unk64_29) {
                actor->unk54 = func_8080264C_sucoaster(actor, coaster);
            }
            break;
        case 9:
            coaster->unk18_21 = 0;
            sucoaster_entrypoint_6(actor, 0.0f);
            break;
        case 10:
            sucoaster_entrypoint_6(
                actor, (f32) _sucoasterdata_entrypoint_4(coaster->unk18_28));
            sucoaster_entrypoint_11(
                actor, (f32) _sucoasterdata_entrypoint_3(coaster->unk18_28));
            actor->unk54 = func_8080230C_sucoaster(actor, coaster);
            break;
        case 11:
            COASTER_DATA(actor)->unkC = 0.0f;
            break;
        case 12:
            func_80802260_sucoaster(actor, coaster);
            break;
        case 14:
            actor_disableCollision(actor);
            sucoaster_entrypoint_6(actor, 0.0f);
            coaster->unk18_26 = 1;
            actor->unk64_24 = 0;
            COASTER_DATA(actor)->unkC = 0.0f;
            actor->unk58 = 3.0f;
            _subaddiefade_entrypoint_5(actor);
            break;
        case 15:
            COASTER_DATA(actor)->unkC = 0.0f;
            actor->unk58 = 0.7f;
            coaster->unk14 = 0;
            break;
        case 18:
            coaster->unk18_24 = rand_percentChance(0.5f);
            COASTER_DATA(actor)->unkC = 0.0f;
            sucoaster_entrypoint_6(
                actor, (f32) _sucoasterdata_entrypoint_4(coaster->unk18_28) * 1.2f);
            sucoaster_entrypoint_11(
                actor, (f32) _sucoasterdata_entrypoint_3(coaster->unk18_28));
    }
    return 1;
}

void sucoaster_entrypoint_11(Actor *actor, f32 speed)
{
    CoasterMem *coaster;
    f32 base;
    f32 ratio;

    coaster = actor_getAdditionalMem(actor, 0);
    base = func_8010203C(actor, actor->unk70_10);
    speed *= coaster->unkC * 0.00390625f;
    if (coaster->unkE != 0.0f) {
        ratio = speed / coaster->unkE;
        if (ratio < 0.4f) {
            ratio = 0.4f;
        }
        func_80101CDC(actor, base * ratio);
    }
}

s32 sucoaster_entrypoint_12(Actor *actor)
{
    CoasterMem *coaster;
    coaster = actor_getAdditionalMem(actor, 0);
    if (!coaster->unk18_23 &&
        _subaddierouteDll_entrypoint_4(actor) == 0) {
        return 0;
    }
    return _subaddierouteDll_entrypoint_7(actor, &coaster->route, actor->rotation[1],
                                          actor->rotation[1], coaster->unk10, 0x102);
}

int func_808015F8_sucoaster(Actor *actor, CoasterMem *coaster)
{
    f32 pos[3];
    u8 unk_0;
    s32 unk_1;
    s32 node;
    node = func_80802760_sucoaster(coaster);
    unk_0 = coaster->unk15;
    unk_1 = unk_0 ? unk_0 : actor->unk70_4;
    character_getCoords(node, pos);
    coaster->unk15 =
        func_800CC338(pos, actor->unk70_25 - 1, unk_1 - 1) + 1;
    return coaster->unk15 != 0;
}

s32 sucoaster_entrypoint_13(Actor *actor)
{
    CoasterMem *coaster = actor_getAdditionalMem(actor, 0);

    if (actor->unk6C_0)
        actor->unk6C_0--;
    if (func_800DB9B0())
        return 0;
    if (func_801072A8(actor))
        return 0;
    if (func_80802760_sucoaster(coaster) == -1)
        return 0;
    if (func_8080202C_sucoaster(actor, coaster)) {
        if (func_80802594_sucoaster(actor, coaster)) {
            sucoaster_entrypoint_9(actor, 10, 0);
            return 2;
        }
        if (actor->unk6C_0)
            return 0;
        if (func_808015F8_sucoaster(actor, coaster) && _suchase_entrypoint_1(actor)) {
            if (actor->unk70_10 != 9 || !sucoaster_entrypoint_9(actor, 8, 0)) {
                sucoaster_entrypoint_9(actor, 5, 0);
            }
            return 1;
        }
    }
    return 0;
}

s32 sucoaster_entrypoint_14(Actor *actor)
{
    CoasterMem *coaster;

    coaster = actor_getAdditionalMem(actor, 0);
    if (func_80802594_sucoaster(actor, coaster)) {
        coaster->unk12 = time_secondsToFrames(rand_fBounded(5.0f, 8.0f));
        return 1;
    }
    if (func_8080202C_sucoaster(actor, coaster) && func_808015F8_sucoaster(actor, coaster) &&
        _suchase_entrypoint_1(actor))
        return 0;
    coaster->unk12 = time_secondsToFrames(rand_fBounded(5.0f, 8.0f));
    return 1;
}

void sucoaster_entrypoint_15(Actor *actor)
{
    CoasterMem *coaster;
    coaster = actor_getAdditionalMem(actor, 0);
    if (func_80802594_sucoaster(actor, coaster)) {
        sucoaster_entrypoint_9(actor, 10, 0);
    } else if (actor->unk70_10 == 8) {
        sucoaster_entrypoint_9(actor, 4, 0);
        actor->unk58 = rand_fBounded(2.0f, 4.0f);
    } else {
        sucoaster_entrypoint_9(actor, 3, 0);
    }
    coaster->unk12 = time_secondsToFrames(rand_fBounded(5.0f, 8.0f));
    actor->unk6C_0 = (u16) time_secondsToFrames(2.0f);
    _subaddierouteDll_entrypoint_6(actor, &coaster->route, coaster->unk16, 0, 1.0f, 40, 60);
}

s32 sucoaster_entrypoint_16(Actor *actor, s32 event)
{
    CoasterData *kind_data;
    f32 unk_0;
    kind_data = _sucoasterdata_entrypoint_1(((CoasterMem *) actor_getAdditionalMem(actor, 0))->unk18_28);
    if (kind_data->unk4[event].sound == 0)
        return 0;
    unk_0 = kind_data->unk4[event].time * (1.0f / 256.0f);
    if (func_80101E14(actor, unk_0)) {
        sucoaster_entrypoint_17(actor, event);
        return 1;
    }
    return 0;
}

int sucoaster_entrypoint_17(Actor *actor, s32 event)
{
    f32 pitch;
    CoasterData *data;
    CoasterMem *coaster;
    f32 ref_pos[3];

    coaster = actor_getAdditionalMem(actor, 0);
    data = _sucoasterdata_entrypoint_1(coaster->unk18_28);
    if (data->unk4[event].sound) {
        func_8010D640(ref_pos);
        if (ml_vec3f_distance_sq(ref_pos, actor->position) >= 6250000.0f) {
            return 0;
        }
        pitch =
            data->unk4[event].pitch * 0.00390625f + rand_fBounded(-0.05f, 0.05f);
        func_800C4104(data->unk4[event].sound, pitch,
                      data->unk4[event].volume, actor->position, 1250.0f, 2500.0f);
        return 1;
    }
    return 0;
}

void sucoaster_entrypoint_18(Actor* arg0)
{
    func_80105230(arg0,0);
}

void sucoaster_entrypoint_19(Actor *actor)
{
    if (actor_getAdditionalMem(actor, 1)) {
        _suexpression_entrypoint_18(actor_getAdditionalMem(actor, 1), 1);
    }
}

void sucoaster_entrypoint_20(Actor *actor, GraphicsBuffers *gfx)
{
    actor_draw(actor, gfx);
}

// Message handler.
// sucoaster_entrypoint_21
s32 sucoaster_eventHandler(Actor *actor, s32 msg, s32 arg)
{
    CoasterMem *coaster;
    CoasterMem *mem;
    struct {
        f32 pos[3];
        u8 pad[0x14];
    } params;
    s32 flag;
    s32 result;

    switch (msg) {
        case EVENT_01_EVIL_SPIRIT_POSSESS:
        case EVENT_02_EVIL_SPIRIT_RELEASE:
            if (!actor->unk78_2) {
                _sucoasterplayer_entrypoint_1(actor);
            }
            break;
        case EVENT_03_FROZEN:
            actor->unk64_30 = 0;
            actor->unk64_24 = 0;
            break;
        case EVENT_04_UNFROZEN:
            actor->unk64_30 = 1;
            actor->unk64_24 = 1;
            break;
        case EVENT_2B_ON_FIRE:
            coaster = actor_getAdditionalMem(actor, 0);
            flag = arg == 0;
            actor->unk64_30 = flag;
            actor->unk64_24 = flag;
            if (arg != 0) {
                coaster->unk13 = time_secondsToFrames(1.8f);
            }
            break;
        case EVENT_50_PLAYER_HURT_LEVEL:
            if (actor->unk70_10 == 9) {
                mem = actor_getAdditionalMem(actor, 0);
                if (mem->unk18_21) {
                    return _sucoasterdata_entrypoint_1(mem->unk18_28)->unk58 +
                           ((arg >> 16) & 0xFFFF) + 1;
                }
            }
            return 0;
        case EVENT_4D_FELL_OUT_OF_MAP:
            if (func_80107070(actor, 3) == 0) {
                return 0;
            }
            break;
        case EVENT_8F_RESPAWN_STATE:
            switch (arg) {
                case 0:
                    actor_enableCollision(actor);
                    sucoaster_entrypoint_9(actor, 2, 8);
                case 4:
                    actor->unk74_0 = 1;
                default:
                    goto brk;
            }
        case EVENT_29_MODEL_LOADED:
            func_80802690_sucoaster(actor, actor_getAdditionalMem(actor, 0));
            return 1;
        case EVENT_2A_MODEL_UNLOADED:
            func_80802728_sucoaster(actor, actor_getAdditionalMem(actor, 0));
            return 1;
        case EVENT_94_FREEZE_GET_EXPRESSION:
            if (actor_getAdditionalMem(actor, 1) == 0) {
                return 0;
            }
            params.pos[2] = 0.0f;
            _suexpression_entrypoint_13(actor_getAdditionalMem(actor, 1), &params.pos[1], &params.pos[0]);
            event_setVec3(params.pos);
            return 1;
        case EVENT_95_ACTOR_SPAWNED:
            _subaddierouteDll_entrypoint_1(actor);
            return 1;
        case EVENT_38_GET_FREEZY_CONFIG:
            coaster = actor_getAdditionalMem(actor, 0);
            event_setPointer(_sucoasterdata_entrypoint_5(coaster->unk18_28,
                                                      actor->unk6C_9, &result));
            return result;
        case EVENT_9A_COASTER_DIE:
            if (actor->unk70_10 != 0xC) {
                sucoaster_entrypoint_10(actor, 0xC);
                _subaddieDll_entrypoint_4(actor, 1);
            }
        brk:
        case EVENT_42_COASTER_STATE_REQUEST:
            break;
        default:
            return 0;
    }
    return 1;
}

void sucoaster_entrypoint_22(Actor *actor)
{
    CoasterMem *coaster;
    f32 scale;
    f32 unk_0;
    CoasterData *kind_data;
    float unk_1;
    coaster = actor_getAdditionalMem(actor, 0);
    if ((func_801072A8(actor) == 0) || (func_801072E4(actor) != 0)) {
        kind_data = _sucoasterdata_entrypoint_1(coaster->unk18_28);
        scale = (f32) coaster->unkC * 0.00390625f;
        unk_1 = (f32) kind_data->unk54 * scale;
        unk_0 = (f32) kind_data->unk56 * scale;
        func_8010D6E0(actor, actor->position, unk_0, unk_1);
    }
}

s32 func_8080202C_sucoaster(Actor *actor, CoasterMem *coaster)
{
    s32 node;
    f32 pos[3];
    node = func_80802760_sucoaster(coaster);
    if (node == -1)
        return 0;
    if (!func_800F6478(node))
        return 0;
    if (!coaster->unk18_22)
        return 1;
    character_getCoords(node, pos);
    return position_isWithinRangeOf(actor->position, 1800.0f, pos);
}

void func_808020B8_sucoaster(Actor *actor, CoasterMem *coaster, f32 scale)
{
    CoasterData *kind_data;
    kind_data = _sucoasterdata_entrypoint_1(coaster->unk18_28);
    func_80102BF8(actor, kind_data->unk4C * scale, kind_data->unk50 * scale,
                  kind_data->unk52 * scale);
}

void func_80802130_sucoaster(Actor *actor, CoasterMem *coaster, s16 size)
{
    if (actor->unk78_5 && actor->unk74_7 != 0x32) {
        coaster->unk10 = actor->unk74_7;
        coaster->unk18_20 = 1;
    } else {
        coaster->unk10 = actor->scale * size;
        coaster->unk18_20 = 0;
    }
}

f32 func_808021A8_sucoaster(Actor *actor, CoasterMem *coaster, u32 flags)
{
    f32 unk_0;

    if ((flags & 0x1000) || coaster->unk18_20)
        return coaster->unk10;
    unk_0 = ((f32) coaster->unkE / (f32) _sucoasterdata_entrypoint_4(coaster->unk18_28)) *
              ((f32) coaster->unkC * 0.00390625f) * (f32) coaster->unk10;
    return ml_max_f(func_80103EAC(actor) + 50.0f, unk_0);
}

void func_80802260_sucoaster(Actor *actor, CoasterMem *coaster)
{
    actor_disableCollision(actor);
    actor->unk64_24 = 0;
    actor->unk70_4 = 0;
    actor->unk70_25 = actor->unk70_4;
    actor->unk64_30 = 0;
    actor->unk64_31 = actor->unk64_30;
    actor->unk14 &= ~0x80000;
    actor->unk74_0 = 2;
}

f32 func_8080230C_sucoaster(Actor *actor, CoasterMem *coaster)
{
    s32 unk_0;
    f32 angle;

    angle = func_80102D78(actor, COASTER_DATA(actor)->unk0);
    return ml_normalizeAngle_f((mlDiffDegF(actor->rotation[1], angle) > 0.0f ? 110.0f : -110.0f) +
                         angle);
}

s32 func_80802384_sucoaster(Actor *actor, CoasterMem *coaster, f32 angle)
{
    f32 new_angle;
    new_angle = ml_normalizeAngle_f(rand_fBounded(-20.0f, 20.0f) + angle);
    if (_subaddierouteDll_entrypoint_7(actor, &coaster->route, new_angle, new_angle,
                                       coaster->unk10, 2) == 0) {
        return 0;
    }
    return 1;
}

s32 func_80802400_sucoaster(Actor *actor, CoasterMem *coaster)
{
    CoasterData *kind_data;
    f32 range;
    f32 node_pos[3];
    f32 unk_0;
    f32 speed;
    f32 unk_1;
    kind_data = _sucoasterdata_entrypoint_1(coaster->unk18_28);
    unk_0 = func_800F57F0(func_80802760_sucoaster(coaster), node_pos);
    range = (coaster->unkC * 0.00390625f) * (u32) kind_data->unk4A;
    speed = COASTER_DATA(actor)->unkC;
    unk_1 = time_getDelta();
    while (speed > 0.0f) {
        range += unk_1 * speed;
        speed = func_800F15F8(speed, 0.0f, func_80107C00() * 30.0f);
    }
    range += unk_0;
    return ml_vec3f_horizontal_distance_squared_zero_likely(actor->position, node_pos) < range * range;
}

int func_80802550_sucoaster(Actor *actor, CoasterMem *coaster)
{
    if (func_8080202C_sucoaster(actor, coaster)) {
        return !func_80802594_sucoaster(actor, coaster);
    }
    return 1;
}

s32 func_80802594_sucoaster(Actor *actor, CoasterMem *state)
{
    CoasterData *params;
    s32 target;
    s32 unk_2;
    params = _sucoasterdata_entrypoint_1(state->unk18_28);
    target = func_80802760_sucoaster(state);
    if (target == -1)
        return 0;
    if (character_includedInTransformMask(target, params->unk40))
        return 1;
    if (func_800F5C94(target) == 3)
        return 1;
    unk_2 = func_800F52B8(target, actor->unk0);
    if (unk_2 == 0xF || unk_2 == 0x19)
        return 1;
    return 0;
}

f32 func_8080264C_sucoaster(Actor *actor, CoasterMem *state)
{
    s32 target = func_80802760_sucoaster(state);
    if (target == -1) {
        return actor->rotation[1];
    }
    return func_8010CD50(actor, target);
}

// Starts the facial expression of the kind if none is active.
void func_80802690_sucoaster(Actor *actor, CoasterMem *state)
{
    CoasterData *params;

    params = _sucoasterdata_entrypoint_1(state->unk18_28);
    if ((actor_getAdditionalMem(actor, 1) == 0) &&
        (_suexpression_entrypoint_1(params->unk2) != 0)) {
        _suexpression_entrypoint_7(actor, 1, params->unk2);
        _suexpression_entrypoint_12(actor_getAdditionalMem(actor, 1), 60.0f, 40.0f);
        _suexpression_entrypoint_17(actor_getAdditionalMem(actor, 1), 0x960);
    }
}

void func_80802728_sucoaster(Actor *actor, CoasterMem *unk_1)
{
    if (actor_getAdditionalMem(actor, 1)) {
        _suexpression_entrypoint_8(actor, 1);
    }
}

s32 func_80802760_sucoaster(CoasterMem *state)
{
    if (state->unk18_19) {
        return character_getActiveIndex();
    }

    return func_8010D290(_sucoasterdata_entrypoint_1(state->unk18_28)->unk3C);
}
