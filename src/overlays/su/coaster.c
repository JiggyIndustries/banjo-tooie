#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1EA5180.h"
#include "core2/1EB2840.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/rand.h"
#include "su/coasterhit.h"
#include "su/expression.h"
#include "core1/1E29B60.h"
#include "core2/1E9A960.h"
#include "core2/1EB45C0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC070.h"
#include "core2/1EDCA30.h"
#include "core2/1EDDC40.h"
#include "core2/1EE06E0.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4270.h"
#include "core2/1EE5DF0.h"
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

// The route module's target and flags, then the coaster's own state; the caller's data follows.
typedef struct {
    /* 0x00 */ s16 unk0[3];
    /* 0x06 */ u16 unk6;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 unk16;
    /* 0x17 */ s8 unk17;
    /* 0x18 */ u32 unk18_28 : 4;
    /* 0x18 */ u32 unk18_27 : 1;
    /* 0x18 */ u32 unk18_26 : 1;
    /* 0x18 */ u32 unk18_25 : 1;
    /* 0x18 */ u32 unk18_24 : 1;
    /* 0x18 */ u32 unk18_23 : 1;
    /* 0x18 */ u32 unk18_22 : 1;
    /* 0x18 */ u32 unk18_21 : 1;
    /* 0x18 */ u32 unk18_20 : 1;
    /* 0x18 */ u32 unk18_19 : 1;
    /* 0x18 */ u32 pad18_0 : 19;
} CoasterMem_;

typedef struct {
    /* 0x00 */ s16 sound;
    /* 0x02 */ s16 volume;
    /* 0x04 */ s16 pitch;
    /* 0x06 */ s16 time;
} CoasterKindSound;

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ CoasterKindSound unk4[7];
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ s16 unk48;
    /* 0x4A */ u16 unk4A;
    /* 0x4C */ f32 unk4C;
    /* 0x50 */ s16 unk50;
    /* 0x52 */ s16 unk52;
    /* 0x54 */ s16 unk54;
    /* 0x56 */ s16 unk56;
    /* 0x58 */ s16 unk58;
    /* 0x5A */ u8 pad5A[0x2];
} CoasterKindData;

typedef union {
    s32 value;
    struct {
        s16 state_id;
        s8 arg;
    } s;
} CoasterMessage;
extern f32 func_8010203C(Actor *, s32);
s32 sucoaster_entrypoint_9(Actor *actor, s32 state_id, s32 arg);
s32 func_8080202C_sucoaster(Actor *actor, CoasterMem_ *coaster);
void func_80802130_sucoaster();
f32 func_808021A8_sucoaster(Actor *actor, CoasterMem_ *coaster, u32 flags);
s32 func_80802384_sucoaster(Actor *param_0, CoasterMem_ *param_1, f32 param_2);
s32 func_80802594_sucoaster(Actor *actor, CoasterMem_ *state);
s32 func_80802728_sucoaster(Actor *actor, CoasterMem_ *unk_1);
s32 func_80802760_sucoaster(CoasterMem_ *state);
void func_8080027C_sucoaster(Actor *actor, CoasterMem_ *coaster);
s32 sucoaster_entrypoint_10(Actor *actor, s32 state_id);
void sucoaster_entrypoint_11(Actor *param_0, f32 param_1);
int sucoaster_entrypoint_17(Actor *actor, s32 event);
void sucoaster_entrypoint_2(Actor *param_0);
void sucoaster_entrypoint_22(Actor *actor);
f32 func_8080264C_sucoaster(Actor *actor, CoasterMem_ *state);
s32 func_80802400_sucoaster(Actor *actor, CoasterMem_ *coaster);
f32 func_8080230C_sucoaster(Actor *actor, CoasterMem_ *coaster);
void func_808020B8_sucoaster(Actor *param_0, CoasterMem_ *param_1, f32 param_2);
s32 sucoaster_entrypoint_19(Actor *actor);
s32 sucoaster_entrypoint_16(Actor *actor, s32 event);
void sucoaster_entrypoint_15(Actor *actor);
s32 sucoaster_entrypoint_14(Actor *actor);
s32 sucoaster_entrypoint_13(Actor *actor);
void sucoaster_entrypoint_8(Actor *actor);
s32 sucoaster_entrypoint_7(Actor *this, s32 arg1, f32 arg2);
void func_80802260_sucoaster(Actor *actor, CoasterMem_ *coaster);
void func_80802690_sucoaster(Actor *actor, CoasterMem_ *state);

void sucoaster_entrypoint_18(Actor* arg0);
s32 sucoaster_entrypoint_0(Actor *actor, s32 unk_1);
s32 sucoaster_entrypoint_1(Actor *actor);
void *sucoaster_entrypoint_3(Actor *actor);
void sucoaster_entrypoint_4(Actor *actor);
void sucoaster_entrypoint_5(Actor *actor);
void func_80800C68_sucoaster(Actor *actor, CoasterMem_ *coaster, f32 rate);
void sucoaster_entrypoint_6(Actor *actor, f32 target_speed);
s32 sucoaster_entrypoint_12(Actor *actor);
int func_808015F8_sucoaster(Actor *actor, CoasterMem_ *coaster);
s32 sucoaster_entrypoint_21(Actor *actor, s32 msg, s32 arg);
int func_80802550_sucoaster(Actor *actor, CoasterMem_ *coaster);

void *D_exp_sucoaster_entrypoint_2[] = {(void *) sucoaster_entrypoint_2};
void *D_exp_sucoaster_entrypoint_11[] = {(void *) sucoaster_entrypoint_11};
void *D_exp_sucoaster_entrypoint_17[] = {(void *) sucoaster_entrypoint_17};

s32 sucoaster_entrypoint_0(Actor *actor, s32 unk_1)
{
    CoasterMem_ *coaster;

    coaster = func_80100074(actor, 0, unk_1 + sizeof(CoasterMem_));
    coaster->unk18_28 = _sucoasterdata_entrypoint_0(actor);
    coaster->unk17 = _subaddiesect_entrypoint_1(actor);
    _subaddierouteDll_entrypoint_3(actor, coaster, actor->position);
    func_80802130_sucoaster(actor, coaster, 0x190);
    coaster->unk18_23 = 1;
    coaster->unk18_22 = 1;
    coaster->unkC = (s32) (actor->scale * 256.0f);
    func_80107200(actor);
    return 1;
}

s32 sucoaster_entrypoint_1(Actor *actor)
{
    CoasterMem_ *coaster = actor_getAdditionalMem(actor, 0);
    func_80802728_sucoaster(actor, coaster);
}

// Per-frame update.
void sucoaster_entrypoint_2(Actor *actor)
{
    CoasterMem_ *coaster;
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
                            coaster->unk13 = func_800D9058(1.8f);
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
void func_8080027C_sucoaster(actor, coaster) Actor *actor;
CoasterMem_ *coaster;
{
    CoasterKindData *kind_data;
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
                        actor, coaster, coaster->unk16, 0, 1.0f, 10, 45);
                }
            }

            sucoaster_entrypoint_13(actor);
            sucoaster_entrypoint_8(actor);
            break;

        case 3:
            _subaddierouteDll_entrypoint_6(actor, coaster, coaster->unk16, 7,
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
            _subaddierouteDll_entrypoint_6(actor, coaster, coaster->unk16, 7,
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
                    timer = func_800D9058(2.0f);

                    actor->unk6C_0 = timer;
                }
            } else {
                target = func_8080264C_sucoaster(actor, coaster);

                if (!_subaddierouteDll_entrypoint_7(
                        actor, coaster, actor->unk54, target,
                        (f32) coaster->unk10, 0x5802)) {
                    if (sucoaster_entrypoint_9(actor, 2, 0)) {
                        timer = func_800D9058(2.0f);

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
                            actor, coaster, coaster->unk16, 0, 1.0f, 40, 70);

                        timer = func_800D9058(2.0f);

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
                if (!func_8001210C(7)) {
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
    return (CoasterMem_ *) actor_getAdditionalMem(actor, 0) + 1;
}

void sucoaster_entrypoint_4(Actor *actor)
{
    CoasterMem_ *coaster;

    coaster = actor_getAdditionalMem(actor, 0);
    if (coaster != NULL) {
        coaster->unk18_22 = 0;
    }
}

void sucoaster_entrypoint_5(Actor *actor)
{
    CoasterMem_ *coaster;

    coaster = actor_getAdditionalMem(actor, 0);
    if (coaster) {
        coaster->unk18_19 = 1;
    }
}

void func_80800C68_sucoaster(Actor *actor, CoasterMem_ *coaster, f32 rate)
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
    CoasterMem_ *coaster;

    coaster = actor_getAdditionalMem(actor, 0);
    coaster->unkE = (s32) (func_80107C00() * ((f32) coaster->unkC * 0.00390625f) * target_speed);
}

s32 sucoaster_entrypoint_7(Actor *actor, s32 move_flags, f32 rate)
{
    s32 pad;
    CoasterMem_ *route;
    CoasterKindData *kind_data;
    s32 hit_flags;
    CoasterMem_ *coaster;
    s32 node;
    f32 pos[3];
    f32 angle;

    route = actor_getAdditionalMem(actor, 0);
    coaster = route;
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
        coaster->unk16 = route->unk6;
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
    int flags;
    // Matching: do/while(0) around the temp is needed for the match.
    do {
        flags = 0x505410;
        func_8010BA80(actor, flags, 0x20);
    } while (0);
}

// Requests a state change; returns 1 if accepted.
s32 sucoaster_entrypoint_9(actor, state_id, arg)
Actor *actor;
s32 state_id;
s32 arg;
{
    s32 unk_0;
    CoasterMessage msg;

    msg.s.arg = arg;
    msg.s.state_id = state_id;
    if (event_sendToActor(actor, 0x42, msg.value) > 0) {
        sucoaster_entrypoint_10(actor, state_id);
        return 1;
    }
    return 0;
}

// Enters a state and sets up its per-state values.
s32 sucoaster_entrypoint_10(actor, state_id)
Actor *actor;
s32 state_id;
{
    s8 padA[8];
    CoasterMem_ *coaster;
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
            actor->unk6C_0 = func_800D9058(2.0f);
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
    CoasterMem_ *coaster;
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
    CoasterMem_ *coaster;
    coaster = actor_getAdditionalMem(actor, 0);
    if (!coaster->unk18_23 &&
        _subaddierouteDll_entrypoint_4(actor) == 0) {
        return 0;
    }
    return _subaddierouteDll_entrypoint_7(actor, coaster, actor->rotation[1],
                                          actor->rotation[1], coaster->unk10, 0x102);
}

int func_808015F8_sucoaster(Actor *actor, CoasterMem_ *coaster)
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
    CoasterMem_ *coaster = actor_getAdditionalMem(actor, 0);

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
    CoasterMem_ *coaster;

    coaster = actor_getAdditionalMem(actor, 0);
    if (func_80802594_sucoaster(actor, coaster)) {
        coaster->unk12 = func_800D9058(rand_fBounded(5.0f, 8.0f));
        return 1;
    }
    if (func_8080202C_sucoaster(actor, coaster) && func_808015F8_sucoaster(actor, coaster) &&
        _suchase_entrypoint_1(actor))
        return 0;
    coaster->unk12 = func_800D9058(rand_fBounded(5.0f, 8.0f));
    return 1;
}

void sucoaster_entrypoint_15(Actor *actor)
{
    CoasterMem_ *coaster;
    coaster = actor_getAdditionalMem(actor, 0);
    if (func_80802594_sucoaster(actor, coaster)) {
        sucoaster_entrypoint_9(actor, 10, 0);
    } else if (actor->unk70_10 == 8) {
        sucoaster_entrypoint_9(actor, 4, 0);
        actor->unk58 = rand_fBounded(2.0f, 4.0f);
    } else {
        sucoaster_entrypoint_9(actor, 3, 0);
    }
    coaster->unk12 = func_800D9058(rand_fBounded(5.0f, 8.0f));
    actor->unk6C_0 = (u16) func_800D9058(2.0f);
    _subaddierouteDll_entrypoint_6(actor, coaster, coaster->unk16, 0, 1.0f, 40, 60);
}

s32 sucoaster_entrypoint_16(Actor *actor, s32 event)
{
    CoasterKindData *kind_data;
    f32 unk_0;
    kind_data = _sucoasterdata_entrypoint_1(((CoasterMem_ *) actor_getAdditionalMem(actor, 0))->unk18_28);
    if (kind_data->unk4[event].sound == 0)
        return 0;
    unk_0 = kind_data->unk4[event].time * (1.0f / 256.0f);
    if (func_80101E14(actor, unk_0)) {
        sucoaster_entrypoint_17(actor, event);
        return 1;
    }
    return 0;
}

int sucoaster_entrypoint_17(actor, event)
Actor *actor;
s32 event;
{
    f32 pitch;
    CoasterKindData *data;
    CoasterMem_ *coaster;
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

s32 sucoaster_entrypoint_19(Actor *actor)
{
    if (actor_getAdditionalMem(actor, 1)) {
        _suexpression_entrypoint_18(actor_getAdditionalMem(actor, 1), 1);
    }
}

void sucoaster_entrypoint_20(Actor *actor, GraphicsBuffers *gfx)
{
    func_80101870(actor, gfx);
}

// Message handler.
s32 sucoaster_entrypoint_21(Actor *actor, s32 msg, s32 arg)
{
    CoasterMem_ *coaster;
    CoasterMem_ *mem;
    struct {
        f32 pos[3];
        u8 pad[0x14];
    } params;
    s32 flag;
    s32 result;

    switch (msg) {
        case 1:
        case 2:
            if (!actor->unk78_2) {
                _sucoasterplayer_entrypoint_1(actor);
            }
            break;
        case 3:
            actor->unk64_30 = 0;
            actor->unk64_24 = 0;
            break;
        case 4:
            actor->unk64_30 = 1;
            actor->unk64_24 = 1;
            break;
        case 0x2B:
            coaster = actor_getAdditionalMem(actor, 0);
            flag = arg == 0;
            actor->unk64_30 = flag;
            actor->unk64_24 = flag;
            if (arg != 0) {
                coaster->unk13 = func_800D9058(1.8f);
            }
            break;
        case 0x50:
            if (actor->unk70_10 == 9) {
                mem = actor_getAdditionalMem(actor, 0);
                if (mem->unk18_21) {
                    return ((CoasterKindData *) _sucoasterdata_entrypoint_1(mem->unk18_28))->unk58 +
                           ((arg >> 16) & 0xFFFF) + 1;
                }
            }
            return 0;
        case 0x4D:
            if (func_80107070(actor, 3) == 0) {
                return 0;
            }
            break;
        case 0x8F:
            switch (arg) {
                case 0:
                    actor_enableCollision(actor);
                    sucoaster_entrypoint_9(actor, 2, 8);
                case 4:
                    actor->unk74_0 = 1;
                default:
                    goto brk;
            }
        case 0x29:
            func_80802690_sucoaster(actor, actor_getAdditionalMem(actor, 0));
            return 1;
        case 0x2A:
            func_80802728_sucoaster(actor, actor_getAdditionalMem(actor, 0));
            return 1;
        case 0x94:
            if (actor_getAdditionalMem(actor, 1) == 0) {
                return 0;
            }
            params.pos[2] = 0.0f;
            _suexpression_entrypoint_13(actor_getAdditionalMem(actor, 1), &params.pos[1], &params.pos[0]);
            func_80101010(params.pos);
            return 1;
        case 0x95:
            _subaddierouteDll_entrypoint_1(actor);
            return 1;
        case 0x38:
            coaster = actor_getAdditionalMem(actor, 0);
            func_80101074(_sucoasterdata_entrypoint_5(coaster->unk18_28,
                                                      actor->unk6C_9, &result));
            return result;
        case 0x9A:
            if (actor->unk70_10 != 0xC) {
                sucoaster_entrypoint_10(actor, 0xC);
                _subaddieDll_entrypoint_4(actor, 1);
            }
        brk:
        case 0x42:
            break;
        default:
            return 0;
    }
    return 1;
}

void sucoaster_entrypoint_22(Actor *actor)
{
    CoasterMem_ *coaster;
    f32 scale;
    f32 unk_0;
    CoasterKindData *kind_data;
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

s32 func_8080202C_sucoaster(actor, coaster)
Actor *actor;
CoasterMem_ *coaster;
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

void func_808020B8_sucoaster(Actor *actor, CoasterMem_ *coaster, f32 scale)
{
    CoasterKindData *kind_data;
    kind_data = _sucoasterdata_entrypoint_1(coaster->unk18_28);
    func_80102BF8(actor, kind_data->unk4C * scale, kind_data->unk50 * scale,
                  kind_data->unk52 * scale);
}

void func_80802130_sucoaster(actor, coaster, size) Actor *actor;
CoasterMem_ *coaster;
s16 size;
{
    if (actor->unk78_5 && actor->unk74_7 != 0x32) {
        coaster->unk10 = actor->unk74_7;
        coaster->unk18_20 = 1;
    } else {
        coaster->unk10 = actor->scale * size;
        coaster->unk18_20 = 0;
    }
}

f32 func_808021A8_sucoaster(actor, coaster, flags)
Actor *actor;
CoasterMem_ *coaster;
u32 flags;
{
    f32 unk_0;

    if ((flags & 0x1000) || coaster->unk18_20)
        return coaster->unk10;
    unk_0 = ((f32) coaster->unkE / (f32) _sucoasterdata_entrypoint_4(coaster->unk18_28)) *
              ((f32) coaster->unkC * 0.00390625f) * (f32) coaster->unk10;
    return ml_max_f(func_80103EAC(actor) + 50.0f, unk_0);
}

void func_80802260_sucoaster(Actor *actor, CoasterMem_ *coaster)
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

f32 func_8080230C_sucoaster(Actor *actor, CoasterMem_ *coaster)
{
    s32 unk_0;
    f32 angle;

    angle = func_80102D78(actor, COASTER_DATA(actor)->unk0);
    return ml_normalizeAngle_f((func_800F1DCC(actor->rotation[1], angle) > 0.0f ? 110.0f : -110.0f) +
                         angle);
}

s32 func_80802384_sucoaster(Actor *actor, CoasterMem_ *coaster, f32 angle)
{
    f32 new_angle;
    new_angle = ml_normalizeAngle_f(rand_fBounded(-20.0f, 20.0f) + angle);
    if (_subaddierouteDll_entrypoint_7(actor, coaster, new_angle, new_angle,
                                       coaster->unk10, 2) == 0) {
        return 0;
    }
    return 1;
}

s32 func_80802400_sucoaster(Actor *actor, CoasterMem_ *coaster)
{
    CoasterKindData *kind_data;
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
    return func_800EFC7C(actor->position, node_pos) < range * range;
}

int func_80802550_sucoaster(Actor *actor, CoasterMem_ *coaster)
{
    if (func_8080202C_sucoaster(actor, coaster)) {
        // Matching: the "| 0" is needed for the match.
        return !func_80802594_sucoaster(actor, coaster) | 0;
    }
    return 1;
}

s32 func_80802594_sucoaster(actor, state)
Actor *actor;
CoasterMem_ *state;
{
    CoasterKindData *params;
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

f32 func_8080264C_sucoaster(Actor *actor, CoasterMem_ *state)
{
    s32 target = func_80802760_sucoaster(state);
    if (target == -1) {
        return actor->rotation[1];
    }
    return func_8010CD50(actor, target);
}

// Starts the facial expression of the kind if none is active.
void func_80802690_sucoaster(Actor *actor, CoasterMem_ *state)
{
    CoasterKindData *params;

    params = _sucoasterdata_entrypoint_1(state->unk18_28);
    if ((actor_getAdditionalMem(actor, 1) == 0) &&
        (_suexpression_entrypoint_1(params->unk2) != 0)) {
        _suexpression_entrypoint_7(actor, 1, params->unk2);
        _suexpression_entrypoint_12(actor_getAdditionalMem(actor, 1), 60.0f, 40.0f);
        _suexpression_entrypoint_17(actor_getAdditionalMem(actor, 1), 0x960);
    }
}

s32 func_80802728_sucoaster(actor, unk_1) Actor *actor;
CoasterMem_ *unk_1;
{

if (actor_getAdditionalMem(actor, 1)) {
    _suexpression_entrypoint_8(actor, 1);
}

}

s32 func_80802760_sucoaster(state) CoasterMem_ *state;
{

if (state->unk18_19) {
    return character_getActiveIndex();
}

return func_8010D290(((CoasterKindData *) _sucoasterdata_entrypoint_1(state->unk18_28))->unk3C);
}
