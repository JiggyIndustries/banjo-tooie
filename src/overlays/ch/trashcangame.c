#include "common.h"
#include "core1/trig.h"
#include "core2/collision/dispatch.h"
#include "core2/gc/bound.h"
#include "core2/hudtimer.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/musicplayer.h"
#include "core2/theme.h"
#include "core2/actorlist.h"
#include "core2/rand.h"
#include "gc/statusDll.h"
#include "su/deflect.h"
#include "ca/pod.h"
#include "ch/doormake.h"
#include "ba/model.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particle.h"
#include "core2/map/mapModel.h"
#include "core2/sfx/source.h"
#include "core2/collectable.h"
#include "core2/minigamerecords.h"
#include "core2/huditem.h"
#include "core2/timescore.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actoranim.h"
#include "core2/actormodel.h"
#include "core2/actorspawn.h"
#include "core2/actorplayer.h"
#include "gc/dialogcamera.h"
#include "gc/frontend.h"
#include "su/baddiedialog.h"
#include "su/baddiefind.h"
#include "su/baddiemulti.h"
#include "ch/scorepoints.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ u32 unk4;
    /* 0x08 */ u32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ u32 unk1C;
} TrashcangameData;

#define TRASHCANGAME_DATA(a) ((TrashcangameData *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 unk0[3];
} TrashcangameData2;

#define TRASHCANGAME2_DATA(a) ((TrashcangameData2 *) (a)->actorData)

#define TRASH_IMPACT(volume)                                                                       \
    sfx_playFadeShorthand((((u32) (rand_fBounded(1.05f, 1.15f) * 1023.0f) & 0x7FF) << 21) +                \
                      ((((volume) >> 5) & 0x3FF) << 11) + 0x4C1,                                   \
                  param_0->position, 0x04B000FA)
#define TRASH_RATTLE()                                                                             \
    sfx_playFadeShorthand((((u32) (rand_fBounded(0.95f, 1.05f) * 1023.0f) & 0x7FF) << 21) + 0x157C04,      \
                  param_0->position, 0x04B000FA)
extern void _subaddiemulti_entrypoint_6(f32 *, f32);
// A zone volume (core2/gc/bound.c).
typedef struct {
    /* 0x00 */ f32 pos[3];
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 half_height;
    /* 0x10 */ f32 radius;
    /* 0x14 */ u32 unk14;
} TrashcanVolume;
void func_80800728_chtrashcangame(Actor *actor);
void func_808017F0_chtrashcangame(Actor *actor, s32 dialog_id, s32 param_2);
void func_808003D0_chtrashcangame(Actor *actor, s32 state);
void func_80800BA8_chtrashcangame(Actor *param_0);
void func_8080134C_chtrashcangame(Actor *actor, s32 dialog_id, s32 answer);
s32 func_80801558_chtrashcangame(Actor *actor, s32 dialog_id, s32 answer);
void func_808019EC_chtrashcangame(Actor *actor, s32 mode);
void func_80801EE8_chtrashcangame(Actor *actor, s32 state);
void func_808018E4_chtrashcangame(Actor *actor);
void func_80801740_chtrashcangame(Actor *actor, s32 param_1, s32 param_2);
void func_8080189C_chtrashcangame(Actor *actor);
void func_808016B4_chtrashcangame(Actor *actor, Unk80132ED0 *param_1, s32 param_2, s32 param_3);
extern void _chdoor_update(Actor *);
extern s32 _chdoor_eventHandler(Actor *, s32, s32);

void func_80800180_chtrashcangame(Actor *actor);
s32 func_8080093C_chtrashcangame(Actor *actor, s32 event, s32 value);
void func_80801D54_chtrashcangame(Actor *actor);
void func_80801CF0_chtrashcangame(Actor *param_0);
s32 func_808020D8_chtrashcangame(Actor *actor, s32 event, s32 value);
void func_8080223C_chtrashcangame(Actor *actor);
void func_808021BC_chtrashcangame(Actor *actor);
s32 func_8080292C_chtrashcangame(Actor *actor, s32 event, s32 param_2);
void func_80802C40_chtrashcangame(Actor *actor);
void func_80802CC0_chtrashcangame(Actor *actor);

ActorAnimation D_80802FF0_chtrashcangame[20] = {
    {0.0f, 0, 0},    {7.21f, ASSET_369_ANIM_GUFFO_IDLE, 1}, {7.21f, ASSET_369_ANIM_GUFFO_IDLE, 1}, {7.21f, ASSET_369_ANIM_GUFFO_IDLE, 1}, {7.21f, ASSET_369_ANIM_GUFFO_IDLE, 1},
    {7.21f, ASSET_369_ANIM_GUFFO_IDLE, 1}, {7.21f, ASSET_369_ANIM_GUFFO_IDLE, 1}, {7.21f, ASSET_369_ANIM_GUFFO_IDLE, 1}, {7.21f, ASSET_369_ANIM_GUFFO_IDLE, 1}, {6.67f, ASSET_36A_ANIM_GUFFO_LOSE, 1},
    {6.67f, ASSET_36A_ANIM_GUFFO_LOSE, 1}, {4.95f, ASSET_36B_ANIM_GUFFO_WIN, 1}, {4.95f, ASSET_36B_ANIM_GUFFO_WIN, 1}, {4.95f, ASSET_36B_ANIM_GUFFO_WIN, 1}, {4.95f, ASSET_36B_ANIM_GUFFO_WIN, 1},
    {4.95f, ASSET_36B_ANIM_GUFFO_WIN, 1}, {4.95f, ASSET_369_ANIM_GUFFO_IDLE, 1}, {4.95f, ASSET_369_ANIM_GUFFO_IDLE, 1}, {4.95f, ASSET_36B_ANIM_GUFFO_WIN, 1}, {4.95f, ASSET_36B_ANIM_GUFFO_WIN, 1}};
subaddiedialog_UnkStruct0 D_80803090_chtrashcangame = {FLAG_38E_DIALOG_CCL_GUFFO, 350, ASSET_13EE_DIALOG_GUFFO_FIRST_MEET, ASSET_13EF_DIALOG_GUFFO_REPEAT, 0x400, ASSET_1208_DIALOG_NPC_REFUSE_ONLY_BANJO, 0, ZOOMBOX_SPRITE_6A_GUFFO, 0, 78, 38, 60, 3};
f32 D_808030AC_chtrashcangame[4] = {300.0f, 100.0f, 100.0f, 200.0f};

// Clear all player scores.
void func_80800000_chtrashcangame(Actor *actor)
{
    TRASHCANGAME_DATA(actor)->unk0 = 0;
    TRASHCANGAME_DATA(actor)->unk18 = 0;
    TRASHCANGAME_DATA(actor)->unk14 = 0;
    TRASHCANGAME_DATA(actor)->unk10 = 0;
}

// Score of a player (single-player: slot 0).
s32 func_80800014_chtrashcangame(Actor *actor, s32 player)
{
    if (game_isMultiplayer()) {
        switch (player) {
            case 0:
                return TRASHCANGAME_DATA(actor)->unk10;

            case 1:
                return TRASHCANGAME_DATA(actor)->unk14;

            case 2:
                return TRASHCANGAME_DATA(actor)->unk18;

            case 3:
                return TRASHCANGAME_DATA(actor)->unk0;

            default:
                return 0;
        }
    }
    return TRASHCANGAME_DATA(actor)->unk10;
}

// Set the score of a player.
void func_80800098_chtrashcangame(Actor *actor, s32 player, s32 score)
{
    if (game_isMultiplayer()) {
        if ((s32) actor->unk70_10 == 3) {
            switch (player) {
                case 0:
                    TRASHCANGAME_DATA(actor)->unk10 = score;
                    break;
                case 1:
                    TRASHCANGAME_DATA(actor)->unk14 = score;
                    break;
                case 2:
                    TRASHCANGAME_DATA(actor)->unk18 = score;
                    break;
                case 3:
                    TRASHCANGAME_DATA(actor)->unk0 = score;
                    break;
            }
        }
    } else if (actor->unk70_10 == 8) {
        TRASHCANGAME_DATA(actor)->unk10 = score;
    }
}

// Add points to a player's score.
void func_80800144_chtrashcangame(Actor *actor, s32 player, s32 points)
{
    s32 score;
    score = func_80800014_chtrashcangame(actor, player);
    func_80800098_chtrashcangame(actor, player, score + points);
}

void func_80800180_chtrashcangame(Actor *actor)
{
    _sudeflect_entrypoint_1(actor->position, func_80103EF4(actor), 0.0f, func_80103EAC(actor),
                            30);
    switch (actor->unk70_10) {
        case 1:
            if (timer_reachedZero_dupe(&actor->unk58))
                func_808003D0_chtrashcangame(actor, 2);
            break;
        case 3:
            if (collectable_isSpawned(JIGGY_4E_CCL_TRASH_CAN, TYPE_1_JIGGY))
                D_80803090_chtrashcangame.unk6 = ASSET_13F0_DIALOG_GUFFO_REPEAT_AFTER_JIGGY;
            if (_subaddiedialog_entrypoint_7(actor, actor->position, &D_80803090_chtrashcangame))
                func_80801740_chtrashcangame(actor, 2, 0);
            break;
        case 8:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                actor->unk58 = 0.299987793f;
                actor_queueSpawnCall(actor, 0);
            }
            // Queues a line on every B press in range, even while one is showing (flags 7 include 4).
            if (_subaddiedialog_entrypoint_4(actor->position, 400, 0)) {
                if (collectable_isSpawned(JIGGY_4E_CCL_TRASH_CAN, TYPE_1_JIGGY))
                    _subaddiedialog_entrypoint_11(actor->unk0, rand_iBounded(ASSET_1403_DIALOG_GUFFO_TALK_DURING_GAME_3, ASSET_1404_DIALOG_GUFFO_TALK_DURING_GAME_4 + 1), 7,
                                                  actor->position, ZOOMBOX_SPRITE_6A_GUFFO);
                else
                    _subaddiedialog_entrypoint_11(actor->unk0, rand_iBounded(ASSET_1401_DIALOG_GUFFO_TALK_DURING_GAME_1, ASSET_1404_DIALOG_GUFFO_TALK_DURING_GAME_4 + 1), 7,
                                                  actor->position, ZOOMBOX_SPRITE_6A_GUFFO);
            }
            if (func_800CEAD0(0))
                func_80800728_chtrashcangame(actor);
            func_800D2498(0xF8, func_80800014_chtrashcangame(actor, 0), 0);
            break;
        case 9:
        case 11:
            func_8010CEAC(actor);
            func_800D2498(0xF8, func_80800014_chtrashcangame(actor, 0), 0);
            break;
        case 13:
            if (!_subaddiefind_entrypoint_2(PROP_21F_JIGGY_REAL, 0))
                func_808003D0_chtrashcangame(actor, 14);
            break;
        case 14:
            if (timer_reachedZero_dupe(&actor->unk58))
                func_808003D0_chtrashcangame(actor, 15);
            break;
        case 15:
            func_8010CEAC(actor);
    }
    func_80800BA8_chtrashcangame(actor);
    func_808018E4_chtrashcangame(actor);
}

void func_808003D0_chtrashcangame(Actor *actor, s32 state)
{
    s32 end_dialog;
    s32 intro_dialog;
    s32 result_dialog;

    switch (state) {
        case 1:
            actor->unk58 = rand_fBounded(15.0f, 25.0f);
            break;
        case 2:
            _subaddiedialog_entrypoint_11(actor->unk0, rand_iBounded(ASSET_13FE_DIALOG_GUFFO_IDLE_1, ASSET_1400_DIALOG_GUFFO_IDLE_3 + 1), 4,
                                          actor->position, ZOOMBOX_SPRITE_6A_GUFFO);
            break;
        case 3:
            actor->unk50s = 0;
            TRASHCANGAME_DATA(actor)->unk1C = 10;
            func_8080189C_chtrashcangame(actor);
            break;
        case 4:
            actor->unk79_4 = rand_iBounded(1, 4);
            func_808017F0_chtrashcangame(actor, ASSET_13F1_DIALOG_GUFFO_INSTRUCTIONS, 0x4E);
            break;
        case 5:
            func_808017F0_chtrashcangame(actor, ASSET_13F2_DIALOG_GUFFO_INSTRUCTIONS_SKIPPED, 0x4E);
            break;
        case 6:
            intro_dialog = collectable_isSpawned(JIGGY_4E_CCL_TRASH_CAN, TYPE_1_JIGGY) ? ASSET_13FD_DIALOG_GUFFO_PLAYER_DECLINED_AFTER_JIGGY : ASSET_13F3_DIALOG_GUFFO_PLAYER_DECLINED;
            func_808017F0_chtrashcangame(actor, intro_dialog, 0xF);
            break;
        case 7:
            actor->unk50s = 0;
            if (game_isReplayMinigame()) {
                end_dialog = ASSET_1444_DIALOG_GUFFO_REPLAY_START;
                func_800946C4(character_getPlayerState(character_getActiveIndex()), 1);
            } else if (collectable_isSpawned(JIGGY_4E_CCL_TRASH_CAN, TYPE_1_JIGGY)) {
                end_dialog = ASSET_13F5_DIALOG_GUFFO_START_HIGH_SCORE;
            } else {
                end_dialog = ASSET_13F4_DIALOG_GUFFO_START;
            }
            func_808017F0_chtrashcangame(actor, end_dialog, 0xF);
            func_80800000_chtrashcangame(actor);
            _gcfrontend_entrypoint_9(0x72);
            event_sendToActorsOfType(PROP_533_CCL_TRASH_CAN_DOOR_INSIDE, EVENT_08_DEACTIVATE, 0);
            break;
        case 8:
            func_8080189C_chtrashcangame(actor);
            func_800CE8D8(0, 60.0f, 60);
            func_800CE88C(0, 1);
            actor->unk58 = 0.29998779296875f;
            func_80800098_chtrashcangame(actor, 0, 0);
            actor->unk50s = 0;
            func_800FDC28(12);
            break;
        case 9:
            comusic_playTrack(0x17);
            break;
        case 10:
            result_dialog = collectable_isSpawned(JIGGY_4E_CCL_TRASH_CAN, TYPE_1_JIGGY) ? ASSET_13FC_DIALOG_GUFFO_RETRY_HIGH_SCORE : ASSET_13FB_DIALOG_GUFFO_RETRY;
            func_808017F0_chtrashcangame(actor, result_dialog, 0x4E);
            minigameRecords_submit(0, RECORD_86_TRASH_CAN_GERMS_SCORE, func_80800014_chtrashcangame(actor, 0));
            break;
        case 11:
            comusic_playTrack(0x16);
            break;
        case 12:
            collectable_spawnItem(JIGGY_4E_CCL_TRASH_CAN, TYPE_1_JIGGY, actor->position, 6, 0);
            func_808016B4_chtrashcangame(actor, actor->unk0, 6, 0x10);
            break;
        case 13:
            func_8080189C_chtrashcangame(actor);
            break;
        case 14:
            actor->unk58 = 0.5f;
            break;
        case 15:
            func_808017F0_chtrashcangame(actor, ASSET_13FC_DIALOG_GUFFO_RETRY_HIGH_SCORE, 0x4E);
            minigameRecords_submit(0, RECORD_86_TRASH_CAN_GERMS_SCORE, func_80800014_chtrashcangame(actor, 0));
            break;
        case 16:
            actor->unk50s = 0;
            TRASHCANGAME_DATA(actor)->unk1C = 10;
            func_8080189C_chtrashcangame(actor);
            func_808017F0_chtrashcangame(actor, ASSET_1443_DIALOG_GUFFO_REPLAY_INTRO, 0x4E);
            break;
        case 17:
            func_808017F0_chtrashcangame(actor, ASSET_1451_DIALOG_GUFFO_REPLAY_INSTRUCTIONS, 0xF);
    }
    func_80102424(actor, state);
}

// Evaluate the final score and pick the end dialog.
void func_80800728_chtrashcangame(Actor *actor)
{
    s32 score;
    func_800FDC28(0);
    event_sendToActorsOfType(PROP_533_CCL_TRASH_CAN_DOOR_INSIDE, EVENT_07_ACTIVATE, 0);
    if (game_isReplayMinigame() != 0) {
        score = func_80800014_chtrashcangame(actor, 0);
        if (score == minigameRecords_get(RECORD_86_TRASH_CAN_GERMS_SCORE)) {
            func_800FC660(0x17);
            func_808017F0_chtrashcangame(actor, ASSET_1446_DIALOG_GUFFO_REPLAY_HIGH_SCORE_EQUALED, 0xF);
        } else {
            score = func_80800014_chtrashcangame(actor, 0);
            if (score < minigameRecords_get(RECORD_86_TRASH_CAN_GERMS_SCORE)) {
                func_800FC660(0x17);
                func_808017F0_chtrashcangame(actor, ASSET_1445_DIALOG_GUFFO_REPLAY_HIGH_SCORE_NOT_BEATEN, 0xF);
            } else {
                func_800FC660(0x16);
                func_808017F0_chtrashcangame(actor, ASSET_1447_DIALOG_GUFFO_REPLAY_NEW_HIGH_SCORE, 0xF);
            }
        }
        func_808003D0_chtrashcangame(actor, 0x12);
        return;
    }
    if (collectable_isSpawned(JIGGY_4E_CCL_TRASH_CAN, TYPE_1_JIGGY) != 0) {
        score = func_80800014_chtrashcangame(actor, 0);
        if (score == minigameRecords_get(RECORD_86_TRASH_CAN_GERMS_SCORE)) {
            func_808017F0_chtrashcangame(actor, ASSET_13F9_DIALOG_GUFFO_RECORD_EQUALED, 0xF);
            func_808003D0_chtrashcangame(actor, 9);
            return;
        }
        score = func_80800014_chtrashcangame(actor, 0);
        if (score < minigameRecords_get(RECORD_86_TRASH_CAN_GERMS_SCORE)) {
            func_808017F0_chtrashcangame(actor, ASSET_13F8_DIALOG_GUFFO_RECORD_NOT_BEATEN, 0xF);
            func_808003D0_chtrashcangame(actor, 9);
            return;
        }
        func_808017F0_chtrashcangame(actor, ASSET_13FA_DIALOG_GUFFO_NEW_RECORD, 0xF);
        func_808003D0_chtrashcangame(actor, 0xB);
        return;
    }
    if (func_80800014_chtrashcangame(actor, 0) < 0x32) {
        func_808017F0_chtrashcangame(actor, ASSET_13F6_DIALOG_GUFFO_LOSE, 0xF);
        func_808003D0_chtrashcangame(actor, 9);
        return;
    }
    func_808017F0_chtrashcangame(actor, ASSET_13F7_DIALOG_GUFFO_WIN, 0xF);
    func_808003D0_chtrashcangame(actor, 0xB);
}

s32 func_8080093C_chtrashcangame(Actor *actor, s32 event, s32 value)
{
    s32 lo;
    u32 hi;

    switch (event) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_8080134C_chtrashcangame(actor, ((s16 *) &value)[0], ((s16 *) &value)[1]);
            return 1;
        case EVENT_2F_ACTOR_DIALOG_EVENT:
            actor_queueSpawnCall(actor, ((s16 *) &value)[1]);
            return 1;
        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            return func_80801558_chtrashcangame(actor, ((s16 *) &value)[0],
                                                ((s16 *) &value)[1]);
        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_808019EC_chtrashcangame(actor, value);
            return 1;
        case EVENT_0B_CAMERA_PATH_ENDED:
            if (value == 6) {
                func_808003D0_chtrashcangame(actor, 13);
            }
            return 4;
        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_4(actor->position);
            _gcdialogcamera_entrypoint_3(D_808030AC_chtrashcangame, actor->scale);
            return 3;
        case EVENT_57_DIALOG_CAMERA_REQUEST:
            lo = value & 0xFFFF;
            hi = (value & 0xFFFF0000) >> 16;
            if (_gcdialogcamera_entrypoint_0(lo, hi)) {
                func_80801740_chtrashcangame(actor, lo, hi);
                return 2;
            }
            return 1;
        case EVENT_95_ACTOR_SPAWNED:
            actor->unk74_7 = 0;
            TRASHCANGAME_DATA(actor)->unkC = 0.0f;
            if (_glcutDll_entrypoint_20()) {
                func_808003D0_chtrashcangame(actor, 19);
            } else if (game_isReplayMinigame()) {
                func_808003D0_chtrashcangame(actor, 16);
            } else if (!character_includedInTransformMask(character_getActiveIndex(), 0x400)) {
                func_808003D0_chtrashcangame(actor, 1);
            } else {
                func_808003D0_chtrashcangame(actor, 3);
            }
            func_800BF744(1, 1);
            return 1;
        default:
            return 0;
    }
}

// Count garbage creatures near pos.
s32 func_80800B64_chtrashcangame(f32 *pos)
{
    Actor *found[50];
    f32 radius;

    radius = 300.0f;
    return _subaddiefind_entrypoint_5(PROP_476_GARBAGE_CREATURE, found, 50, pos, radius, ml_vec3f_horizontal_distance_squared_zero_likely);
}

void func_80800BA8_chtrashcangame(Actor *param_0)
{
    // Pick impact and rattle sounds from the animation frame.
    switch (D_80802FF0_chtrashcangame[param_0->unk70_10].anim_index) {
        // One explicit strong impact, then table-driven softer hits.
        case ASSET_369_ANIM_GUFFO_IDLE: {
            f32 unk_0[4] = {0.191f, 0.765f, 0.845f, -1.0f};
            f32 unk_1[4] = {0.22f, 0.801f, 0.886f, -1.0f};
            f32 unk_2[4] = {0.125f, 0.757f, 0.841f, -1.0f};
            s32 impact = 0;
            if (func_80101E14(param_0, 0.157f))
                impact = 22000;
            else if (func_80101E4C(param_0, unk_0))
                impact = 10000;
            else if (func_80101E4C(param_0, unk_1))
                impact = 5000;
            if (func_80101E4C(param_0, unk_2))
                TRASH_RATTLE();
            if (impact)
                TRASH_IMPACT(impact);
            break;
        }
        // Explicit normalized animation times; no rattle branch.
        case ASSET_36A_ANIM_GUFFO_LOSE: {
            f32 unk_3[4] = {0.191f, 0.765f, 0.845f, -1.0f};
            f32 unk_4[4] = {0.22f, 0.801f, 0.886f, -1.0f};
            f32 unk_5[4] = {0.125f, 0.757f, 0.841f, -1.0f};
            s32 impact = 0;
            if (func_80101E14(param_0, 0.126f))
                impact = 22000;
            else if (func_80101E14(param_0, 0.156f) || func_80101E14(param_0, 0.888f))
                impact = 10000;
            else if (func_80101E14(param_0, 0.918f))
                impact = 5000;
            if (impact)
                TRASH_IMPACT(impact);
            break;
        }
        // Table-driven strong/medium hits and independent rattles.
        case ASSET_36B_ANIM_GUFFO_WIN: {
            f32 unk_6[4] = {0.145f, 0.229f, 0.321f, -1.0f};
            f32 unk_7[7] = {0.182f, 0.265f, 0.359f, 0.405f, 0.628f, 0.713f, -1.0f};
            f32 unk_8[7] = {0.131f, 0.216f, 0.307f, 0.39f, 0.681f, 0.767f, -1.0f};
            s32 impact = 0;
            if (func_80101E4C(param_0, unk_6))
                impact = 22000;
            else if (func_80101E4C(param_0, unk_7))
                impact = 10000;
            else if (func_80101E14(param_0, 0.44f) || func_80101E14(param_0, 0.994f))
                impact = 5000;
            if (func_80101E4C(param_0, unk_8))
                TRASH_RATTLE();
            if (impact)
                TRASH_IMPACT(impact);
        }
    }
}

extern s16 D_80803174_chtrashcangame[32];

void func_8080134C_chtrashcangame(Actor *actor, s32 dialog_id, s32 answer)
{
    switch (dialog_id) {
        case ASSET_13EE_DIALOG_GUFFO_FIRST_MEET:
            if (answer) {
                func_808003D0_chtrashcangame(actor, 4);
                return;
            }
            func_808003D0_chtrashcangame(actor, 5);
            return;
        case ASSET_13EF_DIALOG_GUFFO_REPEAT:
        case ASSET_13F0_DIALOG_GUFFO_REPEAT_AFTER_JIGGY:
        case ASSET_13F1_DIALOG_GUFFO_INSTRUCTIONS:
        case ASSET_13F2_DIALOG_GUFFO_INSTRUCTIONS_SKIPPED:
            if (answer) {
                func_808003D0_chtrashcangame(actor, 7);
                return;
            }
            func_808003D0_chtrashcangame(actor, 6);
            return;
        case ASSET_13F3_DIALOG_GUFFO_PLAYER_DECLINED:
            func_808003D0_chtrashcangame(actor, 3);
            return;
        case ASSET_13F4_DIALOG_GUFFO_START:
        case ASSET_13F5_DIALOG_GUFFO_START_HIGH_SCORE:
        case ASSET_1444_DIALOG_GUFFO_REPLAY_START:
            func_808003D0_chtrashcangame(actor, 8);
            return;
        case ASSET_13F6_DIALOG_GUFFO_LOSE:
        case ASSET_13F8_DIALOG_GUFFO_RECORD_NOT_BEATEN:
        case ASSET_13F9_DIALOG_GUFFO_RECORD_EQUALED:
            func_808003D0_chtrashcangame(actor, 10);
            return;
        case ASSET_13FA_DIALOG_GUFFO_NEW_RECORD:
            func_808003D0_chtrashcangame(actor, 15);
            return;
        case ASSET_13F7_DIALOG_GUFFO_WIN:
            func_808003D0_chtrashcangame(actor, 12);
            return;
        case ASSET_13FD_DIALOG_GUFFO_PLAYER_DECLINED_AFTER_JIGGY:
            func_808003D0_chtrashcangame(actor, 3);
            return;
        case ASSET_13FC_DIALOG_GUFFO_RETRY_HIGH_SCORE:
            if (answer) {
                func_808003D0_chtrashcangame(actor, 7);
                return;
            }
            func_808003D0_chtrashcangame(actor, 6);
            return;
        case ASSET_13FB_DIALOG_GUFFO_RETRY:
            if (answer) {
                func_808003D0_chtrashcangame(actor, 7);
                return;
            }
            func_808003D0_chtrashcangame(actor, 6);
            return;
        case ASSET_13FE_DIALOG_GUFFO_IDLE_1:
        case ASSET_13FF_DIALOG_GUFFO_IDLE_2:
        case ASSET_1400_DIALOG_GUFFO_IDLE_3:
            func_808003D0_chtrashcangame(actor, 1);
            return;
        case ASSET_1443_DIALOG_GUFFO_REPLAY_INTRO:
            if (answer) {
                func_808003D0_chtrashcangame(actor, 17);
                return;
            }
            func_808003D0_chtrashcangame(actor, 7);
            return;
        case ASSET_1451_DIALOG_GUFFO_REPLAY_INSTRUCTIONS:
            func_808003D0_chtrashcangame(actor, 7);
            return;
        case ASSET_1445_DIALOG_GUFFO_REPLAY_HIGH_SCORE_NOT_BEATEN:
        case ASSET_1446_DIALOG_GUFFO_REPLAY_HIGH_SCORE_EQUALED:
        case ASSET_1447_DIALOG_GUFFO_REPLAY_NEW_HIGH_SCORE:
            func_808017F0_chtrashcangame(actor, ASSET_1448_DIALOG_GUFFO_REPLAY_RETRY, 0x4E);
            minigameRecords_submit(0, RECORD_86_TRASH_CAN_GERMS_SCORE, func_80800014_chtrashcangame(actor, 0));
            return;
        case ASSET_1448_DIALOG_GUFFO_REPLAY_RETRY:
            if (answer) {
                func_808003D0_chtrashcangame(actor, 7);
                return;
            }
            func_800C0850();
            _gcfrontend_entrypoint_10();
    }
}

s32 func_80801558_chtrashcangame(Actor *actor, s32 dialog_id, s32 answer)
{
    switch (dialog_id) {
        case ASSET_13EF_DIALOG_GUFFO_REPEAT:;
        case ASSET_13F1_DIALOG_GUFFO_INSTRUCTIONS:
        case ASSET_13F2_DIALOG_GUFFO_INSTRUCTIONS_SKIPPED:
            return 0x32;
        case ASSET_13F0_DIALOG_GUFFO_REPEAT_AFTER_JIGGY:
            return minigameRecords_get(RECORD_86_TRASH_CAN_GERMS_SCORE);
        case ASSET_13F4_DIALOG_GUFFO_START:
            if (answer != 0) {
                return 0x32;
            }
            return 0x3C;
        case ASSET_13F5_DIALOG_GUFFO_START_HIGH_SCORE:
            if (answer != 0) {
                return minigameRecords_get(RECORD_86_TRASH_CAN_GERMS_SCORE);
            }
            return 0x3C;
        case ASSET_13F8_DIALOG_GUFFO_RECORD_NOT_BEATEN:
            if (answer != 0) {
                return minigameRecords_get(RECORD_86_TRASH_CAN_GERMS_SCORE);
            }
            return func_80800014_chtrashcangame(actor, 0);
        case ASSET_13FA_DIALOG_GUFFO_NEW_RECORD:
            return func_80800014_chtrashcangame(actor, 0);
        case ASSET_13F6_DIALOG_GUFFO_LOSE:;
        case ASSET_13F7_DIALOG_GUFFO_WIN:
        case ASSET_13F9_DIALOG_GUFFO_RECORD_EQUALED:
            return func_80800014_chtrashcangame(actor, 0);
        case ASSET_1443_DIALOG_GUFFO_REPLAY_INTRO:
            return 0x3C;
        case ASSET_1444_DIALOG_GUFFO_REPLAY_START:
            if (answer != 0) {
                return minigameRecords_get(RECORD_86_TRASH_CAN_GERMS_SCORE);
            }
            return 0x3C;
        case ASSET_1445_DIALOG_GUFFO_REPLAY_HIGH_SCORE_NOT_BEATEN:;
        case ASSET_1446_DIALOG_GUFFO_REPLAY_HIGH_SCORE_EQUALED:
        case ASSET_1447_DIALOG_GUFFO_REPLAY_NEW_HIGH_SCORE:
            if (answer != 0) {
                return minigameRecords_get(RECORD_86_TRASH_CAN_GERMS_SCORE);
            }
            return func_80800014_chtrashcangame(actor, 0);
        case ASSET_1451_DIALOG_GUFFO_REPLAY_INSTRUCTIONS:
            return 0x3C;
        default:
            return 0;
    }
}

void func_808016B4_chtrashcangame(Actor *actor, Unk80132ED0 *param_1, s32 param_2, s32 param_3)
{
    switch (actor->unk74_7) {
        case 0:
            _capod_entrypoint_2(actor->unk0, 0x2A, 0x10);
        case 1:
            actor->unk74_7 = 2;
        case 2:
            _capod_entrypoint_6(param_1, param_2, param_3);
    }

}

void func_80801740_chtrashcangame(Actor *actor, s32 param_1, s32 param_2)
{
    switch (actor->unk74_7) {
        case 0:
            _capod_entrypoint_2(actor->unk0, 0x2A, 0x10);

        case 2:
            _capod_entrypoint_8(1);
            actor->unk74_7 = 1;
            param_1 = 2;
            param_2 = 1;
            _gcdialogcamera_entrypoint_6(actor->unk0);
            _gcdialogcamera_entrypoint_8();

        case 1:
            _capod_entrypoint_7(param_1, param_2);
    }
}

void func_808017F0_chtrashcangame(Actor *actor, s32 dialog_id, s32 param_2)
{
    u32 state;

    state = actor->unk74_7;

    switch (state) {
        case 0:
            _capod_entrypoint_2(actor->unk0, 0x2A, 0x10);

        case 2:
            _capod_entrypoint_8(1);
            actor->unk74_7 = 1;
            _gcdialogcamera_entrypoint_6(actor->unk0);
            _gcdialogcamera_entrypoint_8();
            _capod_entrypoint_7(2, 1);
    }

    _subaddiedialog_entrypoint_11(actor->unk0, dialog_id, param_2, actor->position,
                                  ZOOMBOX_SPRITE_6A_GUFFO);
}

void func_8080189C_chtrashcangame(Actor *actor)
{
    if (actor->unk74_7 != 0) {
        _capod_entrypoint_3(0);
        actor->unk74_7 = 0;
    }
}

void func_808018E4_chtrashcangame(Actor *actor)
{
    f32 pos[3];
    Emitter *particle;

    if (actor->unk70_10 != 8 && timer_reachedZero_dupe(&TRASHCANGAME_DATA(actor)->unkC)) {
        s32 colours[4] = {-0x699BB97E, -0x6969B97E, 0x64964682,
                          0x64644682};
        func_800CD08C(actor->unk70_25 - 1, pos);
        pos[1] = func_800C6920(pos, 1000.0f, -1000.0f, 0);
        particle = func_800BABB8(0, pos, pos, 1.0f, D_80803174_chtrashcangame);
        func_800BAB80(particle, (u8 *) &colours[rand_iBounded(0, 4)]);
        func_800BA22C(particle, 1);
        TRASHCANGAME_DATA(actor)->unkC = rand_fBounded(1.0f, 2.0f);
    }
}

s16 D_80803174_chtrashcangame[32] = {
    272, 29, ASSET_9DC_SPRITE_SMOKE_2, 24, 0, 2, 3072, 3840, 27, 100, 200, 22, 1536, 44, 0, 50, 0, 0, 100, 0, 34, 51,
    51, 1024, 1280, 21, 102, 128, 43, 768, 1024, 0
};
ActorData D_808031B4_chtrashcangame = {MARKER_158_GENERIC, PROP_475_GUFFO, ASSET_808_MODEL_GUFFO, 3, D_80802FF0_chtrashcangame, func_80800180_chtrashcangame, func_80105834,
    actor_draw, 0, 0, 1.0f, 0, 0, {{0, 265}}, NULL, func_80108ED0, 0, 0, NULL,
    actor_new, {{-32768, 9218}}, func_8080093C_chtrashcangame, NULL};
ActorData D_808031FC_chtrashcangame = {MARKER_158_GENERIC, PROP_51C_TRASH_CAN_MP_CONTROLLER, 0, 1, NULL, func_80801D54_chtrashcangame, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 1}}, NULL, func_80108ED0, 0, 0, func_80801CF0_chtrashcangame,
    actor_new, {{-32768, 9730}}, func_808020D8_chtrashcangame, NULL};
ActorAnimation D_80803244_chtrashcangame[5] = {{0.0f, 0, 0}, {0.5f, ASSET_361_ANIM_GERM_APPEAR, 74}, {1.0f, ASSET_361_ANIM_GERM_APPEAR, 9}, {3.0f, ASSET_362_ANIM_GERM_MOVE, 74}, {0.5f, ASSET_361_ANIM_GERM_APPEAR, 146}};
s16 D_8080326C_chtrashcangame[42] = {
    29, ASSET_9C8_SPRITE_PARTICLE_UNKNOWN, 25, 0, 3, 27, -400, -300, 45, 200, 400, 14, 0, 50, 22, 5120, 39, 0, 150, 0, 450, 35,
    38, 21, 12, 217, 43, 256, 512, 49, -10, 0, 47, 256, 256, 0, 51, 76, 0, 102, 0, 0
};
s16 D_808032C0_chtrashcangame[32] = {
    272, 29, ASSET_9DA_SPRITE_WATER_DROP, 27, -800, -600, 14, 0, 60, 35, 25, 21, 12, 230, 30, 50, 50, 22, 4096, 43, 128,
    256, 47, 25, 51, 0, 0, 0, 0, 130, 0, 0
};
f32 D_80803300_chtrashcangame[9] = {0.025f, 0.05f, 0.075f, 0.1f, 0.15f, 0.2f, 0.25f, 0.3f, -1.0f};
s16 D_80803324_chtrashcangame[32] = {
    29, ASSET_920_MODEL_GERM_1_POINT_PIECE, 27, -900, -600, 45, 500, 700, 14, 0, 20, 39, 0, 0, 500, 500, 22, 5122, 35, 89, 43,
    384, 512, 4, 102, 7, 3, 49, -20, 20, 0, 0
};
s16 D_80803364_chtrashcangame[24] = {
    1552, 29, ASSET_9DA_SPRITE_WATER_DROP, 27, -1000, -900, 45, 500, 600, 14, 0, 20, 22, 4096, 35, 25, 43, 384, 512, 49,
    -50, 50, 0, 0
};
u8 D_80803394_chtrashcangame[4] = {180, 100, 100, 255};
u8 D_80803398_chtrashcangame[4] = {100, 180, 100, 255};
u8 D_8080339C_chtrashcangame[4] = {100, 100, 180, 255};
ActorData D_808033A0_chtrashcangame = {MARKER_122_GARBAGE_CREATURE, PROP_476_GARBAGE_CREATURE, ASSET_806_MODEL_GARBAGE_CREATURE_3, 1, D_80803244_chtrashcangame, func_8080223C_chtrashcangame, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{0, 13}}, NULL, func_80108ED0, 0, 0, func_808021BC_chtrashcangame,
    actor_new, {{-32736, 4096}}, func_8080292C_chtrashcangame, NULL};
ActorData D_808033E8_chtrashcangame = {MARKER_158_GENERIC, PROP_50E_CCL_TRASH_CAN_KAZOOIE_KEEP_OUT, ASSET_8D2_MODEL_CCL_TRASH_CAN_KAZOOIE_KEEP_OUT, 1, NULL, func_80802C40_chtrashcangame, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{2, 3072}}, NULL, func_80108ED0, 0, 0, NULL, actor_new,
    {{-32768, 9216}}, NULL, NULL};
ActorData D_80803430_chtrashcangame = {MARKER_0AC_DOOR, PROP_533_CCL_TRASH_CAN_DOOR_INSIDE, ASSET_8CC_MODEL_CCL_TRASH_CAN_DOOR, 4, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{0, 2048}}, NULL, NULL, 0, 0, func_80802CC0_chtrashcangame, actor_new,
    {{-32768, 9218}}, _chdoor_eventHandler, NULL};

// Spawn a garbage creature (mode 0 = random spot, 1-3 = fixed spots).
void func_808019EC_chtrashcangame(Actor *actor, s32 mode)
{
    f32 pos[3];
    Actor *garbage;
    s32 model_id;
    s32 spawn_slot = -1;
    f32 roll;

    if (actor->unk50s < (s32) TRASHCANGAME_DATA(actor)->unk1C) {
        actor->unk50s++;
        switch (mode) {
            case 0:
                roll = rand_f();
                func_800CD08C(actor->unk70_25 - 1, pos);
                while (func_80800B64_chtrashcangame(pos)) {
                    func_800CD08C(actor->unk70_25 - 1, pos);
                }
                if (roll < 0.5f) {
                    model_id = game_isMultiplayer() ? ASSET_99D_MODEL_MULTIPLAYER_GERM_1_POINT : ASSET_805_MODEL_GARBAGE_CREATURE_1;
                } else if (roll < 0.799987793f) {
                    model_id = game_isMultiplayer() ? ASSET_99E_MODEL_MULTIPLAYER_GERM_2_POINTS : ASSET_804_MODEL_GARBAGE_CREATURE_2;
                } else {
                    model_id = game_isMultiplayer() ? ASSET_99F_MODEL_MULTIPLAYER_GERM_3_POINTS : ASSET_806_MODEL_GARBAGE_CREATURE_3;
                }
                break;
            case 1:
                model_id = ASSET_805_MODEL_GARBAGE_CREATURE_1;
                ml_vec3f_assign_value(pos, -716.0f, 0.0f, -1173.0f);
                spawn_slot = 0;
                break;
            case 2:
                model_id = ASSET_804_MODEL_GARBAGE_CREATURE_2;
                ml_vec3f_assign_value(pos, 1203.0f, 0.0f, -810.0f);
                spawn_slot = 2;
                break;
            case 3:
                model_id = ASSET_806_MODEL_GARBAGE_CREATURE_3;
                ml_vec3f_assign_value(pos, 1050.0f, 0.0f, 500.0f);
                spawn_slot = 4;
        }
        garbage = func_80108528(PROP_476_GARBAGE_CREATURE, pos, 0, &actor);
        garbage->scale = 0.5f;
        func_80103140(garbage, (u16) model_id, garbage->unk0->unk16);
        func_80102424(garbage, garbage->unk70_10);
        garbage->unk3C = actor->unk0;
        if (spawn_slot != -1) {
            func_808016B4_chtrashcangame(actor, actor->unk0, spawn_slot, 0x10);
        }
        if (mode != 0) {
            garbage->unk64_20 = mode == actor->unk79_4;
        } else {
            garbage->unk64_20 = rand_f() < 0.3f;
        }
    }
}

ActorData* chtrashcangame_entrypoint_0(void)
{
    return &D_808031B4_chtrashcangame;
}
void func_80801CF0_chtrashcangame(Actor *param_0)
{
    s32 i;

    _subaddiemulti_entrypoint_3(1);
    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
        func_800946C4(character_getPlayerState(i), 1);
    }
}

void func_80801D54_chtrashcangame(Actor *actor)
{
    s32 i;
    s32 j;
    TrashcanVolume *unk_0;

    switch (actor->unk70_10) {
        case 1:
            if ((func_800C954C() == 0) && (flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTRO_TEXT) == 0)) {
                func_80801EE8_chtrashcangame(actor, 2);
            }

        case 2:
            return;

        case 3:
            unk_0 = func_800CC63C(actor->unk70_25 - 1, actor->unk70_4 - 1);
            _subaddiemulti_entrypoint_6(unk_0->pos, unk_0->radius);
            for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
                func_800D2498(i + 0xC3, func_80800014_chtrashcangame(actor, i), 0);
            }
            if (timer_reachedZero_dupe(&actor->unk58) != 0) {
                actor->unk58 = 0.2999878f;
                actor_queueSpawnCall(actor, 0);
            }
            if (func_800CEAD0(0) != 0) {
                func_80801EE8_chtrashcangame(actor, 4);
            }
            break;

        case 4:
            j = 0;
            if (_gcstatusDll_entrypoint_11() > 0) {
                do {
                    if (j == TRASHCANGAME_DATA(actor)->unk8) {
                        func_800D28A0(j + 0xC3);
                    }
                    func_800D2498(j + 0xC3, func_80800014_chtrashcangame(actor, j), 0);
                    j++;
                } while (j < _gcstatusDll_entrypoint_11());
            }
    }
}

// State changes of the multiplayer host.
void func_80801EE8_chtrashcangame(Actor *actor, s32 state)
{
    s32 i;
    s32 score;
    s32 is_tie;

    switch (state) {
        case 2:
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_13ED_DIALOG_GUFFO_MULTIPLAYER_START, 0xF, 0, ZOOMBOX_SPRITE_6A_GUFFO);
            func_80800000_chtrashcangame(actor);
            break;
        case 3:
            actor->unk58 = 0.299987793f;
            actor->unk50s = 0;
            TRASHCANGAME_DATA(actor)->unk1C = 10;
            for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
                func_80800098_chtrashcangame(actor, i, 0);
                func_800D2748(i + 0xC3, i + 0x5F);
            }
            func_800CE8D8(0, 60.0f, 60);
            func_800CE88C(0, 1);
            _subaddiemulti_entrypoint_2();
            func_800FDC28(12);
            break;
        case 4:
            is_tie = 0;
            TRASHCANGAME_DATA(actor)->unk4 = func_80800014_chtrashcangame(actor, 0);
            TRASHCANGAME_DATA(actor)->unk8 = 0;
            func_800AA20C(0, TRASHCANGAME_DATA(actor)->unk4);
            func_800FC660(0x10);
            for (i = 1; i < _gcstatusDll_entrypoint_11(); i++) {
                score = func_80800014_chtrashcangame(actor, i);
                if ((s32) TRASHCANGAME_DATA(actor)->unk4 < score) {
                    TRASHCANGAME_DATA(actor)->unk4 = score;
                    TRASHCANGAME_DATA(actor)->unk8 = i;
                } else if (score == TRASHCANGAME_DATA(actor)->unk4) {
                    is_tie = 1;
                }
                func_800AA20C(i, score);
            }
            if (is_tie) {
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_13DF_DIALOG_GUFFO_MULTIPLAYER_DRAW, 7, 0, ZOOMBOX_SPRITE_6A_GUFFO);
            } else {
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_13DE_DIALOG_GUFFO_MULTIPLAYER_WINNER, 7, 0, ZOOMBOX_SPRITE_6A_GUFFO);
            }
            _subaddiemulti_entrypoint_0(1);
    }

    func_80101FDC(actor, state);
}

s32 func_808020D8_chtrashcangame(Actor *actor, s32 event, s32 value)
{
    switch (event) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            switch (((s16 *) &value)[0]) {
                case ASSET_13ED_DIALOG_GUFFO_MULTIPLAYER_START:
                    func_80801EE8_chtrashcangame(actor, 3);
                    return 1;
                case ASSET_13DE_DIALOG_GUFFO_MULTIPLAYER_WINNER:
                case ASSET_13DF_DIALOG_GUFFO_MULTIPLAYER_DRAW:
                    _gcfrontend_entrypoint_10();
                    return 1;
                default:
                    return 1;
            }
        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            if (((s16 *) &value)[1])
                return TRASHCANGAME_DATA(actor)->unk4;
            return TRASHCANGAME_DATA(actor)->unk8 + 1;
        case EVENT_95_ACTOR_SPAWNED:
            _subaddiemulti_entrypoint_0(0);
            _subaddiemulti_entrypoint_4(0);
            return 1;
        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_808019EC_chtrashcangame(actor, value);
            return 1;
        default:
            return 0;
    }

}

ActorData* chtrashcangame_entrypoint_1(void)
{
    return &D_808031FC_chtrashcangame;
}
void func_808021BC_chtrashcangame(Actor *actor)
{
    f32 player_pos[3];

    actor->position[1] = func_800C6920(actor->position, 1000.0f, -1000.0f, 0);
    ml_vec3f_copy(TRASHCANGAME2_DATA(actor)->unk0, actor->position);
    func_80102424(actor, 1);
    actor->unk58 = 0.0f;
    character_getCoords(character_getActiveIndex(), player_pos);
    actor->rotation[1] = func_800F1DF4(actor->position, player_pos);
}

void func_8080223C_chtrashcangame(Actor *actor)
{
    extern s16 D_8080326C_chtrashcangame[42];
    extern s16 D_808032C0_chtrashcangame[32];
    extern f32 D_80803300_chtrashcangame[9];
    Emitter *effect;

    switch (actor->unk70_10) {
        case 1:
            if (func_80101E14(actor, 0.01f)) {
                if (func_8010C754(actor) < 1500 || func_800DB9B0()) {
                    if (!game_isMultiplayer()) {
                        func_800BBCB8(actor->position, actor->position, 1.0f, 5,
                                      D_8080326C_chtrashcangame);
                    }
                    sfx_playFadeShorthand((((u32) (rand_fBounded(0.45f, 0.65f) * 1023.0f) & 0x7FF) << 21) +
                                      0x1FF800 + SFX_4B7_UNKNOWN,
                                  actor->position, 0x05DC0190);
                }
            }
            actor->position[1] = TRASHCANGAME2_DATA(actor)->unk0[1] +
                                 (ml_sin_deg(func_80101F24(actor) * 135.0f) - 0.707f) *
                                     (func_80103EF4(actor) * 1.25f);
            actor->scale = func_80101F24(actor) * 0.8f + 0.2f;
            if (func_80101DDC(actor)) {
                if (actor->unk64_20) {
                    func_80102424(actor, 3);
                } else {
                    actor->unk58 = rand_fBounded(2.0f, 3.0f);
                    func_80102424(actor, 2);
                }
            }
            break;
        case 3:
            if (func_80101E14(actor, 0.1f)) {
                if (func_8010C754(actor) < 1500) {
                    sfx_playFadeShorthand((((u32) (rand_fBounded(0.75f, 0.85f) * 1023.0f) & 0x7FF) << 21) +
                                      0x157800 + SFX_49D_SHAKING_MOUTH,
                                  actor->position, 0x05DC0190);
                }
            }
            if (!game_isMultiplayer() && func_80101E4C(actor, D_80803300_chtrashcangame)) {
                effect = func_800BABB8(0, actor->position, actor->position, 1.0f,
                                       D_808032C0_chtrashcangame);
                if (rand_f() < 0.5f) {
                    func_800BA994(effect, -20, (s16) actor->rotation[1] - 75, 300, -45,
                                  (s16) actor->rotation[1] - 75, 500);
                } else {
                    func_800BA994(effect, -20, (s16) actor->rotation[1] + 75, 300, -45,
                                  (s16) actor->rotation[1] + 75, 500);
                }
                func_800BA22C(effect, 1);
            }
            if (func_80101DDC(actor)) {
                func_80102424(actor, 4);
            }
            break;
        case 2:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                func_80102424(actor, 4);
            }
            break;
        case 4:
            if (func_80101E14(actor, 0.05f)) {
                if (func_8010C754(actor) < 1500) {
                    if (!game_isMultiplayer()) {
                        func_800BBCB8(actor->position, actor->position, 1.0f, 5,
                                      D_8080326C_chtrashcangame);
                    }
                    sfx_playFadeShorthand((((u32) (rand_fBounded(0.45f, 0.65f) * 1023.0f) & 0x7FF) << 21) +
                                      0x1FF800 + SFX_401_BANJO_LANDING_01,
                                  actor->position, 0x05DC0190);
                }
            }
            if (func_80101DDC(actor)) {
                actorList_getFromMarker(actor->unk3C)->unk50s--;
                actorMarker_mark_delete(actor->unk0);
            }
            actor->position[1] = TRASHCANGAME2_DATA(actor)->unk0[1] +
                                 (ml_sin_deg(func_80101F24(actor) * 135.0f) - 0.707f) *
                                     (func_80103EF4(actor) * 1.25f);
            actor->scale = func_80101F24(actor) * 0.8f + 0.2f;
    }

    if (actor->scale > 0.5f) {
        actor->scale = 0.5f;
    }

    func_800F4F34(character_getActiveIndex(), actor->position, func_80103EAC(actor) * 2.0f,
                  func_80103EAC(actor) * 0.4f);
}

// Hit by the player: award points, spawn effects, free the slot.
s32 func_8080292C_chtrashcangame(Actor *actor, s32 event, s32 param_2)
{
    Emitter *unk_0;
    Emitter *unk_1;
    Actor *host;
    s32 points;
    s32 player;

    if (event == EVENT_40_ACTOR_KILLED) {
        unk_0 = func_800B53A4(game_isMultiplayer() ? 2 : 6);
        host = actorList_getFromMarker(actor->unk3C);
        player = 0;
        func_800BABB8(unk_0, actor->position, actor->position, 1.0f, D_80803324_chtrashcangame);
        if (!game_isMultiplayer()) {
            unk_1 =
                func_800BABB8(0, actor->position, actor->position, 1.0f, D_80803364_chtrashcangame);
        } else {
            player = _subaddiemulti_entrypoint_5((Unk80132ED0 *) param_2);
        }
        switch (actor->unk0->unk14) {
            case ASSET_805_MODEL_GARBAGE_CREATURE_1:
            case ASSET_99D_MODEL_MULTIPLAYER_GERM_1_POINT:
                if (!game_isMultiplayer()) {
                    func_800BAB80(unk_1, D_80803394_chtrashcangame);
                }
                func_800BA670(unk_0, ASSET_920_MODEL_GERM_1_POINT_PIECE);
                points = 1;
                break;
            case ASSET_804_MODEL_GARBAGE_CREATURE_2:
            case ASSET_99E_MODEL_MULTIPLAYER_GERM_2_POINTS:
                if (!game_isMultiplayer()) {
                    func_800BAB80(unk_1, D_80803398_chtrashcangame);
                }
                func_800BA670(unk_0, ASSET_921_MODEL_GERM_2_POINTS_PIECE);
                points = 2;
                break;
            case ASSET_806_MODEL_GARBAGE_CREATURE_3:
            case ASSET_99F_MODEL_MULTIPLAYER_GERM_3_POINTS:
                if (!game_isMultiplayer()) {
                    func_800BAB80(unk_1, D_8080339C_chtrashcangame);
                }
                func_800BA670(unk_0, ASSET_922_MODEL_GERM_3_POINTS_PIECE);
                points = 3;
        }
        func_80800144_chtrashcangame(actorList_getFromMarker(actor->unk3C), player, points);
        func_800BA22C(unk_0, game_isMultiplayer() ? 2 : 6);
        if (!game_isMultiplayer()) {
            func_800BA22C(unk_1, 6);
        }
        host->unk50s -= 1;
        _chscorepoints_entrypoint_2(points, player, actor->position, 1);
        actorMarker_mark_delete(actor->unk0);
        sfx_playFadeShorthand((((u32) (rand_fBounded(0.45f, 0.65f) * 1023.0f) & 0x7FF) << 21) + 0x1FF800 + SFX_41F_ORANGE_SPLAT,
                      actor->position, 0x05DC0190);
        return 1;
    }

    return 0;
}

ActorData* chtrashcangame_entrypoint_2(void)
{
    return &D_808033A0_chtrashcangame;
}
void func_80802C40_chtrashcangame(Actor *actor)
{
    f32 deflect_pos[3];
    s32 unk_0;

    unk_0 = character_getActiveIndex();

    if (character_includedInTransformMask(unk_0, 0x400)) {
        ml_vec3f_assign_value(deflect_pos, actor->position[0], 1300.0f, actor->position[2]);
        deflect_pos[1] += 150.0f;
        _sudeflect_entrypoint_0(deflect_pos, 0.0f, 200.0f, 2);
    }
}

ActorData* chtrashcangame_entrypoint_3(void)
{
    return &D_808033E8_chtrashcangame;
}
void func_80802CC0_chtrashcangame(Actor *actor)
{
    _chdoormake_entrypoint_3(actor, actor->rotation[1], 90.0f, func_80103EF4(actor), 0x802,
                             0);
    _chdoormake_entrypoint_8(actor, 2);
    _chdoormake_entrypoint_5(actor, 2.0f);
}

ActorData* chtrashcangame_entrypoint_4(void)
{
    return &D_80803430_chtrashcangame;
}
