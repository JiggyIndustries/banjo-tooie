#include "common.h"
#include "core1/trig.h"
#include "core2/hudtimer.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/musicplayer.h"
#include "core2/theme.h"
#include "core2/rand.h"
#include "ba/activeplayer.h"
#include "core2/particle/particle.h"
#include "core2/map/mapModel.h"
#include "core2/sfx/source.h"
#include "core2/collectable.h"
#include "core2/minigamerecords.h"
#include "core2/huditem.h"
#include "core2/viewport.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actorrotation.h"
#include "core2/actormodel.h"
#include "core2/actorlist.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actorplayer.h"
#include "core2/sharedanim.h"
#include "gc/frontend.h"
#include "gc/goto.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/baddiemarker.h"
#include "su/baddiemulti.h"
#include "su/subgame.h"
#include "ch/scorepoints.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
} WaspnestgameData;

#define WASPNESTGAME_DATA(a) ((WaspnestgameData *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ u8 pad10[0xC];
    /* 0x1C */ s32 unk1C;
} WaspnestgameData2;

#define WASPNESTGAME2_DATA(a) ((WaspnestgameData2 *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 pos[2][3];
    /* 0x18 */ f32 distance[2];
    /* 0x20 */ u8 sfx[2];
    /* 0x22 */ u8 pad22[2];
    /* 0x24 */ SubGame unk24;
    /* 0x3C */ f32 nests[3][3];
} WaspnestgameMem;
void func_80800B80_chwaspnestgame(Actor *actor);
void func_80800D7C_chwaspnestgame(Actor *controller, s32 nest);
s32 func_80800DE4_chwaspnestgame(Actor *controller, s32 phase);
void func_80800C7C_chwaspnestgame(Actor *controller, s32 type);
s32 func_80800EB8_chwaspnestgame(Actor *controller, s32 dialog_id, s32 arg);
void func_80800F98_chwaspnestgame(Actor *controller, s32 dialog_id, s32 answer);
void func_80801D28_chwaspnestgame(Actor *actor);

void func_8080047C_chwaspnestgame(Actor *this);
void func_80800400_chwaspnestgame(Actor *actor);
void func_808002EC_chwaspnestgame(Actor *actor);
s32 func_80800724_chwaspnestgame(Actor *actor, s32 msg, s32 arg);
void func_80801A10_chwaspnestgame(Actor *actor);
void func_808019D4_chwaspnestgame(Actor *actor);
void func_80801954_chwaspnestgame(Actor *actor);
s32 func_80801B9C_chwaspnestgame(Actor *actor, s32 msg, s32 arg);

ActorAnimation D_80801F30_chwaspnestgame[8] = {
    {0.0f, 0, 0},
    {0.65f, ASSET_3CB_ANIM_ZUBBA_FLY, 1},
    {0.0f, 0, 0},
    {0.2f, ASSET_3CD_ANIM_ZUBBA_FALL_SHARED, 1},
    {1.0f, ASSET_3CE_ANIM_ZUBBA_DIE, 2},
    {0.0f, 0, 0},
    {0.65f, ASSET_3CB_ANIM_ZUBBA_FLY, 1},
    {1.0f, ASSET_3CE_ANIM_ZUBBA_DIE, 132},
};
u16 D_80801F70_chwaspnestgame[4] = {ASSET_85F_MODEL_ZUBBA, ASSET_76B_MODEL_ZUBBA_RED, ASSET_76C_MODEL_ZUBBA_GREEN, ASSET_76D_MODEL_ZUBBA_BLUE};
s16 D_80801F78_chwaspnestgame[4] = {0x18, 0x14, 0x10, 0x0};
ActorData D_80801F80_chwaspnestgame = {MARKER_158_GENERIC, PROP_1E3_ZUBBA_SHOOTOUT_CONTROLLER, 0, 1, NULL, func_8080047C_chwaspnestgame, func_80102EC0, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 0}}, func_80800400_chwaspnestgame, NULL, 0x60, 0, func_808002EC_chwaspnestgame,
    actor_new, {{-32768, 9218}}, func_80800724_chwaspnestgame, NULL};
ActorData D_80801FC8_chwaspnestgame = {MARKER_1C2_ZUBBA_SHOOTOUT_ZUBBA, PROP_1E4_ZUBBA_SHOOTOUT_ZUBBA, ASSET_85F_MODEL_ZUBBA, 1, D_80801F30_chwaspnestgame, func_80801A10_chwaspnestgame, func_80102EC0,
    actor_drawWithPreDrawEvent, 0, 0, 1.0f, 0, 0, {{0, 260}}, func_808019D4_chwaspnestgame, func_80108ED0,
    0, 0, func_80801954_chwaspnestgame, actor_new, {{-32736, 0}}, func_80801B9C_chwaspnestgame,
    NULL};
s16 D_80802010_chwaspnestgame[10] = {518, 19, SFX_49B_HONEYCOMB_TALKING, 1, 1000, 6000, 22, 10000, 7, 0};
s16 D_80802024_chwaspnestgame[10] = {19, SFX_60E_BIRD_AUUGHH, 1, 1000, 6000, 13, 409, 435, 0, 0};
s16 D_80802038_chwaspnestgame[6] = {19, SFX_41F_ORANGE_SPLAT, 1, 1000, 6000, 0};
s16 D_80802044_chwaspnestgame[18] = {272, 29, ASSET_821_MODEL_PARTICLE_UNKNOWN, 43, 512, 640, 34, 384, 512, 1152, 1280, 21, 0, 128, 51, 3, 0, 0};
s16 D_80802068_chwaspnestgame[10] = {19, SFX_60F_BANJO_LANDING_05, 1, 1000, 6000, 13, 217, 243, 0, 0};
s16 D_8080207C_chwaspnestgame[10] = {19, SFX_610_ZUBBA_OW, 1, 1000, 6000, 13, 243, 281, 0, 0};

void func_80801CE4_chwaspnestgame(Actor *actor);

ActorData* chwaspnestgame_entrypoint_0(void)
{
    return &D_80801F80_chwaspnestgame;
}
ActorData* chwaspnestgame_entrypoint_1(void)
{
    return &D_80801FC8_chwaspnestgame;
}
// Controller state change: sets up the game, ends it with the result dialog, or restarts.
void func_80800018_chwaspnestgame(Actor *actor, s32 state)
{
    WaspnestgameMem *data;
    s32 dialog_id;
    s32 no_page;
    s32 unk_0;
    s32 record;
    s32 score;
    s32 no_jiggy;

    data = actor_getAdditionalMem(actor, 0);
    switch (state) {
        case 2:
            flag_setValueFalse(CCL_ZUBBAS_NEST_SPECIFIC_FLAG_0_ZUBBAS_NEST_SHOOTOUT_INTRO_ACTIVE);
            _susubgame_entrypoint_4(actor, &data->unk24);
            flag_setValueTrue(FLAG2_6E6_CCL_ZUBBAS_NEST_SHOOTOUT_PLAYED);
            _gcfrontend_entrypoint_9(0x73);
            func_800FDC28(12);
            func_80090708(0);
            WASPNESTGAME2_DATA(actor)->unk1C = 0;
            WASPNESTGAME2_DATA(actor)->unkC = 0;
            func_800CE8D8(0, 60.0f, 60);
            func_800CE88C(0, 1);
            func_800D2770(0xF5, 0);
            break;
        case 3:
            record = minigameRecords_submit(0, RECORD_87_ZUBBAS_HIVE_SCORE, WASPNESTGAME2_DATA(actor)->unkC);
            func_80090708(2);
            _susubgame_entrypoint_5(actor, &data->unk24, 5, 1, 0);
            event_sendToActorsOfType(PROP_1E4_ZUBBA_SHOOTOUT_ZUBBA, EVENT_45_MINIGAME_CLEAR, 0);
            if (game_isReplayMinigame()) {
                if (record == 1) {
                    dialog_id = ASSET_144E_DIALOG_ZUBBA_SHOOTOUT_REPLAY_NEW_BEST_SCORE;
                    unk_0 = 0x16;
                } else if (record == 0) {
                    dialog_id = ASSET_144F_DIALOG_ZUBBA_SHOOTOUT_REPLAY_BEST_SCORE_EQUALED;
                    unk_0 = 0x17;
                } else {
                    dialog_id = ASSET_1450_DIALOG_ZUBBA_SHOOTOUT_REPLAY_BEST_SCORE_NOT_BEATEN;
                    unk_0 = 0x17;
                }
            } else if (!collectable_isSpawned(CHEATO_PAGE_18_CCL_ZUBBAS_NEST, TYPE_4_CHEATO) && WASPNESTGAME2_DATA(actor)->unkC >= 40) {
                dialog_id = ASSET_140A_DIALOG_ZUBBA_SHOOTOUT_WIN_SECOND_PRIZE;
                unk_0 = 0x16;
            } else if (!collectable_isSpawned(JIGGY_4B_CCL_ZUBBAS_NEST, TYPE_1_JIGGY) && WASPNESTGAME2_DATA(actor)->unkC >= 50) {
                dialog_id = ASSET_140C_DIALOG_ZUBBA_SHOOTOUT_WIN_FIRST_PRIZE;
                unk_0 = 0x16;
            } else {
                no_jiggy = collectable_isSpawned(JIGGY_4B_CCL_ZUBBAS_NEST, TYPE_1_JIGGY) == 0;
                no_page = collectable_isSpawned(CHEATO_PAGE_18_CCL_ZUBBAS_NEST, TYPE_4_CHEATO) == 0;
                if (no_page + no_jiggy) {
                    score = WASPNESTGAME2_DATA(actor)->unkC;
                    switch (score) {
                        case 0:
                            dialog_id = ASSET_1410_DIALOG_ZUBBA_SHOOTOUT_NO_POINTS;
                            break;
                        case 1:
                            dialog_id = ASSET_144C_DIALOG_ZUBBA_SHOOTOUT_LOSE_ONE_POINT;
                            break;
                        default:
                            dialog_id = ASSET_140E_DIALOG_ZUBBA_SHOOTOUT_LOSE;
                            break;
                    }
                    unk_0 = 0x17;
                } else if (record == 1) {
                    dialog_id = ASSET_140D_DIALOG_ZUBBA_SHOOTOUT_NEW_BEST_SCORE;
                    unk_0 = 0x16;
                } else {
                    dialog_id = WASPNESTGAME2_DATA(actor)->unkC ? ASSET_140F_DIALOG_ZUBBA_SHOOTOUT_BEST_SCORE_NOT_BEATEN : ASSET_1410_DIALOG_ZUBBA_SHOOTOUT_NO_POINTS;
                    unk_0 = 0x17;
                }
            }
            func_800FDC28(0);
            comusic_playTrack(unk_0);
            _subaddiedialog_entrypoint_11(actor->unk0, dialog_id, 6, 0, ZOOMBOX_SPRITE_99_ZUBBA);
            break;
        case 5:
            func_80090708(0);
            _susubgame_entrypoint_4(actor, &data->unk24);
            actor->unk58 = 0.5f;
    }
    func_80101FDC(actor, state);
}

// Controller init: reads the three nest markers.
void func_808002EC_chwaspnestgame(Actor *actor)
{
    WaspnestgameMem *state;
    s32 i;
    MarkerRecord marker;
    state = actor_getAdditionalMem(actor, 0);
    _subaddiemarker_entrypoint_0(actor, PROP_201_CHEATO_PAGE_SPAWN, &marker, 1);
    ml_vec3f_copy(WASPNESTGAME2_DATA(actor)->unk0, marker.position);
    for (i = 0; i < 2; i++) {
        ml_vec3f_clear(state->pos[i]);
        state->distance[i] = -1.0f;
    }
    for (i = 0; i < 3; i++) {
        _subaddiemarker_entrypoint_1(actor, PROP_1C0_SPAWN_POINT, i + 0x33, &marker, 1);
        ml_vec3f_copy(state->nests[i], marker.position);
    }
    _susubgame_entrypoint_0(actor, &state->unk24, 0);
    _susubgame_entrypoint_11(0);
}

void func_80800400_chwaspnestgame(Actor *actor)
{
    WaspnestgameMem *state;
    s32 i;

    state = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < 2; i++) {
        state->sfx[i] = 0;
    }
    _susubgame_entrypoint_11(0);
    if (_susubgame_entrypoint_2(actor, &state->unk24)) {
        _susubgame_entrypoint_4(actor, &state->unk24);
    }
    func_800FDC28(0xC);
}

void func_8080047C_chwaspnestgame(Actor *this)
{
    WaspnestgameMem *local;
    u32 i;
    s32 n;
    f32 r;
    WaspnestgameMem *local2;

    local = actor_getAdditionalMem(this, 0);
    for (i = 0; i < 2; i++) {
        if (0.0f < local->distance[i]) {
            if (local->sfx[i] == 0) {
                local->sfx[i] = sfxsource_runCommandList(0, local->pos[i], D_80802010_chwaspnestgame);
            }
            if (this->unk70_10 == 2) {
                func_800C3224(local->sfx[i], 1.0f, 1.1f, 0.05f);
            } else {
                func_800C3224(local->sfx[i], 0.8f, 0.9f, 0.05f);
            }
            sfxsource_runCommandList(local->sfx[i], local->pos[i], 0);
            local->distance[i] = -1.0f;
        }
    }
    switch (this->unk70_10) {
        case 1:
            break;
        case 2:
            func_800D24E8(0xF5, WASPNESTGAME2_DATA(this)->unkC, 0);
            if (WASPNESTGAME2_DATA(this)->unk1C < 10 && rand_percentChance(0.09999084473f)) {
                n = 1;
                r = rand_f();
                if (r < 0.1666665971f) {
                    n = 3;
                } else if (r < 0.5f) {
                    n = 2;
                }
                actor_queueSpawnCall(this, n);
            }
            if (func_800CEAD0(0)) {
                func_80800018_chwaspnestgame(this, 3);
            }
            break;
        case 5:
            if ((collectable_isSpawned(JIGGY_4B_CCL_ZUBBAS_NEST, TYPE_1_JIGGY) && !collectable_isCollected(JIGGY_4B_CCL_ZUBBAS_NEST, TYPE_1_JIGGY)) ||
                (collectable_isSpawned(CHEATO_PAGE_18_CCL_ZUBBAS_NEST, TYPE_4_CHEATO) && !collectable_isCollected(CHEATO_PAGE_18_CCL_ZUBBAS_NEST, TYPE_4_CHEATO))) {
                break;
            }
            if (timer_reachedZero_dupe(&this->unk58)) {
                local2 = actor_getAdditionalMem(this, 0);
                func_80090708(2);
                _susubgame_entrypoint_5(this, &local2->unk24, 5, 1, 0);
                _subaddiedialog_entrypoint_11(this->unk0, ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN, 0x46, 0, ZOOMBOX_SPRITE_99_ZUBBA);
                func_80101FDC(this, 3);
            }
    }
}

// Controller message handler.
s32 func_80800724_chwaspnestgame(Actor *actor, s32 msg, s32 arg)
{
    WaspnestgameMem *data;
    s32 index;
    s32 no_page;
    s32 no_jiggy;

    data = actor_getAdditionalMem(actor, 0);
    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            if ((collectable_isSpawned(JIGGY_4B_CCL_ZUBBAS_NEST, TYPE_1_JIGGY) && !collectable_isCollected(JIGGY_4B_CCL_ZUBBAS_NEST, TYPE_1_JIGGY)) ||
                (collectable_isSpawned(CHEATO_PAGE_18_CCL_ZUBBAS_NEST, TYPE_4_CHEATO) && !collectable_isCollected(CHEATO_PAGE_18_CCL_ZUBBAS_NEST, TYPE_4_CHEATO))) {
                actor->unk58 = 0.5f;
                func_80101FDC(actor, 5);
            } else {
                func_80090708(2);
                if (game_isReplayMinigame()) {
                    _susubgame_entrypoint_5(actor, &data->unk24, 5, 1, 0);
                    _subaddiedialog_entrypoint_11(actor->unk0, ASSET_144D_DIALOG_ZUBBA_SHOOTOUT_REPLAY_INTRO, 6, 0, ZOOMBOX_SPRITE_99_ZUBBA);
                } else if (flag_getValue(FLAG2_6E6_CCL_ZUBBAS_NEST_SHOOTOUT_PLAYED)) {
                    _susubgame_entrypoint_5(actor, &data->unk24, 5, 1, 0);
                    no_jiggy = !collectable_isSpawned(JIGGY_4B_CCL_ZUBBAS_NEST, TYPE_1_JIGGY);
                    no_page = !collectable_isSpawned(CHEATO_PAGE_18_CCL_ZUBBAS_NEST, TYPE_4_CHEATO);
                    _subaddiedialog_entrypoint_11(actor->unk0, -no_page - no_jiggy + 0x144B, 6, 0,
                                                  ZOOMBOX_SPRITE_99_ZUBBA);
                } else {
                    _susubgame_entrypoint_6(actor, &data->unk24, 8, 0x20, 0);
                    no_jiggy = !collectable_isSpawned(JIGGY_4B_CCL_ZUBBAS_NEST, TYPE_1_JIGGY);
                    no_page = !collectable_isSpawned(CHEATO_PAGE_18_CCL_ZUBBAS_NEST, TYPE_4_CHEATO);
                    _subaddiedialog_entrypoint_11(actor->unk0, -no_page - no_jiggy + 0x1407, 6, 0,
                                                  ZOOMBOX_SPRITE_99_ZUBBA);
                    flag_setValueTrue(CCL_ZUBBAS_NEST_SPECIFIC_FLAG_0_ZUBBAS_NEST_SHOOTOUT_INTRO_ACTIVE);
                    actor_queueSpawnCall(actor, 0);
                }
                func_80800018_chwaspnestgame(actor, 1);
            }
            break;
        case EVENT_3D_SPAWN_QUEUE_CALL:
            if (arg > 0) {
                func_80800C7C_chwaspnestgame(actor, arg);
            } else if (arg < 0) {
                func_80800D7C_chwaspnestgame(actor, -arg);
            } else {
                func_80800B80_chwaspnestgame(actor);
            }
            break;
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80800F98_chwaspnestgame(actor, ((s16 *) &arg)[0], ((s16 *) &arg)[1]);
            break;
        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            return func_80800EB8_chwaspnestgame(actor, ((s16 *) &arg)[0],
                                                ((s16 *) &arg)[1]);
        case EVENT_2F_ACTOR_DIALOG_EVENT:
            index = ((s16 *) &arg)[1];
            event_sendToActorsOfType(PROP_1E4_ZUBBA_SHOOTOUT_ZUBBA, EVENT_45_MINIGAME_CLEAR, 0);
            _susubgame_entrypoint_6(actor, &data->unk24, D_80801F78_chwaspnestgame[index - 1],
                                    0x20, 0);
            actor_queueSpawnCall(actor, -index);
            break;
        case EVENT_0B_CAMERA_PATH_ENDED:
            return func_80800DE4_chwaspnestgame(actor, arg);
        case EVENT_57_DIALOG_CAMERA_REQUEST:
            return _susubgame_entrypoint_3(actor, &data->unk24, arg & 0xFFFF,
                                           (arg & 0xFFFF0000) >> 16);
        case EVENT_96_PLAYER_RESPAWN:
            if (!game_isReplayMinigame()) {
                return 0;
            }
            event_sendToActorsOfType(PROP_1E4_ZUBBA_SHOOTOUT_ZUBBA, EVENT_45_MINIGAME_CLEAR, 0);
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN, 0x46, 0, ZOOMBOX_SPRITE_99_ZUBBA);
            func_80101FDC(actor, 3);
            break;
        default:
            return 0;
    }
    return 1;
}

// Spawns a Zubba (actor 0x1E4) owned by the controller.
Actor *func_80800AF8_chwaspnestgame(Actor *controller, f32 *pos, f32 *target, s32 type)
{
    Actor *zubba;
    zubba = func_80108528(PROP_1E4_ZUBBA_SHOOTOUT_ZUBBA, pos, 0, &controller);
    zubba->unk3C = controller->unk0;
    ml_vec3f_copy(WASPNESTGAME_DATA(zubba)->unk0, target);
    zubba->unk6C_0 = type;
    func_80103140(zubba, D_80801F70_chwaspnestgame[type], 0);
    return zubba;
}

// Spawns a Zubba near the player.
void func_80800B80_chwaspnestgame(Actor *actor)
{
    f32 player_pos[3];
    f32 offset[3];
    Actor *zubba;
    activePlayer_getCoords(player_pos);
    ml_vec3f_getVecFromYaw(offset, activePlayer_getYaw(), 300.0f);
    offset[1] = 100.0f;
    ml_vec3f_add(player_pos, offset);
    zubba = func_80800AF8_chwaspnestgame(actor, actor->position, actor->position, 0);
    actor->unk3C = zubba->unk0;
    zubba->unk74_20 = 0;
}

void func_80800C00_chwaspnestgame(f32 *vec, f32 scale)
{
    vec[0] = rand_fBounded(-100.0f, 100.0f);
    vec[1] = rand_fBounded(-100.0f, 100.0f);
    vec[2] = rand_fBounded(-100.0f, 100.0f);
    ml_vec3f_set_length(vec, scale);
}

// Spawns a Zubba from above, found by a downward raycast.
void func_80800C7C_chwaspnestgame(Actor *controller, s32 type)
{
    s32 hit;
    f32 line_start[3];
    f32 line_end[3];
    f32 hit_pos[3];
    f32 spawn_target[3];
    f32 center[3];
    f32 dir[3];
    f32 down[3];

    func_80800C00_chwaspnestgame(center, 500.0f);
    center[1] += 1950.0f;
    func_80800C00_chwaspnestgame(dir, 100.0f);
    ml_vec3f_scaled_sum(line_end, center, dir, 100.0f);
    ml_vec3f_scaled_sum(line_start, center, dir, -100.0f);
    ml_vec3f_assign_value(down, 0.0f, -600.0f, 0.0f);
    hit = func_800F0734(line_start, line_end, down, 4000.0f, 5100.0f, hit_pos, spawn_target);
    if (hit) {
        ml_vec3f_subtract(hit_pos, dir);
        ml_vec3f_add(spawn_target, dir);
        func_80800AF8_chwaspnestgame(controller, hit_pos, spawn_target, type);
        WASPNESTGAME2_DATA(controller)->unk1C++;
    }
}

// Spawns a Zubba at a nest marker.
void func_80800D7C_chwaspnestgame(Actor *controller, s32 nest)
{
    WaspnestgameMem *state;
    f32 pos[3];
    f32 target[3];

    state = actor_getAdditionalMem(controller, 0);
    ml_vec3f_copy(pos, state->nests[nest - 1]);
    ml_vec3f_copy(target, pos);
    func_80800AF8_chwaspnestgame(controller, pos, target, nest);
}

s32 func_80800DE4_chwaspnestgame(Actor *controller, s32 phase)
{
    WaspnestgameMem *state;

    state = actor_getAdditionalMem(controller, 0);
    switch (phase) {
        case 0:
            if ((collectable_isSpawned(JIGGY_4B_CCL_ZUBBAS_NEST, TYPE_1_JIGGY) == 0) && (WASPNESTGAME2_DATA(controller)->unkC >= 0x32)) {
                _susubgame_entrypoint_5(controller, &state->unk24, 5, 1, 0);
                _subaddiedialog_entrypoint_11(controller->unk0, ASSET_140B_DIALOG_ZUBBA_SHOOTOUT_WIN_FIRST_PRIZE_TOO, 4, 0, ZOOMBOX_SPRITE_99_ZUBBA);
                return 4;
            }
            func_80800018_chwaspnestgame(controller, 5);
            return 4;
        case 4:
            func_80800018_chwaspnestgame(controller, 5);
            return 4;
        default:
            return 3;
    }
}

s32 func_80800EB8_chwaspnestgame(Actor *controller, s32 dialog_id, s32 arg)
{
    switch (dialog_id) {
        case ASSET_1405_DIALOG_ZUBBA_SHOOTOUT_INTRO:
        case ASSET_1449_DIALOG_ZUBBA_SHOOTOUT_RETRY:
            return arg ? 50 : 40;
        case ASSET_1406_DIALOG_ZUBBA_SHOOTOUT_INTRO_ONE_PRIZE_LEFT:
        case ASSET_144A_DIALOG_ZUBBA_SHOOTOUT_RETRY_ONE_PRIZE_LEFT:
            return 50;
        case ASSET_1409_DIALOG_ZUBBA_SHOOTOUT_INSTRUCTIONS:
            return 60;
        case ASSET_140E_DIALOG_ZUBBA_SHOOTOUT_LOSE:
        case ASSET_144C_DIALOG_ZUBBA_SHOOTOUT_LOSE_ONE_POINT:
            return WASPNESTGAME2_DATA(controller)->unkC;
        case ASSET_140F_DIALOG_ZUBBA_SHOOTOUT_BEST_SCORE_NOT_BEATEN:
        case ASSET_1450_DIALOG_ZUBBA_SHOOTOUT_REPLAY_BEST_SCORE_NOT_BEATEN:
            if (!arg)
                return WASPNESTGAME2_DATA(controller)->unkC;
    }
    return minigameRecords_get(RECORD_87_ZUBBAS_HIVE_SCORE);
}

void func_80800F98_chwaspnestgame(Actor *controller, s32 dialog_id, s32 answer)
{
    WaspnestgameMem *state;
    s32 next_dialog;
    s32 dialog_arg;
    s32 map;
    s32 entrance;

    state = actor_getAdditionalMem(controller, 0);
    dialog_arg = 4;
    next_dialog = 0;
    switch (dialog_id) {
        case ASSET_1405_DIALOG_ZUBBA_SHOOTOUT_INTRO:

        case ASSET_1406_DIALOG_ZUBBA_SHOOTOUT_INTRO_ONE_PRIZE_LEFT:

        case ASSET_1407_DIALOG_ZUBBA_SHOOTOUT_INTRO_NO_PRIZES_LEFT:
            _susubgame_entrypoint_5(controller, &state->unk24, 5, 1, 0);
            next_dialog = ASSET_1408_DIALOG_ZUBBA_SHOOTOUT_INSTRUCTIONS_OFFER;
            dialog_arg = 0x46;
            break;

        case ASSET_1408_DIALOG_ZUBBA_SHOOTOUT_INSTRUCTIONS_OFFER:
            if (answer == 1) {
                next_dialog = ASSET_1409_DIALOG_ZUBBA_SHOOTOUT_INSTRUCTIONS;
                _susubgame_entrypoint_6(controller, &state->unk24, 0xC, 0x20, 0);
            } else {
                next_dialog = ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN;
                event_sendToActorsOfType(PROP_1E4_ZUBBA_SHOOTOUT_ZUBBA, EVENT_45_MINIGAME_CLEAR, 0);
            }
            break;

        case ASSET_1409_DIALOG_ZUBBA_SHOOTOUT_INSTRUCTIONS:
            event_sendToActorsOfType(PROP_1E4_ZUBBA_SHOOTOUT_ZUBBA, EVENT_45_MINIGAME_CLEAR, 0);
            _susubgame_entrypoint_5(controller, &state->unk24, 5, 1, 0);

        case ASSET_1449_DIALOG_ZUBBA_SHOOTOUT_RETRY:

        case ASSET_144A_DIALOG_ZUBBA_SHOOTOUT_RETRY_ONE_PRIZE_LEFT:

        case ASSET_144B_DIALOG_ZUBBA_SHOOTOUT_RETRY_NO_PRIZES_LEFT:

        case ASSET_144D_DIALOG_ZUBBA_SHOOTOUT_REPLAY_INTRO:
            next_dialog = ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN;
            break;

        case ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN:
            func_80800018_chwaspnestgame(controller, 2);
            break;

        case ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN:
            if (game_isReplayMinigame() != 0) {
                if (answer == 1) {
                    _gcfrontend_entrypoint_11();
                } else {
                    _gcfrontend_entrypoint_10();
                }
            } else {
                if (answer == 1) {
                    map = 0x139;
                    entrance = 1;
                } else {
                    map = 0x136;
                    entrance = 0x13;
                }
                func_80090708(0);
                func_80800018_chwaspnestgame(controller, 4);
                _gcgoto_entrypoint_1(map, entrance);
            }
            break;

        case ASSET_140A_DIALOG_ZUBBA_SHOOTOUT_WIN_SECOND_PRIZE:
            collectable_spawnItem(CHEATO_PAGE_18_CCL_ZUBBAS_NEST, TYPE_4_CHEATO, WASPNESTGAME2_DATA(controller)->unk0, 1, 0);
            _susubgame_entrypoint_6(controller, &state->unk24, 0, 0x20, 0);
            break;

        case ASSET_140B_DIALOG_ZUBBA_SHOOTOUT_WIN_FIRST_PRIZE_TOO:

        case ASSET_140C_DIALOG_ZUBBA_SHOOTOUT_WIN_FIRST_PRIZE:
            collectable_spawnItem(JIGGY_4B_CCL_ZUBBAS_NEST, TYPE_1_JIGGY, 0, 1, 0);
            _susubgame_entrypoint_6(controller, &state->unk24, 4, 0x20, 0);
            break;

        case ASSET_140D_DIALOG_ZUBBA_SHOOTOUT_NEW_BEST_SCORE:

        case ASSET_140E_DIALOG_ZUBBA_SHOOTOUT_LOSE:

        case ASSET_140F_DIALOG_ZUBBA_SHOOTOUT_BEST_SCORE_NOT_BEATEN:

        case ASSET_1410_DIALOG_ZUBBA_SHOOTOUT_NO_POINTS:

        case ASSET_144C_DIALOG_ZUBBA_SHOOTOUT_LOSE_ONE_POINT:

        case ASSET_144E_DIALOG_ZUBBA_SHOOTOUT_REPLAY_NEW_BEST_SCORE:

        case ASSET_144F_DIALOG_ZUBBA_SHOOTOUT_REPLAY_BEST_SCORE_EQUALED:

        case ASSET_1450_DIALOG_ZUBBA_SHOOTOUT_REPLAY_BEST_SCORE_NOT_BEATEN:
            next_dialog = ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN;
            dialog_arg = 0x46;
    }

    if (next_dialog != 0) {
        _subaddiedialog_entrypoint_11(controller->unk0, next_dialog, dialog_arg, 0, ZOOMBOX_SPRITE_99_ZUBBA);
    }
}

// Zubba kill report: adds score to the controller and decrements its alive count.
void func_80801260_chwaspnestgame(Unk80132ED0 *id, s32 amount)
{
    Actor *controller;
    controller = actorList_getFromMarker(id);
    WASPNESTGAME2_DATA(controller)->unkC += amount;
    WASPNESTGAME2_DATA(controller)->unk1C--;
}

void func_8080129C_chwaspnestgame(Unk80132ED0 *id)
{
    WASPNESTGAME2_DATA(actorList_getFromMarker(id))->unk1C--;
}

void func_808012C8_chwaspnestgame(Actor *arg0) 
{
}
void func_808012D0_chwaspnestgame(Actor *zubba)
{
    f32 target_pos[3];
    func_8010D600(target_pos);
    zubba->unk54 = func_80102D78(zubba, target_pos);
    func_80102BF8(zubba, 0.1f, 4.0f, 180.0f);
    func_808012C8_chwaspnestgame(zubba);
}

void func_80801324_chwaspnestgame(f32 *vec, f32 length, f32 new_length)
{
    if (length != 0.0f) {
        ml_vec3f_apply_scale(vec, new_length / length);
    }
}

void func_80801364_chwaspnestgame(Actor *actor, s32 state)
{
    f32 player_pos[3];
    if ((actor->unk70_10 == 2) && (state != 5)) {
        func_8010DCB4(0xA);
    }
    switch (state) {
        case 2:
            func_8010DC50(0xA);
            break;

        case 1:
            activePlayer_getCoords(player_pos);
            WASPNESTGAME_DATA(actor)->unk10[0] = player_pos[2] - actor->position[2];
            WASPNESTGAME_DATA(actor)->unk10[1] = 0;
            WASPNESTGAME_DATA(actor)->unk10[2] = player_pos[0] - actor->position[0];
            ml_vec3f_normalizeMagnitude(WASPNESTGAME_DATA(actor)->unk10);
            WASPNESTGAME_DATA(actor)->unkC = 0.0f;
            WASPNESTGAME_DATA(actor)->unk1C = 0.0f;
            WASPNESTGAME_DATA(actor)->unk10[1] = 1.0f;
            ml_vec3f_copy(WASPNESTGAME_DATA(actor)->unk0, actor->position);
            break;

        case 5:
            actor_disableCollision(actor);
            break;

        case 3:
            sfx_playCommandList(actor->position, D_80802024_chwaspnestgame);
            actor_disableCollision(actor);
            break;

        case 4: {
            sfx_playCommandList(actor->position, D_80802038_chwaspnestgame);
            actor->rotation[0] = 0.0f;
            break;
        }

        case 6:
            ml_vec3f_clear(WASPNESTGAME_DATA(actor)->unk10);
            break;

        case 7:
            _subaddiefade_entrypoint_3(actor);
    }

    func_80102424(actor, state);
}

void func_808014BC_chwaspnestgame(Actor *actor, f32 *accel)
{
    f32 dt;

    dt = time_getDelta();
    actor->position[0] +=
        WASPNESTGAME_DATA(actor)->unk10[0] * dt + accel[0] * dt * dt;
    actor->position[1] +=
        WASPNESTGAME_DATA(actor)->unk10[1] * dt + accel[1] * dt * dt;
    actor->position[2] +=
        WASPNESTGAME_DATA(actor)->unk10[2] * dt + accel[2] * dt * dt;
    WASPNESTGAME_DATA(actor)->unk10[0] += accel[0] * dt;
    WASPNESTGAME_DATA(actor)->unk10[1] += accel[1] * dt;
    WASPNESTGAME_DATA(actor)->unk10[2] += accel[2] * dt;
}

int func_80801590_chwaspnestgame(Actor *actor, f32 radius, f32 max_speed)
{
    f32 dist;
    f32 speed;
    f32 to_target[3];
    f32 old_pos[3];
    f32 new_pos[3];
    f32 hit_pos[3];
    f32 angles[3];
    Emitter *effect;
    ml_getdiff_vec3f(to_target, WASPNESTGAME_DATA(actor)->unk0, actor->position);
    dist = ml_vec3f_magnitude(to_target);
    if (dist < 2.0f * radius)
        func_80801324_chwaspnestgame(to_target, dist, 8.0f * max_speed);
    else
        func_80801324_chwaspnestgame(to_target, dist, 2.0f * max_speed);
    ml_vec3f_copy(old_pos, actor->position);
    func_808014BC_chwaspnestgame(actor, to_target);
    speed = ml_vec3f_magnitude(WASPNESTGAME_DATA(actor)->unk10);
    if (max_speed < speed)
        func_80801324_chwaspnestgame(WASPNESTGAME_DATA(actor)->unk10, speed, max_speed);
    ml_vec3f_copy(new_pos, actor->position);
    if (actor->unk74_30)
        ml_vec3f_copy(new_pos, actor->position);
    else {
        ml_vec3f_copy(new_pos, old_pos);
        ml_vec3f_copy(old_pos, actor->position);
    }
    if (mapModel_intersectLine(old_pos, new_pos, hit_pos, 0x20020)) {
        actor->unk74_30 = (s32) actor->unk74_30 ^ 1;
        func_800F1988(hit_pos, &angles[0], &angles[1]);
        angles[2] = 0.0f;
        effect = func_800BABB8(0, new_pos, 0, 1.0f, D_80802044_chwaspnestgame);
        func_800BA77C(effect, (s16) (s32) angles[0], (s16) (s32) angles[1],
                      (s16) (s32) angles[2]);
        func_800BA22C(effect, 1);
        sfx_playCommandList(actor->position, D_80802068_chwaspnestgame);
    }
    return dist < 0.5f * radius;
}

s32 func_808017DC_chwaspnestgame(Actor *actor, f32 gravity, s32 check_hit)
{
    f32 accel[3];
    f32 old_pos[3];
    f32 hit_pos[3];

    ml_vec3f_assign_value(accel, 0.0f, -gravity, 0.0f);
    ml_vec3f_copy(old_pos, actor->position);
    func_808014BC_chwaspnestgame(actor, accel);
    return check_hit != 0
               ? (mapModel_intersectLine(old_pos, actor->position, hit_pos, 0x20020) ? 1
                                                                                             : 0)
               : 0;
}

void func_80801880_chwaspnestgame(Actor *state, f32 amp, f32 speed_a, f32 speed_b)
{
    f32 dt;

    dt = time_getDelta();
    WASPNESTGAME_DATA(state)->unk1C += speed_a * dt;
    WASPNESTGAME_DATA(state)->unkC += speed_b * dt;
    state->position[0] = WASPNESTGAME_DATA(state)->unk0[0] + (WASPNESTGAME_DATA(state)->unk10[0] * amp) * ml_cos_deg(WASPNESTGAME_DATA(state)->unk1C);
    state->position[2] = WASPNESTGAME_DATA(state)->unk0[2] + (WASPNESTGAME_DATA(state)->unk10[2] * amp) * ml_cos_deg(WASPNESTGAME_DATA(state)->unk1C);
    state->position[1] = WASPNESTGAME_DATA(state)->unk0[1] + (WASPNESTGAME_DATA(state)->unk10[1] * amp) * ml_sin_deg(WASPNESTGAME_DATA(state)->unkC);
}

void func_80801954_chwaspnestgame(Actor *actor)
{
    if (ml_vec3f_distance_sq(WASPNESTGAME_DATA(actor)->unk0, actor->position) > 1.0f) {
        func_80801364_chwaspnestgame(actor, 2);
    } else {
        func_80801364_chwaspnestgame(actor, 1);
    }
    if (flag_getValue(CCL_ZUBBAS_NEST_SPECIFIC_FLAG_0_ZUBBAS_NEST_SHOOTOUT_INTRO_ACTIVE)) {
        actor_disableCollision(actor);
    }
}

void func_808019D4_chwaspnestgame(Actor *actor)
{
    if (actor->unk70_10 == 2 || actor->unk70_10 == 5) {
        func_8010DCB4(10);
    }
}

void func_80801A10_chwaspnestgame(Actor *actor)
{
    switch (actor->unk70_10) {
        case 1:
            func_80801D28_chwaspnestgame(actor);
            func_808012D0_chwaspnestgame(actor);
            func_80801880_chwaspnestgame(actor, 5e+01f, 2.4e+02f, 1.9e+02f);
            return;

        case 2:
            func_80801D28_chwaspnestgame(actor);
            func_80801CE4_chwaspnestgame(actor);
            if (func_80801590_chwaspnestgame(actor, 1e+02f, 5e+02f) != 0) {
                if (flag_getValue(CCL_ZUBBAS_NEST_SPECIFIC_FLAG_0_ZUBBAS_NEST_SHOOTOUT_INTRO_ACTIVE) == 0) {
                    func_8080129C_chwaspnestgame(actor->unk3C);
                    actorMarker_mark_delete(actor->unk0);
                    return;
                }
                func_80801364_chwaspnestgame(actor, 1);
            }

            return;

        case 5:
            func_80801D28_chwaspnestgame(actor);
            func_80801CE4_chwaspnestgame(actor);
            if (func_80801590_chwaspnestgame(actor, 2e+02f, 2e+03f) != 0) {
                actorMarker_mark_delete(actor->unk0);
            }
            break;

        case 3:
            func_808012C8_chwaspnestgame(actor);
            if (func_808017DC_chwaspnestgame(actor, 1e+03f, 1) != 0) {
                func_80801364_chwaspnestgame(actor, 4);
            }
            break;

        case 4:
            if (func_80101DDC(actor) != 0) {
                func_80801364_chwaspnestgame(actor, 7);
            }
            break;

        case 6:
            func_80801D28_chwaspnestgame(actor);
            if (func_808017DC_chwaspnestgame(actor, 5e+02f, 1) != 0) {
                func_80801364_chwaspnestgame(actor, 7);
            }
    }
}

s32 func_80801B9C_chwaspnestgame(Actor *actor, s32 msg, s32 arg)
{
    s32 points;
    s32 type;
    switch (msg) {
        case EVENT_3E_ACTOR_TOUCHED:
            sfx_playCommandList(actor->position, D_8080207C_chwaspnestgame);
            return 1;
        case EVENT_40_ACTOR_KILLED:
            points = _subaddiemulti_entrypoint_5((Unk80132ED0 *) arg);
            type = actor->unk6C_0;
            _chscorepoints_entrypoint_2(type, points, actor->position, 1);
            func_80801260_chwaspnestgame(actor->unk3C, type);
            func_80801364_chwaspnestgame(actor, 3);
            return 1;
        case EVENT_45_MINIGAME_CLEAR:
            if (actor->unk70_10 == 2) {
                func_80801364_chwaspnestgame(actor, 5);
            } else if (actor->unk70_10 == 1) {
                func_80801364_chwaspnestgame(actor, 6);
            }
            break;
        case EVENT_1F_ACTOR_PRE_DRAW:
            if (actor->unk70_10 == 2 || actor->unk70_10 == 5)
                func_8010DD20(actor, 10, *(ModelBin **) &arg);
            else
                actor_predrawMethod(actor);
            return 1;
        default:
            return 0;
    }
    return 1;
}

void func_80801CE4_chwaspnestgame(Actor *actor)
{
    f32 dir[2];
    func_800F1A88(WASPNESTGAME_DATA(actor)->unk10, dir);
    actor->rotation[0] = -dir[0];
    actor->rotation[1] = dir[1];
}

void func_80801D28_chwaspnestgame(Actor *actor)
{
    s32 i;
    WaspnestgameMem *closest;
    s32 j;
    f32 player_pos[3];
    f32 dist;

    closest = actor_getAdditionalMem(actorList_getFromMarker(actor->unk3C), 0);
    viewport_getPosition_vec3f(player_pos);
    dist = ml_vec3f_distance(actor->position, player_pos);
    for (i = 0; i < 2; i++) {
        if (closest->distance[i] < 0.0f || dist < closest->distance[i]) {
            break;
        }
    }
    if (i < 2) {
        for (j = 1; j > i; j--) {
            ml_vec3f_copy(closest->pos[j], closest->pos[j - 1]);
            closest->distance[j] = closest->distance[j - 1];
        }
        ml_vec3f_copy(closest->pos[i], actor->position);
        closest->distance[i] = dist;
    }
}
