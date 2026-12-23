#include "common.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/musicplayer.h"
#include "core2/theme.h"
#include "core2/rand.h"
#include "gs/propctrl.h"
#include "ca/pod.h"
#include "core1/joy.h"
#include "core2/gc/dialog.h"
#include "core2/sfx/source.h"
#include "core2/map/cutscene_triggers.h"
#include "core2/spline.h"
#include "core2/collectable.h"
#include "core2/asset.h"
#include "core2/model/modelRender.h"
#include "core2/map/gsworld.h"
#include "ba/playerapi.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actorrotation.h"
#include "core2/actormodel.h"
#include "core2/actorspline.h"
#include "core2/actorplayer.h"
#include "gc/cubesearch.h"
#include "gc/dialogcamera.h"
#include "gc/goto.h"
#include "gl/splinefind.h"
#include "su/baddieDll.h"
#include "su/baddiedialog.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ u8 pad4[8];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ u8 pad10[4];
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
} FantasyAthleteData;

#define FANTASYATHLETE_DATA(a) ((FantasyAthleteData *) (a)->actorData)


typedef struct {
    f32 start[3];
    f32 dir[3];
    f32 mid[3];
    f32 halfLen;
} AthleteLane;
typedef struct {
    /* 0x00 */ AthleteLane lane[3];
    /* 0x78 */ s32 models[7];
    /* 0x94 */ f32 rotations[7];
} FantasyAthleteMem;
typedef struct {
    Vec2f local_0[6];
} AthleteCurve6;
typedef struct {
    Vec2f local_0[5];
} AthleteCurve5;
extern f32 func_80105B0C(Actor *, f32);
void func_808015D8_chfantasyathlete(f32 *end_pos, f32 *start_pos, f32 *mid, f32 *dir, f32 *half_len);
void func_80801654_chfantasyathlete(Actor *actor, FantasyAthleteMem *paths);
s32 func_80802950_chfantasyathlete(Actor *actor);
void func_80802D74_chfantasyathlete(Actor *actor);
void func_8080094C_chfantasyathlete(Actor *actor, s32 state);
void func_80801974_chfantasyathlete(Actor *actor);
s32 func_8080298C_chfantasyathlete(Actor *param_0, f32 *param_1, f32 *param_2, f32 *param_3,
                                   f32 param_4);
s32 func_80802730_chfantasyathlete(Actor *param_0, s32 param_1, s32 param_2, s16 param_3,
                                   s16 param_4, s32 param_5);
void func_80801718_chfantasyathlete(Actor *actor);
s32 func_80801114_chfantasyathlete(Actor *param_0, f32 *param_1, f32 *param_2, f32 *param_3,
                                   f32 param_4, f32 *param_5, f32 *param_6);
void func_80802C94_chfantasyathlete(Actor *actor, s32 param_1, s32 param_2);
void func_80802C18_chfantasyathlete(Actor *actor, ActorMarker *param_1, s32 param_2, s32 param_3);
void func_808018B8_chfantasyathlete(Actor *param_0, FantasyAthleteMem *param_1, s32 param_2,
                                    u8 param_3);

void func_80802DA8_chfantasyathlete(Actor *actor);
void func_80802D38_chfantasyathlete(Actor *actor);
void func_80800314_chfantasyathlete(Actor *actor);
void func_80800060_chfantasyathlete(Actor *this);
s32 func_808011E4_chfantasyathlete(Actor *actor, s32 msg, s32 arg);

ActorAnimation D_80803030_chfantasyathlete[36] = {
    {0.0f, 0, 0},
    {5.7f, ASSET_3F9_ANIM_MR_FIT_IDLE, 9},
    {5.7f, ASSET_3F9_ANIM_MR_FIT_IDLE, 9},
    {5.7f, ASSET_3F9_ANIM_MR_FIT_IDLE, 9},
    {4.4f, ASSET_3FE_ANIM_MR_FIT_LOSE, 9},
    {1.0f, ASSET_3FA_ANIM_MR_FIT_RUN, 9},
    {1.0f, ASSET_3FA_ANIM_MR_FIT_RUN, 9},
    {2.2f, ASSET_3FC_ANIM_MR_FIT_SACK_RACE_MOVE, 9},
    {1.0f, ASSET_3FB_ANIM_MR_FIT_SACK_RACE_IDLE, 9},
    {1.0f, ASSET_3FB_ANIM_MR_FIT_SACK_RACE_IDLE, 9},
    {1.0f, ASSET_3FB_ANIM_MR_FIT_SACK_RACE_IDLE, 9},
    {1.0f, ASSET_3FB_ANIM_MR_FIT_SACK_RACE_IDLE, 9},
    {1.0f, ASSET_3FC_ANIM_MR_FIT_SACK_RACE_MOVE, 9},
    {1.0f, ASSET_3FB_ANIM_MR_FIT_SACK_RACE_IDLE, 9},
    {2.6f, ASSET_3FF_ANIM_MR_FIT_SACK_RACE_WIN, 9},
    {2.6f, ASSET_400_ANIM_MR_FIT_SACK_RACE_LOSE, 9},
    {2.6f, ASSET_3FF_ANIM_MR_FIT_SACK_RACE_WIN, 9},
    {2.6f, ASSET_3FF_ANIM_MR_FIT_SACK_RACE_WIN, 9},
    {2.6f, ASSET_3FF_ANIM_MR_FIT_SACK_RACE_WIN, 9},
    {1.0f, ASSET_3FC_ANIM_MR_FIT_SACK_RACE_MOVE, 9},
    {1.0f, ASSET_3FC_ANIM_MR_FIT_SACK_RACE_MOVE, 9},
    {2.2f, ASSET_3FA_ANIM_MR_FIT_RUN, 9},
    {5.7f, ASSET_3F9_ANIM_MR_FIT_IDLE, 9},
    {5.7f, ASSET_3F9_ANIM_MR_FIT_IDLE, 9},
    {5.7f, ASSET_3F9_ANIM_MR_FIT_IDLE, 9},
    {5.7f, ASSET_3F9_ANIM_MR_FIT_IDLE, 9},
    {5.7f, ASSET_3FA_ANIM_MR_FIT_RUN, 9},
    {5.7f, ASSET_3F9_ANIM_MR_FIT_IDLE, 9},
    {2.6f, ASSET_3FD_ANIM_MR_FIT_WIN, 9},
    {4.4f, ASSET_3FE_ANIM_MR_FIT_LOSE, 9},
    {5.7f, ASSET_3F9_ANIM_MR_FIT_IDLE, 9},
    {2.6f, ASSET_3FD_ANIM_MR_FIT_WIN, 9},
    {5.7f, ASSET_3F9_ANIM_MR_FIT_IDLE, 9},
    {1.0f, ASSET_3FA_ANIM_MR_FIT_RUN, 9},
    {2.6f, ASSET_3FD_ANIM_MR_FIT_WIN, 0x4A},
    {5.7f, ASSET_3F9_ANIM_MR_FIT_IDLE, 9},
};
f32 D_80803150_chfantasyathlete[3] = {1.395e+04f, 4045.0f, -1.399e+04f};
AthleteCurve6 D_8080315C_chfantasyathlete = {{{0.0f, 0.4f}, {0.2f, 1.0f}, {0.3f, 1.0f}, {0.5f, 0.4f}, {0.7f, 1.0f}, {0.8f, 1.0f}}};
AthleteCurve5 D_8080318C_chfantasyathlete = {{{0.16f, 0.0f}, {0.2f, 0.75f}, {0.43f, 1.0f}, {0.7f, 0.75f}, {0.64f, 0.0f}}};
ActorData D_808031B4_chfantasyathlete = {MARKER_158_GENERIC, PROP_477_MR_FIT, ASSET_89E_MODEL_MR_FIT, 1, D_80803030_chfantasyathlete, func_80802DA8_chfantasyathlete,
    func_80800314_chfantasyathlete, actor_drawWithPreDrawEvent, 0xBB8, 0, 1.5f, 0, 0, {{132, 256}},
    NULL, func_80108ED0, 0xB0, 0, func_80800060_chfantasyathlete, actor_new,
    {{-31744, 17410}}, func_808011E4_chfantasyathlete, NULL};

void func_80800000_chfantasyathlete(Actor *unk_0, s32 enable)
{
    if (enable != 0) {
        if (!flag_getAndSetValue(FLAG3_A51_CCL_MR_FIT_MUSIC_STATE_SUSPENDED, 1)) {
            func_800C78CC(1);
        }
    } else {
        if (flag_getAndSetValue(FLAG3_A51_CCL_MR_FIT_MUSIC_STATE_SUSPENDED, 0) != 0) {
            func_800C78CC(0);
        }
    }
}

void func_80800060_chfantasyathlete(Actor *this)
{
    FantasyAthleteMem *local;
    Prop *props[2];
    f32 vec[3];

    if (_glcutDll_entrypoint_20()) {
        func_8080094C_chfantasyathlete(this, 0x22);
        return;
    }
    local = actor_getAdditionalMem(this, 0);
    if (!collectable_isSpawned(JIGGY_48_CCL_MR_FIT, TYPE_1_JIGGY)) {
        func_80801654_chfantasyathlete(this, local);
        _gccubesearch_entrypoint_9(PROP_47B_MR_FIT_SPRINT_LINE, props, 2);
        _gspropctrl_entrypoint_11(props[0], vec);
        _gspropctrl_entrypoint_11(props[1], local->lane[2].start);
        func_808015D8_chfantasyathlete(vec, local->lane[2].start, local->lane[2].mid,
                                       local->lane[2].dir, &local->lane[2].halfLen);
        if (flag_getValue(FLAG_3DD_CCL_MR_FIT_SACK_RACE_WON)) {
            if (map_getCurrentExit() != 0x18) {
                func_8080094C_chfantasyathlete(this, 0x16);
            }
        } else {
            _gccubesearch_entrypoint_9(PROP_47A_MR_FIT_SACK_RACE_LINE, props, 2);
            _gspropctrl_entrypoint_11(props[0], local->lane[1].start);
            _gspropctrl_entrypoint_11(props[1], vec);
            func_808015D8_chfantasyathlete(vec, local->lane[1].start, local->lane[1].mid,
                                           local->lane[1].dir, &local->lane[1].halfLen);
            if (flag_getValue(FLAG_3DC_CCL_MR_FIT_HIGH_JUMP_WON)) {
                if (map_getCurrentExit() != 0x17) {
                    func_8080094C_chfantasyathlete(this, 8);
                }
            } else {
                _gccubesearch_entrypoint_9(PROP_478_MR_FIT_HIGH_JUMP_LINE, props, 2);
                _gspropctrl_entrypoint_11(props[1], local->lane[0].start);
                _gspropctrl_entrypoint_11(props[0], vec);
                func_808015D8_chfantasyathlete(vec, local->lane[0].start, local->lane[0].mid,
                                               local->lane[0].dir, &local->lane[0].halfLen);
                func_8080094C_chfantasyathlete(this, 1);
            }
        }
        if (map_getCurrentExit() == 0x17) {
            func_800F608C(character_getActiveIndex(), 3);
            if (flag_getValue(FLAG2_6D6_CCL_MR_FIT_RACE_FINISHED)) {
                if (flag_getValue(FLAG2_6D7_CCL_MR_FIT_RACE_WON)) {
                    func_8080094C_chfantasyathlete(this, 0xF);
                } else {
                    func_8080094C_chfantasyathlete(this, 0xE);
                }
                flag_setValueFalse(FLAG2_6D6_CCL_MR_FIT_RACE_FINISHED);
            } else {
                func_8080094C_chfantasyathlete(this, 0xB);
            }
        } else if (map_getCurrentExit() == 0x18) {
            if (flag_getValue(FLAG2_6D6_CCL_MR_FIT_RACE_FINISHED)) {
                if (flag_getValue(FLAG2_6D7_CCL_MR_FIT_RACE_WON)) {
                    func_8080094C_chfantasyathlete(this, 0x1D);
                } else {
                    func_8080094C_chfantasyathlete(this, 0x1C);
                }
                flag_setValueFalse(FLAG2_6D6_CCL_MR_FIT_RACE_FINISHED);
            } else {
                func_8080094C_chfantasyathlete(this, 0x19);
            }
        }
    } else {
        actorMarker_mark_delete(this->unk0);
    }
}

void func_80800314_chfantasyathlete(Actor *actor)
{
    FantasyAthleteMem *data;
    s32 text_first;
    s32 text_repeat;
    f32 player_pos[3];

    data = actor_getAdditionalMem(actor, 0);

    switch (actor->unk70_10) {
        case 1:
            text_first = 0;

            switch (character_getTransform(character_getActiveIndex())) {
                case 1:
                    text_first = ASSET_13E0_DIALOG_MR_FIT_FIRST_MEET;
                    text_repeat = ASSET_13E1_DIALOG_MR_FIT_HIGH_JUMP_REPEAT;
                    break;
                case 0xA:
                    text_first = ASSET_1454_DIALOG_MR_FIT_MEET_AS_BANJO;
                    text_repeat = ASSET_13E1_DIALOG_MR_FIT_HIGH_JUMP_REPEAT;
                    break;
                case 0xB:
                    text_first = ASSET_1455_DIALOG_MR_FIT_MEET_AS_KAZOOIE;
                    text_repeat = ASSET_1456_DIALOG_MR_FIT_HIGH_JUMP_REMINDER_AS_KAZOOIE;
            }

            if (text_first != 0) {
                func_80802730_chfantasyathlete(actor, FLAG_3D9_DIALOG_CCL_MR_FIT, 0x1F4, (s16) text_first, text_repeat, 0);
            }

            if (func_800F6720(character_getActiveIndex()) != 0) {
                break;
            }

            if (!flag_getValue(FLAG_3D9_DIALOG_CCL_MR_FIT)) {
                break;
            }

            character_getCoords(character_getActiveIndex(), player_pos);

            if (func_80801114_chfantasyathlete(actor, data->lane[0].dir, data->lane[0].mid,
                                               data->lane[0].start, data->lane[0].halfLen, player_pos,
                                               &FANTASYATHLETE_DATA(actor)->unk14)) {
                func_8080094C_chfantasyathlete(actor, 2);
            }
            break;

        case 2:
            if (character_isStable(character_getActiveIndex())) {
                func_8080094C_chfantasyathlete(actor, 3);
            }
            break;

        case 3:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                func_8080094C_chfantasyathlete(actor, 4);
            }
            break;

        case 4:
            func_80802730_chfantasyathlete(actor, 0, 0, ASSET_13E2_DIALOG_MR_FIT_HIGH_JUMP_WIN, 0, 0);
            break;

        case 5:
            if (func_80802950_chfantasyathlete(actor)) {
                func_8080094C_chfantasyathlete(actor, actor->unk70_10 + 1);
            }
            break;

        case 6:
        case 7:
        case 20:
        case 21:
            func_80801718_chfantasyathlete(actor);
            func_80105834(actor);

            if (func_80105A5C(actor)) {
                func_8080094C_chfantasyathlete(actor, actor->unk70_10 + 1);
            }
            break;

        case 8:
            if (character_includedInTransformMask(character_getActiveIndex(), 0x200) && func_800F5C94(character_getActiveIndex()) == 0xC) {
                if (timer_reachedZero_dupe(&actor->unk58)) {
                    func_80802730_chfantasyathlete(actor, 0, 0x1F4,
                                                   flag_getValue(FLAG_341_CCL_MR_FIT_SACK_RACE_RUN) ? ASSET_1435_DIALOG_MR_FIT_SACK_RACE_OFFER_AGAIN : ASSET_1434_DIALOG_MR_FIT_SACK_RACE_OFFER, 0, 1);
                }
            } else {
                actor->unk58 = 2.0f;
                func_80802730_chfantasyathlete(actor, FLAG_3DA_DIALOG_CCL_MR_FIT_SACK_RACE, 0x1F4, ASSET_13E3_DIALOG_MR_FIT_SACK_RACE_INTRO, ASSET_13E4_DIALOG_MR_FIT_SACK_RACE_REPEAT, 0);
            }
            break;

        case 11:
            actor->unk54 = func_80105B0C(actor, 0);

            func_80802950_chfantasyathlete(actor);
            break;

        case 12:
            if (func_8080298C_chfantasyathlete(actor, data->lane[1].dir, data->lane[1].mid,
                                               data->lane[1].start, data->lane[1].halfLen)) {
                func_8080094C_chfantasyathlete(actor, 0xD);
                flag_setValueTrue(FLAG_341_CCL_MR_FIT_SACK_RACE_RUN);
            }
            break;

        case 14:
            func_80802730_chfantasyathlete(actor, 0, 0, ASSET_13E7_DIALOG_MR_FIT_SACK_RACE_LOSE, 0, 1);
            break;

        case 15:
            func_80802730_chfantasyathlete(actor, 0, 0, ASSET_13E6_DIALOG_MR_FIT_SACK_RACE_WIN, 0, 0);
            break;

        case 17:
            if (func_80802950_chfantasyathlete(actor)) {
                func_8080094C_chfantasyathlete(actor, 0x12);
            }
            break;

        case 18:
            if (!func_8010C9B0(actor->position, 0x1F4) || controller_getHeldFrames(0, 1)) {
                func_8080094C_chfantasyathlete(actor, 8);
            }
            break;

        case 19:
            if (func_80802950_chfantasyathlete(actor)) {
                func_8080094C_chfantasyathlete(actor, 0x14);
            }
            break;

        case 22:
            if (character_statetimer_get(character_getActiveIndex(), 3) > 0.0f) {
                func_80802730_chfantasyathlete(actor, FLAG_448_DIALOG_CCL_MR_FIT_SPRINT_RACE_OFFER, 0x1F4, ASSET_1437_DIALOG_MR_FIT_SPRINT_RACE_OFFER, ASSET_1437_DIALOG_MR_FIT_SPRINT_RACE_OFFER, 1);
            } else {
                func_80802730_chfantasyathlete(actor, FLAG_3DB_DIALOG_CCL_MR_FIT_SPRINT_RACE, 0x1F4, ASSET_13E8_DIALOG_MR_FIT_SPRINT_RACE_INTRO, ASSET_13E9_DIALOG_MR_FIT_SPRINT_RACE_REPEAT, 1);
            }
            break;

        case 25:
            actor->unk54 = func_80105B0C(actor, 0);

            func_80802950_chfantasyathlete(actor);
            break;

        case 26:
            if (func_8080298C_chfantasyathlete(actor, data->lane[2].dir, data->lane[2].mid,
                                               data->lane[2].start, data->lane[2].halfLen)) {
                func_8080094C_chfantasyathlete(actor, 0x1B);
            }
            break;

        case 27:
            if (!comusic_isTrackQueued(0x16) && !comusic_isTrackQueued(0x17)) {
                _gcgoto_entrypoint_1(map_getCurrent(), 0x18);
            }
            break;

        case 28:
            func_80802730_chfantasyathlete(actor, 0, 0, ASSET_13EC_DIALOG_MR_FIT_SPRINT_RACE_LOSE, 0, 1);
            break;

        case 29:
            func_80802730_chfantasyathlete(actor, 0, 0, ASSET_13EB_DIALOG_MR_FIT_SPRINT_RACE_WIN, 0, 0);
            break;

        case 31:
            if (func_80802950_chfantasyathlete(actor)) {
                func_8080094C_chfantasyathlete(actor, 0x20);
            }
            break;

        case 32:
            if (!func_8010C9B0(actor->position, 0x1F4) || controller_getHeldFrames(0, 1)) {
                func_8080094C_chfantasyathlete(actor, 0x16);
            }
            break;

        case 33:
            func_80801718_chfantasyathlete(actor);
            func_80105834(actor);

            if (func_80105A5C(actor)) {
                func_80802D38_chfantasyathlete(actor);
                func_80800000_chfantasyathlete(actor, 0);
                actorMarker_mark_delete(actor->unk0);
            }
            break;

        case 34:
            if (func_80101DDC(actor)) {
                func_8080094C_chfantasyathlete(actor, 0x23);
            }
    }

    func_8010C908(actor, actor->position);

    func_80801974_chfantasyathlete(actor);
}

void func_8080094C_chfantasyathlete(Actor *actor, s32 state)
{
    extern f32 D_80803150_chfantasyathlete[];

    FantasyAthleteMem *data;
    f32 saved_val;
    f32 dialog_pos[3];
    f32 player_pos[3];
    f32 saved_val2;
    f32 dialog_pos2[3];
    f32 player_pos2[3];

    data = actor_getAdditionalMem(actor, 0);

    if (actor->unk70_10 == 0x16) {
        func_80800000_chfantasyathlete(actor, 1);
    }

    switch (state) {
        case 1:
            FANTASYATHLETE_DATA(actor)->unk14 = 1.0f;

            func_808018B8_chfantasyathlete(actor, data, 0, 0xA);

            FANTASYATHLETE_DATA(actor)->unk18 = 0.0f;
            FANTASYATHLETE_DATA(actor)->unkC = 0.0f;
            break;

        case 2:
            comusic_playTrack(0x10);
            break;

        case 3:
            flag_setValueTrue(FLAG_3DC_CCL_MR_FIT_HIGH_JUMP_WON);
            actor->unk58 = 0.0f;
            break;

        case 5:
            saved_val = actor->rotation[1];

            func_80802C18_chfantasyathlete(actor, actor->unk0, 0x3B, 0x2810);

            _subaddieDll_entrypoint_4(actor, 1);
            func_8010573C(actor, 0.0f);

            actor->unk54 = actor->rotation[1];

            actor->rotation[1] = saved_val;
            break;

        case 6:
            FANTASYATHLETE_DATA(actor)->unk18 = 750.0f;
            break;

        case 7:
            func_808018B8_chfantasyathlete(actor, data, 1, 6);

            func_80802C18_chfantasyathlete(actor, actor->unk0, 0x3C, 0x2810);

            FANTASYATHLETE_DATA(actor)->unk18 = 800.0f;
            FANTASYATHLETE_DATA(actor)->unkC = 800.0f;
            break;

        case 8:
            if (actor->unk70_10 == 7) {
                func_808018B8_chfantasyathlete(actor, data, 2, 5);
            } else {
                func_808018B8_chfantasyathlete(actor, data, 2, 0xA);
            }

            _subaddieDll_entrypoint_4(actor, 0);

            FANTASYATHLETE_DATA(actor)->unk18 = 0.0f;
            FANTASYATHLETE_DATA(actor)->unkC = 0.0f;
            actor->unk58 = 2.0f;

            func_80802D38_chfantasyathlete(actor);
            break;

        case 9:
            actor->unk79_4 = 2;

            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1412_DIALOG_MR_FIT_SACK_RACE_REFUSE, 0xF,
                                          actor->position, ZOOMBOX_SPRITE_6B_MR_FIT);
            break;

        case 10:
            func_80802D38_chfantasyathlete(actor);
            flag_setValueFalse(FLAG2_6D6_CCL_MR_FIT_RACE_FINISHED);
            _gcgoto_entrypoint_1(map_getCurrent(), 0x17);
            break;

        case 11:
            character_getCoords(character_getActiveIndex(), player_pos);

            ml_vec3f_getVecFromYaw(dialog_pos, 65.0f, 200.0f);

            ml_vec3f_add(dialog_pos, player_pos);

            func_808018B8_chfantasyathlete(actor, data, 2, 6);

            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_13E5_DIALOG_MR_FIT_SACK_RACE_START, 0xF, dialog_pos,
                                          ZOOMBOX_SPRITE_6B_MR_FIT);

            func_80802C94_chfantasyathlete(actor, 2, 0);
            _subaddieDll_entrypoint_4(actor, 1);
            func_800F7B9C(character_getActiveIndex(), 0x7F);
            break;

        case 12:
            actor->unk64_20 = 0;
            actor->unk64_19 = 0;

            FANTASYATHLETE_DATA(actor)->unk14 = 1.0f;
            FANTASYATHLETE_DATA(actor)->unk1C = 1.0f;
            FANTASYATHLETE_DATA(actor)->unk18 = 1050.0f;

            func_800FDC28(0x13);
            func_80802D38_chfantasyathlete(actor);
            break;

        case 13:
            flag_setValue(FLAG2_6D7_CCL_MR_FIT_RACE_WON, !actor->unk64_19);

            flag_setValueTrue(FLAG2_6D6_CCL_MR_FIT_RACE_FINISHED);
            _gcgoto_entrypoint_1(map_getCurrent(), 0x17);
            break;

        case 14:
            func_808018B8_chfantasyathlete(actor, data, 2, 0xA);

            actor->rotation[1] = func_8010CD28(actor);
            break;

        case 15:
            flag_setValueTrue(FLAG_3DD_CCL_MR_FIT_SACK_RACE_WON);

            func_808018B8_chfantasyathlete(actor, data, 2, 0xA);

            actor->rotation[1] = func_8010CD28(actor);
            break;

        case 16:
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1413_DIALOG_MR_FIT_SACK_RACE_REMATCH_REFUSE, 0xF,
                                          actor->position, ZOOMBOX_SPRITE_6B_MR_FIT);

            func_800F7B9C(character_getActiveIndex(), 0x80);
            break;

        case 17:
            actor->unk54 = data->rotations[2];

            func_80802D38_chfantasyathlete(actor);
            break;

        case 19:
            saved_val2 = actor->rotation[1];

            func_808018B8_chfantasyathlete(actor, data, 3, 5);

            actor->unk54 = actor->rotation[1];

            actor->rotation[1] = saved_val2;

            func_80802C18_chfantasyathlete(actor, actor->unk0, 0x3D, 0x2811);
            break;

        case 20:
            _subaddieDll_entrypoint_4(actor, 1);

            FANTASYATHLETE_DATA(actor)->unkC = 0.0f;
            FANTASYATHLETE_DATA(actor)->unk18 = 750.0f;
            break;

        case 21:
            func_80802C18_chfantasyathlete(actor, actor->unk0, 0x3E, 0x2811);

            func_808018B8_chfantasyathlete(actor, data, 4, 6);

            FANTASYATHLETE_DATA(actor)->unk18 = 750.0f;
            FANTASYATHLETE_DATA(actor)->unkC = 750.0f;

            func_800F7B9C(character_getActiveIndex(), 0x80);
            break;

        case 22:
            _subaddieDll_entrypoint_4(actor, 0);

            if (actor->unk70_10 == 0x15) {
                func_808018B8_chfantasyathlete(actor, data, 5, 5);
            } else {
                func_808018B8_chfantasyathlete(actor, data, 5, 0xA);
            }

            FANTASYATHLETE_DATA(actor)->unk18 = 0.0f;
            FANTASYATHLETE_DATA(actor)->unkC = 0.0f;

            func_80800000_chfantasyathlete(actor, 0);
            func_80802D38_chfantasyathlete(actor);
            break;

        case 23:
            actor->unk79_4 = 2;

            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1414_DIALOG_MR_FIT_SPRINT_RACE_REFUSE, 0xF,
                                          actor->position, ZOOMBOX_SPRITE_6B_MR_FIT);
            break;

        case 24:
            func_80802D38_chfantasyathlete(actor);
            flag_setValueFalse(FLAG2_6D6_CCL_MR_FIT_RACE_FINISHED);
            _gcgoto_entrypoint_1(map_getCurrent(), 0x18);
            break;

        case 25:
            character_getCoords(character_getActiveIndex(), player_pos2);

            ml_vec3f_getVecFromYaw(dialog_pos2, 335.0f, 200.0f);

            ml_vec3f_add(dialog_pos2, player_pos2);

            func_808018B8_chfantasyathlete(actor, data, 5, 6);

            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_13EA_DIALOG_MR_FIT_SPRINT_RACE_START, 0xF, dialog_pos2,
                                          ZOOMBOX_SPRITE_6B_MR_FIT);
            break;

        case 26:
            func_80802D38_chfantasyathlete(actor);

            actor->unk64_20 = 0;
            actor->unk64_19 = 0;

            FANTASYATHLETE_DATA(actor)->unk14 = 1.0f;
            FANTASYATHLETE_DATA(actor)->unk1C = 1.0f;

            _subaddieDll_entrypoint_4(actor, 1);

            FANTASYATHLETE_DATA(actor)->unkC = 0.0f;
            FANTASYATHLETE_DATA(actor)->unk18 = 1400.0f;

            func_800FDC28(0x13);
            break;

        case 27:
            flag_setValue(FLAG2_6D7_CCL_MR_FIT_RACE_WON, !actor->unk64_19);

            flag_setValueTrue(FLAG2_6D6_CCL_MR_FIT_RACE_FINISHED);
            _gcgoto_entrypoint_1(map_getCurrent(), 0x18);
            break;

        case 28:
            func_808018B8_chfantasyathlete(actor, data, 5, 0xA);

            actor->rotation[1] = func_8010CD28(actor);
            break;

        case 29:
            func_808018B8_chfantasyathlete(actor, data, 5, 0xA);

            actor->rotation[1] = func_8010CD28(actor);
            break;

        case 30:
            func_800F82D4(character_getActiveIndex(), 0);

            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1415_DIALOG_MR_FIT_SPRINT_RACE_REMATCH_REFUSE, 0xF,
                                          actor->position, ZOOMBOX_SPRITE_6B_MR_FIT);
            break;

        case 31:
            actor->unk54 = data->rotations[5];
            break;

        case 32:
            func_80802D38_chfantasyathlete(actor);
            break;

        case 33:
            collectable_spawnItem(JIGGY_48_CCL_MR_FIT, TYPE_1_JIGGY, actor->position, 0, 0);

            func_80802C18_chfantasyathlete(actor, actor->unk0, 0x40, 0x2830);

            func_808018B8_chfantasyathlete(actor, data, 6, 5);

            _subaddieDll_entrypoint_4(actor, 1);

            actor->unk58 = 1.0f;
            FANTASYATHLETE_DATA(actor)->unkC = 0.0f;
            FANTASYATHLETE_DATA(actor)->unk18 = 700.0f;
            break;

        case 34:
            ml_vec3f_copy(actor->position, D_80803150_chfantasyathlete);
    }

    func_80102424(actor, state);
}

s32 func_80801114_chfantasyathlete(Actor *actor, f32 *unk_1, f32 *unk_2, f32 *unk_3,
                                   f32 unk_4, f32 *player_pos, f32 *last_value)
{
    f32 progress;
    f32 dir[3];
    s32 crossed;

    if (func_800F00A4(unk_2, unk_4, 1000.0f, 0.0f, player_pos)) {
        ml_getdiff_vec3f(dir, player_pos, unk_3);
        ml_vec3f_normalizeMagnitude(dir);
        progress = func_800F1CF0(unk_1, dir);
        crossed = progress >= 0.0f && *last_value <= 0.0f;
        *last_value = progress;
        return crossed;
    }
    *last_value = 1.0f;
    return 0;
}

s32 func_808011E4_chfantasyathlete(Actor *actor, s32 msg, s32 arg)
{
    f32 cam_params[4];
    s32 dialog_id;
    u32 choice;

    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            actor->unk79_4 = 3;
            switch (((s16 *) &arg)[0]) {
                case ASSET_13E2_DIALOG_MR_FIT_HIGH_JUMP_WIN:
                    func_8080094C_chfantasyathlete(actor, 5);
                    break;
                case ASSET_1434_DIALOG_MR_FIT_SACK_RACE_OFFER:
                case ASSET_1435_DIALOG_MR_FIT_SACK_RACE_OFFER_AGAIN:
                    if (((s16 *) &arg)[1] == 1) {
                        func_8080094C_chfantasyathlete(actor, 0xA);
                    } else {
                        func_8080094C_chfantasyathlete(actor, 9);
                    }
                    break;
                case ASSET_1412_DIALOG_MR_FIT_SACK_RACE_REFUSE:
                    func_8080094C_chfantasyathlete(actor, 8);
                    break;
                case ASSET_1411_DIALOG_MR_FIT_SACK_RACE_REMINDER:
                    func_8080094C_chfantasyathlete(actor, 8);
                    break;
                case ASSET_13E5_DIALOG_MR_FIT_SACK_RACE_START:
                    func_8080094C_chfantasyathlete(actor, 0xC);
                    break;
                case ASSET_13E7_DIALOG_MR_FIT_SACK_RACE_LOSE:
                    if (((s16 *) &arg)[1] == 1) {
                        func_8080094C_chfantasyathlete(actor, 0xB);
                    } else {
                        func_8080094C_chfantasyathlete(actor, 0x10);
                    }
                    break;
                case ASSET_1413_DIALOG_MR_FIT_SACK_RACE_REMATCH_REFUSE:
                    func_8080094C_chfantasyathlete(actor, 0x11);
                    break;
                case ASSET_13E6_DIALOG_MR_FIT_SACK_RACE_WIN:
                    func_800C01A8(0x6B, 0x4000);
                    func_8080094C_chfantasyathlete(actor, 0x13);
                    break;
                case ASSET_13E8_DIALOG_MR_FIT_SPRINT_RACE_INTRO:
                case ASSET_13E9_DIALOG_MR_FIT_SPRINT_RACE_REPEAT:
                case ASSET_1437_DIALOG_MR_FIT_SPRINT_RACE_OFFER:
                    if (((s16 *) &arg)[1] == 1) {
                        func_8080094C_chfantasyathlete(actor, 0x18);
                    } else {
                        func_8080094C_chfantasyathlete(actor, 0x17);
                    }
                    break;
                case ASSET_1414_DIALOG_MR_FIT_SPRINT_RACE_REFUSE:
                    func_8080094C_chfantasyathlete(actor, 0x16);
                    break;
                case ASSET_13EA_DIALOG_MR_FIT_SPRINT_RACE_START:
                    func_8080094C_chfantasyathlete(actor, 0x1A);
                    break;
                case ASSET_13EC_DIALOG_MR_FIT_SPRINT_RACE_LOSE:
                    if (((s16 *) &arg)[1] == 1) {
                        func_8080094C_chfantasyathlete(actor, 0x19);
                    } else {
                        func_8080094C_chfantasyathlete(actor, 0x1E);
                    }
                    break;
                case ASSET_1415_DIALOG_MR_FIT_SPRINT_RACE_REMATCH_REFUSE:
                    func_8080094C_chfantasyathlete(actor, 0x20);
                    break;
                case ASSET_13EB_DIALOG_MR_FIT_SPRINT_RACE_WIN:
                    func_8080094C_chfantasyathlete(actor, 0x21);
                    break;
                case ASSET_13E0_DIALOG_MR_FIT_FIRST_MEET:
                case ASSET_13E1_DIALOG_MR_FIT_HIGH_JUMP_REPEAT:
                case ASSET_13E3_DIALOG_MR_FIT_SACK_RACE_INTRO:
                case ASSET_13E4_DIALOG_MR_FIT_SACK_RACE_REPEAT:
                case ASSET_1454_DIALOG_MR_FIT_MEET_AS_BANJO:
                case ASSET_1455_DIALOG_MR_FIT_MEET_AS_KAZOOIE:
                case ASSET_1456_DIALOG_MR_FIT_HIGH_JUMP_REMINDER_AS_KAZOOIE:
                    func_80802D38_chfantasyathlete(actor);
            }
            return 1;
        case EVENT_52_DIALOG_CAMERA_FRAMING:
            cam_params[0] = func_80103EF4(actor);
            cam_params[1] = func_80103EAC(actor);
            cam_params[2] = func_80103EAC(actor);
            cam_params[3] = cam_params[0] * 0.25f;
            _gcdialogcamera_entrypoint_3(cam_params, actor->scale);
            return 1;
        case EVENT_57_DIALOG_CAMERA_REQUEST:
            dialog_id = arg & 0xFFFF;
            choice = (arg & 0xFFFF0000) >> 16;
            if (_gcdialogcamera_entrypoint_0(dialog_id, choice)) {
                func_80802C94_chfantasyathlete(actor, dialog_id, choice);
                return 2;
            }
            return 1;
        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(actor);
            switch (D_80803030_chfantasyathlete[actor->unk70_10].anim_index) {
                case ASSET_3F9_ANIM_MR_FIT_IDLE:
                case ASSET_3FA_ANIM_MR_FIT_RUN:
                case ASSET_3FD_ANIM_MR_FIT_WIN:
                case ASSET_3FE_ANIM_MR_FIT_LOSE:
                    modelRender_setAppendageVisibility(3, 0);
                    modelRender_setAppendageVisibility(4, 1);
                    break;
                case ASSET_3FB_ANIM_MR_FIT_SACK_RACE_IDLE:
                case ASSET_3FC_ANIM_MR_FIT_SACK_RACE_MOVE:
                case ASSET_3FF_ANIM_MR_FIT_SACK_RACE_WIN:
                case ASSET_400_ANIM_MR_FIT_SACK_RACE_LOSE:
                    modelRender_setAppendageVisibility(3, 1);
                    modelRender_setAppendageVisibility(4, 2);
            }
            return 1;
        default:
            return 0;
    }
}

void func_808015D8_chfantasyathlete(f32 *end_pos, f32 *start_pos, f32 *mid, f32 *dir, f32 *half_len)
{
    ml_getdiff_vec3f(dir, end_pos, start_pos);
    ml_vec3f_normalizeMagnitude(dir);
    ml_vec3f_sum(mid, start_pos, end_pos);
    ml_vec3f_apply_scale(mid, 0.5f);
    *half_len = ml_vec3f_distance(start_pos, end_pos) * 0.5f;
}

void func_80801654_chfantasyathlete(Actor *actor, FantasyAthleteMem *paths)
{
    Prop *props[10];
    s32 count;
    s32 i;
    f32 pos[3];
    s32 index;

    count = _gccubesearch_entrypoint_9(PROP_479_MR_FIT_PATH_START, props, 10);
    for (i = 0; i < count; i++) {
        index = _gspropctrl_entrypoint_8(props[i]) - 0x32;
        _gspropctrl_entrypoint_11(props[i], pos);
        paths->rotations[index] = (f32) _gspropctrl_entrypoint_12(props[i]);
        paths->models[index] = _glsplinefind_entrypoint_3(pos);
    }
}

void func_80801718_chfantasyathlete(Actor *actor)
{
    FANTASYATHLETE_DATA(actor)->unkC =
        func_800F15F8(FANTASYATHLETE_DATA(actor)->unkC, FANTASYATHLETE_DATA(actor)->unk18, 50.0f);
    switch (D_80803030_chfantasyathlete[actor->unk70_10].anim_index) {
        case ASSET_3FA_ANIM_MR_FIT_RUN: {
            AthleteCurve6 curve = *&D_8080315C_chfantasyathlete;
            func_80101CDC(actor, ml_map_f(FANTASYATHLETE_DATA(actor)->unkC, 250.0f, 1000.0f,
                                                 1.25f, 0.5f));
            func_80105A9C(actor, FANTASYATHLETE_DATA(actor)->unkC *
                                       func_800F3780(func_80101F24(actor), curve.local_0, 6));
            break;
        }
        case ASSET_3FC_ANIM_MR_FIT_SACK_RACE_MOVE: {
            AthleteCurve5 curve = *&D_8080318C_chfantasyathlete;
            func_80101CDC(actor, ml_map_f(FANTASYATHLETE_DATA(actor)->unkC, 250.0f, 800.0f,
                                                 1.5f, 0.75f));
            func_80105A9C(actor, FANTASYATHLETE_DATA(actor)->unkC *
                                       func_800F3780(func_80101F24(actor), curve.local_0, 5));
        }
    }
}

void func_808018B8_chfantasyathlete(Actor *actor, FantasyAthleteMem *models, s32 index,
                                    u8 flags)
{
    if (flags & 2) {
        func_800C7A68(func_800D7520(models->models[index]), 0.0f, actor->position);
    }
    func_801058C4(actor, models->models[index], 0.0f, (flags & 2) ? 0 : 1);
    if (flags & 8) {
        actor->rotation[1] = models->rotations[index];
    }
}

void func_80801974_chfantasyathlete(Actor *actor)
{
    switch (D_80803030_chfantasyathlete[actor->unk70_10].anim_index) {
        case ASSET_3F9_ANIM_MR_FIT_IDLE:
            if (func_80101E14(actor, 0.06f) || func_80101E14(actor, 0.26f) ||
                func_80101E14(actor, 0.46f)) {
                sfx_playFadeShorthand(((u16) (u32) (rand_fBounded(1.1f, 1.2f) * 1023.0f) << 21) + 0x1B5800 + SFX_623_TICKER_TALKING,
                              actor->position, 0x04B000FA);
            }

            if (func_80101E14(actor, 0.17f) || func_80101E14(actor, 0.37f) ||
                func_80101E14(actor, 0.57f)) {
                sfx_playFadeShorthand(((u16) (u32) (rand_fBounded(1.1f, 1.2f) * 1023.0f) << 21) + 0x1B5800 + SFX_624_MR_FIT_IDLE,
                              actor->position, 0x04B000FA);
            }

            if (func_80101E14(actor, 0.7f)) {
                sfx_playFadeShorthand(((u16) (u32) (rand_fBounded(0.95f, 1.05f) * 1023.0f) << 21) +
                                  0x1B5800 + SFX_626_UNKNOWN,
                              actor->position, 0x04B000FA);
            }
            break;

        case ASSET_3FA_ANIM_MR_FIT_RUN:
            if (func_80101E14(actor, 0.45f) || func_80101E14(actor, 0.95f)) {
                sfx_playFadeShorthand(((u16) (u32) (rand_fBounded(0.9f, 1.1f) * 1023.0f) << 21) + 0x1F4000 + SFX_404_BANJO_LANDING_04,
                              actor->position, 0x04B000FA);
            }

            if (func_80101E14(actor, 0.4f)) {
                sfx_playFadeShorthand(((u16) (u32) (rand_fBounded(1.25f, 1.35f) * 1023.0f) << 21) + 0xBB800 + SFX_58A_BANJO_PACK_MOVE_1,
                              actor->position, 0x04B000FA);
            }

            if (func_80101E14(actor, 0.9f)) {
                sfx_playFadeShorthand(((u16) (u32) (rand_fBounded(1.25f, 1.35f) * 1023.0f) << 21) + 0x1F000 + SFX_58B_BANJO_PACK_MOVE_2,
                              actor->position, 0x04B000FA);
            }
            break;

        case ASSET_3FD_ANIM_MR_FIT_WIN:
            if (func_80101E14(actor, 0.05f)) {
                sfx_playFadeShorthand(((u16) (u32) (rand_fBounded(0.95f, 1.05f) * 1023.0f) << 21) +
                                  0x1B5800 + SFX_626_UNKNOWN,
                              actor->position, 0x04B000FA);
            }

            if (func_80101E14(actor, 0.42f)) {
                sfx_playFadeShorthand(((u16) (u32) (rand_fBounded(0.75f, 0.85f) * 1023.0f) << 21) +
                                  0x1B5800 + SFX_61F_UNKNOWN,
                              actor->position, 0x04B000FA);
            }

            if (func_80101E14(actor, 0.66f)) {
                sfx_playFadeShorthand(((u16) (u32) (rand_fBounded(0.75f, 0.85f) * 1023.0f) << 21) +
                                  0x1B5800 + SFX_61F_UNKNOWN,
                              actor->position, 0x04B000FA);
            }
            break;

        case ASSET_3FE_ANIM_MR_FIT_LOSE:
            if (func_80101E14(actor, 0.32f)) {
                sfx_playFadeShorthand(((u16) (u32) (rand_fBounded(0.55f, 0.65f) * 1023.0f) << 21) +
                                  0x1B5800 + SFX_61E_UNKNOWN,
                              actor->position, 0x04B000FA);
                return;
            }

            if (func_80101E14(actor, 0.1f)) {
                sfx_playFadeShorthand(((u16) (u32) (rand_fBounded(0.95f, 1.05f) * 1023.0f) << 21) +
                                  0x1B5800 + SFX_625_MR_FIT_LOSE,
                              actor->position, 0x04B000FA);
            }
            break;

        case ASSET_3FC_ANIM_MR_FIT_SACK_RACE_MOVE:
            if (func_80101E14(actor, 0.1f)) {
                sfx_playFadeShorthand(((u16) (u32) (rand_fBounded(1.1f, 1.2f) * 1023.0f) << 21) + 0x138800 + SFX_623_TICKER_TALKING,
                              actor->position, 0x04B000FA);
            }

            if (func_80101E14(actor, 0.17f)) {
                sfx_playFadeShorthand(0x7FF38800 + SFX_4D5_UNKNOWN, actor->position, 0x04B000FA);
            }

            if (func_80101E14(actor, 0.7f)) {
                sfx_playFadeShorthand(((u16) (u32) (rand_fBounded(1.25f, 1.35f) * 1023.0f) << 21) + 0x9C000 + SFX_58B_BANJO_PACK_MOVE_2,
                              actor->position, 0x04B000FA);
            }
            break;

        case ASSET_3FF_ANIM_MR_FIT_SACK_RACE_WIN:
            if (func_80101E14(actor, 0.1f) || func_80101E14(actor, 0.42f) ||
                func_80101E14(actor, 0.6f)) {
                sfx_playFadeShorthand(0x665B5800 + SFX_61F_UNKNOWN, actor->position, 0x04B000FA);
            }
            break;

        case ASSET_400_ANIM_MR_FIT_SACK_RACE_LOSE:
            if (func_80101E14(actor, 0.34f)) {
                sfx_playFadeShorthand(((u16) (u32) (rand_fBounded(0.55f, 0.65f) * 1023.0f) << 21) +
                                  0x1B5800 + SFX_61E_UNKNOWN,
                              actor->position, 0x04B000FA);
            }
    }
}

s32 func_80802730_chfantasyathlete(Actor *actor, s32 flag_id, s32 range, s16 text_first,
                                   s16 text_repeat, s32 unk_5)
{
    s32 dialog_flags;
    s32 in_range;
    f32 *pos;

    dialog_flags = (unk_5 ? 0x40 : 1) | 0xE;
    switch (actor->unk79_4) {
        case 0:
            in_range = range ? func_8010C9B0(actor->position, range) : 1;
            if (in_range && character_isStable(character_getActiveIndex())) {
                actor->unk54 = func_8010CD28(actor);
                actor->unk50 = actor->rotation[1];
                if (flag_id) {
                    if (flag_getValue(flag_id)) {
                        if (controller_getHeldFrames(0, 1)) {
                            actor->unk79_4 = 1;
                            _subaddiedialog_entrypoint_11(actor->unk0, text_repeat, dialog_flags,
                                                          actor->position, ZOOMBOX_SPRITE_6B_MR_FIT);
                            func_80802D74_chfantasyathlete(actor);
                            return 1;
                        }
                    } else {
                        actor->unk79_4 = 1;
                        pos = actor->position;
                        flag_setValueTrue(flag_id);
                        _subaddiedialog_entrypoint_11(actor->unk0, text_first, dialog_flags, pos,
                                                      ZOOMBOX_SPRITE_6B_MR_FIT);
                        func_80802D74_chfantasyathlete(actor);
                        return 1;
                    }
                } else {
                    actor->unk79_4 = 1;
                    _subaddiedialog_entrypoint_11(actor->unk0, text_first, dialog_flags,
                                                  actor->position, ZOOMBOX_SPRITE_6B_MR_FIT);
                    func_80802D74_chfantasyathlete(actor);
                    return 1;
                }
            }
            return 0;
        case 1:
            if (func_80802950_chfantasyathlete(actor)) {
                actor->unk79_4 = 2;
            }
            return 1;
        case 2:
            return 1;
        case 3:
            actor->unk54 = actor->unk50;
            if (func_80802950_chfantasyathlete(actor)) {
                actor->unk79_4 = 0;
                return 0;
            }
            return 1;
        default:
            return 0;
    }
}

s32 func_80802950_chfantasyathlete(Actor *actor)
{
    func_80102BAC(actor, 0.2f, 0.1f, 10.0f);
    return func_80102CCC(actor);
}

s32 func_8080298C_chfantasyathlete(Actor *actor, f32 *param_1, f32 *param_2, f32 *param_3,
                                   f32 param_4)
{
    f32 player_pos[3];
    func_80801718_chfantasyathlete(actor);
    func_80105834(actor);
    character_getCoords(character_getActiveIndex(), player_pos);

    if (!actor->unk64_19) {
        if (player_pos[1] < param_2[1] - 150.0f && !character_isStable(character_getActiveIndex())) {
            character_statetimer_set(character_getActiveIndex(), 3, 0.0f);
            func_800FDC28(0);
            if (!actor->unk64_20) {
                comusic_playTrack(0x17);
                actor->unk64_19 = 1;
            }
            return 1;
        }
        if (func_80801114_chfantasyathlete(actor, param_1, param_2, param_3, param_4, player_pos,
                                           &FANTASYATHLETE_DATA(actor)->unk14)) {
            func_800FDC28(0);
            comusic_playTrack(0x16);
            actor->unk64_20 = 1;
        }
    }

    if (!actor->unk64_20) {
        if (player_pos[1] < param_2[1] - 150.0f && !character_isStable(character_getActiveIndex())) {
            character_statetimer_set(character_getActiveIndex(), 3, 0.0f);
            func_800FDC28(0);
            comusic_playTrack(0x17);
            actor->unk64_19 = 1;
            return 1;
        }
        if (func_80801114_chfantasyathlete(actor, param_1, param_2, param_3, param_4,
                                           actor->position, &FANTASYATHLETE_DATA(actor)->unk1C)) {
            func_800FDC28(0);
            comusic_playTrack(0x17);
            actor->unk64_19 = 1;
        }
    }

    if (actor->unk64_20 || actor->unk64_19) {
        character_statetimer_set(character_getActiveIndex(), 3, 0.0f);
        FANTASYATHLETE_DATA(actor)->unkC *= 0.9f;
        if (!comusic_isTrackQueued(0x16) && !comusic_isTrackQueued(0x17)) {
            return 1;
        }
        return 0;
    }

    return 0;
}

void func_80802C18_chfantasyathlete(Actor *actor, ActorMarker *param_1, s32 param_2, s32 param_3)
{
    volatile s32 *state_ptr;

    state_ptr = &FANTASYATHLETE_DATA(actor)->unk0;

    switch (*state_ptr) {
        case 0:
            _capod_entrypoint_2(actor->unk0, 0x2B, 0x10);

        case 1:
            *state_ptr = 2;

        case 2:
            _capod_entrypoint_6(param_1, param_2, param_3);
    }
}

void func_80802C94_chfantasyathlete(Actor *actor, s32 param_1, s32 param_2)
{
    s32 state;
    state = FANTASYATHLETE_DATA(actor)->unk0;

    switch (state) {
        case 0:
            _capod_entrypoint_2(actor->unk0, 0x2B, 0);
        case 2:
            _capod_entrypoint_8(1);
            FANTASYATHLETE_DATA(actor)->unk0 = 1;
            param_1 = 2;
            param_2 = 1;
            _gcdialogcamera_entrypoint_6(actor->unk0);
            _gcdialogcamera_entrypoint_8();
        case 1:
            _capod_entrypoint_7(param_1, param_2);
    }
}

void func_80802D38_chfantasyathlete(Actor *actor)
{
    if (FANTASYATHLETE_DATA(actor)->unk0 != 0) {
        _capod_entrypoint_3(0);
        FANTASYATHLETE_DATA(actor)->unk0 = 0;
    }

}

void func_80802D74_chfantasyathlete(Actor *actor)
{
    if (FANTASYATHLETE_DATA(actor)->unk0 != 1) {
        func_80802C94_chfantasyathlete(actor, 2, 0);
    }

}

void func_80802DA8_chfantasyathlete(Actor *actor)
{
    if (_glcutDll_entrypoint_20()) {
        func_80800314_chfantasyathlete(actor);
    }

}

ActorData* chfantasyathlete_entrypoint_0(void)
{
    return &D_808031B4_chfantasyathlete;
}
