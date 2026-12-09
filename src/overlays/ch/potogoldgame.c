#include "common.h"
#include "core1/trig.h"
#include "core2/hudtimer.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/mlmtxf.h"
#include "core2/musicplayer.h"
#include "core2/theme.h"
#include "core2/actorlist.h"
#include "gs/propctrl.h"
#include "ca/pod.h"
#include "ch/appearfx.h"
#include "core2/particle/particle.h"
#include "core2/map/mapModel.h"
#include "core2/vtx/gclights.h"
#include "core2/collectable.h"
#include "core2/minigamerecords.h"
#include "core2/huditem.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actoranim.h"
#include "core2/actorspawn.h"
#include "core2/actorplayer.h"
#include "gc/cubesearch.h"
#include "gc/dialogcamera.h"
#include "gc/frontend.h"
#include "gl/id.h"
#include "su/baddiedialog.h"
#include "su/baddiefind.h"
#include "su/baddielink.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ u32 unk1C;
} PotogoldgameData;

#define POTOGOLDGAME_DATA(a) ((PotogoldgameData *) (a)->actorData)

// Additional memory 0.
typedef struct {
    /* 0x00 */ u8 cells[5][4][5];
    /* 0x64 */ u8 unk64;
    /* 0x65 */ u8 unk65;
    /* 0x66 */ u8 unk66;
} PotogoldgameMem;
// Additional memory 1 is an array of 10 of these.
typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ BaddieLink unkC[1];
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 pad15[3];
} PotogoldgameEgg;
typedef struct {
    f32 ranges[4][2];
} PotGoldHeightRanges;
extern void _chpotogoldgame_entrypoint_1(s32, Vtx *, Vtx *, s32, s32);
extern void _chpotogoldgame_entrypoint_3(s32, Vtx *, Vtx *, s32, Unk80132ED0 *);
extern void _chpotogoldgame_entrypoint_0(s32, Unk80132ED0 *);
typedef struct {
    s32 value[3];
} PotGoldVector;
void func_8080111C_chpotogoldgame(Actor *actor);
void func_8080227C_chpotogoldgame(Actor *actor);
void func_808011DC_chpotogoldgame(Actor *actor);
void func_808013BC_chpotogoldgame(Actor *actor, s32 sector, s32 layer, s32 slot, s32 lit, f32 *egg);
void func_80801494_chpotogoldgame(Actor *actor, s32 value);
int func_808016E8_chpotogoldgame(f32 *pos, s32 *layer, s32 *sector, s32 *slot);
void func_80801870_chpotogoldgame(s32 layer, s32 sector, s32 slot, s32 lit);
int func_80801998_chpotogoldgame(Vtx *vtx);
s32 func_80801A7C_chpotogoldgame(Actor *actor);
s32 func_8080206C_chpotogoldgame(Actor *actor);
void func_80802124_chpotogoldgame(Actor *actor, s32 unk_1, s32 unk_2);
void func_80800434_chpotogoldgame(Actor *actor, s32 state);
void func_80801558_chpotogoldgame(Actor *actor);
void func_80801244_chpotogoldgame(Actor *actor);
void func_8080219C_chpotogoldgame(Actor *actor, s32 dialog_id, s32 unk_2);
void func_8080117C_chpotogoldgame(Actor *actor);
void func_808010A0_chpotogoldgame(Actor *actor);

void func_80800124_chpotogoldgame(Actor *actor);
void func_80800000_chpotogoldgame(Actor *actor);
s32 func_80800A94_chpotogoldgame(Actor *actor, s32 msg, s32 arg);

Vec3f D_808024F0_chpotogoldgame = {0.0f, 1075.0f, -2.7e+03f};
s16 D_808024FC_chpotogoldgame[34] = {
    29, ASSET_9E2_SPRITE_GOLD_SPARKLE, 27, -600, -800, 45, 200, 300, 14, 10, 40, 34, 38, 76, 25, 25, 21, 25, 230, 43, 256,
    384, 47, 102, 92, 81, 25, 20, 30, 192, 49, -50, -100, 0
};
PotGoldVector D_80802540_chpotogoldgame = {{80, 80, 80}};
PotGoldVector D_8080254C_chpotogoldgame = {{220, 220, 220}};

void func_80800000_chpotogoldgame(Actor *actor)
{
    func_808011DC_chpotogoldgame(actor);
    actor->unk64_20 = 0;
    if (flag_getValue(FLAG2_6B6_TOWER_OF_TRAGEDY_QUIZ_ACTIVE) != 0) {
        func_80800434_chpotogoldgame(actor, 0xF);
    } else if ((collectable_isSpawned(JIGGY_49_CCL_POT_O_GOLD, TYPE_1_JIGGY) != 0) || (collectable_isSpawned(CHEATO_PAGE_17_CCL_POT_O_GOLD, TYPE_4_CHEATO) != 0) ||
               (flag_getValue(FLAG_1DB_CCL_POT_O_GOLD_ACTIVATED) != 0) || (game_isReplayMinigame() != 0)) {
        POTOGOLDGAME_DATA(actor)->unk0 = 2.0f;
        POTOGOLDGAME_DATA(actor)->unk14 = 2.0f;
        POTOGOLDGAME_DATA(actor)->unk10 = 2.0f;
        POTOGOLDGAME_DATA(actor)->unk18 = 2.0f;
        POTOGOLDGAME_DATA(actor)->unk4 = 2.0f;
        if (game_isReplayMinigame() != 0) {
            func_80800434_chpotogoldgame(actor, 0xD);
        } else {
            func_80800434_chpotogoldgame(actor, 4);
        }
    } else {
        POTOGOLDGAME_DATA(actor)->unk0 = 0.0f;
        POTOGOLDGAME_DATA(actor)->unk14 = 0.0f;
        POTOGOLDGAME_DATA(actor)->unk10 = 0.0f;
        POTOGOLDGAME_DATA(actor)->unk18 = 0.0f;
        POTOGOLDGAME_DATA(actor)->unk4 = 0.0f;
    }
    func_80801A7C_chpotogoldgame(actor);
    func_80801494_chpotogoldgame(actor, 1);
    func_80801558_chpotogoldgame(actor);
    POTOGOLDGAME_DATA(actor)->unk1C = 0;
    _sueggmisc_entrypoint_3();
}

void func_80800124_chpotogoldgame(Actor *actor)
{
    s32 count;
    PotogoldgameMem *data;

    data = actor_getAdditionalMem(actor, 0);
    switch (actor->unk70_10) {
        case 1:
            func_80801A7C_chpotogoldgame(actor);
            if (flag_getValue(FLAG3_9F6_CCL_POT_O_GOLD_NORMAL_EGG_HIT) && flag_getValue(FLAG3_9F7_CCL_POT_O_GOLD_FIRE_EGG_HIT) && flag_getValue(FLAG3_9F8_CCL_POT_O_GOLD_ICE_EGG_HIT) &&
                flag_getValue(FLAG3_9F9_CCL_POT_O_GOLD_GRENADE_EGG_HIT)) {
                func_80800434_chpotogoldgame(actor, 2);
            }
            break;
        case 2:
            if (func_80801A7C_chpotogoldgame(actor)) {
                func_808013BC_chpotogoldgame(actor, data->unk64, data->unk65,
                                             data->unk66, 0, NULL);
                if (++data->unk65 == 4) {
                    data->unk65 = 0;
                    if (++data->unk66 == 5) {
                        data->unk66 = 0;
                        if (++data->unk64 == 5) {
                            func_80800434_chpotogoldgame(actor, 4);
                        }
                    }
                }
            }
            break;
        case 4:
            if (actor->unk64_20 && !_subaddiefind_entrypoint_2(PROP_1CD_NEST_GOLDEN_EGGS, 0)) {
                actor->unk64_20 = 0;
                if (character_includedInTransformMask(character_getActiveIndex(), 0x10220)) {
                    func_80800434_chpotogoldgame(actor, 12);
                } else {
                    func_80800434_chpotogoldgame(actor, 5);
                }
            }
            break;
        case 5:
            if (data->unk64 < 5) {
                func_808011DC_chpotogoldgame(actor);
                for (count = 0; count != 4; count++) {
                    func_808013BC_chpotogoldgame(actor, data->unk64, count,
                                                 data->unk66, 0, NULL);
                }
                if (++data->unk66 == 5) {
                    data->unk66 = 0;
                    data->unk64++;
                }
            }
            break;
        case 7:
            func_80801244_chpotogoldgame(actor);
            count = func_8080206C_chpotogoldgame(actor);
            func_800D2498(0xEB, count, 0);
            if (count == 100) {
                POTOGOLDGAME_DATA(actor)->unk8 = (s32) (45.0f - func_800CEA84(0));
                if (game_isReplayMinigame()) {
                    func_80800434_chpotogoldgame(actor, 14);
                } else {
                    func_80800434_chpotogoldgame(actor, 8);
                }
                func_800CE88C(0, 0);
            }
            break;
        case 12:
            if (!func_8010CB84(actor->position, 500) &&
                !character_includedInTransformMask(character_getActiveIndex(), 0x10220)) {
                actor_queueSpawnCall(actor, 0);
                func_80800434_chpotogoldgame(actor, 4);
            }
    }
    func_80801558_chpotogoldgame(actor);
}

void func_80800434_chpotogoldgame(Actor *actor, s32 state)
{
    s32 end_dialog;
    s32 replay_dialog;
    Vec3f pos;
    s32 intro_dialog;
    s32 replay_cells;
    s32 cells;
    s32 k;
    s32 j;
    s32 i;
    PotogoldgameMem *data;
    data = actor_getAdditionalMem(actor, 0);
    switch (state) {
        case 2:
            flag_setValueTrue(FLAG_1DB_CCL_POT_O_GOLD_ACTIVATED);
            actor_queueSpawnCall(actor, 0);
            data->unk65 = 0;
            data->unk66 = 0;
            data->unk64 = 0;
            func_80802124_chpotogoldgame(actor, 0, 0x10);
            break;

        case 5:
            if (minigameRecords_get(RECORD_84_POT_O_GOLD_SCORE) == 0x64) {
                intro_dialog = ASSET_1425_DIALOG_POT_O_GOLD_INTRO_TIME_RECORD;
            } else if (collectable_isSpawned(JIGGY_49_CCL_POT_O_GOLD, TYPE_1_JIGGY) != 0) {
                intro_dialog = ASSET_13D1_DIALOG_GRUNTY_POT_O_GOLD_RETRY_ALL_100;
            } else if (collectable_isSpawned(CHEATO_PAGE_17_CCL_POT_O_GOLD, TYPE_4_CHEATO) != 0) {
                intro_dialog = ASSET_13D0_DIALOG_GRUNTY_POT_O_GOLD_RETRY_FIRST_PRIZE;
            } else {
                intro_dialog = (flag_getValue(FLAG_1E2_DIALOG_CCL_POT_O_GOLD_INSTRUCTIONS) != 0) ? ASSET_13CF_DIALOG_GRUNTY_POT_O_GOLD_RETRY : ASSET_13CD_DIALOG_GRUNTY_POT_O_GOLD_INSTRUCTIONS;
            }
            func_800F8294(character_getActiveIndex(), actor->position);
            func_8080219C_chpotogoldgame(actor, intro_dialog, 0x4E);
            data->unk65 = 0;
            data->unk66 = 0;
            data->unk64 = 0;
            actor->unk64_20 = 0;
            break;

        case 6:
            func_8080219C_chpotogoldgame(actor, ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN, 0xE);
            func_800CE8D8(0, 45.0f, 45);
            func_800CE928(0, _chpotogoldgame_entrypoint_0, actor->unk0);
            _gcfrontend_entrypoint_9(0x71);
            break;

        case 7:
            pos = D_808024F0_chpotogoldgame;
            for (i = 0; i < 5; i++) {
                for (j = 0; j < 4; j++) {
                    for (k = 0; k < 5; k++) {
                        func_808013BC_chpotogoldgame(actor, i, j, k, 0, NULL);
                    }
                }
            }

            func_808011DC_chpotogoldgame(actor);
            func_8080227C_chpotogoldgame(actor);
            func_800F7C0C(character_getActiveIndex(), 0x5F, -1.0f);
            func_800F7CF4(character_getActiveIndex(), 0x5E, pos.f);
            func_800CE88C(0, 1);
            func_800FDC28(0xC);
            flag_setValueTrue(FLAG_1E2_DIALOG_CCL_POT_O_GOLD_INSTRUCTIONS);
            break;

        case 8:
            cells = func_8080206C_chpotogoldgame(actor);
            if (minigameRecords_get(RECORD_84_POT_O_GOLD_SCORE) == 0x64) {
                if (cells < 0x64) {
                    comusic_playTrack(0x17);
                    end_dialog = ASSET_141E_DIALOG_POT_O_GOLD_TIME_RECORD_NOT_ALL_HIT;
                } else if (POTOGOLDGAME_DATA(actor)->unk8 < minigameRecords_get(RECORD_89_POT_O_GOLD_TIME)) {
                    comusic_playTrack(0x16);
                    end_dialog = ASSET_1421_DIALOG_POT_O_GOLD_NEW_TIME_RECORD;
                } else if (minigameRecords_get(RECORD_89_POT_O_GOLD_TIME) == POTOGOLDGAME_DATA(actor)->unk8) {
                    comusic_playTrack(0x17);
                    end_dialog = ASSET_1420_DIALOG_POT_O_GOLD_TIME_RECORD_EQUALED;
                } else {
                    comusic_playTrack(0x17);
                    end_dialog = ASSET_141F_DIALOG_POT_O_GOLD_TIME_RECORD_NOT_BEATEN;
                }
            } else if (collectable_isSpawned(JIGGY_49_CCL_POT_O_GOLD, TYPE_1_JIGGY) != 0) {
                if (minigameRecords_get(RECORD_84_POT_O_GOLD_SCORE) == cells) {
                    comusic_playTrack(0x17);
                    end_dialog = ASSET_13D9_DIALOG_GRUNTY_POT_O_GOLD_RECORD_EQUALED;
                } else if (cells < minigameRecords_get(RECORD_84_POT_O_GOLD_SCORE)) {
                    comusic_playTrack(0x17);
                    end_dialog = ASSET_13D7_DIALOG_GRUNTY_POT_O_GOLD_RECORD_NOT_BEATEN;
                } else if (cells == 0x64) {
                    comusic_playTrack(0x16);
                    end_dialog = ASSET_1422_DIALOG_POT_O_GOLD_ALL_100_HIT;
                } else {
                    comusic_playTrack(0x16);
                    end_dialog = ASSET_13D8_DIALOG_GRUNTY_POT_O_GOLD_NEW_RECORD;
                }
            } else if (collectable_isSpawned(CHEATO_PAGE_17_CCL_POT_O_GOLD, TYPE_4_CHEATO) != 0) {
                if (cells < 0x5A) {
                    comusic_playTrack(0x17);
                    end_dialog = ASSET_13D5_DIALOG_GRUNTY_POT_O_GOLD_LOSE_FIRST_PRIZE;
                } else if (cells == 0x64) {
                    comusic_playTrack(0x16);
                    end_dialog = ASSET_1423_DIALOG_POT_O_GOLD_ALL_100_HIT_WIN_FIRST_PRIZE;
                } else {
                    comusic_playTrack(0x16);
                    end_dialog = ASSET_13D6_DIALOG_GRUNTY_POT_O_GOLD_WIN_FIRST_PRIZE;
                }
            } else if (cells < 0x4B) {
                comusic_playTrack(0x17);
                end_dialog = ASSET_13D2_DIALOG_GRUNTY_POT_O_GOLD_LOSE;
            } else if (cells < 0x5A) {
                comusic_playTrack(0x16);
                end_dialog = ASSET_13D3_DIALOG_GRUNTY_POT_O_GOLD_WIN_SECOND_PRIZE;
            } else if (cells == 0x64) {
                comusic_playTrack(0x16);
                end_dialog = ASSET_1424_DIALOG_POT_O_GOLD_ALL_100_HIT_WIN_BOTH_PRIZES;
            } else {
                comusic_playTrack(0x16);
                end_dialog = ASSET_13D4_DIALOG_GRUNTY_POT_O_GOLD_WIN_BOTH_PRIZES;
            }
            func_8080219C_chpotogoldgame(actor, end_dialog, 0xE);
            func_800F7C0C(character_getActiveIndex(), 0x5F, 0.0f);
            func_800FDC28(0);
            break;

        case 9:
            func_8080117C_chpotogoldgame(actor);
            break;

        case 10:
            func_8080111C_chpotogoldgame(actor);
            break;

        case 11:
            func_8080117C_chpotogoldgame(actor);
            break;

        case 12:
            if (character_includedInTransformMask(character_getActiveIndex(), 0x10220) == 0) {
                func_8080219C_chpotogoldgame(actor, ASSET_141D_DIALOG_POT_O_GOLD_REFUSE, 0xE);
            }
            break;

        case 4:
            func_8080227C_chpotogoldgame(actor);
            actor_queueSpawnCall(actor, 1);
            break;

        case 13:
            func_800F8294(character_getActiveIndex(), actor->position);
            if (minigameRecords_get(RECORD_84_POT_O_GOLD_SCORE) == 0x64) {
                func_8080219C_chpotogoldgame(actor, ASSET_1439_DIALOG_POT_O_GOLD_REPLAY_INTRO_TIME_RECORD, 0xE);
            } else {
                func_8080219C_chpotogoldgame(actor, ASSET_1438_DIALOG_POT_O_GOLD_REPLAY_INTRO, 0xE);
            }
            break;

        case 14:
            replay_cells = func_8080206C_chpotogoldgame(actor);
            if (minigameRecords_get(RECORD_84_POT_O_GOLD_SCORE) == 0x64) {
                if (replay_cells < 0x64) {
                    comusic_playTrack(0x17);
                    replay_dialog = ASSET_143A_DIALOG_POT_O_GOLD_REPLAY_TIME_RECORD_NOT_ALL_HIT;
                } else if (POTOGOLDGAME_DATA(actor)->unk8 < minigameRecords_get(RECORD_89_POT_O_GOLD_TIME)) {
                    comusic_playTrack(0x16);
                    replay_dialog = ASSET_143D_DIALOG_POT_O_GOLD_REPLAY_NEW_TIME_RECORD;
                } else if (minigameRecords_get(RECORD_89_POT_O_GOLD_TIME) == POTOGOLDGAME_DATA(actor)->unk8) {
                    comusic_playTrack(0x17);
                    replay_dialog = ASSET_143C_DIALOG_POT_O_GOLD_REPLAY_TIME_RECORD_EQUALED;
                } else {
                    comusic_playTrack(0x17);
                    replay_dialog = ASSET_143B_DIALOG_POT_O_GOLD_REPLAY_TIME_RECORD_NOT_BEATEN;
                }
            } else if (minigameRecords_get(RECORD_84_POT_O_GOLD_SCORE) == replay_cells) {
                comusic_playTrack(0x17);
                replay_dialog = ASSET_1440_DIALOG_POT_O_GOLD_REPLAY_HIGH_SCORE_EQUALED;
            } else if (replay_cells < minigameRecords_get(RECORD_84_POT_O_GOLD_SCORE)) {
                comusic_playTrack(0x17);
                replay_dialog = ASSET_143F_DIALOG_POT_O_GOLD_REPLAY_HIGH_SCORE_NOT_BEATEN;
            } else if (replay_cells == 0x64) {
                comusic_playTrack(0x16);
                replay_dialog = ASSET_143E_DIALOG_POT_O_GOLD_REPLAY_ALL_100_HIT;
            } else {
                comusic_playTrack(0x16);
                replay_dialog = ASSET_1441_DIALOG_POT_O_GOLD_REPLAY_NEW_HIGH_SCORE;
            }
            func_8080219C_chpotogoldgame(actor, replay_dialog, 0xE);
            func_800FDC28(0);
    }

    func_80101FDC(actor, state);
}

s32 func_80800A94_chpotogoldgame(Actor *actor, s32 msg, s32 arg)
{
    Actor *spawned;
    s16 *args;
    s32 code;
    s32 value;

    args = (s16 *) &arg;

    switch (msg) {
        case EVENT_3D_SPAWN_QUEUE_CALL:
            if (!actor->unk64_20) {
                spawned = func_80108528(PROP_1CD_NEST_GOLDEN_EGGS, actor->position, 0, &actor);

                spawned->unk74_7 = 50;

                actor->unk64_20 = 1;

                if (arg == 0) {
                    _chappearfx_entrypoint_1(spawned, 0x20, 0, 1.0f);
                }

                return 1;
            }
            return 0;

        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            code = args[0];

            switch (code) {
                case ASSET_141F_DIALOG_POT_O_GOLD_TIME_RECORD_NOT_BEATEN:
                case ASSET_1420_DIALOG_POT_O_GOLD_TIME_RECORD_EQUALED:
                case ASSET_1421_DIALOG_POT_O_GOLD_NEW_TIME_RECORD:
                    if (args[1] != 0) {
                        return minigameRecords_get(RECORD_89_POT_O_GOLD_TIME);
                    }
                    return POTOGOLDGAME_DATA(actor)->unk8;

                case ASSET_1422_DIALOG_POT_O_GOLD_ALL_100_HIT:
                case ASSET_1423_DIALOG_POT_O_GOLD_ALL_100_HIT_WIN_FIRST_PRIZE:
                case ASSET_1424_DIALOG_POT_O_GOLD_ALL_100_HIT_WIN_BOTH_PRIZES:
                    return POTOGOLDGAME_DATA(actor)->unk8;

                case ASSET_1425_DIALOG_POT_O_GOLD_INTRO_TIME_RECORD:
                    return minigameRecords_get(RECORD_89_POT_O_GOLD_TIME);

                case ASSET_13D2_DIALOG_GRUNTY_POT_O_GOLD_LOSE:
                case ASSET_13D3_DIALOG_GRUNTY_POT_O_GOLD_WIN_SECOND_PRIZE:
                case ASSET_13D4_DIALOG_GRUNTY_POT_O_GOLD_WIN_BOTH_PRIZES:
                case ASSET_13D5_DIALOG_GRUNTY_POT_O_GOLD_LOSE_FIRST_PRIZE:
                case ASSET_13D6_DIALOG_GRUNTY_POT_O_GOLD_WIN_FIRST_PRIZE:
                case ASSET_13D9_DIALOG_GRUNTY_POT_O_GOLD_RECORD_EQUALED:
                case ASSET_141E_DIALOG_POT_O_GOLD_TIME_RECORD_NOT_ALL_HIT:
                    return func_8080206C_chpotogoldgame(actor);

                case ASSET_13D7_DIALOG_GRUNTY_POT_O_GOLD_RECORD_NOT_BEATEN:
                case ASSET_13D8_DIALOG_GRUNTY_POT_O_GOLD_NEW_RECORD:
                    if (args[1] != 0) {
                        return minigameRecords_get(RECORD_84_POT_O_GOLD_SCORE);
                    }
                    return func_8080206C_chpotogoldgame(actor);

                case ASSET_13CD_DIALOG_GRUNTY_POT_O_GOLD_INSTRUCTIONS:
                case ASSET_13CF_DIALOG_GRUNTY_POT_O_GOLD_RETRY:
                    value = args[1];

                    switch (value) {
                        case 1:
                            return 0x2D;
                        case 2:
                            return 0x5A;
                    }
                    return 0x4B;

                case ASSET_13D0_DIALOG_GRUNTY_POT_O_GOLD_RETRY_FIRST_PRIZE:
                    if (args[1] != 0) {
                        return 0x2D;
                    }
                    return 0x5A;

                case ASSET_13D1_DIALOG_GRUNTY_POT_O_GOLD_RETRY_ALL_100:
                    return minigameRecords_get(RECORD_84_POT_O_GOLD_SCORE);

                case ASSET_1438_DIALOG_POT_O_GOLD_REPLAY_INTRO:
                    if (args[1] != 0) {
                        return minigameRecords_get(RECORD_84_POT_O_GOLD_SCORE);
                    }
                    return 0x2D;

                case ASSET_1439_DIALOG_POT_O_GOLD_REPLAY_INTRO_TIME_RECORD:
                    if (args[1] != 0) {
                        return minigameRecords_get(RECORD_89_POT_O_GOLD_TIME);
                    }
                    return 0x2D;

                case ASSET_143A_DIALOG_POT_O_GOLD_REPLAY_TIME_RECORD_NOT_ALL_HIT:
                    return func_8080206C_chpotogoldgame(actor);

                case ASSET_143D_DIALOG_POT_O_GOLD_REPLAY_NEW_TIME_RECORD:
                    if (args[1] != 0) {
                        return minigameRecords_get(RECORD_89_POT_O_GOLD_TIME);
                    }
                    return POTOGOLDGAME_DATA(actor)->unk8;

                case ASSET_143C_DIALOG_POT_O_GOLD_REPLAY_TIME_RECORD_EQUALED:
                    return POTOGOLDGAME_DATA(actor)->unk8;

                case ASSET_143B_DIALOG_POT_O_GOLD_REPLAY_TIME_RECORD_NOT_BEATEN:
                    if (args[1] != 0) {
                        return minigameRecords_get(RECORD_89_POT_O_GOLD_TIME);
                    }
                    return POTOGOLDGAME_DATA(actor)->unk8;

                case ASSET_1440_DIALOG_POT_O_GOLD_REPLAY_HIGH_SCORE_EQUALED:
                    return func_8080206C_chpotogoldgame(actor);

                case ASSET_143F_DIALOG_POT_O_GOLD_REPLAY_HIGH_SCORE_NOT_BEATEN:
                    if (args[1] != 0) {
                        return minigameRecords_get(RECORD_84_POT_O_GOLD_SCORE);
                    }
                    return func_8080206C_chpotogoldgame(actor);

                case ASSET_143E_DIALOG_POT_O_GOLD_REPLAY_ALL_100_HIT:
                    return POTOGOLDGAME_DATA(actor)->unk8;

                case ASSET_1441_DIALOG_POT_O_GOLD_REPLAY_NEW_HIGH_SCORE:
                    if (args[1] != 0) {
                        return minigameRecords_get(RECORD_84_POT_O_GOLD_SCORE);
                    }
                    return func_8080206C_chpotogoldgame(actor);

                default:
                    return 1;
            }

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            code = args[0];

            switch (code) {
                case ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN:
                    func_80800434_chpotogoldgame(actor, 7);
                    return 1;

                case ASSET_13CD_DIALOG_GRUNTY_POT_O_GOLD_INSTRUCTIONS:
                case ASSET_13CF_DIALOG_GRUNTY_POT_O_GOLD_RETRY:
                case ASSET_13D0_DIALOG_GRUNTY_POT_O_GOLD_RETRY_FIRST_PRIZE:
                case ASSET_13D1_DIALOG_GRUNTY_POT_O_GOLD_RETRY_ALL_100:
                case ASSET_1425_DIALOG_POT_O_GOLD_INTRO_TIME_RECORD:
                    if (args[1] != 0) {
                        func_80800434_chpotogoldgame(actor, 6);
                    } else {
                        func_80800434_chpotogoldgame(actor, 0xC);
                    }
                    return 1;

                case ASSET_13D3_DIALOG_GRUNTY_POT_O_GOLD_WIN_SECOND_PRIZE:
                    func_808010A0_chpotogoldgame(actor);
                    func_80800434_chpotogoldgame(actor, 9);
                    return 1;

                case ASSET_13D6_DIALOG_GRUNTY_POT_O_GOLD_WIN_FIRST_PRIZE:
                case ASSET_1423_DIALOG_POT_O_GOLD_ALL_100_HIT_WIN_FIRST_PRIZE:
                    func_808010A0_chpotogoldgame(actor);
                    func_80800434_chpotogoldgame(actor, 0xA);
                    return 1;

                case ASSET_13D4_DIALOG_GRUNTY_POT_O_GOLD_WIN_BOTH_PRIZES:
                case ASSET_1424_DIALOG_POT_O_GOLD_ALL_100_HIT_WIN_BOTH_PRIZES:
                    func_808010A0_chpotogoldgame(actor);
                    func_80800434_chpotogoldgame(actor, 0xB);
                    return 1;

                case ASSET_13D2_DIALOG_GRUNTY_POT_O_GOLD_LOSE:
                case ASSET_13D5_DIALOG_GRUNTY_POT_O_GOLD_LOSE_FIRST_PRIZE:
                case ASSET_13D7_DIALOG_GRUNTY_POT_O_GOLD_RECORD_NOT_BEATEN:
                case ASSET_13D8_DIALOG_GRUNTY_POT_O_GOLD_NEW_RECORD:
                case ASSET_13D9_DIALOG_GRUNTY_POT_O_GOLD_RECORD_EQUALED:
                case ASSET_141E_DIALOG_POT_O_GOLD_TIME_RECORD_NOT_ALL_HIT:
                case ASSET_141F_DIALOG_POT_O_GOLD_TIME_RECORD_NOT_BEATEN:
                case ASSET_1420_DIALOG_POT_O_GOLD_TIME_RECORD_EQUALED:
                case ASSET_1421_DIALOG_POT_O_GOLD_NEW_TIME_RECORD:
                case ASSET_1422_DIALOG_POT_O_GOLD_ALL_100_HIT:
                    func_808010A0_chpotogoldgame(actor);
                    func_80800434_chpotogoldgame(actor, 5);
                    return 1;

                case ASSET_141D_DIALOG_POT_O_GOLD_REFUSE:
                    func_8080227C_chpotogoldgame(actor);
                    value = character_getActiveIndex();
                    func_800F7B9C(value, 0x93);
                    return 1;

                case ASSET_1438_DIALOG_POT_O_GOLD_REPLAY_INTRO:
                case ASSET_1439_DIALOG_POT_O_GOLD_REPLAY_INTRO_TIME_RECORD:
                    func_80800434_chpotogoldgame(actor, 6);
                    return 1;

                case ASSET_143A_DIALOG_POT_O_GOLD_REPLAY_TIME_RECORD_NOT_ALL_HIT:
                case ASSET_143B_DIALOG_POT_O_GOLD_REPLAY_TIME_RECORD_NOT_BEATEN:
                case ASSET_143C_DIALOG_POT_O_GOLD_REPLAY_TIME_RECORD_EQUALED:
                case ASSET_143D_DIALOG_POT_O_GOLD_REPLAY_NEW_TIME_RECORD:
                case ASSET_143E_DIALOG_POT_O_GOLD_REPLAY_ALL_100_HIT:
                case ASSET_143F_DIALOG_POT_O_GOLD_REPLAY_HIGH_SCORE_NOT_BEATEN:
                case ASSET_1440_DIALOG_POT_O_GOLD_REPLAY_HIGH_SCORE_EQUALED:
                case ASSET_1441_DIALOG_POT_O_GOLD_REPLAY_NEW_HIGH_SCORE:
                    func_808010A0_chpotogoldgame(actor);
                    func_8080219C_chpotogoldgame(actor, ASSET_1442_DIALOG_POT_O_GOLD_REPLAY_RETRY, 0x4E);
                    return 1;

                case ASSET_1442_DIALOG_POT_O_GOLD_REPLAY_RETRY:
                    if (args[1] != 0) {
                        func_80800434_chpotogoldgame(actor, 6);
                    } else {
                        func_8080227C_chpotogoldgame(actor);
                        func_800C0850();
                        _gcfrontend_entrypoint_10();
                    }
                    return 1;

                default:
                    return 1;
            }

        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg == 5 && (s32) actor->unk70_10 == 0xB) {
                func_8080111C_chpotogoldgame(actor);
                return 4;
            }

            if (arg == 0) {
                func_80800434_chpotogoldgame(actor, 4);
                return 4;
            }
            if (arg == 3 || arg == 5) {
                func_80800434_chpotogoldgame(actor, 5);
                return 4;
            }
            func_80800434_chpotogoldgame(actor, 5);
            return 4;

        case EVENT_95_ACTOR_SPAWNED:
            if (actor->unk70_10 == 4) {
                actor_queueSpawnCall(actor, 1);
                actor->unk64_20 = 0;
            }

            return 1;

        default:
            return 0;
    }
}

void chpotogoldgame_entrypoint_0(s32 unk_0, Unk80132ED0 *unk_1)
{
    if (game_isReplayMinigame()) {
        func_80800434_chpotogoldgame(actorList_getFromMarker(unk_1), 0xE);
    } else {
        func_80800434_chpotogoldgame(actorList_getFromMarker(unk_1), 8);
    }
}

void func_808010A0_chpotogoldgame(Actor *actor)
{
    s32 cells;
    cells = func_8080206C_chpotogoldgame(actor);
    if (minigameRecords_get(RECORD_84_POT_O_GOLD_SCORE) == 100) {
        minigameRecords_submit(1, RECORD_89_POT_O_GOLD_TIME, POTOGOLDGAME_DATA(actor)->unk8);
    } else {
        if (cells == 100) {
            minigameRecords_submit(1, RECORD_89_POT_O_GOLD_TIME, POTOGOLDGAME_DATA(actor)->unk8);
        }
        minigameRecords_submit(0, RECORD_84_POT_O_GOLD_SCORE, cells);
    }
}

void func_8080111C_chpotogoldgame(Actor *actor)
{
    f32 pos[3];
    _gspropctrl_entrypoint_11(_gccubesearch_entrypoint_1(PROP_1F6_JIGGY_SPAWN, actor->position), pos);
    collectable_spawnItem(JIGGY_49_CCL_POT_O_GOLD, TYPE_1_JIGGY, pos, 1, 0);
    func_80802124_chpotogoldgame(actor, 3, 0x10);
}

void func_8080117C_chpotogoldgame(Actor *actor)
{
    f32 pos[3];

    _gspropctrl_entrypoint_11(_gccubesearch_entrypoint_1(PROP_201_CHEATO_PAGE_SPAWN, actor->position), pos);
    collectable_spawnItem(CHEATO_PAGE_17_CCL_POT_O_GOLD, TYPE_4_CHEATO, pos, 1, 0);
    func_80802124_chpotogoldgame(actor, 5, 0x10);
}

void func_808011DC_chpotogoldgame(Actor *actor)
{
    s32 i;
    PotogoldgameEgg *links;

    links = actor_getAdditionalMem(actor, 1);
    for (i = 0; i < 10; i++) {
        links[i].unk14 = 0;
        _subaddielink_entrypoint_0(links[i].unkC);
    }
}

void func_80801244_chpotogoldgame(Actor *actor)
{
    s32 off;
    s32 n;
    Actor *objs[10];
    PotogoldgameEgg *base;
    s32 x;
    s32 y;
    s32 z;
    s32 i;

    // Matching: the (s32) casts on the egg size below are needed for the match.
    base = actor_getAdditionalMem(actor, 1);
    off = 0;
    if (base->unk14 != 0) {
        do {
            if (_subaddielink_entrypoint_4(((PotogoldgameEgg *) ((u8 *) base + off))->unkC) == 0 &&
                func_808016E8_chpotogoldgame(((PotogoldgameEgg *) ((u8 *) base + off))->unk0, &x, &y, &z) != 0) {
                func_808013BC_chpotogoldgame(actor, y, x, z, 1, ((PotogoldgameEgg *) ((u8 *) base + off))->unk0);
                // Matching: empty test steers IDO's code generation.
                if (off) {
                }
            }
            off += (s32) sizeof(PotogoldgameEgg);
        } while (off < 10 * (s32) sizeof(PotogoldgameEgg) && ((PotogoldgameEgg *) ((u8 *) base + off))->unk14 != 0);
    }
    n = _subaddiefind_entrypoint_4(PROP_15F_GOLDEN_EGG, objs, 10);
    i = 0;
    if (n > 0) {
        do {
            // Matching: empty block steers IDO's code generation.
            if (1) {
            }
            off = i * (s32) sizeof(PotogoldgameEgg);
            ml_vec3f_copy(((PotogoldgameEgg *) ((u8 *) base + off))->unk0, objs[i]->position);
            _subaddielink_entrypoint_1(((PotogoldgameEgg *) ((u8 *) base + off))->unkC,objs[i]->unk0);
            i += 1;
            ((PotogoldgameEgg *) ((u8 *) base + i * (s32) sizeof(PotogoldgameEgg)))[-1].unk14 = 1;
        } while (i < n);
    }
    if (i < 10) {
        do {
            i += 1;
            ((PotogoldgameEgg *) ((u8 *) base + i * (s32) sizeof(PotogoldgameEgg)))[-1].unk14 = 0;
        } while (i < 10);
    }
}

// Sets one grid cell (sector, layer, slot) lit or unlit and updates its vertex colours.
void func_808013BC_chpotogoldgame(Actor *actor, s32 sector, s32 layer, s32 slot, s32 lit, f32 *egg)
{
    u8(*cells)[4][5];
    cells = actor_getAdditionalMem(actor, 0);
    if (lit && !cells[sector][layer][slot]) {
        if (egg)
            func_800BBCB8(egg, egg, 1.0f, 30, D_808024FC_chpotogoldgame);
        func_800FC660(14);
    }
    cells[sector][layer][slot] = lit;
    func_80801870_chpotogoldgame(layer, sector, slot, lit);
}

void func_80801494_chpotogoldgame(Actor *actor, s32 value)
{
    u8(*cells)[4][5];
    s32 sector;
    s32 layer;
    s32 slot;

    cells = actor_getAdditionalMem(actor, 0);
    for (sector = 0; sector < 5; sector++) {
        for (layer = 0; layer < 4; layer++) {
            for (slot = 0; slot < 5; slot++) {
                cells[sector][layer][slot] = value;
                func_80801870_chpotogoldgame(layer, sector, slot, value);
            }
        }
    }
}

void func_80801558_chpotogoldgame(Actor *actor)
{
    s32 color[3];
    PotGoldVector low;
    PotGoldVector high;
    f32 blend;
    low = *&D_80802540_chpotogoldgame;
    high = *&D_8080254C_chpotogoldgame;
    blend = ml_map_f((f32) func_8080206C_chpotogoldgame(actor), 100.0f, 0.0f, 0.0f, 0.5f);
    blend += ml_map_f(POTOGOLDGAME_DATA(actor)->unk14, 0.0f, 2.0f, 0.0f, 0.1f);
    blend += ml_map_f(POTOGOLDGAME_DATA(actor)->unk18, 0.0f, 2.0f, 0.0f, 0.1f);
    blend += ml_map_f(POTOGOLDGAME_DATA(actor)->unk0, 0.0f, 2.0f, 0.0f, 0.1f);
    blend += ml_map_f(POTOGOLDGAME_DATA(actor)->unk10, 0.0f, 2.0f, 0.0f, 0.1f);
    blend += ml_map_f(POTOGOLDGAME_DATA(actor)->unk4, 0.0f, 2.0f, 0.0f, 0.1f);
    func_800F3214(color, low.value, high.value, blend);
    func_800BF48C(color[0], color[1], color[2]);
    func_800C8C90(color);
}

int func_808016E8_chpotogoldgame(f32 *pos, s32 *layer, s32 *sector, s32 *slot)
{
    f32 angle;
    PotGoldHeightRanges ranges = {1825.0f, 1.57e+03f, 1475.0f, 1125.0f,
                                                 1025.0f, 6.5e+02f,  575.0f,  2.5e+02f};
    for (*layer = 0; *layer < 4; (*layer)++) {
        if (ranges.ranges[0][*layer << 1] < pos[1])
            return 0;
        if (ranges.ranges[0][(*layer << 1) + 1] < pos[1])
            break;
    }
    if (*layer >= 4)
        return 0;
    func_800F1EA4(pos, &angle);
    angle = ml_normalizeAngle_f(angle - 7.0f);
    *sector = (s32) (angle / 72.0f);
    angle = ml_remainder_f(angle, 72.0f);
    if (angle > 58.0f)
        return 0;
    *slot = (s32) (angle / 12.0f);
    if (ml_remainder_f(angle, 12.0f) > 10.0f)
        return 0;
    return 1;
}

ActorData D_80802578_chpotogoldgame = {MARKER_163_POT_O_GOLD_GAME, PROP_405_POT_O_GOLD_GAME, 0, 1, NULL, func_80800124_chpotogoldgame, func_80105834, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 0}}, NULL, func_80108ED0, 0x67, 10 * sizeof(PotogoldgameEgg), func_80800000_chpotogoldgame,
    actor_new, {{-32768, 9216}}, func_80800A94_chpotogoldgame, NULL};

void func_80801870_chpotogoldgame(s32 layer, s32 sector, s32 slot, s32 lit)
{
    sector = ((lit & 1) * 0x10) | sector;
    _glid_entrypoint_0(func_800BEA88(0), ((layer * 5) - slot) + 5,
                       (GlIdRunFunc) _chpotogoldgame_entrypoint_1, (void *) sector);
}

void chpotogoldgame_entrypoint_1(s32 unk_0, Vtx *src_vtx, Vtx *vtx, s32 count, s32 arg)
{
    s32 dim;
    Vtx *end;

    dim = arg & 0x10;
    arg &= 0xF;
    end = vtx + count;
    while (vtx < end) {
        if (func_80801998_chpotogoldgame(src_vtx) == arg) {
            if (dim) {
                vtx->v.cn[0] = 100;
                vtx->v.cn[1] = 100;
                vtx->v.cn[2] = 100;
            } else {
                vtx->v.cn[0] = 255;
                vtx->v.cn[1] = 255;
                vtx->v.cn[2] = 255;
            }
        }
        vtx++;
        src_vtx++;
    }
}

int func_80801998_chpotogoldgame(Vtx *vtx)
{
    f32 angle;
    f32 pos[3];
    ml_vec3s_to_vec3f(pos, vtx->v.ob);
    func_800F1EA4(pos, &angle);
    return angle / 72.0f;
}

void chpotogoldgame_entrypoint_2(Prop *unk_0, Unk80132ED0 *unk_1)
{
    s32 flag;
    Actor *actor;
    actor = actorList_getFromMarker(unk_1);
    switch (actor->unk6C_9) {
        case PROP_15A_NORMAL_EGG:
            flag = FLAG3_9F6_CCL_POT_O_GOLD_NORMAL_EGG_HIT;
            break;
        case PROP_15B_FIRE_EGG:
            flag = FLAG3_9F7_CCL_POT_O_GOLD_FIRE_EGG_HIT;
            break;
        case PROP_15C_ICE_EGG:
            flag = FLAG3_9F8_CCL_POT_O_GOLD_ICE_EGG_HIT;
            break;
        case PROP_15D_GRENADE_EGG:
            flag = FLAG3_9F9_CCL_POT_O_GOLD_GRENADE_EGG_HIT;
            break;
        default:
            return;
    }
    if (!flag_getValue(flag)) {
        comusic_playTrack(0xE);
        flag_setValueTrue(flag);
    }
}

s32 func_80801A7C_chpotogoldgame(Actor *actor)
{
    s32 result;

    result = 1;
    if (flag_getValue(FLAG3_9F6_CCL_POT_O_GOLD_NORMAL_EGG_HIT) || flag_getValue(FLAG_1DB_CCL_POT_O_GOLD_ACTIVATED)) {
        result &= timer_reachedValueInc(&POTOGOLDGAME_DATA(actor)->unk0, 2.0f);
    }
    if (flag_getValue(FLAG3_9F7_CCL_POT_O_GOLD_FIRE_EGG_HIT) || flag_getValue(FLAG_1DB_CCL_POT_O_GOLD_ACTIVATED)) {
        result &= timer_reachedValueInc(&POTOGOLDGAME_DATA(actor)->unk14, 2.0f);
    }
    if (flag_getValue(FLAG3_9F8_CCL_POT_O_GOLD_ICE_EGG_HIT) || flag_getValue(FLAG_1DB_CCL_POT_O_GOLD_ACTIVATED)) {
        result &= timer_reachedValueInc(&POTOGOLDGAME_DATA(actor)->unk10, 2.0f);
    }
    if (flag_getValue(FLAG3_9F9_CCL_POT_O_GOLD_GRENADE_EGG_HIT) || flag_getValue(FLAG_1DB_CCL_POT_O_GOLD_ACTIVATED)) {
        result &= timer_reachedValueInc(&POTOGOLDGAME_DATA(actor)->unk18, 2.0f);
    }
    if (flag_getValue(FLAG3_9F6_CCL_POT_O_GOLD_NORMAL_EGG_HIT) && flag_getValue(FLAG3_9F7_CCL_POT_O_GOLD_FIRE_EGG_HIT) && flag_getValue(FLAG3_9F8_CCL_POT_O_GOLD_ICE_EGG_HIT) &&
        flag_getValue(FLAG3_9F9_CCL_POT_O_GOLD_GRENADE_EGG_HIT)) {
        result &= timer_reachedValueInc(&POTOGOLDGAME_DATA(actor)->unk4, 2.0f);
    }
    _glid_entrypoint_0(func_800BEA88(0), 0x18, (GlIdRunFunc) _chpotogoldgame_entrypoint_3, actor->unk0);
    _glid_entrypoint_0(func_800BEA88(0), 0x15, (GlIdRunFunc) _chpotogoldgame_entrypoint_3, actor->unk0);
    _glid_entrypoint_0(func_800BEA88(0), 0x17, (GlIdRunFunc) _chpotogoldgame_entrypoint_3, actor->unk0);
    _glid_entrypoint_0(func_800BEA88(0), 0x16, (GlIdRunFunc) _chpotogoldgame_entrypoint_3, actor->unk0);
    _glid_entrypoint_0(func_800BEA88(0), 0x19, (GlIdRunFunc) _chpotogoldgame_entrypoint_3, actor->unk0);
    return result;
}

void chpotogoldgame_entrypoint_3(s32 light_id, Vtx *unk_1, Vtx *vtx, s32 count,
                                 Unk80132ED0 *link)
{
    Actor *actor;
    Vtx *end;
    u8 brightness;

    actor = actorList_getFromMarker(link);
    switch (light_id) {
        case 0x15:
            brightness = ml_map_f(POTOGOLDGAME_DATA(actor)->unk14, 0.0f, 2.0f, 100.0f, 255.0f);
            break;
        case 0x16:
            brightness = ml_map_f(POTOGOLDGAME_DATA(actor)->unk18, 0.0f, 2.0f, 100.0f, 255.0f);
            break;
        case 0x17:
            brightness = ml_map_f(POTOGOLDGAME_DATA(actor)->unk10, 0.0f, 2.0f, 100.0f, 255.0f);
            break;
        case 0x18:
            brightness = ml_map_f(POTOGOLDGAME_DATA(actor)->unk0, 0.0f, 2.0f, 100.0f, 255.0f);
            break;
        case 0x19:
            brightness = ml_map_f(POTOGOLDGAME_DATA(actor)->unk4, 0.0f, 2.0f, 100.0f, 255.0f);
    }
    for (end = vtx + count; vtx < end; vtx++) {
        vtx->v.cn[0] = brightness;
        vtx->v.cn[1] = brightness;
        vtx->v.cn[2] = brightness;
    }
}

// Returns the number of lit cells (0-100).
s32 func_8080206C_chpotogoldgame(Actor *actor)
{
    u8(*cells)[4][5];
    s32 layer;
    s32 sector;
    s32 count;
    s32 slot;

    count = 0;
    cells = actor_getAdditionalMem(actor, 0);
    for (sector = 0; sector < 5; sector++) {
        for (layer = 0; layer < 4; layer++) {
            for (slot = 0; slot < 5; slot++) {
                if (cells[sector][layer][slot]) {
                    count++;
                }
            }
        }
    }
    return count;
}

void func_80802124_chpotogoldgame(Actor *actor, s32 unk_1, s32 unk_2)
{
    s32 state;
    state = POTOGOLDGAME_DATA(actor)->unk1C;

    switch (state) {
        case 0:
            _capod_entrypoint_2(actor->unk0, 0x29, 0x10);
        case 1:
            POTOGOLDGAME_DATA(actor)->unk1C = 2;
        case 2:
            _capod_entrypoint_6(actor->unk0, unk_1, unk_2);
    }
}

void func_8080219C_chpotogoldgame(Actor *actor, s32 dialog_id, s32 unk_2)
{
    f32 pos[3];
    f32 offset[3];

    switch (POTOGOLDGAME_DATA(actor)->unk1C) {
        case 1:
            break;
        case 0:
            _capod_entrypoint_2(actor->unk0, 0x29, 0x10);
        default:
            _capod_entrypoint_8(1);
            POTOGOLDGAME_DATA(actor)->unk1C = 1;
            _gcdialogcamera_entrypoint_6(actor->unk0);
            _gcdialogcamera_entrypoint_8();
            _capod_entrypoint_7(5, 1);
    }

    character_getCoords(character_getActiveIndex(), pos);
    ml_vec3f_getVecFromYaw(offset, character_getYaw(character_getActiveIndex()), 300.0f);
    ml_vec3f_add(pos, offset);
    _subaddiedialog_entrypoint_11(actor->unk0, dialog_id, unk_2, pos, ZOOMBOX_SPRITE_22_GRUNTY);
}

void func_8080227C_chpotogoldgame(Actor *actor)
{
    u32 *ptr = &POTOGOLDGAME_DATA(actor)->unk1C;

    if (*ptr) {
        _capod_entrypoint_3(0);
        *ptr = 0;
    }
}

ActorData* chpotogoldgame_entrypoint_4(void)
{
    return &D_80802578_chpotogoldgame;
}
