#include "common.h"

#include "ba/playerstate.h"
#include "ba/deathmatch.h"
#include "ba/invisible.h"
#include "core1/init.h"
#include "ba/model.h"
#include "core2/health.h"
#include "ba/stepfx.h"
#include "ba/camera.h"
#include "core2/fx/weather_snow.h"
#include "core2/vtx/gclights.h"
#include "core2/time.h"
#include "core2/map/gsworld.h"
#include "core2/actor_cubepropsystem.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "ba/playerapi.h"
#include "core2/character.h"
#include "core2/musicplayer.h"
#include "core2/theme.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actorlist.h"
#include "core2/actorspawn.h"
#include "core2/actorlayer.h"
#include "fx/dialog.h"
#include "gc/cubesearch.h"
#include "gc/frontend.h"
#include "gc/statusDll.h"
#include "su/baddiedialog.h"
#include "su/deathmatch.h"
#include "su/egg.h"
#include "sc/radar.h"
#include "su/multiscore.h"

typedef struct {
    s32 local_0;
    u8 pad_0[0x10];
    u8 local_1[1];
} FpsGamePlayers;
extern s32 func_80016BBC(s32, u16);
extern void _sumultiscore_entrypoint_11(MultiScoreBoard *, s32, s32, f32);
typedef struct {
    /* 0x0 */ Unk80132ED0 *egg;
    /* 0x4 */ u32 time;
} FpsEgg;
typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ FpsEgg eggs[10];
} FpsEggList;
typedef struct {
    /* 0x0 */ s32 state;
    /* 0x4 */ f32 timer;
} FpsPlayerSlot;
extern u32 _bsfirstp_entrypoint_3(s32, s32, s32);
typedef struct {
    /* 0x000 */ s32 count;
    /* 0x004 */ s32 unk4;
    /* 0x008 */ s32 unk8;
    /* 0x00C */ f32 unkC;
    /* 0x010 */ f32 unk10;
    /* 0x014 */ MultiScoreBoard score;
    /* 0x530 */ FpsPlayerSlot slot[4];
    /* 0x550 */ s32 state;
    /* 0x554 */ f32 timer;
    /* 0x558 */ u8 unk558;
    /* 0x559 */ u8 unk559;
    /* 0x55A */ u8 unk55A;
    /* 0x55B */ u8 unk55B;
    /* 0x55C */ f32 unk55C;
    /* 0x560 */ f32 unk560;
    /* 0x564 */ f32 unk564;
    /* 0x568 */ FpsEggList unk568[4];
} FpsgameMem;
extern void _sumultiscore_entrypoint_9(MultiScoreBoard *, s32, s32, u32);
extern void _sumultiscore_entrypoint_10(MultiScoreBoard *, s32);
extern void _bainvisible_entrypoint_8(PlayerState *, s32, f32, f32);
void func_808015EC_chfpsgame(Actor *actor);
void func_80801758_chfpsgame(Actor *actor);
// Draws the round clock as "%d:%02d".
void func_80801B30_chfpsgame(Actor *actor, GraphicsBuffers *dl);
// Removes the oldest placed egg of `player`.
void func_80801F34_chfpsgame(Actor *actor, s32 player);
// Switches the end-of-round state machine to `state`.
void func_80800CF8_chfpsgame(Actor *actor, s32 state);
void func_80800FF4_chfpsgame(Actor *actor);
void func_808013DC_chfpsgame(Actor *actor, s32 player, s32 state);
// Sets up the round clock from the time limit.
void func_80801814_chfpsgame(Actor *actor);
void func_808018E0_chfpsgame(Actor *actor);
void func_80801DF0_chfpsgame(Actor *actor, s32 player, Unk80132ED0 *egg_id);
void func_808003D0_chfpsgame(Actor *param_0, s32 param_1);
void func_808004E0_chfpsgame(Actor *param_0);
void func_808005B0_chfpsgame(Actor *param_0);
void func_808006A8_chfpsgame(Actor *param_0);
// Game type 5: sets the "it" timer (6/4/2 s by player count) and the scores.
void func_8080075C_chfpsgame(Actor *param_0);
// Adds a kill score (-1 for a teammate); in team games every team member scores.
void func_80800BCC_chfpsgame(Actor *param_0, s32 param_1, s32 param_2);
int func_8080121C_chfpsgame(Actor *param_0);
s32 func_808012CC_chfpsgame(Actor *param_0);
void func_8080135C_chfpsgame(Actor *param_0);
void func_808018B0_chfpsgame(Actor *param_0);
void func_80801A8C_chfpsgame(Actor *param_0, f32 param_1);
s32 func_80801ADC_chfpsgame(Actor *actor);
void func_80801C5C_chfpsgame(Actor *param_0);
// Removes all placed eggs of every player.
void func_80801C9C_chfpsgame(Actor *param_0);
// Registers a placed egg for `player` (max 10), dropping the oldest if full.
void func_80801D40_chfpsgame(Actor *param_0, s32 param_1, Unk80132ED0 *param_2);
// Unregisters egg `egg_id` of `player`.
void func_80802020_chfpsgame(Actor *param_0, s32 param_1, Unk80132ED0 *param_2);

void func_8080000C_chfpsgame(Actor *actor, s32 bit, s32 set);
int func_80800074_chfpsgame(Actor *actor, s32 bit);
int func_808000BC_chfpsgame(u32 mask);
void func_80800138_chfpsgame(s32 value);
void func_8080019C_chfpsgame(Actor **actor_slot);
void func_808002FC_chfpsgame(Actor *actor);
void func_808008D4_chfpsgame(Actor *actor);
s32 func_80800914_chfpsgame(Actor *actor, s32 event, s32 data);
void func_80801780_chfpsgame(Actor *actor, GraphicsBuffers *player);
void func_8080090C_chfpsgame(Actor *arg0);

ActorData D_808021A0_chfpsgame = {MARKER_158_GENERIC, PROP_2C4_FPS_GAME, 0xFFFF, 1, NULL, func_808008D4_chfpsgame, func_80105834, func_80801780_chfpsgame,
    0, 0, 0.0f, 0, 0, {{2112, 1024}}, func_8080090C_chfpsgame, NULL, 0x6B8, 0, func_808002FC_chfpsgame,
    actor_new, {{-32768, -31742}}, func_80800914_chfpsgame, NULL};

ActorData* chfpsgame_entrypoint_0(void)
{
    return &D_808021A0_chfpsgame;
}
// Sets or clears bit `bit` in the controller flags.
void func_8080000C_chfpsgame(Actor *actor, s32 bit, s32 set)
{
    FpsgameMem *ctrl;
    ctrl = actor_getAdditionalMem(actor, 0);
    if (set != 0) {
        ctrl->unk4 |= 1 << bit;
    } else {
        ctrl->unk4 &= ~(1 << bit);
    }
}

int func_80800074_chfpsgame(Actor *actor, s32 bit)
{
    FpsgameMem *ctrl;
    s32 result;
    ctrl = actor_getAdditionalMem(actor, 0);
    if (ctrl->unk4 & 1 << bit) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

int func_808000BC_chfpsgame(u32 mask)
{
    s32 i;
    s32 result;
    result = 0;
    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
        result |= func_80016BBC(i, (u16) mask);
    }
    return result ? 1 : 0;
}

// Applies `value` to every player that passes the check.
void func_80800138_chfpsgame(s32 value)
{
    s32 i;
    for (i = 0; i < character_getMaxCharacters(); i++) {
        if (character_existsAtIndex(i)) {
            func_800F7F98(i, value);
        }
    }
}

// Spawns actors from the map cubes depending on the first-person state.
void func_8080019C_chfpsgame(Actor **actor_slot)
{
    Unk80132ED0 *saved_id;
    Actor *actor;
    Prop *cubes[28];
    s32 cube_count;
    s32 unk_0;
    s32 unk_1;
    Actor *spawned;
    s32 i;
    s32 spawn_id;

    actor = *actor_slot;
    saved_id = actor->unk0;
    cube_count = _gccubesearch_entrypoint_9(PROP_2BA_FIRST_PERSON_SPAWN_POINT, cubes, 28);
    unk_0 = map_getCurrent();
    unk_1 = _gcstatusDll_entrypoint_19();
    for (i = 0; i < cube_count; i++) {
        switch (_bsfirstp_entrypoint_3(unk_0, unk_1, cubes[i]->unk6_7 - 0x32)) {
            case 0:
                spawn_id = 0;
                break;
            case 1:
                spawn_id = PROP_1C8_NEST_NORMAL_EGGS;
                break;
            case 2:
                spawn_id = PROP_1C9_NEST_FIRE_EGGS;
                break;
            case 3:
                spawn_id = PROP_1CA_NEST_ICE_EGGS;
                break;
            case 4:
                spawn_id = PROP_1CB_NEST_GRENADE_EGGS;
                break;
            case 5:
                spawn_id = PROP_1CC_NEST_CLOCKWORK_EGGS;
                break;
            case 6:
                spawn_id = PROP_2B8_NEST_PROXIMITY_EGGS;
                break;
            case 7:
                spawn_id = PROP_1CD_NEST_GOLDEN_EGGS;
        }
        if (spawn_id != 0) {
            spawned = func_801085CC(spawn_id, cubes[i]->position, cubes[i]->FlagOrRotation);
            spawned->unk74_7 = 0x33;
            actor = actorList_getFromMarker(saved_id);
        }
    }
    *actor_slot = actor;
}

// Sets up scores and players for the current game type.
void func_808002FC_chfpsgame(Actor *actor)
{
    FpsgameMem *ctrl;
    s32 game_type;

    ctrl = actor_getAdditionalMem(actor, 0);
    game_type = _gcstatusDll_entrypoint_14();
    ctrl->unk4 = 0;
    func_80800CF8_chfpsgame(actor, 0);
    func_80801C5C_chfpsgame(actor);
    ctrl->count = _gcstatusDll_entrypoint_11();
    switch (game_type) {
        case 1:
        case 4:
            func_808003D0_chfpsgame(actor, game_type);
            break;
        case 3:
            func_808004E0_chfpsgame(actor);
            break;
        case 2:
            func_808005B0_chfpsgame(actor);
            break;
        case 6:
            func_808006A8_chfpsgame(actor);
            break;
        case 5:
            func_8080075C_chfpsgame(actor);
            break;
    }
}

void func_808003D0_chfpsgame(Actor *actor, s32 game_type)
{
    FpsgameMem *ctrl;
    s32 unk_0;
    s32 i;
    PlayerState *player;
    s32 unk_1;
    MultiScoreBoard *scores;

    ctrl = actor_getAdditionalMem(actor, 0);
    scores = &ctrl->score;
    unk_0 = _gcstatusDll_entrypoint_19();
    for (i = 0; i < ctrl->count; i++) {
        player = character_getPlayerState(i);
        unk_1 = _gcstatusDll_entrypoint_13(i);
        _bsfirstp_entrypoint_4(player, unk_0);
        _bsfirstp_entrypoint_5(player, 1, unk_1);
    }
    _sumultiscore_entrypoint_3(scores);
    _sumultiscore_entrypoint_4(scores, 1, 0, 1);
    _sumultiscore_entrypoint_4(scores, 2, 1, 1);
    _sumultiscore_entrypoint_4(scores, 3, 2, 1);
    _sumultiscore_entrypoint_4(scores, 4, 3, 0);
}

void func_808004E0_chfpsgame(Actor *actor)
{
    s32 i;
    MultiScoreBoard *scores;
    s32 unk_0;
    PlayerState *player;
    FpsgameMem *ctrl;

    ctrl = actor_getAdditionalMem(actor, 0);
    scores = &ctrl->score;
    for (i = 0; i < ctrl->count; i++) {
        player = character_getPlayerState(i);
        unk_0 = _gcstatusDll_entrypoint_13(i);
        _bsfirstp_entrypoint_4(player, 0);
        _bsfirstp_entrypoint_5(player, 3, unk_0);
    }
    _sumultiscore_entrypoint_3(scores);
    _sumultiscore_entrypoint_4(scores, 2, 0, 1);
    _sumultiscore_entrypoint_4(scores, 3, 2, 1);
}

void func_808005B0_chfpsgame(Actor *actor)
{
    FpsgameMem *ctrl;
    MultiScoreBoard *scores;
    s32 unk_0;
    s32 i;
    PlayerState *player;
    s32 unk_1;

    ctrl = actor_getAdditionalMem(actor, 0);
    scores = &ctrl->score;
    unk_0 = _gcstatusDll_entrypoint_19();
    for (i = 0; i < ctrl->count; i++) {
        player = character_getPlayerState(i);
        unk_1 = _gcstatusDll_entrypoint_13(i);
        _bsfirstp_entrypoint_4(player, unk_0);
        _bsfirstp_entrypoint_5(player, 2, unk_1);
    }
    _sumultiscore_entrypoint_3(scores);
    _sumultiscore_entrypoint_4(scores, 2, 0, 1);
    _sumultiscore_entrypoint_4(scores, 3, 2, 1);
    _sumultiscore_entrypoint_4(scores, 4, 3, 0);
}

void func_808006A8_chfpsgame(Actor *actor)
{
    s32 i;
    MultiScoreBoard *scores;
    PlayerState *player;
    FpsgameMem *ctrl;

    ctrl = actor_getAdditionalMem(actor, 0);
    scores = &ctrl->score;
    for (i = 0; i < ctrl->count; i++) {
        player = character_getPlayerState(i);
        func_800A18C8(player, 1);
        player_setCurrentHealth(player, 1);
        _badeathmatch_entrypoint_11(player, 1, 1);
    }
    _sumultiscore_entrypoint_3(scores);
    _sumultiscore_entrypoint_4(scores, 2, 0, 1);
}

void func_8080075C_chfpsgame(Actor *actor)
{
    FpsgameMem *ctrl;
    MultiScoreBoard *scores;
    s32 it_player;
    s32 i;
    PlayerState *player;
    ctrl = actor_getAdditionalMem(actor, 0);
    scores = &ctrl->score;
    it_player = _gcstatusDll_entrypoint_15();
    switch (ctrl->count) {
        case 2:
            ctrl->unk10 = 6.0f;
            break;
        case 3:
            ctrl->unk10 = 4.0f;
            break;
        case 4:
            ctrl->unk10 = 2.0f;
            break;
    }
    ctrl->unkC = ctrl->unk10;
    _sumultiscore_entrypoint_3(scores);
    _sumultiscore_entrypoint_4(scores, 2, 0, 1);
    _sumultiscore_entrypoint_4(scores, 3, 2, 1);
    for (i = 0; i < ctrl->count; i++) {
        player = character_getPlayerState(i);
        if (i == it_player) {
            _badeathmatch_entrypoint_10(player, 3, 0x19, 0x19);
            _badeathmatch_entrypoint_7(player, 3);
        } else {
            _badeathmatch_entrypoint_10(player, 1, 1, -1);
            scores->players[i].cards[2].value = 0;
        }
    }
}

void func_808008D4_chfpsgame(Actor *actor)
{
    func_808015EC_chfpsgame(actor);
    func_80800FF4_chfpsgame(actor);
    func_80801758_chfpsgame(actor);
    func_808018E0_chfpsgame(actor);
}

void func_8080090C_chfpsgame(Actor *arg0) 
{
}
s32 func_80800914_chfpsgame(Actor *actor, s32 event, s32 data)
{
    FpsgameMem *ctrl;
    s32 scorer;
    s32 other;
    s32 unk_0;
    s32 unk_1;
    Unk80132ED0 *egg_id;
    s32 pad;
    Unk80132ED0 *egg_id_2;

    ctrl = actor_getAdditionalMem(actor, 0);
    switch (event) {
        case EVENT_49_MAP_LOADED:
            func_8080019C_chfpsgame(&actor);
            return 1;
        case EVENT_70_MULTIPLAYER_KILL:
            scorer = data & 0xF;
            other = data >> 4;
            switch (_gcstatusDll_entrypoint_14()) {
                case 5:
                    if (_gcstatusDll_entrypoint_15() == other) {
                        func_800FC660(0x19);
                        func_80800BCC_chfpsgame(actor, scorer, other);
                        ctrl->unkC = ctrl->unk10;
                    } else {
                        ctrl->unk8++;
                    }
                    break;
                case 3:
                    func_800FC660(0x19);
                    func_80800BCC_chfpsgame(actor, scorer, other);
                    return 1;
                case 6:
                    func_80800BCC_chfpsgame(actor, scorer, other);
                    if (character_getTransform(other) == TRANSFORM_C_SUB) {
                        ctrl->unk8++;
                    }
                    break;
                default:
                    func_80800BCC_chfpsgame(actor, scorer, other);
                    ctrl->unk8++;
            }
            break;
        case EVENT_71_MULTIPLAYER_RESPAWN:
            if (_gcstatusDll_entrypoint_14() == 6) {
                func_800F7C0C(data, 0x83, 4.0f);
            } else {
                func_808013DC_chfpsgame(actor, data, 1);
            }
            ctrl->unk8--;
            break;
        case EVENT_72_MULTIPLAYER_AMMO_GAINED:
            _sumultiscore_entrypoint_5(&ctrl->score, data & 0xF, 3,
                                       (data >> 4) & 0xF);
            return 1;
        case EVENT_73_PROXIMITY_EGG_PLACED:
            egg_id = (Unk80132ED0 *) data;
            unk_0 = _suegg_entrypoint_7(egg_id);
            func_80801D40_chfpsgame(actor, unk_0, egg_id);
            return 1;
        case EVENT_74_PROXIMITY_EGG_REMOVED:
            egg_id_2 = (Unk80132ED0 *) data;
            unk_1 = _suegg_entrypoint_7(egg_id_2);
            func_80802020_chfpsgame(actor, unk_1, egg_id_2);
            return 1;
        case EVENT_75_MULTIPLAYER_CLOCKWORK_KAZOOIE_TIME:
            _sumultiscore_entrypoint_9(&ctrl->score, data & 0xFFFF, 4,
                                       (data >> 16) & 0xFFFF);
            return 1;
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            if (((s16 *) &data)[0] == ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN) {
                func_80800CF8_chfpsgame(actor, 2);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

// __chfpsgame_scoreKill?
void func_80800BCC_chfpsgame(Actor *actor, s32 scorer, s32 other)
{
    FpsgameMem *ctrl;
    s32 team;
    s32 delta;
    s32 i;

    ctrl = actor_getAdditionalMem(actor, 0);
    team = _gcstatusDll_entrypoint_16(scorer);
    delta = 1;
    if (other >= 0 && _gcstatusDll_entrypoint_16(other) == team) {
        delta = -1;
    }
    if (team < 4) {
        _sumultiscore_entrypoint_7(&ctrl->score, scorer, 2, delta);
        _sumultiscore_entrypoint_11(&ctrl->score, scorer, 2, 0.75f);
    } else {
        for (i = 0; i < ctrl->count; i++) {
            if (_gcstatusDll_entrypoint_16(i) == team) {
                _sumultiscore_entrypoint_7(&ctrl->score, i, 2, delta);
                _sumultiscore_entrypoint_11(&ctrl->score, i, 2, 0.75f);
            }
        }
    }
}

void func_80800CF8_chfpsgame(Actor *actor, s32 state)
{
    FpsgameMem *ctrl;
    s32 j;
    s32 i;
    s32 k;
    s32 value;
    s32 best;

    ctrl = actor_getAdditionalMem(actor, 0);
    switch (state) {
        case 0:
            func_80800138_chfpsgame(1);
            break;
        case 1:
            func_8080000C_chfpsgame(actor, 0, 0);
            break;
        case 2:
            func_80800138_chfpsgame(0);
            func_8010A828(actor, 0x18);
            func_80801814_chfpsgame(actor);
            value = character_getTransform(character_getActiveIndex());
            if (value == 6 || value == 0xC) {
                func_800FDC28(0xC);
            }
            break;
        case 3:
            ctrl->timer = 2.0f;
            func_8080000C_chfpsgame(actor, 0, 1);
            break;
        case 4:
            func_80800138_chfpsgame(1);
            func_8080000C_chfpsgame(actor, 0, 1);
            func_808018B0_chfpsgame(actor);
            func_80801C9C_chfpsgame(actor);
            event_sendToAllActors(EVENT_78_MULTIPLAYER_GAME_OVER, 0);
            break;
        case 5:
            for (j = 0; j < ctrl->count; j++) {
                func_808013DC_chfpsgame(actor, j, 4);
            }
            comusic_playTrack(0x16);
            value = character_getTransform(character_getActiveIndex());
            if (value == 6 || value == 0xC) {
                func_800FDC28(0);
            }
            break;
        case 6:
            best = _sumultiscore_entrypoint_8(&ctrl->score, 0, 2);
// Matching: empty block steers IDO's register allocation.
            if (1) {
            }
            ctrl->timer = 5.0f;
            _sumultiscore_entrypoint_4(&ctrl->score, 5, 5, 2);
            for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
                value = _sumultiscore_entrypoint_8(&ctrl->score, i, 2);
                _sumultiscore_entrypoint_9(&ctrl->score, i, 5, value);
                if (value != best && best < value) {
                    best = value;
                }
            }
            for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
                if (_sumultiscore_entrypoint_8(&ctrl->score, i, 2) == best) {
                    _sumultiscore_entrypoint_10(&ctrl->score, i);
                }
            }
            break;
        case 7:
            for (k = 0; k < _gcstatusDll_entrypoint_11(); k++) {
                func_800AA20C(k, _sumultiscore_entrypoint_8(&ctrl->score, k, 2));
            }
            _gcfrontend_entrypoint_10();
    }
    ctrl->state = state;
}

void func_80800FF4_chfpsgame(Actor *actor)
{
    FpsgameMem *ctrl;
    PlayerState *player;
    s32 i;
    s32 all_done;
    ctrl = actor_getAdditionalMem(actor, 0);
    switch (ctrl->state) {
        case 0:
            if (func_800C954C() == 0) {
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN, 0x22, 0, ZOOMBOX_SPRITE_6F_JAMJARS);
                func_80800CF8_chfpsgame(actor, 1);
            }

        default:
            return;

        case 2:
            func_8080135C_chfpsgame(actor);
            if (func_8080121C_chfpsgame(actor) != 0) {
                func_80800CF8_chfpsgame(actor, 4);
                return;
            }
            if (func_808012CC_chfpsgame(actor) != 0) {
                func_80800CF8_chfpsgame(actor, 3);
            }
            break;

        case 3:
            func_8080135C_chfpsgame(actor);
            if (ml_timer_update(&ctrl->timer, time_getDelta()) != 0) {
                func_80800CF8_chfpsgame(actor, 4);
                return;
            }
            if (func_8080121C_chfpsgame(actor) != 0) {
                func_80800CF8_chfpsgame(actor, 4);
            }
            break;

        case 4:
            if (ctrl->unk8 == 0) {
                func_80800CF8_chfpsgame(actor, 5);
            }
            break;

        case 5:
            all_done = TRUE;
            for (i = 0; i < ctrl->count; i++) {
                player = character_getPlayerState(i);
                if (func_800C96CC(func_800A4C68(player)) == 0) {
                    all_done = FALSE;
                    break;
                }
            }
            if (all_done) {
                func_80800CF8_chfpsgame(actor, 6);
            }

        case 6:
            if (ml_timer_update(&ctrl->timer, time_getDelta()) != 0) {
                func_80800CF8_chfpsgame(actor, 7);
                return;
            }
            if ((ctrl->timer < 4.5f) &&
                (func_808000BC_chfpsgame(0xD000) != 0)) {
                func_80800CF8_chfpsgame(actor, 7);
            }
    }
}

int func_8080121C_chfpsgame(Actor *actor)
{
    FpsgameMem *ctrl;
    s32 score_limit;
    s32 i;
    MultiScoreBoard *scores;
    ctrl = actor_getAdditionalMem(actor, 0);
    score_limit = _gcstatusDll_entrypoint_18();
    if (func_80801ADC_chfpsgame(actor) != 0) {
        return 1;
    }
    if (score_limit != 0) {
        scores = &ctrl->score;
        for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
            if (_sumultiscore_entrypoint_8(scores, i, 2) == score_limit) {
                return 1;
            }
        }
    }
    return 0;
}

s32 func_808012CC_chfpsgame(Actor *actor)
{
    s32 i;
    s32 count;
    if (_gcstatusDll_entrypoint_14() == 3) {
        count = 0;
        for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
            count += _badeathmatch_entrypoint_9(character_getPlayerState(i), 1);
        }
        return count ? 0 : 1;
    }
    return 0;
}

void func_8080135C_chfpsgame(Actor *actor)
{
    FpsgameMem *ctrl;
    ctrl = actor_getAdditionalMem(actor, 0);
    if ((_gcstatusDll_entrypoint_14() == 5) &&
        (ml_timer_update(&ctrl->unkC, time_getDelta()) != 0)) {
        func_800FC660(0xE);
        ctrl->unkC = ctrl->unk10;
        func_80800BCC_chfpsgame(actor, _gcstatusDll_entrypoint_15(), -1);
    }
}

void func_808013DC_chfpsgame(Actor *actor, s32 player, s32 state)
{
    FpsgameMem *ctrl;
    s32 prev_state;
    f32 spawn_a[3];
    f32 spawn_b[3];
    PlayerState *player_state;

    ctrl = actor_getAdditionalMem(actor, 0);
    player_state = character_getPlayerState(player);
    switch (state) {
        case 1:
            func_800C968C(func_800A4C68(player_state), 0x13);
            _bainvisible_entrypoint_8(player_state, 1, 0.0f, 1.0f);
            _bainvisible_entrypoint_8(player_state, 2, 1.0f, 0.01f);
            break;
        case 2:
            func_800A38F0(player_state, 0, 0);
            func_800F44DC(player_state, 0);
            func_80093370(player_state, 0);
            ctrl->slot[player].timer = 5.0f;
            break;
        case 3:
            func_800C968C(func_800A4C68(player_state), 0x12);
            if (_sudeathmatch_entrypoint_0(player, spawn_a, spawn_b)) {
                character_setRotation(player, spawn_b);
                func_800F8294(player, spawn_a);
            }
            player_setCurrentHealth(player_state, player_getMaxHealth(player_state));
            func_800A38F0(player_state, 1, 1);
            _bainvisible_entrypoint_3(player_state);
            func_80093370(player_state, 1);
            func_8009337C(player_state, 1);
            func_800F44DC(player_state, 1);
            func_800F7C0C(player, 0x83, 0.0f);
            func_800F7F98(player, 1);
            break;
        case 0:
            func_800F7F98(player, 0);
            break;
        case 4:
            prev_state = ctrl->slot[player].state;
            if (prev_state == 0 || prev_state == 3) {
                func_800C968C(func_800A4C68(player_state), 0x13);
            }
    }
    ctrl->slot[player].state = state;
}

void func_808015EC_chfpsgame(Actor *actor)
{
    FpsgameMem *ctrl;
    s32 i;
    PlayerState *player_state;
    FpsPlayerSlot *slot;

    ctrl = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
// Matching: empty block steers IDO's register allocation.
        if (1) {
        }
        player_state = character_getPlayerState(i);
        slot = ctrl->slot + i;
        switch (slot->state) {
            case 1:
                if (func_800C96CC(func_800A4C68(player_state)))
                    func_808013DC_chfpsgame(actor, i, 2);
                break;
            case 2:
                if (!func_80800074_chfpsgame(actor, 0)) {
                    if (ml_timer_update(&slot->timer, time_getDelta()) ||
                        func_80016BBC(character_getControllerIndex(i), 0xD000)) {
                        func_808013DC_chfpsgame(actor, i, 3);
                    }
                }
                break;
            case 3:
                if (func_800C9714(func_800A4C68(player_state)))
                    func_808013DC_chfpsgame(actor, i, 0);
        }
    }
}

void func_80801758_chfpsgame(Actor *actor)
{
    _sumultiscore_entrypoint_6(&((FpsgameMem *) actor_getAdditionalMem(actor, 0))->score);
}

void func_80801780_chfpsgame(Actor *actor, GraphicsBuffers *player)
{
    FpsgameMem *ctrl;
    ctrl = actor_getAdditionalMem(actor, 0);
    switch (func_800EB854()) {
        case 3:
            _sumultiscore_entrypoint_12(&ctrl->score, player, 1);
            _scradar_entrypoint_0();
            _scradar_entrypoint_1(&player->gfx);
            return;
        case 4:
            func_80801B30_chfpsgame(actor, player);
            _sumultiscore_entrypoint_12(&ctrl->score, player, 2);
    }
}

void func_80801814_chfpsgame(Actor *actor)
{
    FpsgameMem *hud;
    s32 minutes;

    hud = actor_getAdditionalMem(actor, 0);
    minutes = _gcstatusDll_entrypoint_17();
    if (minutes != 0) {
        hud->unk55A = minutes;
        hud->unk55B = 0;
        hud->unk55C = minutes * 60.0f + 0.99f;
        func_80801A8C_chfpsgame(actor, 10.99f);
    } else {
        hud->unk55C = 0.0f;
        func_80801A8C_chfpsgame(actor, 0);
    }
    hud->unk560 = hud->unk55C;
}

void func_808018B0_chfpsgame(Actor *actor)
{
    FpsgameMem *ctrl;

    ctrl = actor_getAdditionalMem(actor, 0);
    ctrl->unk558 = 0;
    ctrl->unk559 = 0;
    ctrl->unk55C = 0.0f;
}

void func_808018E0_chfpsgame(Actor *actor)
{
    FpsgameMem *ctrl;
    f32 minutes;
    f32 whole_minutes;
    s32 step;
    ctrl = actor_getAdditionalMem(actor, 0);
    if (ctrl->unk55C != 0.0f) {
        ml_timer_update(&ctrl->unk560, time_getDelta());
        minutes = ctrl->unk560 * (1.0f / 60.0f);
        whole_minutes = (s32) minutes;
        ctrl->unk55A = (s32) whole_minutes;
        ctrl->unk55B = (s32) ((minutes - whole_minutes) * 60.0f);
        if (ctrl->unk558) {
            step = (s32) (time_getDelta() * 256.0f);
            if (ml_timer_update(&ctrl->unk564, time_getDelta()))
                func_80801A8C_chfpsgame(actor, 0.0f);
            if (ctrl->unk564 > 1.0f)
                ctrl->unk559 = ml_min_i(ctrl->unk559 + step * 4, 255);
            else if (ctrl->unk564 < 0.5f)
                ctrl->unk559 = ml_max_i(ctrl->unk559 - step * 2, 0);
        } else if (ctrl->unk560 < 10.99f)
            func_80801A8C_chfpsgame(actor, 60.0f);
        else if (!ctrl->unk55B)
            func_80801A8C_chfpsgame(actor, 2.5f);
    }
}

void func_80801A8C_chfpsgame(Actor *actor, f32 duration)
{
    FpsgameMem *ctrl = actor_getAdditionalMem(actor, 0);
    ctrl->unk564 = duration;
    if (duration != 0.0f) {
        ctrl->unk558 = 1;
    } else {
        ctrl->unk558 = 0;
    }
}

s32 func_80801ADC_chfpsgame(Actor *actor)
{
    FpsgameMem *ctrl = actor_getAdditionalMem(actor, 0);
    return (ctrl->unk55C != 0.0f && ctrl->unk560 == 0.0f) ? 1 : 0;
}

void func_80801B30_chfpsgame(Actor *actor, GraphicsBuffers *dl)
{
    char text[8];
    s32 whole;
    FpsgameMem *hud;
    f32 frac;

    hud = actor_getAdditionalMem(actor, 0);

    if (hud->unk558) {
        frac = hud->unk560 * 0.5f;
        whole = (s32) frac;
        frac -= whole;
        _fxdialog_entrypoint_1(0x8F, 0x72);
        _fxdialog_entrypoint_2(0.75f);
        _fxdialog_entrypoint_4(dl, ASSET_B4F_SPRITE_HUD_GRUNTY_TIMER, (s32) (frac * 20.0f), 0.0f, 0.0f,
                               hud->unk559, 0);
        graphics_resetTextParams();
        graphics_setTextAlpha(hud->unk559);
        graphics_setTextFont(3);
        graphics_setTextColors(255, 255, 255);
        func_800B7F14(dl);
        sprintf(text, "%d:%02d", hud->unk55A, hud->unk55B);
        graphics_drawString(dl, 0x99, 0x72, text);
        func_800B811C(dl);
    }
}

void func_80801C5C_chfpsgame(Actor *actor)
{
    FpsgameMem *ctrl = actor_getAdditionalMem(actor, 0);
    ctrl->unk568[1].count = 0;
    ctrl->unk568[1].eggs[0].egg = NULL;
    ctrl->unk568[2].count = 0;
    ctrl->unk568[2].eggs[0].egg = NULL;
    ctrl->unk568[3].count = 0;
    ctrl->unk568[3].eggs[0].egg = NULL;
    ctrl->unk568[0].count = 0;
    ctrl->unk568[0].eggs[0].egg = NULL;
}

void func_80801C9C_chfpsgame(Actor *actor)
{
    FpsgameMem *ctrl;
    s32 i;
    FpsEggList *list;

    ctrl = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < 4; i++) {
        list = &ctrl->unk568[i];

        if (list->count != 0) {
            do {
                event_sendToActorByMarker(list->eggs[--list->count].egg, EVENT_45_MINIGAME_CLEAR, 0);
            } while (list->count != 0);
        }
    }
}

void func_80801D40_chfpsgame(Actor *actor, s32 player, Unk80132ED0 *egg_id)
{
    s32 pad[2];
    FpsEgg *entry;
    FpsEggList *list;

    list = &((FpsgameMem *) actor_getAdditionalMem(actor, 0))->unk568[player];
    func_80801DF0_chfpsgame(actor, player, egg_id);
    if (list->count >= 10)
        func_80801F34_chfpsgame(actor, player);
    entry = &list->eggs[list->count];
    entry->egg = egg_id;
    entry->time = globalTimer_getTime();
    list->count++;
}

void func_80801DF0_chfpsgame(Actor *actor, s32 player, Unk80132ED0 *egg_id)
{
    FpsgameMem *base;
    Actor *new_egg;
    Actor *other_egg;
    s32 found;
    s32 i;
    s32 j;
    FpsEggList *e;

    base = actor_getAdditionalMem(actor, 0);
    new_egg = actorList_getFromMarker(egg_id);
    found = 0;
    for (i = 0; i < base->count; i++) {
        e = &base->unk568[i];
        for (j = 0; j < e->count; j++) {
            other_egg = actorList_getFromMarker(e->eggs[j].egg);

            if (ml_vec3f_distance_sq(new_egg->position, other_egg->position) < 90000.0f) {
                found = 1;
                event_sendToActor(other_egg, EVENT_40_ACTOR_KILLED, 0);
            }
        }
    }
    if (found != 0) {
        event_sendToActor(new_egg, EVENT_40_ACTOR_KILLED, 0);
    }
}

void func_80801F34_chfpsgame(Actor *actor, s32 player)
{
    u32 oldest_time;
    FpsEggList *list;
    s32 pad[2];
    s32 oldest;
    s32 i;

    list = ((FpsgameMem *) actor_getAdditionalMem(actor, 0))->unk568 + player;
    oldest_time = globalTimer_getTime();
    for (i = 0; i < list->count; i++) {
        if (list->eggs[i].time < oldest_time) {
            oldest_time = list->eggs[i].time;
            oldest = i;
        }
    }
    event_sendToActorByMarker(list->eggs[oldest].egg, EVENT_4F_FINISHED, 0);
    list->count--;
    list->eggs[oldest].egg = list->eggs[list->count].egg;
    list->eggs[oldest].time = list->eggs[list->count].time;
}

void func_80802020_chfpsgame(Actor *actor, s32 player, Unk80132ED0 *egg_id)
{
    FpsEggList *list;
    s32 i;

    list = &((FpsgameMem *) actor_getAdditionalMem(actor, 0))->unk568[player];
    list->count--;
    for (i = 0; i < list->count; i++) {
        if (egg_id == list->eggs[i].egg) {
            list->eggs[i].egg = list->eggs[list->count].egg;
            list->eggs[i].time = list->eggs[list->count].time;
            break;
        }
    }
}
