#include "ch/egg/proximity.h"
#include "core1/1E2B200.h"
#include "core2/1EB2840.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "su/egg.h"
#include "ba/motor.h"
#include "ch/baddiesetup.h"
#include "ch/egg/splode.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDFED0.h"
#include "core2/1EE27C0.h"
#include "core2/1EE7080.h"
#include "fx/egg.h"
#include "gc/egg.h"
#include "su/eggmove.h"

s32 _sueggmove_entrypoint_10_raw();
s32 event_sendToActorsOfType_raw();

// Proximity egg (mine): lands, arms, explodes when a player comes near.
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 velocity[3];
} EggProximityData;

#define EGGPROXIMITY_DATA(a) ((EggProximityData *) (a)->actorData)

typedef struct {
    /* 0x00 */ u8 pad0[0x28];
    /* 0x28 */ f32 unk28;
    /* 0x2C */ u8 pad2C[4];
    /* 0x30 */ f32 unk30;
    /* 0x34 */ u8 pad34[5];
    /* 0x39 */ u8 triggered : 1;
    /* 0x39 */ u8 unk39_6 : 1;
    /* 0x39 */ u8 pad39_0 : 6;
    /* 0x3A */ s16 owner;
    /* 0x3C */ u8 pad3C[0x10];
} EggProximityMem;
extern void _cheggproximity_entrypoint_2(void);
typedef struct {
    /* 0x00 */ f32 dy[8];
    /* 0x20 */ f32 dist[8];
    /* 0x40 */ s32 state[8];
    /* 0x60 */ s32 prev[8];
    /* 0x80 */ f32 rumble_timer[8];
    /* 0xA0 */ s32 best;
    /* 0xA4 */ s32 flag;
    /* 0xA8 */ s32 unkA8;
} EggProximityMem2;
void func_80800AFC_cheggproximity();
s32 func_80800BF4_cheggproximity();
int func_8080048C_cheggproximity();
void func_80800718_cheggproximity();
void func_80800874_cheggproximity();
void func_808006A4_cheggproximity();
void func_80800650_cheggproximity();
void func_808005EC_cheggproximity();
void func_80800588_cheggproximity();
void func_80800510_cheggproximity();
// TU-NOTE: the overlay .data (formerly asm/data/overlays/ch/egg/proximity.data.s) is defined here in
// C; IDO schedules some functions differently unless the tables are in the same unit. Values are
// from the ROM. Externs adjusted: D_80800CE0_cheggproximity -> int[], D_80800D28_cheggproximity -> s32[].

void func_80800330_cheggproximity(Actor *actor);
void func_80800164_cheggproximity(Actor *actor);
s32 func_808000A8_cheggproximity(Actor *actor, s32 msg, s32 param_2);

ActorData D_80800CE0_cheggproximity = {365, 352, 0x9C5, 1, NULL, func_80800330_cheggproximity, func_80105834, func_80800164_cheggproximity,
    0, 0, 1.0f, 0, 0, {{0, 4}}, _suegg_entrypoint_2, func_80108ED0, 0x4C, 0xAC, _suegg_entrypoint_5,
    func_80107C2C, {{-32768, 16}}, func_808000A8_cheggproximity, NULL};
s16 D_80800D28_cheggproximity[12] = {19, 1630, 22, 14000, 1, 300, 2000, 0, 0, 0, 0, 0};

ActorData* cheggproximity_entrypoint_0()
{
    return &D_80800CE0_cheggproximity;
}
Actor *cheggproximity_entrypoint_1(f32 *param_0, f32 *param_1, f32 *velocity, s32 param_3)
{
    Actor *egg;
    _sueggmove_entrypoint_10_raw(param_0, param_1);
    egg = _suegg_entrypoint_11(0x160, param_1, param_3);
    egg->scale = 0.25f;
    egg->rotation[1] = func_80013B7C(velocity[0], velocity[2]);
    _sueggmove_entrypoint_5(egg, 0);
    _sueggmove_entrypoint_6(egg, 0.0f, -22000.0f);
    _sueggmove_entrypoint_7(egg, velocity);
    _suegg_entrypoint_1(egg, 30.0f);
    return egg;
}

// Message handler: 0x4F removes, 0x40 explodes, 0x45/0x78 set the flag.
s32 func_808000A8_cheggproximity(Actor *actor, s32 msg, s32 param_2)
{
    EggProximityMem *base;
    base = actor_getAdditionalMem(actor, 0);
    switch (msg) {
        case 0x4F:
            actor_mark_delete(actor);
            return 1;
        case 0x45:
        case 0x78:
            ((EggProximityMem2 *) actor_getAdditionalMem(actor, 1))->flag = 1;
            break;
        case 0x40:
            func_80800718_cheggproximity(actor, 6);
            base->triggered = 1;
            break;
        default:
            return 0;
    }
    return 1;
}

// Draw; uses render mode 1 while the alpha is not 0xFF.
void func_80800164_cheggproximity(Actor *actor)
{
    u32 saved_mode = actor->unk79_0;

    if (actor->alpha != 0xFF) {
        actor->unk79_0 = 1;
    }
    _subaddiedraw25d_entrypoint_1(actor);
    actor->unk79_0 = saved_mode;
}

// Emits egg particles on a countdown timer.
void func_808001CC_cheggproximity(actor) Actor *actor;
{
    EggProximityMem *base;
    f32 interval;
    f32 pos[3];
    f32 unk_0[3];

    base = actor_getAdditionalMem(actor, 0);
    base->unk28 -= time_getDelta();
    interval = ml_map_f(base->unk30, 0, 2.0f, 0.0333f, 0.1f);
    _suegg_entrypoint_20(actor, unk_0);
    while (0.0f >= base->unk28) {
        base->unk28 += interval;
        ml_vec3f_copy(pos, actor->position);
        _fxegg_entrypoint_5(actor->position, unk_0, actor->scale);
    }
}

// Deferred explosion: spawns the blast through cheggsplode.
void cheggproximity_entrypoint_2(Unk80132ED0 *param_0)
{
    Actor *egg_ref;
    Actor *egg;
    s32 owner;

    egg = func_80106790(param_0);
    egg_ref = egg;
    owner = ((EggProximityMem *) actor_getAdditionalMem(egg, 0))->owner;
    _cheggsplode_entrypoint_1(&egg_ref, owner,
                              _gcegg_entrypoint_0(param_0->unk24_22));
    _suegg_entrypoint_4(egg_ref, 0);
}

// Update: dispatches on the current state (unk70_10).
void func_80800330_cheggproximity(Actor *actor)
{
    EggProximityMem *base = actor_getAdditionalMem(actor, 0);
    EggProximityMem2 *prox;

    switch (actor->unk70_10) {
        case 1:
            if (!_suegg_entrypoint_8(actor))
                func_8080048C_cheggproximity(actor, base);
            break;
        case 2:
            if (!_suegg_entrypoint_8(actor))
                func_80800510_cheggproximity(actor, base);
            break;
        case 3:
            func_80800588_cheggproximity(actor, base);
            break;
        case 4:
            func_808005EC_cheggproximity(actor, base);
            break;
        case 5:
            func_80800650_cheggproximity(actor, base);
            break;
        case 6:
            func_808006A4_cheggproximity(actor, base);
            break;
    }
    if (base->triggered && !base->unk39_6) {
        prox = actor_getAdditionalMem(actor, 1);
        if (prox->unkA8)
            event_sendToActorsOfType(0x2C4, 0x74, actor->unk0);
        if (actor->unk70_10 == 6)
            _chbaddiesetup_entrypoint_1(_cheggproximity_entrypoint_2, actor->unk0);
        else
            actor_mark_delete(actor);
    }
}

int func_8080048C_cheggproximity(actor, base)
Actor *actor;
EggProximityMem *base;
{
    if (ml_vec3f_is_zero(EGGPROXIMITY_DATA(actor)->velocity) != 0) {
        func_80800718_cheggproximity(actor, 3);
        return;
    }
    func_808001CC_cheggproximity(actor);
    _suegg_entrypoint_16(actor);
    if (base->unk30 > 0.19999695f) {
        func_80800718_cheggproximity(actor, 2);
    }
}

void func_80800510_cheggproximity(Actor *actor, EggProximityMem *base)
{
    if (ml_vec3f_is_zero(EGGPROXIMITY_DATA(actor)->velocity) != 0) {
        func_80800718_cheggproximity(actor, 3);
        return;
    }
    func_808001CC_cheggproximity(actor);
    _suegg_entrypoint_16(actor);
    if (_suegg_entrypoint_14(actor) != 0) {
        base->triggered = 1;
    }
}

void func_80800588_cheggproximity(Actor *actor, EggProximityMem *base)
{
    if (((EggProximityMem2 *) actor_getAdditionalMem(actor, 1))->flag == 0) {
        func_80800874_cheggproximity(actor);
        if (!func_80800BF4_cheggproximity(actor) &&
            timer_reachedZero(&base->unk30)) {
            func_80800718_cheggproximity(actor, 4);
        }
    }
}

void func_808005EC_cheggproximity(Actor *actor, EggProximityMem *base)
{
    if (((EggProximityMem2 *) actor_getAdditionalMem(actor, 1))->flag == 0) {
        func_80800874_cheggproximity(actor);
        if (!func_80800BF4_cheggproximity(actor) &&
            timer_reachedZero(&base->unk30)) {
            func_80800718_cheggproximity(actor, 5);
        }
    }
}

// Fades the actor out (alpha -8 per frame), then enters state 6.
void func_80800650_cheggproximity(actor, param_1) Actor *actor;
u8 param_1;
{
    // Matching: the temporaries are needed for the match.
    Actor *actor_alias;
    Actor *bytes;
    actor_alias = actor;
    func_80800874_cheggproximity();
    func_80800AFC_cheggproximity(actor_alias);
    bytes = actor;
    if ((s32) bytes->alpha < 0x79) {
        func_80800718_cheggproximity(actor_alias, 6);
        return;
    }
    actor_alias->alpha = (u8) (bytes->alpha - 8);
}

void func_808006A4_cheggproximity(Actor *actor, EggProximityMem *base)
{
    EggProximityMem2 *prox;
    s32 player;

    prox = actor_getAdditionalMem(actor, 1);
    player = prox->best;
    func_80800874_cheggproximity(actor);
    func_80800AFC_cheggproximity(actor);
    if (prox->state[player] == 1) {
        base->triggered = 1;
    }
}

// Enters a new state and runs its setup.
void func_80800718_cheggproximity(actor, new_state) Actor *actor;
s32 new_state;
{
    EggProximityMem *base = actor_getAdditionalMem(actor, 0);
    EggProximityMem2 *prox = actor_getAdditionalMem(actor, 1);
    s32 i;

    func_80101FDC(actor, new_state);
    switch (new_state) {
        case 1:
            prox->unkA8 =0;
            break;
        case 2:
            _sueggmove_entrypoint_6(actor, -3000.0f, -22000.0f);
            break;
        case 3:
            actor_enableCollision(actor);
            prox->unkA8 =1;
            _suegg_entrypoint_23(actor);
            base->unk30 = 1.0f;
            event_sendToActorsOfType(0x2C4, 0x73, actor->unk0);
            break;
        case 4:
            base->unk30 = 3.5f;
            break;
        case 5:
            for (i = 0; i < 8; i++) {
                prox->prev[i] = -1;
                prox->state[i] = -1;
            }
            func_8010D930(4, actor->unk70_0, actor->position,
                          &D_80800D28_cheggproximity);
        case 6:
            break;
    }
}

// Updates each player's proximity zone (-1 out of range, 0..2 by distance) and picks the closest.
void func_80800874_cheggproximity(actor) Actor *actor;
{
    EggProximityMem *base;
    EggProximityMem2 *prox;
    s32 best;
    s32 i;
    s32 state;
    f32 player_pos[3];
    f32 dist;
    f32 dy;

    base = actor_getAdditionalMem(actor, 0);
    prox = actor_getAdditionalMem(actor, 1);
    best = -1;
    for (i = 0; i < character_getMaxCharacters(); i++) {
        state = -1;
        if ((actor->unk70_10 != 3 || i != base->owner) && prox->flag == 0) {
            if (func_800F6438(i) && !func_800F6CC8(i)) {
                character_getCoords(i, player_pos);
                dist = func_800EFC7C(player_pos, actor->position);
                dy = player_pos[1] - actor->position[1];
                prox->dist[i] = dist;
                prox->dy[i] = dy;
                if (!(160000.0f < dist)) {
                    if (90000.0f < dist) {
                        state = 0;
                    } else {
                        state = (3600.0f < dist) ? 1 : 2;
                    }
                }
                switch (state) {
                    case 2:
                        if (-dy < 175.0f && dy < 100.0f) {
                            break;
                        }
                        state = 1;
                    case 1:
                        if (-dy < 300.0f && dy < 300.0f) {
                            break;
                        }
                        state = 0;
                    case 0:
                        if (-dy < 400.0f && dy < 400.0f) {
                            break;
                        }
                        state = -1;
                }
                if (state != -1) {
                    if (best < 0) {
                        best = i;
                    } else if (prox->dist[i] < prox->dist[best]) {
                        best = i;
                    }
                }
            }
            prox->prev[i] = prox->state[i];
            prox->state[i] = state;
        }
    }
    prox->best = best;
}

// Rumbles in-range players, on entry and then periodically.
void func_80800AFC_cheggproximity(actor) Actor *actor;
{
    EggProximityMem2 *prox;
    s32 i;

    prox = actor_getAdditionalMem(actor, 1);
    if (prox->flag == 0) {
        for (i = 0; i < character_getMaxCharacters(); i++) {
            if (prox->state[i] != -1) {
                if (prox->prev[i] == -1) {
                    prox->rumble_timer[i] = 1.0f;
                    _bamotor_entrypoint_0(character_getPlayerState(i), 1.0f, 0.25f);
                } else if (timer_reachedZero(&prox->rumble_timer[i])) {
                    prox->rumble_timer[i] = 1.0f;
                    _bamotor_entrypoint_0(character_getPlayerState(i), 1.0f, 0.25f);
                }
            }
        }
    }
}

s32 func_80800BF4_cheggproximity(actor)
Actor *actor;
{
    EggProximityMem2 *prox;
    s32 player;

    prox = actor_getAdditionalMem(actor, 1);
    player = prox->best;
    if (player >= 0 && prox->state[player] == 2) {
        if (((EggProximityMem2 *) actor_getAdditionalMem(actor, 1))->unkA8) {
            event_sendToActorsOfType_raw(0x2C4, 0x74, actor->unk0, player);
        }
        func_800F7664(player, 0x45, 1);
        _sueggmisc_entrypoint_2(actor->position, 6);
        actor_mark_delete(actor);
        return 1;
    }
    return 0;
}
