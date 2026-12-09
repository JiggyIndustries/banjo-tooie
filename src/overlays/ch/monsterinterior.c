#include "common.h"
#include "ch/introtext.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particle.h"
#include "core2/vtx/gclights.h"
#include "core2/gc/bound.h"
#include "core2/hudtimer.h"
#include "core2/collectable.h"
#include "core2/minigamerecords.h"
#include "core2/huditem.h"
#include "core2/gamestate.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/character.h"
#include "core2/musicplayer.h"
#include "core2/theme.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actorrotation.h"
#include "core2/1EDC7B0.h"
#include "core2/actormodel.h"
#include "core2/actorfloor.h"
#include "core2/actorlist.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actormove.h"
#include "core2/actorplayer.h"
#include "core2/sfxchannel.h"
#include "core2/sharedanim.h"
#include "core2/rand.h"
#include "gc/frontend.h"
#include "gc/goto.h"
#include "gc/statusDll.h"
#include "gl/cutDll.h"
#include "su/baddieDll.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/baddiefind.h"
#include "su/baddiejoy.h"
#include "su/baddiemulti.h"
#include "su/baddierouteDll.h"
#include "su/subgame.h"
#include "ch/scorepoints.h"
#include "su/multiscore.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ f32 unk18;
} MonsterinteriorData;

#define MONSTERINTERIOR_DATA(a) ((MonsterinteriorData *) (a)->actorData)

typedef struct {
    /* 0x000 */ s32 unk0;
    /* 0x004 */ s32 unk4;
    /* 0x008 */ s32 unk8;
    /* 0x00C */ s32 unkC;
    /* 0x010 */ SubGame unk10;
    /* 0x028 */ MultiScoreBoard unk28;
} MonsterinteriorMem;

typedef struct {
    /* 0x00 */ RouteResult route;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ u8 pad10[0x18];
    /* 0x28 */ f32 unk28;
} MonsterinteriorMem2;

extern void _sumultiscore_entrypoint_11(MultiScoreBoard *, s32, s32, f32);
void func_80800BC8_chmonsterinterior(Actor *actor, s32 size);
void func_80801114_chmonsterinterior(Actor *actor, s32 dialog_id, s32 arg);
s32 func_80801180_chmonsterinterior(Actor *actor, s32 dialog_id, s32 arg);
void func_80801930_chmonsterinterior(Actor *target, Unk80132ED0 *shooter);
void func_8080068C_chmonsterinterior(Actor *actor);
void func_8080078C_chmonsterinterior(Actor *actor, s32 dialog_id, s32 answer);
s32 func_80800C38_chmonsterinterior(Actor *actor, s32 *out_arg);
void func_80800A44_chmonsterinterior(Actor *controller, s32 size);
s32 func_808009C0_chmonsterinterior(Actor *actor, s32 request, s32 arg);
void func_808011BC_chmonsterinterior(Actor *actor);
f32 func_80801B7C_chmonsterinterior(s32 size);
f32 func_80801ADC_chmonsterinterior(s32 size, f32 *out_value);
s32 func_80801C78_chmonsterinterior(Actor *data);
s32 func_80801C1C_chmonsterinterior(Actor *data);

void func_808000BC_chmonsterinterior(Actor *actor);
void func_8080060C_chmonsterinterior(Actor *actor);
void func_8080003C_chmonsterinterior(Actor *actor);
s32 func_808002D4_chmonsterinterior(Actor *actor, s32 event, s32 arg);
void func_80800E0C_chmonsterinterior(Actor *actor);
void func_8080101C_chmonsterinterior(Actor *actor, GraphicsBuffers *player);
void func_80800DA4_chmonsterinterior(Actor *actor);
s32 func_80801050_chmonsterinterior(Actor *actor, s32 event, s32 arg);
void func_808014E8_chmonsterinterior(Actor *actor);
void func_808017E8_chmonsterinterior(Actor *arg0);
void func_808013D0_chmonsterinterior(Actor *actor);
s32 func_808017F0_chmonsterinterior(Actor *actor, s32 event, s32 arg);

s16 D_80801E50_chmonsterinterior[4] = {3, 2, 1, 0};
ActorAnimation D_80801E58_chmonsterinterior[5] = {
    {0.0f, 0, 0}, {1.0f, ASSET_361_ANIM_GERM_APPEAR, 0x4A}, {4.0f, ASSET_362_ANIM_GERM_MOVE, 9}, {1.0f, ASSET_361_ANIM_GERM_APPEAR, 0x92}, {1.0f, ASSET_361_ANIM_GERM_APPEAR, 9},
};
ActorData D_80801E80_chmonsterinterior = {MARKER_158_GENERIC, PROP_451_CHOMPAS_BELLY_CONTROLLER, 0, 1, NULL, func_808000BC_chmonsterinterior, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 1}}, func_8080060C_chmonsterinterior, NULL, 0x544, 0,
    func_8080003C_chmonsterinterior, actor_new, {{-32768, 1538}}, func_808002D4_chmonsterinterior,
    NULL};
ActorData D_80801EC8_chmonsterinterior = {MARKER_158_GENERIC, PROP_455_CHOMPAS_BELLY_MULTIPLAYER_CONTROLLER, 0xFFFF, 1, NULL, func_80800E0C_chmonsterinterior, func_80105834, func_8080101C_chmonsterinterior,
    0, 0, 0.0f, 0, 0, {{64, 1025}}, func_8080060C_chmonsterinterior, NULL, 0x544,
    0, func_80800DA4_chmonsterinterior, actor_new, {{-32768, 1026}}, func_80801050_chmonsterinterior,
    NULL};
ActorData D_80801F10_chmonsterinterior = {MARKER_2A6_CHOMPAS_BELLY_GERM, PROP_452_CHOMPAS_BELLY_GERM_3_POINTS, 0xFFFF, 1, NULL, func_808014E8_chmonsterinterior, func_80105834, actor_drawWithPreDrawEvent,
    0, 0, 0.0f, 0, 0, {{0, 292}}, func_808017E8_chmonsterinterior, func_80108ED0,
    0x2C, 0, func_808013D0_chmonsterinterior, actor_new, {{-32732, 4097}}, func_808017F0_chmonsterinterior,
    NULL};
ActorData D_80801F58_chmonsterinterior = {MARKER_2A6_CHOMPAS_BELLY_GERM, PROP_453_CHOMPAS_BELLY_GERM_2_POINTS, 0xFFFF, 1, NULL, func_808014E8_chmonsterinterior, func_80105834, actor_drawWithPreDrawEvent,
    0, 0, 0.0f, 0, 0, {{0, 292}}, func_808017E8_chmonsterinterior, func_80108ED0,
    0x2C, 0, func_808013D0_chmonsterinterior, actor_new, {{-32732, 4097}}, func_808017F0_chmonsterinterior,
    NULL};
ActorData D_80801FA0_chmonsterinterior = {MARKER_2A6_CHOMPAS_BELLY_GERM, PROP_454_CHOMPAS_BELLY_GERM_1_POINT, 0xFFFF, 1, NULL, func_808014E8_chmonsterinterior, func_80105834, actor_drawWithPreDrawEvent,
    0, 0, 0.0f, 0, 0, {{0, 292}}, func_808017E8_chmonsterinterior, func_80108ED0,
    0x2C, 0, func_808013D0_chmonsterinterior, actor_new, {{-32732, 4097}}, func_808017F0_chmonsterinterior,
    NULL};
u16 D_80801FE8_chmonsterinterior[4] = {ASSET_806_MODEL_GARBAGE_CREATURE_3, ASSET_804_MODEL_GARBAGE_CREATURE_2, ASSET_805_MODEL_GARBAGE_CREATURE_1, 0};
u16 D_80801FF0_chmonsterinterior[4] = {ASSET_99F_MODEL_MULTIPLAYER_GERM_3_POINTS, ASSET_99E_MODEL_MULTIPLAYER_GERM_2_POINTS, ASSET_99D_MODEL_MULTIPLAYER_GERM_1_POINT, 0};
s32 D_80801FF8_chmonsterinterior[3][3] = {{0, 0, 255}, {0, 255, 0}, {255, 0, 0}};
s16 D_8080201C_chmonsterinterior[10] = {19, SFX_4B2_UNKNOWN, 13, 166, 192, 1, 800, 2200, 0, 0};
s16 D_80802030_chmonsterinterior[10] = {19, SFX_60F_BANJO_LANDING_05, 13, 243, 268, 1, 800, 2200, 0, 0};
s16 D_80802044_chmonsterinterior[28] = {
    22, 4608, 21, 0, 204, 43, 179, 204, 34, 204, 307, 128, 153, 45, 600, 800, 39, -200, -200, 200,
    200, 14, 25, 50, 27, -1000, -800, 0
};
s16 D_8080207C_chmonsterinterior[8] = {19, SFX_41F_ORANGE_SPLAT, 24, 13, 243, 268, 0, 0};
s16 D_8080208C_chmonsterinterior[10] = {ASSET_922_MODEL_GERM_3_POINTS_PIECE, ASSET_921_MODEL_GERM_2_POINTS_PIECE, ASSET_920_MODEL_GERM_1_POINT_PIECE, 0, 0, 0, 0, 0, 0, 0};

ActorData* chmonsterinterior_entrypoint_0(void)
{
    return &D_80801E80_chmonsterinterior;
}
ActorData* chmonsterinterior_entrypoint_1(void)
{
    return &D_80801EC8_chmonsterinterior;
}
ActorData* chmonsterinterior_entrypoint_2(void)
{
    return &D_80801F10_chmonsterinterior;
}
ActorData* chmonsterinterior_entrypoint_3(void)
{
    return &D_80801F58_chmonsterinterior;
}
ActorData* chmonsterinterior_entrypoint_4(void)
{
    return &D_80801FA0_chmonsterinterior;
}
void func_8080003C_chmonsterinterior(Actor *actor)
{
    MonsterinteriorMem *data;
    data = actor_getAdditionalMem(actor, 0);
    if (!func_800F6438(character_getActiveIndex())) {
        actor_mark_delete(actor);
    } else {
        data->unk0 = 0;
        _susubgame_entrypoint_0(actor, &data->unk10, 0);
        _susubgame_entrypoint_11(0);
        actor->unk6C_0 = 0;
    }
}

void func_808000BC_chmonsterinterior(Actor *actor)
{
    MonsterinteriorMem *data;
    s32 player;
    f32 roll;
    s32 size;

    data = actor_getAdditionalMem(actor, 0);
    switch (actor->unk70_10) {
        case 3:
            player = character_getActiveIndex();
            func_800D2498(0xF7, data->unk0, 0);
            if (func_800CEAD0(actor->unk6C_0)) {
                data->unk8 = func_80800C38_chmonsterinterior(actor, &data->unkC);
                func_800F8300(player, 2, 0);
                func_800F7C0C(player, 0x5F, 0.0f);
                func_80101FDC(actor, 4);
                return;
            }
            if (timer_reachedZeroRepeating(&actor->unk58, rand_fBounded(0.5f, 1.0f))) {
                roll = rand_f();
                if (roll < 0.166666f) {
                    size = 0;
                } else if (roll < 0.5f) {
                    size = 1;
                } else {
                    size = 2;
                }
                actor_queueSpawnCall(actor, size);
            }
        case 1:
            break;
        case 4:
            if (_susubgame_entrypoint_9()) {
                _susubgame_entrypoint_5(actor, &data->unk10, 5, 1, 0);
                _subaddiedialog_entrypoint_11(actor->unk0, data->unk8,
                                              data->unkC, NULL, ZOOMBOX_SPRITE_B3_CHOMPASAURUS);
                func_80101FDC(actor, 5);
            }
            break;
        case 7:
            if (collectable_isCollected(JIGGY_2E_TDL_CHOMPAS_BELLY, TYPE_1_JIGGY)) {
                func_800F8300(character_getActiveIndex(), 2, 0);
                data->unk8 = ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN;
                data->unkC = 0x46;
                func_80101FDC(actor, 4);
            }
    }
}

s32 func_808002D4_chmonsterinterior(Actor *actor, s32 event, s32 arg)
{
    MonsterinteriorMem *data;
    s32 player;
    s32 dialog_id;

    data = actor_getAdditionalMem(actor, 0);
    switch (event) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_8080078C_chmonsterinterior(actor, ((s16 *) &arg)[0], ((s16 *) &arg)[1]);
            break;
        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            return func_808009C0_chmonsterinterior(actor, ((s16 *) &arg)[0],
                                                   ((s16 *) &arg)[1]);
        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_80800A44_chmonsterinterior(actor, arg);
            break;
        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg == 6) {
                _susubgame_entrypoint_4(actor, &data->unk10);
                func_800F7B9C(character_getActiveIndex(), 0x62);
                func_800F82D4(character_getActiveIndex(), 0);
                func_80101FDC(actor, 7);
                return 4;
            }
            return 3;
        case EVENT_49_MAP_LOADED:
            player = character_getActiveIndex();
            if (actor->unk70_10 != 1) {
                return 0;
            }
            if (_glcutDll_entrypoint_20() != 0) {
                actor_mark_delete(actor);
                return 0;
            }
            if (flag_getAndSetValue(FLAG_370_HAS_ENTERED_CHOMPAS_BELLY, 1) == 0) {
                func_800F49D4(player, (s32 (*)()) _bsfirstp_entrypoint_18, 0);
                _susubgame_entrypoint_6(actor, &data->unk10, 0, 0x20, 0);
                _chintrotext_entrypoint_2(1);
            } else {
                func_800F49D4(player, 0, 0);
                func_800F7B9C(player, 0x8F);
                func_800F7B9C(player, 0x63);
                func_800F7C58(player, 0x61, 0);
                _susubgame_entrypoint_5(actor, &data->unk10, 5, 1, 0);
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN, 0x46, 0, ZOOMBOX_SPRITE_B3_CHOMPASAURUS);
                func_800F82D4(character_getActiveIndex(), 2);
            }
            func_80101FDC(actor, 2);
            break;
        case EVENT_77_PLAYER_ENTERED_FIRST_PERSON:
            if (game_isReplayMinigame() != 0) {
                dialog_id = ASSET_181A_DIALOG_CHOMPASAURUS_BELLY_REPLAY_INTRO;
            } else {
                dialog_id = ASSET_17F2_DIALOG_CHOMPASAURUS_BELLY_INTRO;
            }
            _subaddiedialog_entrypoint_11(actor->unk0, dialog_id, 0x46, 0, ZOOMBOX_SPRITE_B3_CHOMPASAURUS);
            func_800F82D4(character_getActiveIndex(), 2);
            break;
        case EVENT_57_DIALOG_CAMERA_REQUEST:
            return _susubgame_entrypoint_3(actor, &data->unk10, arg & 0xFFFF,
                                           (arg & 0xFFFF0000) >> 0x10);
        case EVENT_59_SPAWN_QUEUE_CALL_2:
            dialog_id = arg;
            switch (dialog_id) {
                case 0xCEC:
                    func_8080068C_chmonsterinterior(actor);
                    _susubgame_entrypoint_4(actor, &data->unk10);
                    break;
                case 0xCEB:
                    _susubgame_entrypoint_4(actor, &data->unk10);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void func_8080060C_chmonsterinterior(Actor *actor)
{
    MonsterinteriorMem *data;
    data = actor_getAdditionalMem(actor, 0);
    if (func_800CEAA8(actor->unk6C_0)) {
        func_800CE88C(actor->unk6C_0, 0);
    }
    if (_susubgame_entrypoint_2(actor, &data->unk10)) {
        _susubgame_entrypoint_4(actor, &data->unk10);
    }
}

void func_8080068C_chmonsterinterior(Actor *actor)
{
    s32 i;
    s16 time_limit;

    _subaddiemulti_entrypoint_2();
    func_80101FDC(actor, 3);
    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
        if (game_isMultiplayer() == 0) {
            func_800F7B9C(i, 0x73);
            func_800F7C0C(i, 0x5F, -1.0f);
        } else {
            func_800F7C0C(i, 0x5F, -1.0f);
        }
    }
    time_limit = 60;
    func_800CE8D8(actor->unk6C_0, time_limit, time_limit);
    func_800CE88C(actor->unk6C_0, 1);
    actor->unk58 = 0.01f;
    func_800FDC28(0xC);
}

void func_8080078C_chmonsterinterior(Actor *actor, s32 dialog_id, s32 answer)
{
    MonsterinteriorMem *data;
    data = actor_getAdditionalMem(actor, 0);
    switch (dialog_id) {
        case ASSET_17F2_DIALOG_CHOMPASAURUS_BELLY_INTRO:
        case ASSET_181A_DIALOG_CHOMPASAURUS_BELLY_REPLAY_INTRO:
            if (answer > 0) {
                _susubgame_entrypoint_6(actor, &data->unk10, 3, 0x20, 0);
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_17F3_DIALOG_CHOMPASAURUS_BELLY_INSTRUCTIONS, 0x44, 0, ZOOMBOX_SPRITE_B3_CHOMPASAURUS);
                actor_queueSpawnCall(actor, 0);
            } else
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN, 7, 0, ZOOMBOX_SPRITE_B3_CHOMPASAURUS);
            _gcfrontend_entrypoint_9(0x6B);
            break;
        case ASSET_17F3_DIALOG_CHOMPASAURUS_BELLY_INSTRUCTIONS:
            _susubgame_entrypoint_5(actor, &data->unk10, 5, 1, 0);
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN, 7, 0, ZOOMBOX_SPRITE_B3_CHOMPASAURUS);
            break;
        case ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN:
            func_800F82D4(character_getActiveIndex(), 0);
            func_80101FDC(actor, 6);
            if (game_isReplayMinigame()) {
                if (answer > 0)
                    _gcfrontend_entrypoint_11();
                else
                    _gcfrontend_entrypoint_10();
            } else if (answer > 0)
                _gcgoto_entrypoint_1(0x123, 1);
            else
                actor_queueSpawnCall2(actor, 0xCEB);
            break;
        case ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN:
            actor_queueSpawnCall2(actor, 0xCEC);
            break;
        case ASSET_17FA_DIALOG_CHOMPASAURUS_BELLY_COMPLETE:
            _susubgame_entrypoint_6(actor, &data->unk10, 6, 0x20, 0);
            collectable_spawnItem(JIGGY_2E_TDL_CHOMPAS_BELLY, TYPE_1_JIGGY, 0, 1, 0);
            break;
        case ASSET_17F7_DIALOG_CHOMPASAURUS_BELLY_NEW_BEST_SCORE:
        case ASSET_1807_DIALOG_CHOMPASAURUS_BELLY_LOSE:
        case ASSET_1808_DIALOG_CHOMPASAURUS_BELLY_BELOW_BEST:
        case ASSET_1809_DIALOG_CHOMPASAURUS_BELLY_MATCH_BEST:
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN, 0x46, 0, ZOOMBOX_SPRITE_B3_CHOMPASAURUS);
    }
}

s32 func_808009C0_chmonsterinterior(Actor *actor, s32 request, s32 arg)
{
    MonsterinteriorMem *data;

    data = actor_getAdditionalMem(actor, 0);
    switch (request) {
        case ASSET_17F7_DIALOG_CHOMPASAURUS_BELLY_NEW_BEST_SCORE:
            return data->unk0;
        case ASSET_17F3_DIALOG_CHOMPASAURUS_BELLY_INSTRUCTIONS:
            return 0x4B;
        case ASSET_1808_DIALOG_CHOMPASAURUS_BELLY_BELOW_BEST:
        case ASSET_181A_DIALOG_CHOMPASAURUS_BELLY_REPLAY_INTRO:
            return minigameRecords_get(RECORD_85_CHOMPAS_BELLY_SCORE);
    }
    return 0;
}

// Spawns a target (ulcer) of the given size.
void func_80800A44_chmonsterinterior(Actor *controller, s32 size)
{
    Actor *target;
    f32 pos[3];
    f32 ground_y;
    s32 unk_0;
    s32 is_multi;
    MonsterinteriorMem *data;
    if (size == 0 || size == 1 || size == 2) {
        is_multi = game_isMultiplayer();
        data = actor_getAdditionalMem(controller, 0);
        if (_susubgame_entrypoint_2(controller, &data->unk10))
            ml_vec3f_copy(pos, controller->position);
        else
            func_800CD08C(controller->unk70_25 - 1, pos);
        pos[1] = controller->position[1];
        func_80105138(controller, pos, 200.0f, -200.0f, &ground_y);
        pos[1] = ground_y;
        unk_0 = rand_iBounded(0, 0x167);
        target = func_80108528(size + 0x452, pos, unk_0, &controller);
        target->unk3C = controller->unk0;
        target->unk64_20 = is_multi;
        target->actorData[5] = size;
        target->unk6C_0 = controller->unk6C_0;
        target->unk64_19 = _susubgame_entrypoint_2(controller, &data->unk10);
        target->unk70_24 = !is_multi;
        func_80800BC8_chmonsterinterior(target, size);
    }
}

// Ulcer target: model by size, rise, move along a route or steered by a player, sink, hit scoring.
void func_80800BC8_chmonsterinterior(Actor *actor, s32 size)
{
    if (game_isMultiplayer() != 0) {
        func_801032B0(actor, D_80801FF0_chmonsterinterior[size], actor->unk0->unk16);
        return;
    }

    func_801032B0(actor, D_80801FE8_chmonsterinterior[size], actor->unk0->unk16);
}

// Picks the end-of-game dialog and records the score.
s32 func_80800C38_chmonsterinterior(Actor *actor, s32 *out_arg)
{
    MonsterinteriorMem *data;
    s32 score;
    s32 dialog_id;
    s32 new_best;
    s32 reached_75;
    u32 jiggy_earned;
    s32 jiggy_collected;
    s32 is_multi;
    s32 record_result;

    data = actor_getAdditionalMem(actor, 0);
    score = data->unk0;
    jiggy_collected = collectable_isSpawned(JIGGY_2E_TDL_CHOMPAS_BELLY, TYPE_1_JIGGY);
    is_multi = game_isReplayMinigame();
    record_result = minigameRecords_submit(0, RECORD_85_CHOMPAS_BELLY_SCORE, score);
    new_best = record_result == 1 && (jiggy_collected || is_multi);
    reached_75 = score >= 75;
    jiggy_earned = reached_75 && !jiggy_collected && !is_multi;
    func_800FDC28(0);
    comusic_playTrack((jiggy_earned || new_best) ? 0x16 : 0x17);
    *out_arg = 6;

    if (jiggy_earned) {
        dialog_id = ASSET_17FA_DIALOG_CHOMPASAURUS_BELLY_COMPLETE;
    } else if (new_best) {
        dialog_id = ASSET_17F7_DIALOG_CHOMPASAURUS_BELLY_NEW_BEST_SCORE;

    } else if (!game_isReplayMinigame()) {
        if (jiggy_collected) {
            if (record_result == 0)
                dialog_id = ASSET_1809_DIALOG_CHOMPASAURUS_BELLY_MATCH_BEST;
            else
                dialog_id = ASSET_1808_DIALOG_CHOMPASAURUS_BELLY_BELOW_BEST;
        } else {
            dialog_id = ASSET_1807_DIALOG_CHOMPASAURUS_BELLY_LOSE;
        }
    } else {
        dialog_id = ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN;
        *out_arg = 0x46;
    }
    return dialog_id;
}

// Multiplayer mode: score board for up to 8 players, ranking with tie detection, winner dialogs.
void func_80800DA4_chmonsterinterior(Actor *actor)
{
    MonsterinteriorMem *data;

    data = actor_getAdditionalMem(actor, 0);
    _subaddiemulti_entrypoint_3(10);
    actor->unk6C_0 = 5;
    _sumultiscore_entrypoint_3(&data->unk28);
    _sumultiscore_entrypoint_4(&data->unk28, 8, 0, 1);
}

void func_80800E0C_chmonsterinterior(Actor *actor)
{
    MonsterinteriorMem *data;
    s32 unk_0;
    s32 size;
    s32 state;
    s32 count;
    f32 roll;
    f32 interval;

    data = actor_getAdditionalMem(actor, 0);
    _sumultiscore_entrypoint_6(&data->unk28);
    state = actor->unk70_10;
    switch (state) {
        case 1:
            if (!func_800C954C() && !flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTRO_TEXT)) {
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN, 7, 0, ZOOMBOX_SPRITE_B3_CHOMPASAURUS);
                func_80101FDC(actor, 2);
            }
            break;
        case 3:
            if (func_800CEAD0(actor->unk6C_0)) {
                func_808011BC_chmonsterinterior(actor);
            } else {
                count = _subaddiefind_entrypoint_9(PROP_453_CHOMPAS_BELLY_GERM_2_POINTS);
                state = _subaddiefind_entrypoint_9(PROP_452_CHOMPAS_BELLY_GERM_3_POINTS);

                if (_subaddiefind_entrypoint_9(PROP_454_CHOMPAS_BELLY_GERM_1_POINT) + state + count < 5) {
                    interval = rand_fBounded(0.5f, 1.0f);
                    if (timer_reachedZeroRepeating(&actor->unk58,
                                      interval / (f32) _gcstatusDll_entrypoint_11())) {
                        roll = rand_f();
                        if (roll < 0.25f) {
                            size = 0;
                        } else if (roll < 0.6f) {
                            size = 1;
                        } else {
                            size = 2;
                        }
                        actor_queueSpawnCall(actor, size);
                    }
                }
            }
            break;
        case 4:
            if (_susubgame_entrypoint_9()) {
                _susubgame_entrypoint_5(actor, &data->unk10, 5, 1, 0);
                _subaddiedialog_entrypoint_11(actor->unk0, data->unk8,
                                              data->unkC, 0, ZOOMBOX_SPRITE_B3_CHOMPASAURUS);
                func_80101FDC(actor, 5);
            }
    }
}

void func_8080101C_chmonsterinterior(Actor *actor, GraphicsBuffers *player)
{
    MonsterinteriorMem *data;
    data = actor_getAdditionalMem(actor, 0);
    _sumultiscore_entrypoint_12(&data->unk28, player, 1);
}

s32 func_80801050_chmonsterinterior(Actor *actor, s32 event, s32 arg)
{
    switch (event) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80801114_chmonsterinterior(actor, ((s16 *) &arg)[0], ((s16 *) &arg)[1]);
            break;
        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            return func_80801180_chmonsterinterior(actor, ((s16 *) &arg)[0],
                                                   ((s16 *) &arg)[1]);
        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_80800A44_chmonsterinterior(actor, arg);
            break;
        case EVENT_95_ACTOR_SPAWNED:
            _subaddiemulti_entrypoint_1(0, 0);
            func_800BF544(0, 0, 0);
            func_800BF544(1, 0, 0);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80801114_chmonsterinterior(Actor *actor, s32 dialog_id, s32 arg)
{
    switch (dialog_id) {
        case ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN:
            func_8080068C_chmonsterinterior(actor);
            break;
        case ASSET_17F8_DIALOG_CHOMPASAURUS_BELLY_MULTIPLAYER_WIN:
        case ASSET_17F9_DIALOG_CHOMPASAURUS_BELLY_MULTIPLAYER_DRAW:
            _subaddiemulti_entrypoint_2();
            func_80101FDC(actor, 6);
            _gcfrontend_entrypoint_10();
    }
}

s32 func_80801180_chmonsterinterior(Actor *actor, s32 dialog_id, s32 arg)
{
    if (dialog_id == ASSET_17F8_DIALOG_CHOMPASAURUS_BELLY_MULTIPLAYER_WIN) {
        MonsterinteriorMem *data;
        data = actor_getAdditionalMem(actor, 0);
        return data->unk4 + 1;
    }
    return 0;
}

// Multiplayer end of game: ranks the scores and picks the winner dialog.
void func_808011BC_chmonsterinterior(Actor *actor)
{
    MonsterinteriorMem *data;
    s32 scores[8];
    s32 best;
    s32 i;
    s32 j;
    s32 k;
    s32 tmp;
    s32 dialog_id;

    data = actor_getAdditionalMem(actor, 0);
    best = -1;
    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
        scores[i] = _sumultiscore_entrypoint_8(&data->unk28, i, 8);
        if (best < scores[i]) {
            best = scores[i];
        }
        func_800AA20C(i, scores[i]);
    }
    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
        if (best == scores[i]) {
            _sumultiscore_entrypoint_11(&data->unk28, i, 8, 3.0f);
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
        for (k = 0; _sumultiscore_entrypoint_8(&data->unk28, k, 8) != scores[0];
             k++) {
        }
        data->unk4 = k;
        dialog_id = ASSET_17F8_DIALOG_CHOMPASAURUS_BELLY_MULTIPLAYER_WIN;
    } else {
        dialog_id = ASSET_17F9_DIALOG_CHOMPASAURUS_BELLY_MULTIPLAYER_DRAW;
    }
    _subaddiemulti_entrypoint_1(0, 0);
    func_80101FDC(actor, 4);
    data->unk8 = dialog_id;
    data->unkC = 6;
}

void func_808013D0_chmonsterinterior(Actor *actor)
{
    MonsterinteriorMem2 *data;
    s32 size;
    data = actor_getAdditionalMem(actor, 0);
    size = MONSTERINTERIOR_DATA(actor)->unk14;
    func_8010A3E8(actor, 0.3f);
    data->unkC = 0;
    actor->position[1] -= 250.0f;
    MONSTERINTERIOR_DATA(actor)->unk10 = 0.6f;
    MONSTERINTERIOR_DATA(actor)->unk18 =
        func_80801ADC_chmonsterinterior(size, &data->unk28);
    actor->unk58 = func_80801B7C_chmonsterinterior(size);
    func_80102FDC(actor, rand_fBounded(0.6f, 0.8f));
    _subaddieDll_entrypoint_1(actor);
    _subaddierouteDll_entrypoint_3(actor, &data->route, actor->position);
    _subaddierouteDll_entrypoint_1(actor);
    if (actor->unk64_19) {
        actor->unk64_24 = 0;
        actor->unk58 = 5.5f;
    }
    func_8010D930(4, actor->unk70_0, actor->position,
                  D_8080201C_chmonsterinterior);
}

void func_808014E8_chmonsterinterior(Actor *actor)
{
    MonsterinteriorMem2 *data;
    f32 delta_time;
    f32 unk_0;
    f32 *unk_1;

    data = actor_getAdditionalMem(actor, 0);
    delta_time = time_getDelta();
    if (actor->unk70_10 != 4 && func_800CEAD0(actor->unk6C_0) && !actor->unk64_19) {
        actor_disableCollision(actor);
        func_80101FDC(actor, 4);
        _subaddiefade_entrypoint_3(actor);
    }
    switch (actor->unk70_10) {
        case 1:
            if (func_80801C1C_chmonsterinterior(actor)) {
                func_80101FDC(actor, 2);
            }
            break;
        case 2:
            func_8010C93C(actor, actor->position, 1.0f);
            unk_1 = &actor->unk54;
            if (actor->unk64_29) {
                unk_0 = _subaddiejoy_entrypoint_9(actor, unk_1, 3);
                MONSTERINTERIOR_DATA(actor)->unkC = data->unk28 * 1.4f;
                func_80102BF8(actor, 0.2f, 8.0f, 600.0f);
                func_8010C3A8(actor, 0x200025, unk_0);

            } else {
                if (_subaddierouteDll_entrypoint_4(actor)) {
                    _subaddierouteDll_entrypoint_7(actor, &data->route, actor->rotation[1],
                                                   actor->unk54, 400.0f, 0x4802);
                    data->unkC = data->route.flags;
                }

                _subaddierouteDll_entrypoint_6(actor, &data->route, data->unkC, 0x3F,
                                               0.4f, 20, 40);
                _subaddierouteDll_entrypoint_5(actor, &data->route, data->unkC, 0.2f,
                                               4.0f, 200.0f);
                MONSTERINTERIOR_DATA(actor)->unkC =
                    func_800F15F8(MONSTERINTERIOR_DATA(actor)->unkC, MONSTERINTERIOR_DATA(actor)->unk18,
                                  delta_time * 800.0f);

                if (!actor->unk64_19) {
                    func_8010B990(actor, 0x325);
                }
            }
            if (timer_reachedZero(&actor->unk58)) {
                func_80101FDC(actor, 3);
                MONSTERINTERIOR_DATA(actor)->unk10 = 0.6f;
                actor->unk64_24 = 0;
            }
            break;
        case 3:
            if (!actor->unk64_19 &&
                ml_map_f(MONSTERINTERIOR_DATA(actor)->unk10, 0.0f, 0.6f, 1.0f, 0.0f) > 0.3f) {
                func_8010D930(5, actor->unk70_0, actor->position,
                              D_80802030_chmonsterinterior);
                actor->unk64_19 = 1;
            }
            if (func_80801C78_chmonsterinterior(actor)) {
                actor_mark_delete(actor);
            }
        case 4:
            break;
    }
}

void func_808017E8_chmonsterinterior(Actor *arg0)
{
}
s32 func_808017F0_chmonsterinterior(Actor *actor, s32 event, s32 arg)
{
    ModelBin *data;

    switch (event) {
        case EVENT_40_ACTOR_KILLED:
            func_80801930_chmonsterinterior(actor, (Unk80132ED0 *) arg);
            break;
        case EVENT_99_GET_ANIMATIONS:
            event_setPointer(actor->unk64_20 ? 0 : D_80801E58_chmonsterinterior);
            break;
        case EVENT_1F_ACTOR_PRE_DRAW:
            data = *(ModelBin **) &arg;
            if (actor->unk64_20)
                func_8010DD20(actor, actor->unk6C_9 - 0x44B, data);
            else
                actor_predrawMethod(actor);
            break;
        case EVENT_29_MODEL_LOADED:
            if (actor->unk64_20)
                func_8010DC50(actor->unk6C_9 - 0x44B);
            break;
        case EVENT_2A_MODEL_UNLOADED:
            if (actor->unk64_20)
                func_8010DCB4(actor->unk6C_9 - 0x44B);
            break;
        default:
            return 0;
    }
    return 1;
}

// Hit handler of a target: plays effects, adds points, removes the target.
void func_80801930_chmonsterinterior(Actor *target, Unk80132ED0 *shooter)
{
    Actor *controller;
    MonsterinteriorMem *score;
    s32 unk_0;
    Emitter *unk_1;
    s32 player;
    f32 hit_pos[3];
    f32 score_pos[3];

    controller = actorList_getFromMarker(target->unk3C);
    score = actor_getAdditionalMem(controller, 0);
    if (game_isMultiplayer() != 0) {
        unk_0 = 2;
    } else {
        unk_0 = rand_iBounded(6, 8);
    }
    unk_1 = func_800B53A4(unk_0);
    player = _subaddiemulti_entrypoint_5(shooter);
    func_80103DFC(target, hit_pos);
    func_800BABB8(unk_1, hit_pos, hit_pos, 1.0f, D_80802044_chmonsterinterior);
    func_800BA670(unk_1, D_8080208C_chmonsterinterior[MONSTERINTERIOR_DATA(target)->unk14]);
    func_800BA22C(unk_1, unk_0);
    if (game_isMultiplayer() != 0) {
        _sumultiscore_entrypoint_7(&score->unk28, player, 8,
                                   D_80801E50_chmonsterinterior[MONSTERINTERIOR_DATA(target)->unk14]);
    } else {
        score->unk0 += D_80801E50_chmonsterinterior[MONSTERINTERIOR_DATA(target)->unk14];
    }
    func_8010D930(1, target->unk70_0, hit_pos,
                  D_8080207C_chmonsterinterior);
    func_80103DFC(target, score_pos);
    _chscorepoints_entrypoint_2(
        D_80801E50_chmonsterinterior[MONSTERINTERIOR_DATA(target)->unk14],
        player, score_pos, 1);
    actor_mark_delete(target);
    if (shooter->unk18_16) {
        event_sendToActorByMarker(shooter, EVENT_98_SHOT_SCORED, 0);
    }
}

f32 func_80801ADC_chmonsterinterior(s32 size, f32 *out_value)
{
    switch (size) {
        case 0:
            *out_value = 600.0f;
            return rand_fBounded(500.0f, 600.0f);
        case 1:
            *out_value = 450.0f;
            return rand_fBounded(350.0f, 450.0f);
        case 2:
            *out_value = 300.0f;
            return rand_fBounded(200.0f, 300.0f);
        default:
            return -1.0f;
    }
}

f32 func_80801B7C_chmonsterinterior(s32 size)
{
    switch (size) {
        case 0:
            return rand_fBounded(2.5f, 3.0f);
        case 1:
            return rand_fBounded(3.0f, 3.5f);
        case 2:
            return rand_fBounded(3.5f, 4.5f);
        default:
            return -1.0f;
    }
}

s32 func_80801C1C_chmonsterinterior(Actor *data)
{
    s32 done = timer_reachedZero(&MONSTERINTERIOR_DATA(data)->unk10);
    data->position[1] = func_800F12D4(MONSTERINTERIOR_DATA(data)->unk10, 0.0f, 0.6f, 0.0f, -250.0f);
    return done;
}

s32 func_80801C78_chmonsterinterior(Actor *data)
{
    s32 done = timer_reachedZero(&MONSTERINTERIOR_DATA(data)->unk10);
    data->position[1] = func_800F12D4(MONSTERINTERIOR_DATA(data)->unk10, 0.0f, 0.6f, -250.0f, 0.0f);
    return done;
}
