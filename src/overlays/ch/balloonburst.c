#include "common.h"
#include "core1/trig.h"
#include "core2/hudtimer.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/musicplayer.h"
#include "core2/theme.h"
#include "core2/actorlist.h"
#include "core2/rand.h"
#include "gc/statusDll.h"
#include "ca/pod.h"
#include "ch/introtext.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particle.h"
#include "core2/map/mapModel.h"
#include "core2/collectable.h"
#include "core2/minigamerecords.h"
#include "core2/huditem.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"
#include "core2/actormodel.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actorlayer.h"
#include "core2/sfxchannel.h"
#include "core2/sharedanim.h"
#include "gc/frontend.h"
#include "gc/goto.h"
#include "gl/cutDll.h"
#include "pl/camera.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/baddiefind.h"
#include "su/baddiemulti.h"
#include "su/subgame.h"
#include "ch/scorepoints.h"
#include "su/multiscore.h"

// The additional memory of actors 847 and 1100.
typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ SubGame unk18;
    /* 0x30 */ MultiScoreBoard unk30;
} BalloonburstMem;
extern void _sumultiscore_entrypoint_11(MultiScoreBoard *, s32, s32, f32);
void func_80800970_chballoonburst(Actor *actor, s32 unk_1);
void func_808011A8_chballoonburst(Actor *actor, s32 dialog_id, s32 choice);
s32 func_80801254_chballoonburst(Actor *actor, s32 dialog_id, s32 choice);
void func_80801290_chballoonburst(Actor *actor);
void func_80801338_chballoonburst(Actor *actor);
void func_80801948_chballoonburst(Actor *actor);
void func_80801A10_chballoonburst(Actor *actor);
void func_80801A50_chballoonburst(Actor *actor, s32 unk_1, s32 unk_2);
void func_80801ABC_chballoonburst(Actor *actor);
void func_80801AFC_chballoonburst(Actor *actor);
void func_80800BE8_chballoonburst(Actor *actor, s32 forced_color);
void func_80801B6C_chballoonburst(Actor *actor);
s32 func_80800A7C_chballoonburst(Actor *actor, s32 *dialog_arg);
void func_80800790_chballoonburst(Actor *actor);
void func_80800704_chballoonburst(Actor *actor, s32 unk_1, s32 arg);
u32 func_8080066C_chballoonburst(Actor *actor, s32 dialog_id, s32 choice);
void func_808003C4_chballoonburst(Actor *actor, s32 dialog_id, s32 choice);

void func_80800098_chballoonburst(Actor *actor);
void func_808008F0_chballoonburst(Actor *actor);
void func_80800024_chballoonburst(Actor *actor);
s32 func_808001FC_chballoonburst(Actor *actor, s32 event, s32 arg);
void func_80800F4C_chballoonburst(Actor *actor);
void func_808010D8_chballoonburst(Actor *actor, GraphicsBuffers *player);
void func_80800EDC_chballoonburst(Actor *actor);
s32 func_8080110C_chballoonburst(Actor *actor, s32 event, s32 payload);
void func_808015D4_chballoonburst(Actor *actor);
void func_8080154C_chballoonburst(Actor *actor);
s32 func_808017A4_chballoonburst(Actor *actor, s32 event, s32 arg);

ActorData D_80801C40_chballoonburst = {MARKER_2B1_BALLOON_BURST_CONTROLLER, PROP_34F_BALLOON_BURST_CONTROLLER, 0, 1, NULL, func_80800098_chballoonburst, func_80105834, func_8010A730,
    0, 0, 0.0f, 0, 0, {{64, 0}}, func_808008F0_chballoonburst, NULL, 0x54C, 0, func_80800024_chballoonburst,
    actor_new, {{-32768, 1538}}, func_808001FC_chballoonburst, NULL};
ActorData D_80801C88_chballoonburst = {MARKER_2B1_BALLOON_BURST_CONTROLLER, PROP_44C_BALLOON_BURST_MULTIPLAYER_CONTROLLER, 0xFFFF, 1, NULL, func_80800F4C_chballoonburst, func_80105834, func_808010D8_chballoonburst,
    0, 0, 0.0f, 0, 0, {{64, 1024}}, func_808008F0_chballoonburst, NULL, 0x54C, 0,
    func_80800EDC_chballoonburst, actor_new, {{-32768, 1026}}, func_8080110C_chballoonburst,
    NULL};
ActorData D_80801CD0_chballoonburst = {MARKER_2B2_BALLOON_BURST_BALLOON, PROP_350_BALLOON_BURST_BALLOON, 0xFFFF, 1, NULL, func_808015D4_chballoonburst, func_80105834, actor_drawWithPreDrawEvent,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, func_80108ED0, 0, 0, func_8080154C_chballoonburst,
    actor_new, {{-32736, 128}}, func_808017A4_chballoonburst, NULL};
s16 D_80801D18_chballoonburst[8] = {19, SFX_4FB_BURST, 24, 1, 2000, 5000, 0, 0};
s16 D_80801D28_chballoonburst[26] = {
    275, 29, ASSET_9E2_SPRITE_GOLD_SPARKLE, 22, 4096, 21, 0, 179, 43, 307, 409, 34, 76, 89, 38, 51, 14, 10, 20, 45, 1200,
    1500, 27, -100, -200, 0
};
s16 D_80801D5C_chballoonburst[30] = {
    275, 22, 4096, 21, 0, 204, 43, 307, 409, 34, 256, 256, 102, 153, 14, 10, 20, 45, 1200, 1500, 27,
    -100, -200, 39, 200, 200, 400, 400, 0, 0
};
s16 D_80801D98_chballoonburst[18] = {29, ASSET_9DD_SPRITE_SMOKE_1, 43, 512, 640, 34, 768, 896, 2048, 2560, 21, 0, 38, 25, 0, 7, 0, 0};
s16 D_80801DBC_chballoonburst[26] = {
    275, 29, ASSET_9E5_SPRITE_LIGHT_BLUE_SPARKLE, 27, 200, 800, 11, 120, 140, 100, 0, 35, 153, 43, 307, 358, 21, 0, 140, 22, 4608,
    30, -80, -80, 0, 0
};
s16 D_80801DF0_chballoonburst[6] = {19, SFX_3ED_BUBBLE_POP, 1, 1000, 2500, 0};
s16 D_80801DFC_chballoonburst[18] = {19, SFX_4FD_DEFLATE_LOOP, 13, 243, 268, 21, 0, 307, 51, 1, 1000, 2500, 0, 0, 0, 0, 0, 0};

ActorData* chballoonburst_entrypoint_0(void)
{
    return &D_80801C40_chballoonburst;
}
ActorData* chballoonburst_entrypoint_1(void)
{
    return &D_80801C88_chballoonburst;
}
ActorData* chballoonburst_entrypoint_2(void)
{
    return &D_80801CD0_chballoonburst;
}
void func_80800024_chballoonburst(Actor *actor)
{
    BalloonburstMem *state;
    state = actor_getAdditionalMem(actor, 0);
    flag_setValueFalse(WW_BALLOON_BURST_SPECIFIC_FLAG_0_RULES_ACTIVE);
    flag_setValueFalse(WW_BALLOON_BURST_SPECIFIC_FLAG_3_RULES_BLUE_BALLOON_EXPLAINED);
    flag_setValueFalse(WW_BALLOON_BURST_SPECIFIC_FLAG_2_RULES_GREEN_BALLOON_EXPLAINED);
    flag_setValueFalse(WW_BALLOON_BURST_SPECIFIC_FLAG_1_RULES_RED_BALLOON_EXPLAINED);
    actor->unk6C_0 = 0;
    state->unkC = 0;
    _susubgame_entrypoint_0(actor, &state->unk18, 0);
    _susubgame_entrypoint_11(0);
}

// Single-player controller update: waits for the intro, then the end dialogs.
void func_80800098_chballoonburst(Actor *actor)
{
    BalloonburstMem *state = actor_getAdditionalMem(actor, 0);

    switch (actor->unk70_10) {
        // Matching: empty block before the first case is needed for the match.
        if (1) {
        }
        case 3:
            func_800D24E8(0xC1, state->unk4, 0);
            if (timer_reachedZeroRepeating(&actor->unk58, rand_fBounded(0.5f, 1.0f)))
                actor_queueSpawnCall(actor, -1);
            if (func_800CEAD0(actor->unk6C_0)) {
                state->unk10 = func_80800A7C_chballoonburst(actor, &state->unk14);
                func_800F8300(character_getActiveIndex(), 2, 0);
                func_800F7C0C(character_getActiveIndex(), 0x5F, 0.0f);
                func_80101FDC(actor, 4);
            }
            break;
        case 4:
            if (_susubgame_entrypoint_9()) {
                _susubgame_entrypoint_5(actor, &state->unk18, 5, 1, 0);
                func_80101FDC(actor, 5);
                _subaddiedialog_entrypoint_11(actor->unk0, state->unk10,
                                              state->unk14, NULL, ZOOMBOX_SPRITE_22_GRUNTY);
            }
        case 1:
        case 2:
        case 5:
        case 6:
            break;
    }
}

s32 func_808001FC_chballoonburst(Actor *actor, s32 event, s32 arg)
{
    BalloonburstMem *state;
    state = actor_getAdditionalMem(actor, 0);
    switch (event) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_808003C4_chballoonburst(actor, ((s16 *) &arg)[0], ((s16 *) &arg)[1]);
            break;
        case EVENT_2F_ACTOR_DIALOG_EVENT:
            func_80800704_chballoonburst(actor, ((s16 *) &arg)[0], ((s16 *) &arg)[1]);
            break;
        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            return func_8080066C_chballoonburst(actor, ((s16 *) &arg)[0],
                                                ((s16 *) &arg)[1]);
        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_80800BE8_chballoonburst(actor, arg);
            break;
        case EVENT_0E_CAMERA_UPDATE:
            if (arg == 4 && actor->unk3C)
                _capod_entrypoint_19(actorList_getFromMarker(actor->unk3C)->position);
            return 3;
        case EVENT_32_PLAYER_GOTO_DONE:
            _subaddiedialog_entrypoint_11(actor->unk0, game_isReplayMinigame() ? ASSET_1118_DIALOG_GRUNTY_WW_BALLOON_BURST_REPLAY_INTRO : ASSET_10BE_DIALOG_GRUNTY_WW_BALLOON_BURST_INTRO, 0x46, 0,
                                          ZOOMBOX_SPRITE_22_GRUNTY);
            func_800F82D4(character_getActiveIndex(), 2);
            break;
        case EVENT_57_DIALOG_CAMERA_REQUEST:
            return _susubgame_entrypoint_3(actor, &state->unk18, arg & 0xFFFF,
                                           (arg & 0xFFFF0000) >> 16);
        case EVENT_95_ACTOR_SPAWNED:
            func_80800790_chballoonburst(actor);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_808003C4_chballoonburst(Actor *actor, s32 dialog_id, s32 choice)
{
    BalloonburstMem *state;
    s32 player;

    state = actor_getAdditionalMem(actor, 0);
    switch (dialog_id) {
        case ASSET_10BE_DIALOG_GRUNTY_WW_BALLOON_BURST_INTRO:

        case ASSET_1118_DIALOG_GRUNTY_WW_BALLOON_BURST_REPLAY_INTRO:
            if (choice > 0) {
                flag_setValueTrue(WW_BALLOON_BURST_SPECIFIC_FLAG_0_RULES_ACTIVE);
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_10BF_DIALOG_GRUNTY_WW_BALLOON_BURST_INSTRUCTIONS, 0x44, 0, ZOOMBOX_SPRITE_22_GRUNTY);
                actor_queueSpawnCall(actor, 0);
            } else {
                _plcamera_entrypoint_8(character_getActiveIndex());
                _susubgame_entrypoint_5(actor, &state->unk18, 5, 1, 0);
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN, 7, 0, ZOOMBOX_SPRITE_22_GRUNTY);
            }
            _gcfrontend_entrypoint_9(0x68);
            return;

        case ASSET_10BF_DIALOG_GRUNTY_WW_BALLOON_BURST_INSTRUCTIONS:
            _susubgame_entrypoint_5(actor, &state->unk18, 5, 1, 0);
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN, 7, 0, ZOOMBOX_SPRITE_22_GRUNTY);
            return;

        case ASSET_10C0_DIALOG_GRUNTY_WW_BALLOON_BURST_NEW_BEST_SCORE:

        case ASSET_10F8_DIALOG_GRUNTY_WW_BALLOON_BURST_LOSE:

        case ASSET_10F9_DIALOG_GRUNTY_WW_BALLOON_BURST_BEST_SCORE_NOT_BEATEN:

        case ASSET_10FA_DIALOG_GRUNTY_WW_BALLOON_BURST_BEST_SCORE_EQUALED:
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN, 0x46, 0, ZOOMBOX_SPRITE_22_GRUNTY);
            return;

        case ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN:
            player = character_getActiveIndex();
            func_800F82D4(player, 0);
            func_80101FDC(actor, 6);
            if (game_isReplayMinigame() != 0) {
                if (choice > 0) {
                    _gcfrontend_entrypoint_11();
                    return;
                }
                _gcfrontend_entrypoint_10();
                return;
            }
            if (choice > 0) {
                _gcgoto_entrypoint_1(0xE4, 1);
            } else {
                func_800F4CC0(player);
                _susubgame_entrypoint_4(actor, &state->unk18);
            }
            func_800F7C58(player, 0x5D, 0);
            return;

        case ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN:
            _susubgame_entrypoint_4(actor, &state->unk18);
            func_80800970_chballoonburst(actor, 0);
            return;

        case ASSET_10D2_DIALOG_GRUNTY_WW_BALLOON_BURST_WIN:
            _susubgame_entrypoint_4(actor, &state->unk18);
            func_800F82D4(character_getActiveIndex(), 0);
            _glcutDll_entrypoint_6(0xE1, 0x22);
    }
}

u32 func_8080066C_chballoonburst(Actor *actor, s32 dialog_id, s32 choice)
{
    u32 result;

    switch (dialog_id) {
        case ASSET_10BE_DIALOG_GRUNTY_WW_BALLOON_BURST_INTRO:
            return choice == 0 ? actor->unk74_7 : 0x32;
        case ASSET_10C0_DIALOG_GRUNTY_WW_BALLOON_BURST_NEW_BEST_SCORE:
        case ASSET_10F9_DIALOG_GRUNTY_WW_BALLOON_BURST_BEST_SCORE_NOT_BEATEN:
            return minigameRecords_get(RECORD_80_BALLOON_BURST_SCORE);
        case ASSET_1118_DIALOG_GRUNTY_WW_BALLOON_BURST_REPLAY_INTRO:
            if (choice == 0) {
                result = actor->unk74_7;
            } else {
                result = minigameRecords_get(RECORD_80_BALLOON_BURST_SCORE);
            }
            return result;
    }
    return 0;
}

void func_80800704_chballoonburst(Actor *actor, s32 unk_1, s32 arg)
{
    switch (arg) {
        case 1:
            actor_queueSpawnCall(actor, 1);
            flag_setValueTrue(WW_BALLOON_BURST_SPECIFIC_FLAG_3_RULES_BLUE_BALLOON_EXPLAINED);
            break;

        case 2:
            actor_queueSpawnCall(actor, 2);
            flag_setValueTrue(WW_BALLOON_BURST_SPECIFIC_FLAG_2_RULES_GREEN_BALLOON_EXPLAINED);
            break;

        case 3:
            flag_setValueTrue(WW_BALLOON_BURST_SPECIFIC_FLAG_1_RULES_RED_BALLOON_EXPLAINED);
            actor->unk3C = 0;
    }
}

void func_80800790_chballoonburst(Actor *actor)
{
    BalloonburstMem *state;
    s32 player;
    state = actor_getAdditionalMem(actor, 0);
    player = character_getActiveIndex();
    func_800BF744(1, 1);
    func_800BF744(2, 0);
    func_800F4CEC(player, 0x77);
    if ((actor->unk70_10 == 1)) {
        if (_susubgame_entrypoint_10(actor, 2, PROP_320_POINT_B_UNKNOWN, FLAG_1AE_DIALOG_WW_BALLOON_BURST_INSTRUCTIONS) != 0) {
            _chintrotext_entrypoint_2(1);
            _susubgame_entrypoint_6(actor, &state->unk18, 0, 0x20, 0);
        } else {
            _susubgame_entrypoint_5(actor, &state->unk18, 5, 1, 0);
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN, 5, 0, ZOOMBOX_SPRITE_22_GRUNTY);
            func_800F82D4(player, 2);
        }
        func_800F7C58(player, 0x5D, 1);
        func_80101FDC(actor, 2);
        return;
    }
    func_800F8300(player, 2, 0);
    _susubgame_entrypoint_5(actor, &state->unk18, 5, 1, 0);
    _subaddiedialog_entrypoint_11(actor->unk0, ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN, 0x46, 0, ZOOMBOX_SPRITE_22_GRUNTY);
}

void func_808008F0_chballoonburst(Actor *actor)
{
    BalloonburstMem *state;
    state = actor_getAdditionalMem(actor, 0);
    if (func_800CEAA8(actor->unk6C_0)) {
        func_800CE88C(actor->unk6C_0, 0);
    }
    if (_susubgame_entrypoint_2(actor, &state->unk18)) {
        _susubgame_entrypoint_4(actor, &state->unk18);
    }
}

void func_80800970_chballoonburst(Actor *actor, s32 unk_1)
{
    s32 i;
    _subaddiemulti_entrypoint_2();
    func_80101FDC(actor, 3);
    func_800D2770(0xC1, 0);
    func_800CE8D8(actor->unk6C_0, (f32) actor->unk74_7, actor->unk74_7);
    func_800CE88C(actor->unk6C_0, 1);
    flag_setValueFalse(WW_BALLOON_BURST_SPECIFIC_FLAG_0_RULES_ACTIVE);
    flag_setValueFalse(WW_BALLOON_BURST_SPECIFIC_FLAG_3_RULES_BLUE_BALLOON_EXPLAINED);
    flag_setValueFalse(WW_BALLOON_BURST_SPECIFIC_FLAG_2_RULES_GREEN_BALLOON_EXPLAINED);
    flag_setValueFalse(WW_BALLOON_BURST_SPECIFIC_FLAG_1_RULES_RED_BALLOON_EXPLAINED);
    func_800FDC28(0xC);
    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
        func_800F7B9C(i, 0x69);
        func_800F7C0C(i, 0x5F, -1.0f);
    }
}

// Evaluates the final score (target 50 for the jiggy) and picks the result dialog.
s32 func_80800A7C_chballoonburst(Actor *actor, s32 *dialog_arg)
{
    BalloonburstMem *state;
    s32 score;
    s32 dialog_id;
    s32 is_record;
    s32 reached_target;
    u32 earns_jiggy;
    s32 has_jiggy;
    s32 is_replay;
    s32 record_result;

    state = actor_getAdditionalMem(actor, 0);
    score = state->unk4;
    has_jiggy = collectable_isSpawned(JIGGY_19_WW_BALLOON_BURST, TYPE_1_JIGGY);
    is_replay = game_isReplayMinigame();
    record_result = minigameRecords_submit(0, RECORD_80_BALLOON_BURST_SCORE, score);
    is_record = record_result == 1 && (has_jiggy || is_replay);
    reached_target = score >= 50;
    earns_jiggy = reached_target && !has_jiggy && !is_replay;
    func_800FDC28(0);
    comusic_playTrack((earns_jiggy || is_record) ? 0x16 : 0x17);
    *dialog_arg = 6;
    if (earns_jiggy) {
        dialog_id = ASSET_10D2_DIALOG_GRUNTY_WW_BALLOON_BURST_WIN;
    } else if (is_record) {
        dialog_id = ASSET_10C0_DIALOG_GRUNTY_WW_BALLOON_BURST_NEW_BEST_SCORE;
    } else if (!game_isReplayMinigame()) {
        if (has_jiggy) {
            if (record_result == 0)
                dialog_id = ASSET_10FA_DIALOG_GRUNTY_WW_BALLOON_BURST_BEST_SCORE_EQUALED;
            else
                dialog_id = ASSET_10F9_DIALOG_GRUNTY_WW_BALLOON_BURST_BEST_SCORE_NOT_BEATEN;
        } else {
            dialog_id = ASSET_10F8_DIALOG_GRUNTY_WW_BALLOON_BURST_LOSE;
        }
    } else {
        dialog_id = ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN;
        *dialog_arg = 0x46;
    }
    return dialog_id;
}

void func_80800BE8_chballoonburst(Actor *actor, s32 forced_color)
{
    f32 pos[3];
    Actor *balloon;
    BalloonburstMem *state;
    f32 roll;
    s32 color;
    s32 unk_0;
    s32 multi;

    state = actor_getAdditionalMem(actor, 0);
    unk_0 = flag_getValue(WW_BALLOON_BURST_SPECIFIC_FLAG_0_RULES_ACTIVE);
    if (unk_0) {
        if (actor->unk3C) {
            ml_vec3f_copy(pos, actorList_getFromMarker(actor->unk3C)->position);
        } else {
            ml_vec3f_assign_value(pos, 1400.0f, 350.0f, -1400.0f);
        }
    } else {
        pos[0] = rand_fBounded(-1800.0f, 1800.0f);
        pos[1] = rand_fBounded(100.0f, 200.0f);
        pos[2] = rand_fBounded(-1800.0f, 1800.0f);
    }
    balloon = func_80108528(PROP_350_BALLOON_BURST_BALLOON, pos, (s32) rand_fBounded(0.0f, 360.0f), &actor);
    roll = rand_f();
    if (roll < 0.1666f) {
        color = 0;
    } else {
        if (roll < 0.5f) {
            color = 1;
        } else {
            color = 2;
        }
    }
    if (forced_color != -1) {
        color = forced_color;
    }
    balloon->actorData[4] = 2 - color;
    multi = state->unkC;
    balloon->unk64_20 = (multi == 0);
    switch (color) {
        case 0:
            func_80102424(balloon, 4);
            func_801032B0(balloon, ASSET_78C_MODEL_BALLOON_1, 0);
            balloon->unk54 = 350.0f;
            break;
        case 1:
            func_80102424(balloon, 3);
            func_801032B0(balloon, ASSET_78D_MODEL_BALLOON_2, 0);
            balloon->unk54 = 300.0f;
            break;
        case 2:
            func_80102424(balloon, 2);
            func_801032B0(balloon, ASSET_796_MODEL_BALLOON_3, 0);
            balloon->unk54 = 250.0f;
    }
    balloon->unk3C = actor->unk0;
    balloon->unk6C_0 = actor->unk6C_0;
    balloon->unk64_19 = state->unkC;
    if (unk_0) {
        balloon->unk54 = 50.0f;
        _susubgame_entrypoint_6(actor, &state->unk18, 4, 0xA0, 0);
        if (forced_color != -1 && actor->unk3C) {
            func_80801B6C_chballoonburst(actorList_getFromMarker(actor->unk3C));
        }
        actor->unk3C = balloon->unk0;
    }
}

void func_80800EDC_chballoonburst(Actor *actor)
{
    BalloonburstMem *state;
    state = actor_getAdditionalMem(actor, 0);
    actor->unk6C_0 = 5;
    state->unkC = 1;
    _subaddiemulti_entrypoint_3(0xA);
    _sumultiscore_entrypoint_3(&state->unk30);
    _sumultiscore_entrypoint_4(&state->unk30, 6, 0, 1);
}

void func_80800F4C_chballoonburst(Actor *actor)
{
    BalloonburstMem *state;
    state = actor_getAdditionalMem(actor, 0);
    _sumultiscore_entrypoint_6(&state->unk30);
    switch (actor->unk70_10) {
        case 1:
            if (!func_800C954C() && !flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTRO_TEXT)) {
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN, 7, 0, ZOOMBOX_SPRITE_22_GRUNTY);
                func_80101FDC(actor, 2);
            }
            return;
        case 3:
            if (_subaddiefind_entrypoint_9(PROP_350_BALLOON_BURST_BALLOON) < 8) {
                if (timer_reachedZeroRepeating(&actor->unk58,
                                  rand_fBounded(0.5f, 1.0f) / (f32) _gcstatusDll_entrypoint_11())) {
                    actor_queueSpawnCall(actor, -1);
                }
            }
            if (func_800CEAD0(actor->unk6C_0)) {
                func_80801338_chballoonburst(actor);
            }
            break;
        case 4:
            if (_susubgame_entrypoint_9()) {
                _susubgame_entrypoint_5(actor, &state->unk18, 5, 1, 0);
                _subaddiedialog_entrypoint_11(actor->unk0, state->unk10,
                                              state->unk14, 0, ZOOMBOX_SPRITE_22_GRUNTY);
                func_80101FDC(actor, 5);
            }
    }
}

void func_808010D8_chballoonburst(Actor *actor, GraphicsBuffers *player)
{
    BalloonburstMem *state;

    state = actor_getAdditionalMem(actor, 0);
    _sumultiscore_entrypoint_12(&state->unk30, player, 1);
}

s32 func_8080110C_chballoonburst(Actor *actor, s32 event, s32 payload)
{
    switch (event) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_808011A8_chballoonburst(actor, ((s16 *) &payload)[0], ((s16 *) &payload)[1]);
            break;
        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            return func_80801254_chballoonburst(actor, ((s16 *) &payload)[0], ((s16 *) &payload)[1]);
        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_80800BE8_chballoonburst(actor, -1);
            break;
        case EVENT_95_ACTOR_SPAWNED:
            func_80801290_chballoonburst(actor);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_808011A8_chballoonburst(Actor *actor, s32 dialog_id, s32 choice)
{
    s32 i;

    switch (dialog_id) {
        case ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN:
            func_80800970_chballoonburst(actor, 1);
            return;
        case ASSET_10CF_DIALOG_GRUNTY_WW_BALLOON_BURST_MULTIPLAYER_WINNER:;
        case ASSET_10D0_DIALOG_GRUNTY_WW_BALLOON_BURST_MULTIPLAYER_DRAW:
            i = 0;
            if (_gcstatusDll_entrypoint_11() > 0) {
                do {
                    func_800F7C58(i, 0x5D, 1);
                    i += 1;
                } while (i < _gcstatusDll_entrypoint_11());
            }
            _subaddiemulti_entrypoint_2();
            func_80101FDC(actor, 6);
            _gcfrontend_entrypoint_10();
    }
}

s32 func_80801254_chballoonburst(Actor *actor, s32 dialog_id, s32 choice)
{
    if (dialog_id == ASSET_10CF_DIALOG_GRUNTY_WW_BALLOON_BURST_MULTIPLAYER_WINNER) {
        BalloonburstMem *state;
        state = actor_getAdditionalMem(actor, 0);
        return state->unk8 + 1;
    }

    return 0;
}

void func_80801290_chballoonburst(Actor *actor)
{
    s32 i;

    func_800BF744(1, 1);
    func_800BF744(2, 0);
    func_800BF544(0, 0, 0);

    if (actor->unk70_10 == 1) {
        _subaddiemulti_entrypoint_1(2, 0);
    }


    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
            func_800F7C58(i, 0x5D, 1);
            func_800F4CEC(i, 0x77);
        }
}

void func_80801338_chballoonburst(Actor *actor)
{
    BalloonburstMem *state;
    s32 scores[8];
    s32 best;
    s32 i;
    s32 j;
    s32 k;
    s32 tmp;
    s32 dialog_id;

    state = actor_getAdditionalMem(actor, 0);
    best = -1;
    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
        scores[i] = _sumultiscore_entrypoint_8(&state->unk30, i, 6);

        if (best < scores[i]) {
            best = scores[i];
        }

        func_800AA20C(i, scores[i]);
    }
    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
        if (best == scores[i]) {
            _sumultiscore_entrypoint_11(&state->unk30, i, 6, 3.0f);
        }
    }
    for (j = 1; j < _gcstatusDll_entrypoint_11(); j++) {
        for (k = j; k > 0 && scores[k - 1] < scores[k]; k--) {
            tmp = scores[k];
            scores[k] = scores[k - 1];
            scores[k - 1] = tmp;
        }
    }
    comusic_playTrack(0x16);
    if (scores[0] != scores[1]) {
        // Matching: the empty loop body is needed for the match.
        for (k = 0; _sumultiscore_entrypoint_8(&state->unk30, k, 6) != scores[0];
             k++) {
        }
        state->unk8 = k;
        dialog_id = ASSET_10CF_DIALOG_GRUNTY_WW_BALLOON_BURST_MULTIPLAYER_WINNER;
    } else {
        dialog_id = ASSET_10D0_DIALOG_GRUNTY_WW_BALLOON_BURST_MULTIPLAYER_DRAW;
    }
    _subaddiemulti_entrypoint_1(0, 0);
    state->unk10 = dialog_id;
    state->unk14 = 6;
    func_80101FDC(actor, 4);
}

void func_8080154C_chballoonburst(Actor *actor)
{
    f32 dir;
    dir = rand_percentChance(0.5f) ? 1.0f : -1.0f;
    actor->unk50 = rand_fBounded(100.0f, 200.0f) * dir;
    _subaddiefade_entrypoint_2(actor);
    func_8010A800(actor, 2);
    func_80801AFC_chballoonburst(actor);
}

void func_808015D4_chballoonburst(Actor *actor)
{
    f32 dt;
    s32 reached_top;
    s32 unk_0;
    s32 unk_1;
    s32 can_burst;
    f32 scale;

    dt = time_getDelta();
    reached_top = 0;
    unk_0 = flag_getValue(WW_BALLOON_BURST_SPECIFIC_FLAG_0_RULES_ACTIVE);
    unk_1 = 0;
    can_burst = 1;
    if (func_800CEAD0(actor->unk6C_0)) {
        actor_disableCollision(actor);
    }
    actor->rotation[1] = ml_normalizeAngle_f(actor->rotation[1] + actor->unk50 * dt);
    if (actor->position[1] < 2800.0f) {
        actor->position[1] += dt * actor->unk54;
    } else {
        reached_top = 1;
    }
    if (_subaddiefade_entrypoint_0(actor) == 255) {
        func_8010A800(actor, 0);
    }
    switch (actor->unk70_10) {
        case 4:
            unk_1 = flag_getValue(WW_BALLOON_BURST_SPECIFIC_FLAG_3_RULES_BLUE_BALLOON_EXPLAINED);
            break;
        case 3:
            unk_1 = flag_getValue(WW_BALLOON_BURST_SPECIFIC_FLAG_2_RULES_GREEN_BALLOON_EXPLAINED);
            break;
        case 2:
            unk_1 = flag_getValue(WW_BALLOON_BURST_SPECIFIC_FLAG_1_RULES_RED_BALLOON_EXPLAINED);
            break;
        case 5:
            scale = ml_map_f(actor->unk58, 0.0f, 1.4f, 0.2f, 1.0f);
            can_burst = 0;
            func_80102FDC(actor, scale);
            if (timer_reachedZero_dupe(&actor->unk58)) {
                actor_disableCollision(actor);
                actor_mark_delete(actor);
                return;
            }
    }
    if (can_burst && ((!unk_0 && reached_top) || (unk_0 && unk_1))) {
        func_80801B6C_chballoonburst(actor);
    }
}

s32 func_808017A4_chballoonburst(Actor *actor, s32 event, s32 arg)
{
    BalloonburstMem *state;
    Unk80132ED0 *egg;
    s32 player;
    s32 points;
    switch (event) {
        case EVENT_40_ACTOR_KILLED:
            if ((s32) actor->unk70_10 >= 2 && (s32) actor->unk70_10 < 6) {
                egg = (*(Unk80132ED0 **) &arg);
                player = _subaddiemulti_entrypoint_5(egg);
                points = actor->actorData[4] + 1;
                state = actor_getAdditionalMem(actorList_getFromMarker(actor->unk3C), 0);

                if (state->unkC) {
                    _sumultiscore_entrypoint_7(&state->unk30, player, 6, points);
                } else {
                    state->unk4 += points;
                }

                _chscorepoints_entrypoint_2(points, player, actor->position, 1);
                func_80801948_chballoonburst(actor);
                actor_disableCollision(actor);
                actor_mark_delete(actor);

                if (egg->unk18_16) {
                    event_sendToActorByMarker(egg, EVENT_98_SHOT_SCORED, 0);
                }
            }
            break;
        case EVENT_29_MODEL_LOADED:
            if (actor->unk64_20) {
                func_8010DC50(4);
            }
            break;

        case EVENT_2A_MODEL_UNLOADED:
            if (actor->unk64_20) {
                func_8010DCB4(4);
            }
            break;

        case EVENT_1F_ACTOR_PRE_DRAW:
            player = arg;

            if (actor->unk64_20) {
                func_8010DD20(actor, 4, (ModelBin *) player);
            }

            else {
                actor_predrawMethod(actor);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80801948_chballoonburst(Actor *actor)
{
        func_8010D930(1, actor->unk70_0, actor->position,
                      D_80801D18_chballoonburst);
        if (actor->unk64_20) {
            func_80801A50_chballoonburst(actor, ASSET_771_MODEL_BALLOON_PART_1, 2);
            func_80801A50_chballoonburst(actor, ASSET_772_MODEL_BALLOON_PART_2, 3);
            func_80801A50_chballoonburst(actor, ASSET_773_MODEL_BALLOON_PART_3, 4);
            func_80801ABC_chballoonburst(actor);
            func_80801A10_chballoonburst(actor);
            return;
        }
        func_80801A50_chballoonburst(actor, ASSET_771_MODEL_BALLOON_PART_1, 2);
        func_80801A50_chballoonburst(actor, ASSET_772_MODEL_BALLOON_PART_2, 2);
        func_80801A50_chballoonburst(actor, ASSET_773_MODEL_BALLOON_PART_3, 2);
    }

void func_80801A10_chballoonburst(Actor *actor)
{
        f32 *pos;
        pos = actor->position;
        func_800BBCB8(pos, pos, actor->scale, 8,
                      D_80801D28_chballoonburst);
    }

void func_80801A50_chballoonburst(Actor *actor, s32 unk_1, s32 unk_2)
{
        Emitter *handle;
        f32 *pos;

        handle = func_800B53A4(unk_2);
        func_800BA670(handle, unk_1);
        pos = actor->position;
        func_800BABB8(handle, pos, pos, actor->scale,
                      D_80801D5C_chballoonburst);
        func_800BA22C(handle, unk_2);
    }

void func_80801ABC_chballoonburst(Actor *actor)
{
        func_800BBCB8(actor->position, NULL, actor->scale, 1,
                      D_80801D98_chballoonburst);
    }

void func_80801AFC_chballoonburst(Actor *actor)
{
        if (actor->unk64_20) {
            func_800BBCB8(actor->position, 0, actor->scale, 0xE, D_80801DBC_chballoonburst);
        }
        func_8010D930(4, actor->unk70_0, actor->position,
                      D_80801DF0_chballoonburst);
    }

void func_80801B6C_chballoonburst(Actor *actor)
{
        if (actor->unk70_10 != 5) {
            actor->unk58 = 1.4f;
            func_80102424(actor, 5);
            func_8010D930(5, actor->unk70_0, actor->position,
                          D_80801DFC_chballoonburst);
        }
    }
