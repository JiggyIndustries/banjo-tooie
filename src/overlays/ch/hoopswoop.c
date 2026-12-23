#include "common.h"
#include "core1/trig.h"
#include "core2/hudtimer.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/musicplayer.h"
#include "core2/theme.h"
#include "core2/actorlist.h"
#include "core2/rand.h"
#include "gc/statusDll.h"
#include "core2/1E837B0.h"
#include "su/multiscore.h"
#include "ba/model.h"
#include "core2/health.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particle.h"
#include "core2/map/mapModel.h"
#include "core2/vtx/gclights.h"
#include "core2/collectable.h"
#include "core2/minigamerecords.h"
#include "core2/huditem.h"
#include "core2/gamestate.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actormodel.h"
#include "core2/actorspline.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actorlayer.h"
#include "core2/sfxchannel.h"
#include "ch/introtext.h"
#include "ch/scorepoints.h"
#include "gc/cubesearch.h"
#include "gc/frontend.h"
#include "gc/goto.h"
#include "gl/cutDll.h"
#include "pl/camera.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/baddiefind.h"
#include "su/baddiemulti.h"
#include "su/subgame.h"

// size: 0xC
typedef struct {
    /* 0x0 */ s16 id : 15;
    /* 0x0 */ u16 used : 1;
    /* 0x2 */ s16 pos[3];
    /* 0x8 */ f32 timer;
} HoopEntry;
// The additional memory of actors 853 and 1098.
typedef struct {
    /* 0x000 */ s32 count;
    /* 0x004 */ s32 unk4;
    /* 0x008 */ s32 unk8;
    /* 0x00C */ s32 unkC;
    /* 0x010 */ s32 unk10;
    /* 0x014 */ HoopEntry entries[100];
    /* 0x4C4 */ SubGame unk4C4;
    /* 0x4DC */ MultiScoreBoard unk4DC;
    /* 0x9F8 */ f32 unk9F8;
} HoopswoopMem;
// The additional memory of actor 854.
typedef struct {
    /* 0x00 */ s32 unk0[8];
    /* 0x20 */ s32 unk20[8];
    /* 0x40 */ s32 unk40;
} HoopswoopHoopMem;
extern void _sumultiscore_entrypoint_11(MultiScoreBoard *, s32, s32, f32);
void func_80800094_chhoopswoop(Actor *param_0);
void func_80801494_chhoopswoop(Actor *param_0, s32 param_1, s32 param_2);
s32 func_80801500_chhoopswoop(Actor *param_0, s32 param_1, s32 param_2);
void func_8080153C_chhoopswoop(Actor *param_0);
void func_808015A4_chhoopswoop(Actor *param_0);
s32 func_80801A10_chhoopswoop(Actor *actor, s32 param_1, s32 param_2);
s32 func_80801AB4_chhoopswoop(Actor *param_0);
void func_80801D20_chhoopswoop(Actor *param_0, s32 param_1, s32 param_2);
void func_80801D8C_chhoopswoop(Actor *param_0);
void func_80801DCC_chhoopswoop(Actor *param_0);
void func_80800D28_chhoopswoop(Actor *param_0, s32 param_1);
s32 func_808007A4_chhoopswoop(Actor *param_0, s32 *param_1);
void func_80800C9C_chhoopswoop(Actor *param_0, s32 param_1, s32 param_2);
u32 func_80800C04_chhoopswoop(Actor *param_0, s32 param_1, s32 param_2);
void func_80800910_chhoopswoop(Actor *param_0, s32 param_1, s32 param_2);
void func_808004BC_chhoopswoop(Actor *param_0);

void func_80800024_chhoopswoop(Actor *param_0);
void func_8080016C_chhoopswoop(Actor *param_0);
s32 func_80800320_chhoopswoop(Actor *param_0, s32 param_1, s32 param_2);
void func_80800620_chhoopswoop(Actor *param_0);
void func_808006A0_chhoopswoop(Actor *param_0);
void func_80801130_chhoopswoop(Actor *param_0);
void func_808011DC_chhoopswoop(Actor *param_0);
void func_808013C4_chhoopswoop(Actor *param_0, GraphicsBuffers *param_1);
s32 func_808013F8_chhoopswoop(Actor *param_0, s32 param_1, s32 param_2);
void func_808017C4_chhoopswoop(Actor *param_0);
void func_80801838_chhoopswoop(Actor *param_0);
void func_80801A94_chhoopswoop(Actor *param_0, GraphicsBuffers *param_1);

ActorData D_80801EC0_chhoopswoop = {MARKER_2B7_HOOP_HURRY_CONTROLLER, PROP_355_HOOP_HURRY_CONTROLLER, 0, 1, NULL, func_8080016C_chhoopswoop, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{0, 0}}, func_80800620_chhoopswoop, NULL, 0x9FC, 0, func_80800024_chhoopswoop,
    actor_new, {{-32768, 1538}}, func_80800320_chhoopswoop, NULL};
ActorData D_80801F08_chhoopswoop = {MARKER_2B7_HOOP_HURRY_CONTROLLER, PROP_44A_HOOP_HURRY_MP_CONTROLLER, 0xFFFF, 1, NULL, func_808011DC_chhoopswoop, func_80105834, func_808013C4_chhoopswoop,
    0, 0, 0.0f, 0, 0, {{64, 1024}}, func_80800620_chhoopswoop, NULL, 0x9FC, 0, func_80801130_chhoopswoop,
    actor_new, {{-32768, 1026}}, func_808013F8_chhoopswoop, NULL};
ActorData D_80801F50_chhoopswoop = {MARKER_2B8_HOOP_HURRY_HOOP, PROP_356_HOOP_HURRY_HOOP, 0, 1, NULL, func_80801838_chhoopswoop, func_80105834, func_80801A94_chhoopswoop,
    0, 0, 0.0f, 0, 0, {{0, 2052}}, NULL, NULL, 0x44, 0, func_808017C4_chhoopswoop,
    actor_new, {{-32768, 130}}, func_80801A10_chhoopswoop, NULL};
s16 D_80801F98_chhoopswoop[12] = {19, SFX_4EE_DISAPPEAR, 13, 281, 307, 22, 18000, 1, 800, 1600, 0, 0};
s16 D_80801FB0_chhoopswoop[22] = {
    22, 4096, 21, 0, 204, 43, 192, 256, 34, 76, 89, 38, 51, 45, 400, 600, 13, 20, 27, -800, -600, 0
};
s16 D_80801FDC_chhoopswoop[18] = {19, SFX_4ED_APPEAR, 13, 281, 307, 22, 18000, 1, 800, 1600, 0, 0, 0, 0, 0, 0, 0, 0};

ActorData* chhoopswoop_entrypoint_0(void)
{
    return &D_80801EC0_chhoopswoop;
}

ActorData* chhoopswoop_entrypoint_1(void)
{
    return &D_80801F08_chhoopswoop;
}

ActorData* chhoopswoop_entrypoint_2(void)
{
    return &D_80801F50_chhoopswoop;
}

void func_80800024_chhoopswoop(Actor *param_0)
{
    s32 local_0;
    local_0 = character_getActiveIndex();
    func_800946C4(character_getPlayerState(local_0), 1);
    flag_setValueFalse(WW_HOOP_HURRY_SPECIFIC_FLAG_0_RULES_ACTIVE);
    flag_setValueFalse(WW_HOOP_HURRY_SPECIFIC_FLAG_3_RULES_BLUE_HOOP_EXPLAINED);
    flag_setValueFalse(WW_HOOP_HURRY_SPECIFIC_FLAG_2_RULES_GREEN_HOOP_EXPLAINED);
    flag_setValueFalse(WW_HOOP_HURRY_SPECIFIC_FLAG_1_RULES_RED_HOOP_EXPLAINED);
    param_0->unk6C_0 = 0;
    func_80800094_chhoopswoop(param_0);
    _susubgame_entrypoint_11(0);
}

void func_80800094_chhoopswoop(Actor *param_0)
{
    Prop *local_0[100];
    HoopswoopMem *local_1;
    s32 local_2;

    local_1 = actor_getAdditionalMem(param_0, 0);
    local_1->count = _gccubesearch_entrypoint_9(PROP_154_POINT_A_UNKNOWN, local_0, 100);
    for (local_2 = 0; local_2 < local_1->count; local_2++) {
        ml_vec3s_copy(local_1->entries[local_2].pos, local_0[local_2]->position);
        local_1->entries[local_2].id = local_0[local_2]->FlagOrRotation;
        local_1->entries[local_2].timer = 0.0f;
        local_1->entries[local_2].used = 0;
    }
}

void func_8080016C_chhoopswoop(Actor *param_0)
{
    HoopswoopMem *local_0;
    s32 local_1;

    local_0 = actor_getAdditionalMem(param_0, 0);
    switch (param_0->unk70_10) {
        case 3:
            local_1 = local_0->unk4;
            func_800D24E8(0xC2, local_1, 0);
            for (local_1 = 0; local_1 < local_0->count; local_1++) {
                timer_reachedZero_dupe(&local_0->entries[local_1].timer);
            }
            if (timer_reachedZeroRepeating(&param_0->unk58, rand_fBounded(0.5f, 1.0f)))
                actor_queueSpawnCall(param_0, -1);
            if (func_800CEAD0(param_0->unk6C_0)) {
                local_0->unkC = func_808007A4_chhoopswoop(param_0, &local_0->unk10);
                character_statetimer_set(character_getActiveIndex(), 3, 0.0f);
                func_800F8300(character_getActiveIndex(), 2, 0);
                local_0->unk9F8 = 3.0f;
                func_80101FDC(param_0, 4);
            }
            break;
        case 4:
            if (_susubgame_entrypoint_9() || timer_reachedZero(&local_0->unk9F8)) {
                _susubgame_entrypoint_5(param_0, &local_0->unk4C4, 5, 1, 0);
                func_80101FDC(param_0, 5);
                _subaddiedialog_entrypoint_11(param_0->unk0, local_0->unkC,
                                              local_0->unk10, NULL, ZOOMBOX_SPRITE_22_GRUNTY);
                // Matching: empty block needed for the match.
                if (param_0) {
                }
            }
        case 1:
        case 2:
        case 5:
        case 6:
            break;
    }
}

s32 func_80800320_chhoopswoop(Actor *param_0, s32 param_1, s32 param_2)
{
    HoopswoopMem *local_0;
    local_0 = actor_getAdditionalMem(param_0, 0);
    switch (param_1) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80800910_chhoopswoop(param_0, ((s16 *) &param_2)[0], ((s16 *) &param_2)[1]);
            break;
        case EVENT_2F_ACTOR_DIALOG_EVENT:
            func_80800C9C_chhoopswoop(param_0, ((s16 *) &param_2)[0], ((s16 *) &param_2)[1]);
            break;
        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            return func_80800C04_chhoopswoop(param_0, ((s16 *) &param_2)[0], ((s16 *) &param_2)[1]);
        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_80800D28_chhoopswoop(param_0, param_2);
            break;
        case EVENT_32_PLAYER_GOTO_DONE:
            _subaddiedialog_entrypoint_11(param_0->unk0, game_isReplayMinigame() ? ASSET_1119_DIALOG_GRUNTY_WW_HOOP_HURRY_REPLAY_INTRO : ASSET_10C1_DIALOG_GRUNTY_WW_HOOP_HURRY_INTRO, 0x46,
                                          param_0->position, ZOOMBOX_SPRITE_22_GRUNTY);
            func_800F82D4(character_getActiveIndex(), 2);
            break;
        case EVENT_57_DIALOG_CAMERA_REQUEST:
            return _susubgame_entrypoint_3(param_0, &local_0->unk4C4, param_2 & 0xFFFF,
                                           (param_2 & 0xFFFF0000) >> 16);
        case EVENT_95_ACTOR_SPAWNED:
            func_808004BC_chhoopswoop(param_0);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_808004BC_chhoopswoop(Actor *param_0)
{
    HoopswoopMem *local_0 = actor_getAdditionalMem(param_0, 0);

    func_800BF744(1, 0);
    func_800BF744(2, 1);
    if (game_isReplayMinigame())
        func_800A16BC(1);
    if (param_0->unk70_10 == 1) {
        if (_susubgame_entrypoint_10(param_0, 1, PROP_320_POINT_B_UNKNOWN, FLAG_1AD_DIALOG_WW_HOOP_HURRY_INSTRUCTIONS)) {
            _chintrotext_entrypoint_2(1);
            _susubgame_entrypoint_6(param_0, &local_0->unk4C4, 0, 0x20, 0);
        } else {
            _susubgame_entrypoint_5(param_0, &local_0->unk4C4, 5, 1, 0);
            _subaddiedialog_entrypoint_11(param_0->unk0, ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN, 7, param_0->position, ZOOMBOX_SPRITE_22_GRUNTY);
            func_800F82D4(character_getActiveIndex(), 2);
        }
        func_80101FDC(param_0, 2);
        return;
    }
    func_800F8300(character_getActiveIndex(), 2, 0);
    _susubgame_entrypoint_5(param_0, &local_0->unk4C4, 5, 1, 0);
    _subaddiedialog_entrypoint_11(param_0->unk0, ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN, 0x46, NULL, ZOOMBOX_SPRITE_22_GRUNTY);
}

void func_80800620_chhoopswoop(Actor *param_0)
{
    HoopswoopMem *local_0;
    local_0 = actor_getAdditionalMem(param_0, 0);
    if (func_800CEAA8(param_0->unk6C_0)) {
        func_800CE88C(param_0->unk6C_0, 0);
    }
    if (_susubgame_entrypoint_2(param_0, &local_0->unk4C4)) {
        _susubgame_entrypoint_4(param_0, &local_0->unk4C4);
    }
}

void func_808006A0_chhoopswoop(Actor *param_0)
{
    HoopswoopMem *local_0;
    s32 local_1;
    f32 local_2;

    local_0 = actor_getAdditionalMem(param_0, 0);
    local_2 = param_0->unk74_7;
    _subaddiemulti_entrypoint_2();
    for (local_1 = 0; local_1 < local_0->count; local_1++) {
        local_0->entries[local_1].timer = 0.0f;
        local_0->entries[local_1].used = 0;
    }
    func_80101FDC(param_0, 3);
    func_800D2770(0xC2, 0);
    func_800CE8D8(param_0->unk6C_0, local_2, (s32) local_2);
    func_800CE88C(param_0->unk6C_0, 1);
    flag_setValueFalse(WW_HOOP_HURRY_SPECIFIC_FLAG_0_RULES_ACTIVE);
    func_800FDC28(12);
}

// Decides the result dialog from the score; param_1 receives the dialog parameter.
s32 func_808007A4_chhoopswoop(Actor *param_0, s32 *param_1)
{
    HoopswoopMem *data;
    s32 score;
    s32 dialog;
    s32 new_record_bonus;
    s32 reached_goal;
    u32 won;
    s32 jiggy_collected;
    s32 replay_mode;
    s32 record_result;

    data = actor_getAdditionalMem(param_0, 0);
    score = data->unk4;
    jiggy_collected = collectable_isSpawned(JIGGY_15_WW_HOOP_HURRY, TYPE_1_JIGGY);
    replay_mode = game_isReplayMinigame();
    record_result = minigameRecords_submit(0, RECORD_81_HOOP_HURRY_SCORE, score);
    new_record_bonus = record_result == 1 && (jiggy_collected || replay_mode);
    reached_goal = score >= 30;
    won = reached_goal && !jiggy_collected && !replay_mode;
    func_800FDC28(0);
    comusic_playTrack((won || new_record_bonus) ? 0x16 : 0x17);
    *param_1 = 6;
    if (won) {
        dialog = ASSET_10D1_DIALOG_GRUNTY_WW_HOOP_HURRY_WIN;
    } else if (new_record_bonus) {
        dialog = ASSET_10C3_DIALOG_GRUNTY_WW_HOOP_HURRY_NEW_BEST_SCORE;
    } else if (!game_isReplayMinigame()) {
        if (jiggy_collected) {
            if (record_result == 0)
                dialog = ASSET_10F7_DIALOG_GRUNTY_WW_HOOP_HURRY_BEST_SCORE_EQUALED;
            else
                dialog = ASSET_10F6_DIALOG_GRUNTY_WW_HOOP_HURRY_BEST_SCORE_NOT_BEATEN;
        } else {
            dialog = ASSET_10F5_DIALOG_GRUNTY_WW_HOOP_HURRY_LOSE;
        }
    } else {
        dialog = ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN;
        *param_1 = 0x46;
    }
    return dialog;
}

void func_80800910_chhoopswoop(Actor *param_0, s32 param_1, s32 param_2)
{
    HoopswoopMem *local_0;
    Actor *local_1;

    local_0 = actor_getAdditionalMem(param_0, 0);
    switch (param_1) {
        case ASSET_10C1_DIALOG_GRUNTY_WW_HOOP_HURRY_INTRO:
        case ASSET_1119_DIALOG_GRUNTY_WW_HOOP_HURRY_REPLAY_INTRO:
            if (param_2 > 0) {
                flag_setValueTrue(WW_HOOP_HURRY_SPECIFIC_FLAG_0_RULES_ACTIVE);
                _susubgame_entrypoint_6(param_0, &local_0->unk4C4, 7, 0x20, 0);
                _subaddiedialog_entrypoint_11(param_0->unk0, ASSET_10C2_DIALOG_GRUNTY_WW_HOOP_HURRY_INSTRUCTIONS, 0x44, 0, ZOOMBOX_SPRITE_22_GRUNTY);
                actor_queueSpawnCall(param_0, 0);
            } else {
                _plcamera_entrypoint_8(character_getActiveIndex());
                _susubgame_entrypoint_5(param_0, &local_0->unk4C4, 5, 1, 0);
                _subaddiedialog_entrypoint_11(param_0->unk0, ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN, 7, 0, ZOOMBOX_SPRITE_22_GRUNTY);
            }
            flag_setValueTrue(FLAG_1AD_DIALOG_WW_HOOP_HURRY_INSTRUCTIONS);
            _gcfrontend_entrypoint_9(0x67);
            break;
        case ASSET_10C2_DIALOG_GRUNTY_WW_HOOP_HURRY_INSTRUCTIONS:
            _plcamera_entrypoint_8(character_getActiveIndex());
            _susubgame_entrypoint_5(param_0, &local_0->unk4C4, 5, 1, 0);
            _subaddiedialog_entrypoint_11(param_0->unk0, ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN, 7, 0, ZOOMBOX_SPRITE_22_GRUNTY);
            break;
        case ASSET_10C3_DIALOG_GRUNTY_WW_HOOP_HURRY_NEW_BEST_SCORE:
        case ASSET_10F5_DIALOG_GRUNTY_WW_HOOP_HURRY_LOSE:
        case ASSET_10F6_DIALOG_GRUNTY_WW_HOOP_HURRY_BEST_SCORE_NOT_BEATEN:
        case ASSET_10F7_DIALOG_GRUNTY_WW_HOOP_HURRY_BEST_SCORE_EQUALED:
            _subaddiedialog_entrypoint_11(param_0->unk0, ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN, 0x46, 0, ZOOMBOX_SPRITE_22_GRUNTY);
            break;
        case ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN:
            func_800F82D4(character_getActiveIndex(), 0);
            func_80101FDC(param_0, 6);
            if (game_isReplayMinigame()) {
                func_800A16BC(0);
                if (param_2 > 0) {
                    _gcfrontend_entrypoint_11();
                } else {
                    _gcfrontend_entrypoint_10();
                }
            } else if (param_2 > 0) {
                _gcgoto_entrypoint_1(0xE5, 1);
            } else {
                local_1 = _subaddiefind_entrypoint_2(PROP_21A_TURBO_TRAINERS, 0);
                if (local_1) {
                    _subaddiefade_entrypoint_3(local_1);
                    actor_disableCollision(local_1);
                }
                _susubgame_entrypoint_4(param_0, &local_0->unk4C4);
            }
            break;
        case ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN:
            _susubgame_entrypoint_4(param_0, &local_0->unk4C4);
            func_808006A0_chhoopswoop(param_0);
            break;
        case ASSET_10D1_DIALOG_GRUNTY_WW_HOOP_HURRY_WIN:
            _susubgame_entrypoint_4(param_0, &local_0->unk4C4);
            func_800F82D4(character_getActiveIndex(), 0);
            _glcutDll_entrypoint_6(0xE1, 0x21);
    }
}

u32 func_80800C04_chhoopswoop(Actor *param_0, s32 param_1, s32 param_2)
{
    u32 local_0;

    switch (param_1) {
        case ASSET_10C1_DIALOG_GRUNTY_WW_HOOP_HURRY_INTRO:
            return param_2 == 0 ? param_0->unk74_7 : 0x1E;
        case ASSET_10C3_DIALOG_GRUNTY_WW_HOOP_HURRY_NEW_BEST_SCORE:
        case ASSET_10F6_DIALOG_GRUNTY_WW_HOOP_HURRY_BEST_SCORE_NOT_BEATEN:
            return minigameRecords_get(RECORD_81_HOOP_HURRY_SCORE);
        case ASSET_1119_DIALOG_GRUNTY_WW_HOOP_HURRY_REPLAY_INTRO:
            if (param_2 == 0) {
                local_0 = param_0->unk74_7;
            } else {
                local_0 = minigameRecords_get(RECORD_81_HOOP_HURRY_SCORE);
            }
            return local_0;
    }
    return 0;
}

void func_80800C9C_chhoopswoop(Actor *param_0, s32 param_1, s32 param_2)
{
    switch (param_2) {
        case 1:
            actor_queueSpawnCall(param_0, 1);
            flag_setValueTrue(WW_HOOP_HURRY_SPECIFIC_FLAG_3_RULES_BLUE_HOOP_EXPLAINED);
            break;

        case 2:
            actor_queueSpawnCall(param_0, 2);
            flag_setValueTrue(WW_HOOP_HURRY_SPECIFIC_FLAG_2_RULES_GREEN_HOOP_EXPLAINED);
            break;

        case 3:
            flag_setValueTrue(WW_HOOP_HURRY_SPECIFIC_FLAG_1_RULES_RED_HOOP_EXPLAINED);
            param_0->unk3C = 0;
    }
}

void func_80800D28_chhoopswoop(Actor *param_0, s32 param_1)
{
    f32 pos[3];
    Actor *actor;
    HoopswoopMem *list;
    s32 idx;
    s32 found;
    s32 i;
    f32 r;
    s32 height;
    s32 flag;
    HoopswoopHoopMem *data;
    s32 sel;
    s32 snd;

    flag = flag_getValue(WW_HOOP_HURRY_SPECIFIC_FLAG_0_RULES_ACTIVE);
    list = actor_getAdditionalMem(param_0, 0);
    idx = rand_iBounded(0, list->count);
    if (flag) {
        ml_vec3f_assign_value(pos, 1400.0f, 260.0f, -1400.0f);
        idx = -1;
    } else {
        found = 0;
        for (i = 0; i < list->count; i++) {
            if (list->entries[idx].timer == 0.0f && !list->entries[idx].used) {
                found = 1;
                break;
            }
            idx++;
            if (idx >= list->count) {
                idx = 0;
            }
        }
        if (!found) {
            return;
        }
        ml_vec3s_to_vec3f(pos, list->entries[idx].pos);
    }
    actor = actor_spawnWithYaw_f32(PROP_356_HOOP_HURRY_HOOP, pos, list->entries[idx].id);
    data = actor_getAdditionalMem(actor, 0);
    _subaddiefade_entrypoint_2(actor);
    r = rand_f();
    if (r < 0.1666f) {
        sel = 0;
    } else if (r < 0.5f) {
        sel = 1;
    } else {
        sel = 2;
    }
    if (param_1 != -1) {
        sel = param_1;
    }
    data->unk40 = 2 - sel;
    switch (sel) {
        case 0:
            snd = game_isMultiplayer() ? ASSET_958_MODEL_MULTIPLAYER_HOOP_3_POINTS : ASSET_878_MODEL_WW_BLUE_HOOP;
            func_80103140(actor, snd, param_0->unk0->unk16);
            func_80102424(actor, 4);
            height = 100;
            actor->unk58 = 10.0f;
            break;
        case 1:
            snd = game_isMultiplayer() ? ASSET_957_MODEL_MULTIPLAYER_HOOP_2_POINTS : ASSET_877_MODEL_WW_GREEN_HOOP;
            func_80103140(actor, snd, param_0->unk0->unk16);
            func_80102424(actor, 3);
            height = 150;
            actor->unk58 = 10.0f;
            break;
        case 2:
            snd = game_isMultiplayer() ? ASSET_956_MODEL_MULTIPLAYER_HOOP_1_POINT : ASSET_7A1_MODEL_HOOP_3;
            func_80103140(actor, snd, param_0->unk0->unk16);
            func_80102424(actor, 2);
            height = 200;
            actor->unk58 = 10.0f;
    }
    if (!flag) {
        actor->position[1] = height + 80.0f;
    }
    actor->unk3C = param_0->unk0;
    actor->actorData[5] = idx;
    actor->unk6C_0 = param_0->unk6C_0;
    if (idx != -1) {
        list->entries[idx].used = 1;
    }
    if (flag) {
        actor->unk58 = 60.0f;
        if (param_0->unk3C != NULL) {
            event_sendToActorByMarker(param_0->unk3C, EVENT_4F_FINISHED, 1);
        }
        param_0->unk3C = actor->unk0;
    }
}

void func_80801130_chhoopswoop(Actor *param_0)
{
    HoopswoopMem *local_0;
    MultiScoreBoard *local_1;
    s32 local_2;

    local_0 = actor_getAdditionalMem(param_0, 0);
    param_0->unk6C_0 = 5;
    func_80800094_chhoopswoop(param_0);
    _subaddiemulti_entrypoint_3(0xA);
    local_1 = &local_0->unk4DC;
    _sumultiscore_entrypoint_3(local_1);
    _sumultiscore_entrypoint_4(local_1, 7, 0, 1);
    for (local_2 = 0; local_2 < _gcstatusDll_entrypoint_11(); local_2++) {
        func_800946C4(character_getPlayerState(local_2), 1);
    }
}

void func_808011DC_chhoopswoop(Actor *param_0)
{
    HoopswoopMem *local_2;
    s32 local_0;
    HoopEntry *local_3;
    f32 local_1;

    local_2 = actor_getAdditionalMem(param_0, 0);
    _sumultiscore_entrypoint_6(&local_2->unk4DC);
    switch (param_0->unk70_10) {
        case 1:
            if (!func_800C954C() && !flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTRO_TEXT)) {
                _subaddiedialog_entrypoint_11(param_0->unk0, ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN, 7, NULL, ZOOMBOX_SPRITE_22_GRUNTY);
                func_80101FDC(param_0, 2);
            }
            break;
        case 3:
            for (local_0 = 0; local_0 < local_2->count; local_0++) {
                local_3 = &local_2->entries[local_0];
                timer_reachedZero_dupe(&local_3->timer);
            }
            if (_subaddiefind_entrypoint_9(PROP_356_HOOP_HURRY_HOOP) < 5) {
                local_1 = rand_fBounded(0.5f, 1.0f);
                if (timer_reachedZeroRepeating(&param_0->unk58, local_1 / (f32) _gcstatusDll_entrypoint_11())) {
                    actor_queueSpawnCall(param_0, -1);
                }
            }
            if (func_800CEAD0(param_0->unk6C_0)) {
                func_808015A4_chhoopswoop(param_0);
            }
            break;
        case 4:
            if (_susubgame_entrypoint_9() || timer_reachedZero(&local_2->unk9F8)) {
                _susubgame_entrypoint_5(param_0, &local_2->unk4C4, 5, 1, 0);
                _subaddiedialog_entrypoint_11(param_0->unk0, local_2->unkC,
                                              local_2->unk10, NULL, ZOOMBOX_SPRITE_22_GRUNTY);
                func_80101FDC(param_0, 5);
            }
    }
}

void func_808013C4_chhoopswoop(Actor *param_0, GraphicsBuffers *param_1)
{
    HoopswoopMem *temp = actor_getAdditionalMem(param_0, 0);
    _sumultiscore_entrypoint_12(&temp->unk4DC, param_1, 1);
}

s32 func_808013F8_chhoopswoop(Actor *param_0, s32 param_1, s32 param_2)
{
    switch (param_1) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80801494_chhoopswoop(param_0, ((s16 *) &param_2)[0], ((s16 *) &param_2)[1]);
            break;
        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            return func_80801500_chhoopswoop(param_0, ((s16 *) &param_2)[0], ((s16 *) &param_2)[1]);
        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_80800D28_chhoopswoop(param_0, -1);
            break;
        case EVENT_95_ACTOR_SPAWNED:
            func_8080153C_chhoopswoop(param_0);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80801494_chhoopswoop(Actor *param_0, s32 param_1, s32 param_2)
{
    switch (param_1) {
        case ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN:
            func_808006A0_chhoopswoop(param_0);
            break;

        case ASSET_10CD_DIALOG_GRUNTY_WW_HOOP_HURRY_MULTIPLAYER_WINNER:

        case ASSET_10CE_DIALOG_GRUNTY_WW_HOOP_HURRY_MULTIPLAYER_DRAW:
            _subaddiemulti_entrypoint_2();
            func_80101FDC(param_0, 6);
            _gcfrontend_entrypoint_10();
    }
}

s32 func_80801500_chhoopswoop(Actor *param_0, s32 param_1, s32 param_2)
{
    if (param_1 == ASSET_10CD_DIALOG_GRUNTY_WW_HOOP_HURRY_MULTIPLAYER_WINNER) {
        HoopswoopMem *local_0;
        local_0 = actor_getAdditionalMem(param_0, 0);
        return local_0->unk8 + 1;
    }
    return 0;
}

void func_8080153C_chhoopswoop(Actor *param_0)
{
    func_800BF744(1, 0);
    func_800BF744(2, 1);
    func_800BF544(0, 0, 0);
    if (param_0->unk70_10 == 1) {
        _subaddiemulti_entrypoint_1(0, 0);
    }
}

void func_808015A4_chhoopswoop(Actor *param_0)
{
    HoopswoopMem *local_1;
    s32 local_0[8];
    s32 local_2;
    s32 local_3;
    s32 local_4;
    s32 local_8;
    s32 local_5;
    s32 local_7;

    local_1 = actor_getAdditionalMem(param_0, 0);
    local_2 = -1;
    for (local_3 = 0; local_3 < _gcstatusDll_entrypoint_11(); local_3++) {
        local_0[local_3] = _sumultiscore_entrypoint_8(&local_1->unk4DC, local_3, 7);
        if (local_2 < local_0[local_3]) {
            local_2 = local_0[local_3];
        }
        func_800AA20C(local_3, local_0[local_3]);
    }
    for (local_3 = 0; local_3 < _gcstatusDll_entrypoint_11(); local_3++) {
        if (local_2 == local_0[local_3]) {
            _sumultiscore_entrypoint_11(&local_1->unk4DC, local_3, 7, 3.0f);
        }
    }
    for (local_4 = 1; local_4 < _gcstatusDll_entrypoint_11(); local_4++) {
        for (local_8 = local_4; local_8 > 0 && local_0[local_8 - 1] < local_0[local_8]; local_8--) {
            local_5 = local_0[local_8];
            local_0[local_8] = local_0[local_8 - 1];
            local_0[local_8 - 1] = local_5;
        }
    }
    comusic_playTrack(0x16);
    if (local_0[0] != local_0[1]) {
        for (local_8 = 0; _sumultiscore_entrypoint_8(&local_1->unk4DC, local_8, 7) != local_0[0];
             local_8++) {
        }
        local_1->unk8 = local_8;
        local_7 = ASSET_10CD_DIALOG_GRUNTY_WW_HOOP_HURRY_MULTIPLAYER_WINNER;
    } else {
        local_7 = ASSET_10CE_DIALOG_GRUNTY_WW_HOOP_HURRY_MULTIPLAYER_DRAW;
    }
    _subaddiemulti_entrypoint_1(0, 0);
    local_1->unkC = local_7;
    local_1->unk10 = 6;
    local_1->unk9F8 = 3.0f;
    func_80101FDC(param_0, 4);
}

void func_808017C4_chhoopswoop(Actor *param_0)
{
    f32 local_0;

    if (rand_percentChance(0.5f)) {
        local_0 = 1.0f;
    } else {
        local_0 = -1.0f;
    }
    param_0->unk50 = rand_fBounded(50.0f, 100.0f) * local_0;
    func_80801D8C_chhoopswoop(param_0);
}

void func_80801838_chhoopswoop(Actor *param_0)
{
    f32 local_0;
    s32 local_1;
    s32 local_2;
    s32 local_3;
    s32 local_4;

    local_0 = time_getDelta();
    local_2 = flag_getValue(WW_HOOP_HURRY_SPECIFIC_FLAG_0_RULES_ACTIVE);
    local_3 = 0;
    local_4 = 1;
    func_8010A800(param_0, (_subaddiefade_entrypoint_0(param_0) == 255) ? 1 : 0);
    local_1 = timer_reachedZero_dupe(&param_0->unk58);
    if (!local_2 && func_800CEAD0(param_0->unk6C_0)) {
        param_0->unk64_20 = 1;
    }
    switch (param_0->unk70_10) {
        case 4:
            local_3 = flag_getValue(WW_HOOP_HURRY_SPECIFIC_FLAG_3_RULES_BLUE_HOOP_EXPLAINED);
            break;
        case 3:
            local_3 = flag_getValue(WW_HOOP_HURRY_SPECIFIC_FLAG_2_RULES_GREEN_HOOP_EXPLAINED);
            break;
        case 2:
            local_3 = flag_getValue(WW_HOOP_HURRY_SPECIFIC_FLAG_1_RULES_RED_HOOP_EXPLAINED);
            break;
        case 5:
            local_4 = 0;
            if (!_subaddiefade_entrypoint_0(param_0)) {
                func_80801DCC_chhoopswoop(param_0);
                actor_mark_delete(param_0);
                return;
            }
    }
    if (!local_2)
        func_80801AB4_chhoopswoop(param_0);
    param_0->rotation[2] = ml_normalizeAngle_f(param_0->rotation[2] + param_0->unk50 * local_0);
    if (local_4 && ((!local_2 && (local_1 != 0 || param_0->unk64_20)) || (local_2 && local_3))) {
        func_80801A10_chhoopswoop(param_0, EVENT_4F_FINISHED, local_1 != 0 && !local_2);
    }
}

s32 func_80801A10_chhoopswoop(Actor *actor, s32 param_1, s32 param_2)
{
    if (param_1 == EVENT_4F_FINISHED) {
        if (actor->unk70_10 != 5) {
            if (param_2 != 0) {
                func_8010D930(5, actor->unk70_0, actor->position,
                              D_80801F98_chhoopswoop);
            }
            _subaddiefade_entrypoint_5(actor);
            func_80101FDC(actor, 5);
        }
        return 1;
    }
    return 0;
}

void func_80801A94_chhoopswoop(Actor *param_0, GraphicsBuffers *param_1)
{
    actor_draw(param_0, param_1);
}

s32 func_80801AB4_chhoopswoop(Actor *param_0)
{
    f32 local_0[3];
    s32 local_1;
    f32 local_4;
    s32 local_5;
    HoopswoopMem *local_2;
    HoopswoopHoopMem *local_6;
    f32 local_3[3];
    s32 local_7;

    local_2 = actor_getAdditionalMem(actorList_getFromMarker(param_0->unk3C), 0);
    local_4 = func_80103F38(param_0, 0);
    if (param_0->unk64_20)
        return 0;
    local_6 = actor_getAdditionalMem(param_0, 0);
    // BUG: local_1 is only worked out inside the hoop, but recorded for every player.
#ifdef AVOID_UB
    local_1 = 0;
#endif
    for (local_5 = 0; local_5 < _gcstatusDll_entrypoint_11(); local_5++) {
        // Matching: empty block needed for the match.
        if (1) {
        }
        if (func_800F6438(local_5)) {
            character_getCoords(local_5, local_0);
            local_0[1] += 50.0f;
            ml_vec3f_subtract(local_0, param_0->position);
            if (local_6->unk20[local_5] && ml_vec3f_magnitude_sq(local_0) < local_4 * local_4) {
                ml_vec3f_assign_value(local_3, 0.0f, 0.0f, 1.0f);
                ml_vec3f_yaw_rotate_copy(local_3, local_3, param_0->rotation[1]);
                local_1 = (ml_vec3f_dot_product(local_0, local_3) >= 0) ? 1 : -1;
                if (local_1 == -local_6->unk0[local_5]) {
                    local_7 = local_6->unk40 + 1;
                    if (game_isMultiplayer()) {
                        _sumultiscore_entrypoint_7(&local_2->unk4DC, local_5, 7, local_7);
                    } else {
                        local_2->unk4 += local_7;
                        func_80801D20_chhoopswoop(param_0, ASSET_9E2_SPRITE_GOLD_SPARKLE, 0xA);
                    }
                    param_0->unk64_20 = 1;
                    _chscorepoints_entrypoint_2(local_7, local_5, param_0->position, 1);
                    return 1;
                }
            }
            local_6->unk20[local_5] = 1;
            local_6->unk0[local_5] = local_1;
        }
    }
    return 0;
}

void func_80801D20_chhoopswoop(Actor *param_0, s32 param_1, s32 param_2)
{
    Emitter *local_0;
    s16 *local_1 = D_80801FB0_chhoopswoop;
    local_0 = func_800B53A4(param_2);
    func_800BABB8(local_0, param_0->position, param_0->position, 1.0f, local_1);
    func_800BA3FC(local_0, param_1);
    func_800BA22C(local_0, param_2);
}

void func_80801D8C_chhoopswoop(Actor *param_0)
{
    func_8010D930(4, param_0->unk70_0, param_0->position,
                  D_80801FDC_chhoopswoop);
}

void func_80801DCC_chhoopswoop(Actor *param_0)
{
    Actor *local_0;
    Unk80132ED0 **local_1 = &param_0->unk3C;
    local_0 = actorList_getFromMarker(*local_1);
    if (param_0->actorData[5] != -1) {
        HoopswoopMem *local_2 = actor_getAdditionalMem(local_0, 0);
        local_2->entries[param_0->actorData[5]].used = 0;
        local_2->entries[param_0->actorData[5]].timer = 5.0f;
    }
}
