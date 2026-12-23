#include "common.h"
#include "ba/attach.h"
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
#include "core2/actoranctrl.h"
#include "core2/actorlist.h"
#include "core2/anctrl.h"
#include "core2/rand.h"
#include "gc/statusDll.h"
#include "ca/pod.h"
#include "ch/introtext.h"
#include "ba/activeplayer.h"
#include "core2/1E7EDB0.h"
#include "core2/particle/dustemitter.h"
#include "core2/particle/particle.h"
#include "core2/keyhistory.h"
#include "core2/gccube.h"
#include "core2/sfx/source.h"
#include "core2/collectable.h"
#include "core2/minigamerecords.h"
#include "core2/cubeprop.h"
#include "core2/map/gsworld.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actoranim.h"
#include "core2/actorrotation.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "gc/goto.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/baddiefind.h"
#include "su/baddiejoy.h"
#include "su/baddiemulti.h"
#include "su/kickball.h"
#include "su/multiscore.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
} StoneballcontrolData;

#define STONEBALLCONTROL_DATA(a) ((StoneballcontrolData *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
} StoneballcontrolData2;

#define STONEBALLCONTROL2_DATA(a) ((StoneballcontrolData2 *) (a)->actorData)


typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ u8 pad8[2];
    /* 0x0A */ u8 unkA[4];
    /* 0x0E */ u8 padE[2];
    /* 0x10 */ ActorMarker *unk10[4];
    /* 0x20 */ s32 local_0[4];
    /* 0x30 */ u8 local_1[4];
    /* 0x34 */ u8 local_2[4];
    /* 0x38 */ u8 pad38[1];
    /* 0x39 */ u8 local_3;
    /* 0x3A */ u8 local_4;
    /* 0x3B */ u8 local_5;
    /* 0x3C */ u8 local_6;
    /* 0x3D */ u8 pad3D[3];
} StoneballcontrolMem;
extern ActorMarker *_sukickball_entrypoint_8(Actor *, s32);
extern s32 _sukickball_entrypoint_6(Actor *, s32);
extern f32 _sukickball_entrypoint_15(s32);
typedef struct Mass45StoneCounts {
    s32 local_0[4];
} Mass45StoneCounts;
extern void _sukickball_entrypoint_11(Actor *, s32);
extern int _sukickball_entrypoint_13(f32 *, f32 *, f32);
typedef struct Mass45StoneVector_80804B60_chstoneballcontrol {
    f32 local_0[3];
} Mass45StoneVector_80804B60_chstoneballcontrol;
extern int func_800CEB54(s32, f32);
extern f32 func_800EFBFC(f32 *, f32 *);
typedef struct {
    /* 0x00 */ f32 local_0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8[3];
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ u8 local_1;
    /* 0x21 */ u8 pad21[3];
} StoneballMem;
extern void _chstoneballcontrol_entrypoint_1(ActorMarker *, s32, u32, s32);
typedef struct {
    /* 0x00 */ unkfunc_800BCE84 *local_0;
    /* 0x04 */ f32 local_1;
    /* 0x08 */ f32 local_2[3];
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 pad15[3];
} StoneballKickerMem;
extern s32 _sukickball_entrypoint_5(Actor *, f32 *);
extern void _sukickball_entrypoint_2(Actor *, f32, f32);
void func_80801638_chstoneballcontrol(Actor *param_0, Mass45StoneCounts *param_1);
void func_80801734_chstoneballcontrol(Actor *param_0, s32 param_1);
void func_80801808_chstoneballcontrol(Actor *param_0, s32 param_1, s32 param_2);
void func_80801884_chstoneballcontrol(Actor *param_0);
void func_808024F8_chstoneballcontrol(Actor *ball);
void func_80802588_chstoneballcontrol(Actor *ball, s32 variant);
void func_80802648_chstoneballcontrol(f32 *target);
void func_80802D9C_chstoneballcontrol(Actor *ball, Actor *other);
void func_80802E30_chstoneballcontrol(Actor *ball, s32 slot);
void func_80802EA0_chstoneballcontrol(Actor *ball, Actor *other);
void func_80803538_chstoneballcontrol(Actor *ball);
void func_8080419C_chstoneballcontrol(Actor *kicker, s32 slot);
void func_80804D40_chstoneballcontrol(Actor *actor);
void func_80804DA0_chstoneballcontrol(Actor *actor);
void func_80802418_chstoneballcontrol(Actor *param_0);
s32 func_808026A0_chstoneballcontrol(Actor *ball);
void func_8080282C_chstoneballcontrol(Actor *ball, s32 side);
void func_80802F14_chstoneballcontrol(Actor *ball);
void func_80803148_chstoneballcontrol(Actor *ball);
Actor *func_80804810_chstoneballcontrol(Actor *kicker);
f32 func_808000C8_chstoneballcontrol(Actor *);
void func_80800908_chstoneballcontrol(Actor *param_0);
void func_80801330_chstoneballcontrol(Actor *param_0, s32 param_1);
void func_8080128C_chstoneballcontrol(Actor *param_0);
void func_80802C30_chstoneballcontrol(Actor *ball);
void func_80802614_chstoneballcontrol(f32 *target);
void func_808023AC_chstoneballcontrol(Actor *param_0);
void func_80802FBC_chstoneballcontrol(Actor *ball, s32 side);
void func_80804B60_chstoneballcontrol(Actor *actor);
void func_80804304_chstoneballcontrol(Actor *kicker);
void func_80804218_chstoneballcontrol(Actor *kicker);
extern void _sukickball_entrypoint_0(Actor *, GraphicsBuffers *);
extern void _sukickball_entrypoint_1(Actor *, GraphicsBuffers *);

void func_80801944_chstoneballcontrol(Actor *param_0, s32 param_1);
int func_80800000_chstoneballcontrol(Actor *param_0, s32 param_1, s32 param_2);
f32 func_80800040_chstoneballcontrol(Actor *param_0);
f32 func_80800070_chstoneballcontrol(Actor *param_0);
f32 func_8080009C_chstoneballcontrol(Actor *param_0);
int func_80800114_chstoneballcontrol(s32 param_0, s32 param_1);
int func_80800130_chstoneballcontrol(s32 param_0);
void func_80800144_chstoneballcontrol(Actor *param_0);
void func_80800210_chstoneballcontrol(Actor *param_0, s32 ball_kind);
s32 func_80800360_chstoneballcontrol(Actor *param_0, s32 param_1, s32 param_2);
void func_8080079C_chstoneballcontrol(Actor *param_0);
void func_80800B4C_chstoneballcontrol(Actor *param_0, s32 param_1);
void func_80800BCC_chstoneballcontrol(Actor *param_0, f32 *target);
void func_80800D20_chstoneballcontrol(Actor *param_0);
void func_80800DB4_chstoneballcontrol(Actor *param_0, f32 *center);
void func_80800EBC_chstoneballcontrol(s32 param_0, s32 param_1);
void func_80800F24_chstoneballcontrol(Actor *param_0, s32 param_1, s32 param_2);
void func_80800F9C_chstoneballcontrol(Actor *param_0);
void func_8080120C_chstoneballcontrol(Actor *param_0);
void func_808012E0_chstoneballcontrol(Actor *param_0, s32 param_1);
int func_80801320_chstoneballcontrol(Actor *param_0);
void func_8080145C_chstoneballcontrol(Actor *param_0);
void func_808017AC_chstoneballcontrol(ActorMarker *param_0, s32 param_1);
void func_80801B00_chstoneballcontrol(Actor *param_0);
void func_80801B44_chstoneballcontrol(Actor *param_0);
void func_80801BE0_chstoneballcontrol(Actor *param_0);
void chstoneballcontrol_entrypoint_1(ActorMarker *actor_ref, s32 event, u32 value, s32 extra);
s32 func_808036C0_chstoneballcontrol(Actor *kicker, s32 event, s32 data);
void func_80803724_chstoneballcontrol(Actor *kicker);
s32 func_80803FF4_chstoneballcontrol(s32 current, s32 stage);
void func_808040B8_chstoneballcontrol(Actor *kicker);
void func_808046C4_chstoneballcontrol(Actor *kicker);
void func_808047E8_chstoneballcontrol(Actor *kicker);
f32 func_808000F4_chstoneballcontrol(Actor *param_0);
void func_8080367C_chstoneballcontrol(Actor *arg0);

s16 D_80804FC0_chstoneballcontrol[10] = {19, SFX_4B1_TWINKLY_POP, 10, 166, 22, 20000, 1, 500, 5000, 0};
s16 D_80804FD4_chstoneballcontrol[10] = {19, SFX_413_EXPLOSION_1, 10, 256, 22, 32000, 1, 500, 5000, 0};
s16 D_80804FE8_chstoneballcontrol[10] = {19, SFX_4F4_SMASH, 10, 256, 22, 20000, 1, 500, 5000, 0};
f32 D_80804FFC_chstoneballcontrol[5] = {1e+02f, 1.5e+02f, 2e+02f, 0.0f, 4e+02f};
f32 D_80805010_chstoneballcontrol[5][2] = {1.0f, 0.0f,    0.75f,   1.0f,    0.75f,
                                           1.0f, 0.3333f, 0.6666f, 0.3333f, 0.6666f};
int D_80805038_chstoneballcontrol[5][4] = {0x2, 0x0, 0x0, 0x0, 0x3, 0x1, 0x1, 0x0, 0x4, 0x1,
                                           0x0, 0x1, 0x4, 0x0, 0x0, 0x2, 0x5, 0x2, 0x1, 0x1};
s32 D_80805088_chstoneballcontrol[5] = {0x2D, 0x2D, 0x2D, 0x0, 0x3C};
s32 D_8080509C_chstoneballcontrol[5] = {4, 4, 4, 1, 4};

// Match controller: round tables, ball spawning, team setup, intro text, scoring, round end.
int func_80800000_chstoneballcontrol(Actor *param_0, s32 param_1, s32 param_2)
{
    ActorMarker *local_0;
    u32 local_1;
    local_0 = param_0->unk0;
    local_1 = param_2 | 0xE;
    return _subaddiedialog_entrypoint_11(local_0, param_1, local_1, param_0->position, ZOOMBOX_SPRITE_33_FRIENDLY_STONY_KICKBALL);
}

// Stony team members: speed by difficulty, AI chase and kick, controller mode, knock-back, spin.
f32 func_80800040_chstoneballcontrol(Actor *param_0)
{
    return D_80804FFC_chstoneballcontrol[((StoneballKickerMem *) actor_getAdditionalMem(param_0, 0))->unk14];
}

f32 func_80800070_chstoneballcontrol(Actor *param_0)
{
    return func_80800040_chstoneballcontrol(param_0) * 0.75f;
}

f32 func_8080009C_chstoneballcontrol(Actor *param_0)
{
    return func_80800040_chstoneballcontrol(param_0) * 0.33f;
}

f32 func_808000C8_chstoneballcontrol(Actor *param_0)
{
    return func_80800040_chstoneballcontrol(param_0) * 0.05f;
}

f32 func_808000F4_chstoneballcontrol(Actor *param_0)
{
    return func_808000C8_chstoneballcontrol(param_0);
}

int func_80800114_chstoneballcontrol(s32 param_0, s32 param_1)
{
    return D_80805038_chstoneballcontrol[param_0][param_1];
}

int func_80800130_chstoneballcontrol(s32 param_0)
{
    return D_80805088_chstoneballcontrol[param_0];
}

void func_80800144_chstoneballcontrol(Actor *param_0)
{
    StoneballcontrolMem *controller;

    controller = actor_getAdditionalMem(param_0, 0);
    _sukickball_entrypoint_17(param_0);

    if (!flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTRO_TEXT) && param_0->unk79_4 != 1 && !param_0->unk64_20) {
        if (param_0->unk79_4 == 2)
            _capod_entrypoint_14();
        switch (controller->local_3) {
            case 0:
            case 1:
            case 2:
                func_800A54F8(0);
        }
        func_80800000_chstoneballcontrol(param_0, ASSET_F1C_DIALOG_STONY_KICKBALL_START, 0);
        param_0->unk70_10 = 3;
    }
}

void func_80800210_chstoneballcontrol(Actor *param_0, s32 ball_kind)
{
    Actor *ball;

    // Matching: empty block steers IDO's code generation.
    if (1) {
    }
    switch (ball_kind) {
        case 1:
        case 6:
            ball = spawn_child_actor(PROP_155_STONE_BALL_KICKBALL_1, &param_0);
            break;
        case 3:
            ball = spawn_child_actor(PROP_1B8_STONE_BALL_KICKBALL_3, &param_0);
            break;
        case 2:
            ball = spawn_child_actor(PROP_29E_STONE_BALL_KICKBALL_2, &param_0);
    }

    if (map_getCurrent() != MAP_BB_MT_MAYAN_KICKBALL_STADIUM) {
        ball->position[0] = rand_fBounded(-470.0f, 470.0f);
        ball->position[2] = rand_fBounded(-470.0f, 470.0f);
    } else if (ball_kind != 6) {
        ball->position[0] = rand_fBounded(-2850.0f, -1350.0f);
        ball->position[2] = rand_fBounded(-1350.0f, -650.0f);
    } else {
        ball->position[0] = -2100.0f;
        ball->position[2] = -1000.0f;
    }
    ball->unk3C = param_0->unk0;
}

s32 func_80800360_chstoneballcontrol(Actor *param_0, s32 param_1, s32 param_2)
{
    StoneballcontrolMem *local_0;
    f32 local_1;
    s16 *local_4;
    s32 local_2;

    local_0 = actor_getAdditionalMem(param_0, 0);
    local_4 = (s16 *) &param_2;
    switch (param_1) {
        case EVENT_0B_CAMERA_PATH_ENDED:
            param_0->unk79_4 = 2;
            return 3;

        case EVENT_0E_CAMERA_UPDATE:
            switch (local_0->local_3) {
                case 0:
                    local_1 = 0.5f;
                    break;
                case 1:
                    local_1 = 0.5f;
                    break;
                case 2:
                    local_1 = 0.5f;
            }

            if (_capod_entrypoint_17(local_1)) {
                _subaddiedialog_entrypoint_11(
                    param_0->unk0, local_0->local_3 + 0xF3E, 6,
                    actorList_getFromMarker(
                                 _sukickball_entrypoint_8(param_0, local_0->local_3 + 1))->position,
                    0);
                param_0->unk64_20 = 1;
            }

            return 3;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            switch (local_4[0]) {
                case ASSET_F4D_DIALOG_STONY_MT_MAYAN_KICKBALL_REPLAY_WIN:
                case ASSET_F4E_DIALOG_STONY_MT_MAYAN_KICKBALL_REPLAY_LOSE:
                    if (minigameRecords_submit(0, local_0->local_3 + RECORD_8E_MAYAN_KICKBALL_QUARTERFINAL_SCORE, local_0->local_0[0]) == 1) {
                        func_80800000_chstoneballcontrol(param_0, ASSET_F57_DIALOG_STONY_MT_MAYAN_KICKBALL_NEW_BEST_SCORE, 0);
                        break;
                    }
                case ASSET_F21_DIALOG_STONY_MT_MAYAN_KICKBALL_LOSE_NOT_FIRST:
                case ASSET_F22_DIALOG_STONY_MT_MAYAN_KICKBALL_LOSE_LAST:
                case ASSET_F57_DIALOG_STONY_MT_MAYAN_KICKBALL_NEW_BEST_SCORE:
                    func_80800000_chstoneballcontrol(param_0, ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN, 0x40);
                    break;
                case ASSET_F51_DIALOG_STONY_KICKBALL_MULTIPLAYER_WIN:
                case ASSET_F52_DIALOG_STONY_KICKBALL_MULTIPLAYER_DRAW:
                    _gcfrontend_entrypoint_10();
                    break;
                case ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN:
                    if (game_isReplayMinigame()) {
                        if (local_4[1] == 1) {
                            _gcfrontend_entrypoint_11();
                        } else {
                            _gcfrontend_entrypoint_10();
                        }
                    } else if (local_4[1] == 1) {
                        _gcgoto_entrypoint_1(map_getCurrent(), 1);
                    } else {
                        _gcgoto_entrypoint_1(0xBB, 4);
                    }
                    break;
                case ASSET_F1C_DIALOG_STONY_KICKBALL_START:
                    func_800FDC28(0xD);
                    local_2 = func_80800130_chstoneballcontrol(local_0->local_3);
                    func_800CE8D8(0, local_2,
                                  (s32) (f32) func_80800130_chstoneballcontrol(local_0->local_3));
                    func_800CE88C(0, 1);
                    func_80801734_chstoneballcontrol(param_0, 0);
                    param_0->unk70_10 = 4;
                    break;
                case ASSET_F3E_DIALOG_KICKBALL_OPPONENT_QUARTERFINAL_INTRO:
                case ASSET_F3F_DIALOG_KICKBALL_OPPONENT_SEMIFINAL_INTRO:
                case ASSET_F40_DIALOG_KICKBALL_OPPONENT_FINAL_INTRO:
                    param_0->unk64_20 = 0;
            }

            break;

        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            switch (local_4[0]) {
                case ASSET_F51_DIALOG_STONY_KICKBALL_MULTIPLAYER_WIN:
                    return local_0->local_5;
                case ASSET_F57_DIALOG_STONY_MT_MAYAN_KICKBALL_NEW_BEST_SCORE:
                    return minigameRecords_get(local_0->local_3 + RECORD_8E_MAYAN_KICKBALL_QUARTERFINAL_SCORE);
            }

            break;
        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_80800210_chstoneballcontrol(param_0, param_2);
            break;

        case EVENT_49_MAP_LOADED:
            switch (local_0->local_3) {
                case 0:
                case 1:
                case 2:
                    if (!game_isReplayMinigame()) {
                        if (!flag_getAndSetValue(local_0->local_3 + FLAG_41C_MT_MAYAN_KICKBALL_QUARTERFINAL_INTRO_CUTSCENE, 1)) {
                            _capod_entrypoint_13(param_0->unk0, 0, 1, 0x2020);
                            param_0->unk79_4 = 1;
                            break;
                        }
                    }
                    func_800A54F8(0);
                case 3:
                    break;
                case 4:
                    _subaddiemulti_entrypoint_4(0);
            }

            break;
        default:
            return 0;
    }
    return 1;
}

void func_8080079C_chstoneballcontrol(Actor *param_0)
{
    StoneballcontrolMem *local_0;
    f32 local_1;

    local_0 = actor_getAdditionalMem(param_0, 0);
    local_1 = time_getDelta();
    local_0->unk0 -= local_1;
    local_0->unk4 -= local_1;
    switch (param_0->unk70_10) {
        case 1:
            func_80800144_chstoneballcontrol(param_0);
            return;
        case 3:
            _sukickball_entrypoint_17(param_0);
            return;
        case 6:
            _sukickball_entrypoint_19(param_0, 1, local_0->local_4);
            return;
        case 4:
            _sukickball_entrypoint_19(param_0, 0, local_0->local_4);
            func_8080145C_chstoneballcontrol(param_0);

            if (func_800CEB54(0, 6.0f)) {
                func_800FDC28(0xE);
                return;
            }

            if (func_800CEAD0(0))
                func_80800908_chstoneballcontrol(param_0);
            return;
        case 7:
            func_8080145C_chstoneballcontrol(param_0);
            return;
        case 8:
            _sukickball_entrypoint_19(param_0, 1, local_0->local_4);
            if (param_0->unk58 > 0.0f)
                param_0->unk58 -= time_getDelta();
            else
                _gcgoto_entrypoint_1(0xBB, 4);
    }
}

void func_80800908_chstoneballcontrol(Actor *param_0)
{
    StoneballcontrolMem *local_0;
    s32 local_1[4];
    s32 local_3[4];
    s32 local_2;
    s32 local_4;
    s32 local_5;

    local_0 = actor_getAdditionalMem(param_0, 0);
    param_0->unk70_10 = 6;
    func_800FDC28(0);
    func_80801734_chstoneballcontrol(param_0, 1);
    local_2 = _sumultiscore_entrypoint_2(local_0->local_0, local_1, local_3, 0, local_0->local_4);
    if (local_0->local_3 < 3) {
        if (param_0->unk64_19) {
            switch (local_1[0]) {
                case 1:
                    if (local_3[0] == 0) {
                        comusic_playTrack(0x16);
                        func_80800000_chstoneballcontrol(param_0, ASSET_F4D_DIALOG_STONY_MT_MAYAN_KICKBALL_REPLAY_WIN, 0x200);
                        break;
                    }
                case 2:
                case 3:
                case 4:
                    func_80800000_chstoneballcontrol(param_0, ASSET_F4E_DIALOG_STONY_MT_MAYAN_KICKBALL_REPLAY_LOSE, 0x200);
                    comusic_playTrack(0x17);
            }
        } else {
            switch (local_1[0]) {
                case 1:
                    if (local_3[0] == 0) {
                        minigameRecords_submit(0, local_0->local_3 + RECORD_8E_MAYAN_KICKBALL_QUARTERFINAL_SCORE, local_0->local_0[0]);
                        flag_setValueTrue(FLAG3_9CB_MT_MAYAN_KICKBALL_ROUND_WON);
                        comusic_playTrack(0x16);
                        func_80101FDC(param_0, 8);
                        param_0->unk58 = 2.5f;
                        break;
                    }
                case 2:
                case 3:
                    comusic_playTrack(0x17);
                    func_80800000_chstoneballcontrol(param_0, ASSET_F21_DIALOG_STONY_MT_MAYAN_KICKBALL_LOSE_NOT_FIRST, 0x200);
                    break;
                case 4:
                    func_80800000_chstoneballcontrol(param_0, ASSET_F22_DIALOG_STONY_MT_MAYAN_KICKBALL_LOSE_LAST, 0x200);
                    comusic_playTrack(0x17);
            }
        }
    } else {
        for (local_5 = 0; local_5 < local_0->local_4; local_5++) {
            if (local_1[local_5] == 1)
                local_0->local_1[local_5] = 1;
            else
                local_0->local_1[local_5] = 0;
        }
        if (local_2 != 0) {
            local_4 = ASSET_F51_DIALOG_STONY_KICKBALL_MULTIPLAYER_WIN;
            local_0->local_5 = local_2;
        } else {
            local_4 = ASSET_F52_DIALOG_STONY_KICKBALL_MULTIPLAYER_DRAW;
        }
        comusic_playTrack(0x10);
        func_80800000_chstoneballcontrol(param_0, local_4, 0);
    }
}

void func_80800B4C_chstoneballcontrol(Actor *param_0, s32 param_1)
{
    func_80102424(param_0, param_1);
    switch (param_0->unk70_10) {
        case 2:
            if (param_0->unk64_29) {
                param_0->unk70_10 = 10;
                param_0->unk58 = 0.0f;
            }
            break;
        case 8:
            param_0->unk50 = 0.0f;
    }
}

void func_80800BCC_chstoneballcontrol(Actor *param_0, f32 *target)
{
    f32 offset[3] = {0.0f, 0.0f, 0.0f};
    f32 angle;
    f32 target_angle;

    if (!target)
        angle = param_0->rotation[1] + rand_fBounded(110.0f, 250.0f);
    else {
        target_angle = func_80102D78(param_0, target);
        angle = rand_fBounded(110.0f, 250.0f) + target_angle;
    }
    func_800EFCD8(offset, angle, 500.0f);
    ml_vec3f_sum(STONEBALLCONTROL_DATA(param_0)->unk0, param_0->position, offset);
    STONEBALLCONTROL_DATA(param_0)->unkC = func_8080009C_chstoneballcontrol(param_0);
    if (STONEBALLCONTROL_DATA(param_0)->unk0[0] > 720.0f)
        STONEBALLCONTROL_DATA(param_0)->unk0[0] = 720.0f;
    if (STONEBALLCONTROL_DATA(param_0)->unk0[2] > 720.0f)
        STONEBALLCONTROL_DATA(param_0)->unk0[2] = 720.0f;
    if (STONEBALLCONTROL_DATA(param_0)->unk0[0] < -720.0f)
        STONEBALLCONTROL_DATA(param_0)->unk0[0] = -720.0f;
    if (STONEBALLCONTROL_DATA(param_0)->unk0[2] < -720.0f)
        STONEBALLCONTROL_DATA(param_0)->unk0[2] = -720.0f;
    STONEBALLCONTROL_DATA(param_0)->unk1C = rand_fBounded(0.25f, 1.0f);
    func_80800B4C_chstoneballcontrol(param_0, 7);
}

Mass45StoneCounts D_808050BC_chstoneballcontrol = {{0, 0, 0, 0}};

void func_80800D20_chstoneballcontrol(Actor *param_0)
{
    STONEBALLCONTROL_DATA(param_0)->unkC = func_8080009C_chstoneballcontrol(param_0);
    STONEBALLCONTROL_DATA(param_0)->unk1C = rand_fBounded(0.9f, 1.1f) * 45.0f;
    if (rand_f() < 0.5f) {
        STONEBALLCONTROL_DATA(param_0)->unk1C = -STONEBALLCONTROL_DATA(param_0)->unk1C;
    }
    func_80800B4C_chstoneballcontrol(param_0, 9);
    param_0->unk64_20 = 1;
}

// Kickball actors (three kinds): spawn, physics, kicked or scored, burst effects.
void func_80800DB4_chstoneballcontrol(Actor *param_0, f32 *center)
{
    StoneballcontrolMem *state;
    Actor *kicker;
    f32 pos[3];
    s32 i;

    state = actor_getAdditionalMem(param_0, 0);
    for (i = 0; i < state->local_4; i++) {
        if (_sukickball_entrypoint_6(param_0, i)) {
            character_getCoords(i, pos);

            if (ml_vec3f_within_horizontal_distance(pos, 200.0f, center)) {
                func_800F7B9C(i, 0x38);
            }

        } else {
            kicker = actorList_getFromMarker(_sukickball_entrypoint_8(param_0, i));

            if (ml_vec3f_within_horizontal_distance(kicker->position, 200.0f, center)) {
                func_80800D20_chstoneballcontrol(kicker);
            }
        }
    }
}

void func_80800EBC_chstoneballcontrol(s32 param_0, s32 param_1)
{
    switch (param_1) {
        case 0:
            func_800F82D4(param_0, 0);
            break;

        case 1:
            func_800F82D4(param_0, 2);
            _baattach_entrypoint_6(character_getPlayerState(param_0), 3, 0, 0);
    }
}

void func_80800F24_chstoneballcontrol(Actor *param_0, s32 param_1, s32 param_2)
{
    if (param_1 || game_isReplayMinigame()) {
        param_0->unk64_19 = 1;
        _chintrotext_entrypoint_1(ASSET_18AF_DIALOG_MT_MAP_NAMES, param_2 + 0xF, 0, 0);
    } else {
        param_0->unk64_19 = 0;
        _chintrotext_entrypoint_2(1);
    }
}

void func_80800F9C_chstoneballcontrol(Actor *param_0)
{
    s32 local_0;
    StoneballcontrolMem *local_1;
    Actor *local_4;

    local_1 = actor_getAdditionalMem(param_0, 0);
    local_1->local_3 = _sukickball_entrypoint_3();
    local_1->local_6 = 0;
    if (flag_getValue(FLAG2_667_ANTI_TAMPER_MT_MAYAN_KICKBALL) || !activePlayer_includedInTransformMask(0x80)) {
        actor_mark_delete(param_0);
        return;
    }
    if (map_getCurrent() != MAP_BB_MT_MAYAN_KICKBALL_STADIUM)
        flag_setValue(FLAG2_65A_KICKBALL_ACTIVE, 1);
    local_1->local_4 = (D_8080509C_chstoneballcontrol)[local_1->local_3];
    switch (local_1->local_3) {
        case 0:
            local_1->local_3 = 0;
            func_80800F24_chstoneballcontrol(param_0, flag_getValue(FLAG_05E_MT_MAYAN_KICKBALL_QUARTERFINAL_WON), local_1->local_3);
            break;
        case 1:
            func_80800F24_chstoneballcontrol(param_0, flag_getValue(FLAG_05F_MT_MAYAN_KICKBALL_SEMIFINAL_WON), local_1->local_3);
            break;
        case 2:
            func_80800F24_chstoneballcontrol(param_0, collectable_isSpawned(JIGGY_3_MT_MAYAN_KICKBALL, TYPE_1_JIGGY), local_1->local_3);
        case 3:
            break;
        case 4:
            local_0 = 0;
            do {
                if (func_800F6438(local_0))
                    func_800F4CEC(local_0, 0);
                local_0++;
            } while (local_0 != 8);
            local_1->local_4 = _gcstatusDll_entrypoint_11();
    }
    func_8080128C_chstoneballcontrol(param_0);
    if (local_1->local_3 == 4)
        local_1->unkA[0] = 1;
    else
        local_1->unkA[0] = 2;
    local_1->unkA[1] = 1;
    local_1->unkA[2] = 1;
    local_1->unkA[3] = 1;
    for (local_0 = 0; local_0 < local_1->local_4; local_0++) {
        switch (local_1->unkA[local_0]) {
            case 1:
                local_4 = spawn_child_actor(PROP_1B6_STONE_BALL_YELLOW_STONY, &param_0);
                local_1->unk10[local_0] = local_4->unk0;
                local_4->unk3C = param_0->unk0;
            case 2:
                break;
        }
        func_80801330_chstoneballcontrol(param_0, local_0);
    }
    if (map_getCurrent() == MAP_BB_MT_MAYAN_KICKBALL_STADIUM) {
        func_8080145C_chstoneballcontrol(param_0);
        param_0->unk70_10 = 7;
    }
    _sukickball_entrypoint_18(param_0);
    local_1->local_6 = 1;
}

void func_8080120C_chstoneballcontrol(Actor *param_0)
{
    StoneballcontrolMem *local_0;
    s32 local_1;
    local_0 = actor_getAdditionalMem(param_0, 0);
    if (local_0->local_6 != 0) {
        flag_setValue(FLAG2_65A_KICKBALL_ACTIVE, 0);
        if (local_0->local_3 == 4) {
            for (local_1 = 0; local_1 < 8; local_1++) {
                if (func_800F6438(local_1)) {
                    func_800F4CC0(local_1);
                }
            }
        }
    }
}

void func_8080128C_chstoneballcontrol(Actor *param_0)
{
    StoneballcontrolMem *local_0 = actor_getAdditionalMem(param_0, 0);
    s32 i;
    for (i = 0; i < local_0->local_4; i++) {
        local_0->local_2[i] = 0;
        local_0->unk10[i] = NULL;
    }
}

void func_808012E0_chstoneballcontrol(Actor *param_0, s32 param_1)
{
    param_0->unk6C_0 = param_1;
    if (param_1 == 2) {
        param_0->unk64_24 = 1;
    } else {
        param_0->unk64_24 = 0;
    }
}

int func_80801320_chstoneballcontrol(Actor *param_0)
{
    return param_0->unk6C_0;
}

void func_80801330_chstoneballcontrol(Actor *param_0, s32 param_1)
{
    StoneballcontrolMem *local_0;
    Actor *local_1;
    StoneballKickerMem *local_2;
    f32 local_3[3];

    local_0 = actor_getAdditionalMem(param_0, 0);
    switch (local_0->unkA[param_1]) {
        case 1:
            local_1 = actorList_getFromMarker(local_0->unk10[param_1]);
            local_2 = actor_getAdditionalMem(local_1, 0);
            _sukickball_entrypoint_16(param_1, local_1->position);
            ml_vec3f_copy(local_2->local_2, local_1->position);
            local_1->rotation[1] = _sukickball_entrypoint_15(param_1);
            local_1->unk54 = local_1->rotation[1];
            func_808012E0_chstoneballcontrol(local_1, param_1);
            break;
        case 2:
            if (map_getCurrent() != MAP_BB_MT_MAYAN_KICKBALL_STADIUM) {
                func_800F82D4(param_1, 2);
                local_3[0] = 0.0f;
                local_3[1] = _sukickball_entrypoint_15(param_1);
                local_3[2] = 0.0f;
                character_setRotation(param_1, local_3);
                _sukickball_entrypoint_16(param_1, local_3);
                func_800F8294(param_1, local_3);
            }
    }
    local_0->local_2[param_1] = 0;
}

void func_8080145C_chstoneballcontrol(Actor *param_0)
{
    StoneballcontrolMem *local_0;
    Mass45StoneCounts local_1;
    s32 local_2;

    local_0 = actor_getAdditionalMem(param_0, 0);
    local_1 = *&D_808050BC_chstoneballcontrol;
    local_2 = -1;
    func_80801638_chstoneballcontrol(param_0, &local_1);
    if (local_0->local_3 == 3) {
        if (flag_getValue(FLAG_05F_MT_MAYAN_KICKBALL_SEMIFINAL_WON) || flag_getValue(FLAG3_9EA_MT_MAYAN_KICKBALL_UNKNOWN)) {
            if (local_1.local_0[0] <= 0) {
                local_2 = 3;
            }

        } else if (flag_getValue(FLAG_05E_MT_MAYAN_KICKBALL_QUARTERFINAL_WON) || flag_getValue(FLAG3_9E9_MT_MAYAN_KICKBALL_UNKNOWN)) {
            if (local_1.local_0[0] <= 0) {
                local_2 = 2;
            }

        } else if (local_1.local_0[0] <= 0) {
            local_2 = 1;
        }
        if (local_2 != -1) {
            actor_queueSpawnCall(param_0, local_2);
        }
    } else {
        if (local_1.local_0[1] < func_80800114_chstoneballcontrol(local_0->local_3, 1)) {
            local_2 = 1;
        } else if (local_1.local_0[2] < func_80800114_chstoneballcontrol(local_0->local_3, 2)) {
            local_2 = 2;
        } else if (local_1.local_0[3] < func_80800114_chstoneballcontrol(local_0->local_3, 3)) {
            local_2 = 3;
        }
        if (local_2 >= 0) {
            actor_queueSpawnCall(param_0, local_2);
            return;
        }
        if (local_1.local_0[0] < func_80800114_chstoneballcontrol(local_0->local_3, 0)) {
            func_80801884_chstoneballcontrol(param_0);
        }
    }
}

void func_80801638_chstoneballcontrol(Actor *param_0, Mass45StoneCounts *param_1)
{
    Actor *local_0[20];
    s16 local_1[4] = {PROP_155_STONE_BALL_KICKBALL_1, PROP_1B8_STONE_BALL_KICKBALL_3, PROP_29E_STONE_BALL_KICKBALL_2, -1};
    s32 local_2;
    s32 local_5;

    local_2 = _subaddiefind_entrypoint_6(local_1, local_0, 20);
    param_1->local_0[0] = param_1->local_0[1] = param_1->local_0[2] = 0;
    for (local_5 = 0; local_5 < local_2; local_5++) {
        switch (local_0[local_5]->unk6C_9) {
            case PROP_155_STONE_BALL_KICKBALL_1:
                param_1->local_0[1]++;
                break;
            case PROP_29E_STONE_BALL_KICKBALL_2:
                param_1->local_0[2]++;
                break;
            case PROP_1B8_STONE_BALL_KICKBALL_3:
                param_1->local_0[3]++;
        }
    }
    param_1->local_0[0] = param_1->local_0[1] + param_1->local_0[2] + param_1->local_0[3];
}

ActorData D_808050D4_chstoneballcontrol = {MARKER_239_STONE_BALL_CONTROL, PROP_1B7_STONE_BALL_CONTROL, ASSET_637_MODEL_SHADOW_1, 1, NULL, func_8080079C_chstoneballcontrol, func_80105834, func_8010A730,
    0, 0, 0.0f, 0, 0, {{8, 4}}, func_8080120C_chstoneballcontrol, NULL, 0x40, 0,
    func_80800F9C_chstoneballcontrol, actor_new, {{-32768, 514}}, func_80800360_chstoneballcontrol,
    NULL};
u8 D_8080511C_chstoneballcontrol[4] = {255, 255, 255, 200};
u8 D_80805120_chstoneballcontrol[20] = {255, 255, 255, 200, 0, 0, 0, 255, 0, 0, 0, 255, 0, 0, 0, 255, 0, 0, 0, 200};
s16 D_80805134_chstoneballcontrol[34] = {
    2576, 10, -50, 0, -50, 50, 50, 50, 44, -125, 75, -125, 125, 150, 125, 27, -250, -350, 39, -720,
    -720, 720, 720, 34, 256, 384, 128, 256, 42, 128, 256, 768, 1024, 0
};
s16 D_80805178_chstoneballcontrol[36] = {
    29, ASSET_9E2_SPRITE_GOLD_SPARKLE, 27, -250, -250, 21, 102, 204, 34, 64, 76, 7, 7, 39, 0, 200, 0, 240, 22, 4096, 12, 15,
    44, 0, 100, 0, 0, 250, 0, 42, 128, 256, 768, 1024, 0, 0
};
s16 D_808051C0_chstoneballcontrol[40] = {
    29, ASSET_678_MODEL_KICKBALL_3_PIECE, 21, 102, 204, 10, -5, 0, -5, 5, 0, 5, 44, -250, 100, -250, 300, 250, 300, 27, -150,
    -300, 34, 128, 128, 256, 768, 39, -720, -720, 720, 720, 22, 4096, 42, 128, 256, 768, 1024, 0
};
s16 D_80805210_chstoneballcontrol[36] = {
    29, ASSET_9DC_SPRITE_SMOKE_2, 25, 1, 6, 8962, 10, -5, 25, -15, 5, 50, 15, 44, 0, 96, 0, 0, 216, 0, 34, 266, 768,
    512, 1280, 42, 0, 2, 1024, 1792, 21, 76, 179, 22, 4, 0
};
f32 D_80805258_chstoneballcontrol[6][3] = {
    -1.15e+03f, -3e+02f, -1e+03f, -1.55e+03f, -3e+02f, -4e+02f,   -2.1e+03f,  -3e+02f, -4e+02f,
    -2.65e+03f, -3e+02f, -4e+02f, -1.55e+03f, -3e+02f, -1.6e+03f, -2.65e+03f, -3e+02f, -1.6e+03f};
s32 D_808052A0_chstoneballcontrol[4] = {0x0, 0x2, 0x1, 0x3};

void func_80801734_chstoneballcontrol(Actor *param_0, s32 param_1)
{
    StoneballcontrolMem *local_0;
    s32 local_1;

    local_0 = actor_getAdditionalMem(param_0, 0);
    for (local_1 = 0; local_1 < (s32) local_0->local_4; local_1++) {
        func_80801808_chstoneballcontrol(param_0, local_1, param_1);
    }
}

void func_808017AC_chstoneballcontrol(ActorMarker *param_0, s32 param_1)
{
    Actor *local_0;
    local_0 = actorList_getFromMarker(param_0);
    switch (param_1) {
        case 0:
            func_80800B4C_chstoneballcontrol(local_0, 2);
            break;

        case 1:
            func_80800B4C_chstoneballcontrol(local_0, 0xB);
    }
}

void func_80801808_chstoneballcontrol(Actor *param_0, s32 param_1, s32 param_2)
{
    StoneballcontrolMem *local_0;

    local_0 = actor_getAdditionalMem(param_0, 0);
    switch (local_0->unkA[param_1]) {
        case 0:
            break;
        case 2:
            func_80800EBC_chstoneballcontrol(param_1, param_2);
            break;
        case 1:
            func_808017AC_chstoneballcontrol(local_0->unk10[param_1], param_2);
    }
}

void func_80801884_chstoneballcontrol(Actor *param_0)
{
    StoneballcontrolMem *local_1;
    f32 local_0;
    f32 *local_2;
    s32 local_3;

    local_1 = actor_getAdditionalMem(param_0, 0);
    local_0 = rand_f();
    if (map_getCurrent() != MAP_BB_MT_MAYAN_KICKBALL_STADIUM || param_0->unk70_10 != 1) {
        local_2 = D_80805010_chstoneballcontrol[local_1->local_3];
        if (local_0 < local_2[0]) {
            local_3 = 1;
        } else if (local_0 < local_2[1]) {
            local_3 = 2;
        } else {
            local_3 = 3;
        }
        actor_queueSpawnCall(param_0, local_3);
    }
}

ActorData* chstoneballcontrol_entrypoint_0(void)
{
    return &D_808050D4_chstoneballcontrol;
}
void func_80801944_chstoneballcontrol(Actor *param_0, s32 param_1)
{
    StoneballMem *local_0;
    local_0 = actor_getAdditionalMem(param_0, 0);
    if (param_0->unk70_10 == 2 && param_1 != param_0->unk70_10) {
        if (param_0->unk3C) {
            if (_sukickball_entrypoint_6(actorList_getFromMarker(param_0->unk3C), local_0->local_1))
                func_800F4F98(local_0->local_1, param_0->unk0);
            _sukickball_entrypoint_11(actorList_getFromMarker(param_0->unk3C), local_0->local_1);
        }
    }
    if (param_0->unk70_10 == 3 && param_1 == 2 && param_0->unk0->unk24_22 == MARKER_253_STONE_BALL_KICKBALL_3) {
        local_0->unk14 = 20.0f;
        local_0->unk18 = 2.0f;
        _subaddiefade_entrypoint_3(param_0);
        func_808024F8_chstoneballcontrol(param_0);
        param_1 = 4;
    }
    func_80101FDC(param_0, param_1);
    if (param_0->unk70_10 == 6) {
        func_808024F8_chstoneballcontrol(param_0);
        _subaddiefade_entrypoint_3(param_0);
        func_800B4470(param_0->position, 0, D_8080511C_chstoneballcontrol, 1, 0.75f, 0.0f, 125,
                      250, 0);
        switch (param_0->unk0->unk24_22) {
            case MARKER_267_STONE_BALL_KICKBALL_1:
                func_80802588_chstoneballcontrol(param_0, 1);
                break;
            case MARKER_254_STONE_BALL_KICKBALL_2:
                func_80802588_chstoneballcontrol(param_0, 2);
                break;
        }
    }
}

void func_80801B00_chstoneballcontrol(Actor *param_0)
{
    StoneballMem *local_0;
    local_0 = actor_getAdditionalMem(param_0, 0 * 0);
    local_0->local_1 = 0x7F;
    local_0->unk4 = 0.0f;
    local_0->local_0 = .0f;
    STONEBALLCONTROL2_DATA(param_0)->unkC = 0.0f;
}

void func_80801B44_chstoneballcontrol(Actor *param_0)
{
    param_0->unk74_17 = 0;
    actor_enableCollision(param_0);
    param_0->scale = 1.5f;
    param_0->rotation[0] = rand_fBounded(0.0f, 45.0f);
    param_0->rotation[2] = rand_fBounded(0.0f, 45.0f);
    func_80801B00_chstoneballcontrol(param_0);
    if (map_getCurrent() != MAP_BB_MT_MAYAN_KICKBALL_STADIUM) {
        param_0->position[1] = -75.0f;
    } else {
        param_0->position[1] = -425.0f;
    }
}

void func_80801BE0_chstoneballcontrol(Actor *param_0)
{
    extern u8 D_80805120_chstoneballcontrol[20];

    StoneballMem *local_0;
    Actor *local_1;
    f32 local_4[3];
    f32 local_3[3];
    f32 local_5[3];
    Actor *local_2;
    Actor *local_10;
    f32 local_6;
    f32 local_7;

    local_0 = actor_getAdditionalMem(param_0, 0);
    local_1 = actorList_getFromMarker(param_0->unk3C);

    if (!activePlayer_includedInTransformMask(0x80)) {
        func_8008FB58(param_0->position, 0.0f, 25.0f);
    }

    switch (param_0->unk70_10) {
        case 5:
            if (map_getCurrent() != MAP_BB_MT_MAYAN_KICKBALL_STADIUM) {
                if (param_0->position[1] < 25.0f) {
                    param_0->position[1] += 5.0f;
                }

                if ((f32) (u32) param_0->alpha < 240.0f) {
                    param_0->alpha = (u32) ((f32) (u32) param_0->alpha + 15.0f);
                    break;
                }

                if (25.0f <= param_0->position[1]) {
                    param_0->unk70_10 = 1;
                    param_0->alpha = 0xFF;
                }

            } else {
                if (param_0->position[1] < -325.0f) {
                    param_0->position[1] += 5.0f;
                }

                if ((f32) (u32) param_0->alpha < 240.0f) {
                    param_0->alpha = (u32) ((f32) (u32) param_0->alpha + 15.0f);
                    break;
                }

                if (-325.0f <= param_0->position[1]) {
                    param_0->unk70_10 = 1;
                    param_0->alpha = 0xFF;
                }
            }
            break;

        case 1:
            func_80803148_chstoneballcontrol(param_0);
            func_80802C30_chstoneballcontrol(param_0);
            func_808023AC_chstoneballcontrol(param_0);
            break;

        case 2:
            ml_vec3f_copy(local_3, param_0->position);
            func_80802C30_chstoneballcontrol(param_0);

            if (_sukickball_entrypoint_6(local_1, local_0->local_1)) {
                character_getCoords(local_0->local_1, local_4);

                param_0->unk54 = character_getYaw(local_0->local_1);

                param_0->position[1] = 0.0f;

                func_800EFCD8(param_0->position, param_0->unk54, 60.0f);

                ml_vec3f_add(param_0->position, local_4);

                character_get_velocity_vec3f(local_0->local_1, local_5);

                param_0->unk50 =
                    (local_5[0] * local_5[0]) + (local_5[2] * local_5[2]);

                ml_vec3f_copy(STONEBALLCONTROL2_DATA(param_0)->unk0, local_4);
            } else {
                local_2 =
                    actorList_getFromMarker(_sukickball_entrypoint_8(local_1, local_0->local_1));

                param_0->position[1] = 0.0f;

                func_800EFCD8(param_0->position, local_2->rotation[1], 60.0f);

                ml_vec3f_add(param_0->position, local_2->position);

                param_0->unk54 = local_2->rotation[1];

                param_0->unk50 =
                    STONEBALLCONTROL_DATA(local_2)->unkC * STONEBALLCONTROL_DATA(local_2)->unkC;

                ml_vec3f_copy(STONEBALLCONTROL2_DATA(param_0)->unk0, local_2->position);
            }

            if (func_800EFBFC(local_3, param_0->position) > 25.0f) {
                if (rand_f() < 0.1f) {
                    func_800B4470(local_3, 0, D_80805120_chstoneballcontrol, 1, 0.75f, 0.0f, 75,
                                  150, 0);
                }
            }

            timer_reachedZero(&local_0->local_0);
            func_80803148_chstoneballcontrol(param_0);

            if (_sukickball_entrypoint_7(local_1, local_0->local_1)) {
                local_10 =
                    actorList_getFromMarker(_sukickball_entrypoint_8(local_1, local_0->local_1));

                if (local_10->unk64_20 == 1) {
                    func_80803538_chstoneballcontrol(param_0);

                    local_10->unk58 = 0.0f;
                    local_10->unk64_20 = 0;
                }
            }

            func_808023AC_chstoneballcontrol(param_0);
            break;

        case 3:
            func_80802C30_chstoneballcontrol(param_0);

            ml_translateAngleDist(param_0->position, param_0->rotation[1],
                          STONEBALLCONTROL2_DATA(param_0)->unkC * time_getDelta());

            STONEBALLCONTROL2_DATA(param_0)->unkC -= 6.0f;

            if (param_0->unk0->unk24_22 == MARKER_253_STONE_BALL_KICKBALL_3) {
                if (STONEBALLCONTROL2_DATA(param_0)->unkC < 600.0f) {
                    local_0->unk14 += local_0->unk18;

                    local_0->unk18 += 0.5f;
                }
            }

            if (STONEBALLCONTROL2_DATA(param_0)->unkC <= 0.0f) {
                func_80801944_chstoneballcontrol(param_0, 1);
                func_808024F8_chstoneballcontrol(param_0);
            }

            func_80803148_chstoneballcontrol(param_0);

            if (rand_f() < 0.15f && STONEBALLCONTROL2_DATA(param_0)->unkC > 120.0f) {
                func_800B4470(param_0->position, 0, D_80805120_chstoneballcontrol, 1, 0.75f, 0.0f,
                              50, 100, 0);
            }

            func_808023AC_chstoneballcontrol(param_0);
            break;

        case 4:
            func_80802C30_chstoneballcontrol(param_0);
            func_80802418_chstoneballcontrol(param_0);
            break;

        case 6:
            STONEBALLCONTROL2_DATA(param_0)->unkC -= 15.0f;
            func_80802418_chstoneballcontrol(param_0);
    }

    if (STONEBALLCONTROL2_DATA(param_0)->unkC > 30.0f) {
        local_6 = ml_cosf_deg(param_0->rotation[1]);

        local_7 = ml_cachedSinf();

        param_0->rotation[0] += ((local_6 * STONEBALLCONTROL2_DATA(param_0)->unkC) +
                                               (local_6 * STONEBALLCONTROL2_DATA(param_0)->unkC)) /
                                              30.0f;

        param_0->rotation[2] -= ((local_7 * STONEBALLCONTROL2_DATA(param_0)->unkC) +
                                               (local_7 * STONEBALLCONTROL2_DATA(param_0)->unkC)) /
                                              30.0f;
    }

    if (param_0->unk0->unk24_22 == MARKER_253_STONE_BALL_KICKBALL_3) {
        if (param_0->unk70_10 != 4 && param_0->unk70_10 != 6 && param_0->unk7C_12) {
            if (rand_f() < 0.1f) {
                func_80802614_chstoneballcontrol(local_0->unk8);
            }
        }
    }

    if (local_0->unk1C > 0.0f) {
        local_0->unk1C -= time_getDelta();
    }
}

void func_808023AC_chstoneballcontrol(Actor *param_0)
{
    s32 local_0;
    local_0 = func_808026A0_chstoneballcontrol(param_0);
    if (map_getCurrent() != MAP_BB_MT_MAYAN_KICKBALL_STADIUM)
        param_0->position[1] = 30.0f;
    else
        param_0->position[1] = -320.0f;
    if (local_0 != -1)
        func_8080282C_chstoneballcontrol(param_0, local_0);
}

void func_80802418_chstoneballcontrol(Actor *param_0)
{
    f32 local_0;
    u8 local_1;
    local_1 = param_0->alpha;
    param_0->position[1] = param_0->position[1] - 5.0f;
    local_1 += 0;
    local_0 = (f32) local_1;
    param_0->alpha = (u8) ((u32) (local_0 * 0.7f));
    param_0->scale = param_0->scale * 0.95f;
}

void func_808024F8_chstoneballcontrol(Actor *ball)
{
    Actor *controller;

    controller = actorList_getFromMarker(ball->unk3C);
    if (ball->unk0->unk24_22 ==
        MARKER_253_STONE_BALL_KICKBALL_3) {
        func_80802648_chstoneballcontrol(ball->position);
        func_80802F14_chstoneballcontrol(ball);
        _subaddieaudioquick_entrypoint_2(ball, ball->position, D_80804FD4_chstoneballcontrol);
        _subaddiefade_entrypoint_3(ball);
        func_80801944_chstoneballcontrol(ball, 4);
        func_80800DB4_chstoneballcontrol(controller, ball->position);
    }
}

void func_80802588_chstoneballcontrol(Actor *ball, s32 variant)
{
    Emitter *effect;

    effect = func_800BABB8(0, ball->position, NULL, 1.0f, D_80805134_chstoneballcontrol);
    func_800BA670(effect, variant == 1 ? ASSET_679_MODEL_KICKBALL_PIECE : ASSET_67A_MODEL_KICKBALL_2_PIECE);
    func_800BA22C(effect, 10);
    _subaddieaudioquick_entrypoint_2(ball, ball->position, D_80804FE8_chstoneballcontrol);
}

void func_80802614_chstoneballcontrol(f32 *target)
{
    func_800BBCB8(target, 0, 1.0f, 2, D_80805178_chstoneballcontrol);
}

void func_80802648_chstoneballcontrol(f32 *target)
{
    func_800BBCB8(target, 0, 1.0f, 10, D_808051C0_chstoneballcontrol);
    func_800BBCB8(target, 0, 1.0f, 5, D_80805210_chstoneballcontrol);
}

s32 func_808026A0_chstoneballcontrol(Actor *ball)
{
    s32 i;

    if (map_getCurrent() == MAP_BB_MT_MAYAN_KICKBALL_STADIUM) {
        if (ball->position[0] < -3055.0f) {
            return 2;
        }
        if (ball->position[0] > -1145.0f) {
            return 0;
        }
        if (ball->position[2] < -1555.0f) {
            return 3;
        }
        if (ball->position[2] > -445.0f) {
            return 1;
        }
        for (i = 0; i < 6; i++) {
            if (ml_vec3f_within_horizontal_distance(ball->position, 100.0f, D_80805258_chstoneballcontrol[i])) {
                return 1;
            }
        }
        return -1;
    }
    if (ball->position[0] < -675.0f) {
        return 2;
    }
    if (ball->position[0] > 675.0f) {
        return 0;
    }
    if (ball->position[2] < -675.0f) {
        return 3;
    }
    if (ball->position[2] > 675.0f) {
        return 1;
    }
    return -1;
}

void func_8080282C_chstoneballcontrol(Actor *ball, s32 side)
{
    f32 side_z;

    f32 edge_z;
    if (map_getCurrent() != MAP_BB_MT_MAYAN_KICKBALL_STADIUM) {
        switch (side) {
            case 0:
                side_z = ball->position[2];

                if ((side_z > -183.0f) && (side_z < 183.0f)) {
                    if ((ball->unk70_10 != 4) &&
                        (ball->position[0] > 720.0f)) {
                        func_80802FBC_chstoneballcontrol(ball, 0);
                    }
                    if (ball->position[0] > 801.0f) {
                        ball->position[0] = 846.0f;
                        STONEBALLCONTROL2_DATA(ball)->unkC = 0.0f;
                    }
                }

                else {
                    ball->position[0] = 720.0f;
                    STONEBALLCONTROL2_DATA(ball)->unkC = 0.0f;
                    func_80801944_chstoneballcontrol(ball, 6);
                }
                break;

            case 1:
                if ((ball->position[0] < 183.0f) &&
                    (ball->position[0] > -183.0f)) {
                    if ((ball->unk70_10 != 4) &&
                        (ball->position[2] > 720.0f)) {
                        func_80802FBC_chstoneballcontrol(ball, 1);
                    }
                    if (ball->position[2] > 801.0f) {
                        ball->position[2] = 846.0f;
                        STONEBALLCONTROL2_DATA(ball)->unkC = 0.0f;
                    }
                }

                else {
                    ball->position[2] = 720.0f;
                    STONEBALLCONTROL2_DATA(ball)->unkC = 0.0f;
                    func_80801944_chstoneballcontrol(ball, 6);
                }
                break;

            case 2:
                if ((ball->position[2] < 183.0f) &&
                    (ball->position[2] > -183.0f)) {
                    if ((ball->unk70_10 != 4) &&
                        (ball->position[0] < -720.0f)) {
                        func_80802FBC_chstoneballcontrol(ball, 2);
                    }
                    if (ball->position[0] < -801.0f) {
                        ball->position[0] = -846.0f;
                        STONEBALLCONTROL2_DATA(ball)->unkC = 0.0f;
                    }
                }

                else {
                    ball->position[0] = -720.0f;
                    STONEBALLCONTROL2_DATA(ball)->unkC = 0.0f;
                    func_80801944_chstoneballcontrol(ball, 6);
                }
                break;

            case 3:
                if ((ball->position[0] > -183.0f) &&
                    (ball->position[0] < 183.0f)) {
                    if ((ball->unk70_10 != 4) &&
                        (ball->position[2] < -720.0f)) {
                        func_80802FBC_chstoneballcontrol(ball, 3);
                    }
                    if (ball->position[2] < -801.0f) {
                        ball->position[2] = -846.0f;
                        STONEBALLCONTROL2_DATA(ball)->unkC = 0.0f;
                    }
                }

                else {
                    ball->position[2] = -720.0f;
                    STONEBALLCONTROL2_DATA(ball)->unkC = 0.0f;
                    func_80801944_chstoneballcontrol(ball, 6);
                }
        }
    } else {
        if ((((ball->position[0] > (-1145.0f)) ||
              (ball->position[0] < (-3255.0f))) ||
             ((edge_z = ball->position[2], edge_z > (-745.0f)))) ||
            (edge_z < (-1255.0f))) {
            STONEBALLCONTROL2_DATA(ball)->unkC = 0.0f;
            func_80801944_chstoneballcontrol(ball, 6);
        }
    }
}

// Collides the ball with nearby actors found through the spatial cells.
void func_80802C30_chstoneballcontrol(Actor *ball)
{
    Cube **cell_list;
    ActorMarker_2 *entry;
    ActorMarker_2 *entry_end;
    ActorMarker *other;

    cell_list = func_800BE3F8(ball->position);
    while (*cell_list) {
        entry = func_800E9E88(*cell_list);
        entry_end = func_800E9EB4(*cell_list);
        while (entry < entry_end) {
            if (entry->unkA_0) {
                other = entry->unk0;
                if (other != ball->unk0) {
                    if (MARKER_267_STONE_BALL_KICKBALL_1 == other->unk24_22 ||
                        MARKER_253_STONE_BALL_KICKBALL_3 == other->unk24_22 ||
                        MARKER_254_STONE_BALL_KICKBALL_2 == other->unk24_22) {
                        func_80802D9C_chstoneballcontrol(ball, actorList_getFromMarker(other));
                    }
                    if (other->unk24_22 == 0) {
                        func_80802E30_chstoneballcontrol(
                            ball, other->unk18_5);
                    }
                    if (MARKER_237_STONE_BALL_YELLOW_STONY == other->unk24_22) {
                        func_80802EA0_chstoneballcontrol(ball, actorList_getFromMarker(other));
                    }
                }
            }

            entry++;
        }
        cell_list++;
    }
}

void func_80802D9C_chstoneballcontrol(Actor *ball, Actor *other)
{
    StoneballMem *data;

    data = actor_getAdditionalMem(ball, 0);
    if (_sukickball_entrypoint_13(ball->position, other->position, 60.0f)) {
        if (data->unk1C <= 0.0f) {
            sfx_playFadeShorthand(0x7FFF4000 + SFX_482_BANJO_LANDING_10, ball->position, 0x138801F4);
            data->unk1C = 0.75f;
        }
    }
}

void func_80802E30_chstoneballcontrol(Actor *ball, s32 slot)
{
    Actor *controller;
    f32 slot_pos[3];
    controller = actorList_getFromMarker(ball->unk3C);
    if (ball->unk70_10 != 2 && _sukickball_entrypoint_12(controller, slot)) {
        character_getCoords(slot, slot_pos);
        _sukickball_entrypoint_13(slot_pos, ball->position, 60.0f);
    }
}

void func_80802EA0_chstoneballcontrol(Actor *ball, Actor *other)
{
    Actor *controller;
    controller = actorList_getFromMarker(ball->unk3C);
    // Matching: the repeated masks are needed for the match.
    if (ball->unk70_10 != 2) {
        if (_sukickball_entrypoint_12(controller, func_80801320_chstoneballcontrol(other)) != 0) {
            _sukickball_entrypoint_13(other->position, ball->position, 60.0f);
        }
    }
}

void func_80802F14_chstoneballcontrol(Actor *ball)
{
    StoneballMem *data;
    Actor *controller;

    data = actor_getAdditionalMem(ball, 0);
    controller = actorList_getFromMarker(ball->unk3C);
    if (data->local_1 != 0x7F) {
        if (_sukickball_entrypoint_6(controller, data->local_1)) {
            func_800F4F98(data->local_1, ball->unk0);
            _sukickball_entrypoint_11(controller, data->local_1);
        } else {
            _sukickball_entrypoint_11(controller, data->local_1);
        }
        data->local_1 = 0x7F;
        data->local_0 = 10000000.0f;
    }
}

void func_80802FBC_chstoneballcontrol(Actor *ball, s32 side)
{
    Actor *controller;

    controller = actorList_getFromMarker(ball->unk3C);
    func_80802F14_chstoneballcontrol(ball);
    switch (ball->unk0->unk24_22) {
        case MARKER_267_STONE_BALL_KICKBALL_1:
            _sukickball_entrypoint_9(controller, D_808052A0_chstoneballcontrol[side], 1);
            break;
        case MARKER_253_STONE_BALL_KICKBALL_3:
            _sukickball_entrypoint_9(controller, D_808052A0_chstoneballcontrol[side], 3);
            break;
        case MARKER_254_STONE_BALL_KICKBALL_2:
            _sukickball_entrypoint_9(controller, D_808052A0_chstoneballcontrol[side], 2);
    }
    ball->unk70_10 = 4;
    _subaddiefade_entrypoint_3(ball);
}

void chstoneballcontrol_entrypoint_1(ActorMarker *actor_ref, s32 event, u32 value, s32 extra)
{
    Actor *ball;
    StoneballMem *data;

    ball = actorList_getFromMarker(actor_ref);
    data = actor_getAdditionalMem(ball, 0);
    switch (event) {
        case 3:
            func_80801944_chstoneballcontrol(ball, 1);
            break;
        case 1:
            data->unk4 = time_getDelta() * value;
            func_80803538_chstoneballcontrol(ball);
    }
}

void func_80803148_chstoneballcontrol(Actor *ball)
{
    StoneballMem *data = actor_getAdditionalMem(ball, 0);
    f32 distances[4] = {1e+07f, 1e+07f, 1e+07f, 1e+07f};
    Actor *controller;
    StoneballcontrolMem *match_data;
    s32 i;
    s32 best_slot;
    f32 best_dist;

    controller = actorList_getFromMarker(ball->unk3C);
    match_data = actor_getAdditionalMem(controller, 0);
    if ((controller->unk70_10 == 4 || controller->unk70_10 == 7) &&
        (data->local_0 == 0.0f || ball->unk70_10 == 1)) {
        best_slot = 0x7F;
        best_dist = 10000000.0f;
        for (i = 0; i < match_data->local_4; i++) {
            if ((ball->unk70_10 != 2 || i != data->local_1) &&
                !_sukickball_entrypoint_12(controller, i)) {
                f32 kicker_pos[3] = {0.0f, 0.0f, 0.0f};

                if (_sukickball_entrypoint_6(controller, i)) {
                    if (character_isStable(i) && character_getTransform(i) == TRANSFORM_8_STONY) {
                        character_getCoords(i, kicker_pos);
                        if (position_isWithinRangeOf(ball->position, 65.0f, kicker_pos)) {
                            distances[i] =
                                ml_vec3f_distance_sq(ball->position, kicker_pos);
                        }
                    }
                } else {
                    ml_vec3f_copy(
                        kicker_pos,
                        actorList_getFromMarker(_sukickball_entrypoint_8(controller, i))->position);
                    if (position_isWithinRangeOf(ball->position, 65.0f, kicker_pos)) {
                        distances[i] =
                            ml_vec3f_distance_sq(ball->position, kicker_pos);
                    }
                }
            }
        }
        for (i = 0; i < match_data->local_4; i++) {
            if (ball->unk70_10 != 2 || i != data->local_1) {
                if (distances[i] < best_dist) {
                    best_dist = distances[i];
                    best_slot = i;
                }
            }
        }
        if (best_slot != 0x7F) {
            if (data->local_1 != 0x7F) {
                if (_sukickball_entrypoint_7(controller, data->local_1)) {
                    _sukickball_entrypoint_11(controller, data->local_1);
                } else {
                    func_800F4F98(data->local_1, ball->unk0);
                    _sukickball_entrypoint_11(controller, data->local_1);
                }
            }

            data->local_1 = best_slot;
            data->local_0 = 1.5f;

            if (_sukickball_entrypoint_6(controller, data->local_1)) {
                func_800F4950(data->local_1, ball->unk0, _chstoneballcontrol_entrypoint_1);
            } else {
                Actor *kicker = actorList_getFromMarker(_sukickball_entrypoint_8(controller, data->local_1));

                kicker->unk64_20 = 0;
            }
            switch (ball->unk0->unk24_22) {
                case MARKER_267_STONE_BALL_KICKBALL_1:
                    _sukickball_entrypoint_10(controller, data->local_1, 1);
                    break;
                case MARKER_253_STONE_BALL_KICKBALL_3:
                    _sukickball_entrypoint_10(controller, data->local_1, 3);
                    break;
                case MARKER_254_STONE_BALL_KICKBALL_2:
                    _sukickball_entrypoint_10(controller, data->local_1, 2);
                default:
                    break;
            }
            func_80801944_chstoneballcontrol(ball, 2);
            STONEBALLCONTROL2_DATA(ball)->unkC = 0.0f;
        }
    }
}

ActorData D_808052CC_chstoneballcontrol = {MARKER_267_STONE_BALL_KICKBALL_1, PROP_155_STONE_BALL_KICKBALL_1, ASSET_670_MODEL_KICKBALL_1, 5, NULL, func_80801BE0_chstoneballcontrol, func_80105834, _sukickball_entrypoint_0,
    0, 0, 0.0f, 0, 0, {{128, 4}}, func_8080367C_chstoneballcontrol, NULL, 0x24, 0,
    func_80801B44_chstoneballcontrol, actor_new, {{-32768, 2}}, NULL, NULL};
ActorData D_80805314_chstoneballcontrol = {MARKER_253_STONE_BALL_KICKBALL_3, PROP_1B8_STONE_BALL_KICKBALL_3, ASSET_677_MODEL_KICKBALL_3, 5, NULL, func_80801BE0_chstoneballcontrol, func_80105834, _sukickball_entrypoint_0,
    0, 0, 0.0f, 0, 0, {{128, 6}}, func_8080367C_chstoneballcontrol, NULL, 0x24, 0,
    func_80801B44_chstoneballcontrol, actor_new, {{-32768, 2}}, NULL, NULL};
ActorData D_8080535C_chstoneballcontrol = {MARKER_254_STONE_BALL_KICKBALL_2, PROP_29E_STONE_BALL_KICKBALL_2, ASSET_672_MODEL_KICKBALL_2, 5, NULL, func_80801BE0_chstoneballcontrol, func_80105834, _sukickball_entrypoint_0,
    0, 0, 0.0f, 0, 0, {{128, 4}}, func_8080367C_chstoneballcontrol, NULL, 0x24, 0,
    func_80801B44_chstoneballcontrol, actor_new, {{-32768, 2}}, NULL, NULL};
ActorAnimation D_808053A4_chstoneballcontrol[13] = {
    {0.0f, 0, 0},
    {1.0f, ASSET_1D7_ANIM_STONY_RUN, 1},
    {1.0f, ASSET_1D7_ANIM_STONY_RUN, 1},
    {1.2f, ASSET_1D7_ANIM_STONY_RUN, 1},
    {1.0f, ASSET_1D7_ANIM_STONY_RUN, 1},
    {1.0f, ASSET_1D7_ANIM_STONY_RUN, 1},
    {1.0f, ASSET_1D7_ANIM_STONY_RUN, 1},
    {1.0f, ASSET_1D7_ANIM_STONY_RUN, 1},
    {1.0f, ASSET_1EB_ANIM_STONY_LUNGE, 2},
    {10000000.0f, ASSET_1D7_ANIM_STONY_RUN, 1},
    {1.0f, ASSET_1D7_ANIM_STONY_RUN, 1},
    {2.0f, ASSET_1D7_ANIM_STONY_RUN, 1},
    {10000000.0f, ASSET_1D7_ANIM_STONY_RUN, 1},
};
Vec3f D_8080540C_chstoneballcontrol = {0.0f, 0.0f, 0.0f};
u8 D_80805418_chstoneballcontrol[4] = {255, 255, 255, 200};
Vec3f D_8080541C_chstoneballcontrol = {0.0f, 0.0f, 0.0f};
Mass45StoneVector_80804B60_chstoneballcontrol D_80805428_chstoneballcontrol = {{0.0f, 0.0f, 0.0f}};
ActorData D_80805434_chstoneballcontrol = {MARKER_237_STONE_BALL_YELLOW_STONY, PROP_1B6_STONE_BALL_YELLOW_STONY, ASSET_66A_MODEL_YELLOW_STONY, 11, D_808053A4_chstoneballcontrol, func_80803724_chstoneballcontrol,
    func_80105834, _sukickball_entrypoint_1, 0, 0, 0.0f, 0, 0, {{0, 4}}, func_808047E8_chstoneballcontrol,
    NULL, 0x18, 0, func_808046C4_chstoneballcontrol, actor_new, {{-32768, 3}},
    func_808036C0_chstoneballcontrol, NULL};

void func_80803538_chstoneballcontrol(Actor *ball)
{
    Actor *controller;
    StoneballMem *data;
    Actor *kicker;
    controller = actorList_getFromMarker(ball->unk3C);
    data = actor_getAdditionalMem(ball, 0);
    if (_sukickball_entrypoint_6(controller, data->local_1)) {
        ball->rotation[1] = character_getYaw(data->local_1);
        STONEBALLCONTROL2_DATA(ball)->unkC =
            ml_map_f(data->unk4, 0.0f, 1.0f, 450.0f, 900.0f);
        func_800F4F98(data->local_1, ball->unk0);
        _sukickball_entrypoint_11(controller, data->local_1);
    } else {
        kicker = actorList_getFromMarker(_sukickball_entrypoint_8(controller, data->local_1));
        ball->rotation[1] = kicker->rotation[1];
        STONEBALLCONTROL2_DATA(ball)->unkC =
            ml_map_f(kicker->unk58, 8.0f, 16.0f, 450.0f, 900.0f);
        kicker->unk58 = 0.0f;
        _sukickball_entrypoint_11(controller, data->local_1);
    }
    ball->unk70_10 = 3;
    data->local_1 = 0x7F;
    data->local_0 = 0.0f;
    sfx_playFadeShorthand(0x7FFF4000 + SFX_53C_KICKBALL_KICK, ball->position, 0x3E800640);
}

void func_8080367C_chstoneballcontrol(Actor *arg0)
{
    func_80801944_chstoneballcontrol(arg0,0);
}

ActorData* chstoneballcontrol_entrypoint_2(void)
{
    return &D_808052CC_chstoneballcontrol;
}
ActorData* chstoneballcontrol_entrypoint_3(void)
{
    return &D_80805314_chstoneballcontrol;
}
ActorData* chstoneballcontrol_entrypoint_4(void)
{
    return &D_8080535C_chstoneballcontrol;
}
s32 func_808036C0_chstoneballcontrol(Actor *kicker, s32 event, s32 data)
{
    StoneballKickerMem *reader;

    reader = actor_getAdditionalMem(kicker, 0);
    switch (event) {
        case EVENT_01_EVIL_SPIRIT_POSSESS:
            func_800BD268(reader->local_0, kicker->unk64_27);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80803724_chstoneballcontrol(Actor *kicker)
{
    extern Vec3f D_8080540C_chstoneballcontrol;
    extern u8 D_80805418_chstoneballcontrol[4];

    StoneballKickerMem *data;
    Actor *controller;
    f32 dt;
    Vec3f offset;
    f32 slide;

    data = actor_getAdditionalMem(kicker, 0);
    dt = time_getDelta();
    controller = actorList_getFromMarker(kicker->unk3C);

    func_800BD2D0(data->local_0);
    data->local_1 -= dt;

    switch (kicker->unk70_10) {
        case 10:
            STONEBALLCONTROL_DATA(kicker)->unk10[1] = 0.0f;
            STONEBALLCONTROL_DATA(kicker)->unkC = _subaddiejoy_entrypoint_3(kicker);

            if (_sukickball_entrypoint_12(controller, kicker->unk6C_0)) {
                STONEBALLCONTROL_DATA(kicker)->unkC =
                    ml_map_f(STONEBALLCONTROL_DATA(kicker)->unkC, 0.0f, 1.0f, 0.0f,
                                  func_80800070_chstoneballcontrol(kicker));
            } else {
                STONEBALLCONTROL_DATA(kicker)->unkC =
                    ml_map_f(STONEBALLCONTROL_DATA(kicker)->unkC, 0.0f, 1.0f, 0,
                                  func_80800040_chstoneballcontrol(kicker));
            }

            if (_sukickball_entrypoint_12(controller, kicker->unk6C_0)) {
                if (func_800BCFC4(data->local_0, BUTTON_Z)) {
                    kicker->unk58 =
                        ml_map_f((f32) func_800BCD78(data->local_0, BUTTON_Z, 1) * time_getDelta(),
                                      0.0f, 1.0f, 450.0f, 900.0f);

                    kicker->unk64_20 = 1;
                }
            }

            func_80804B60_chstoneballcontrol(kicker);

            _sukickball_entrypoint_2(kicker, func_8080009C_chstoneballcontrol(kicker),
                                     func_80800040_chstoneballcontrol(kicker));

            if (func_800BD030(data->local_0, BUTTON_B)) {
                func_80800B4C_chstoneballcontrol(kicker, 8);
            }
            break;

        case 8:
            if (kicker->unk50 == 0) {
                if (func_80101E14(kicker, 0.3077f)) {
                    anctrl_setPlaybackType(func_80104248(kicker), 3);

                    kicker->unk50 = 1.0f;
                    STONEBALLCONTROL_DATA(kicker)->unkC = 1050.0f;

                    func_800B4470(kicker->position, 0, D_80805418_chstoneballcontrol, 1, 0.75f,
                                  0.0f, 125, 250, 0);
                }
            } else if (kicker->unk50 != 0) {
                kicker->unk50 += dt;

                if (kicker->unk50 > 2.5f ||
                    STONEBALLCONTROL_DATA(kicker)->unkC < 150.0f) {
                    func_80800B4C_chstoneballcontrol(kicker, 2);

                    STONEBALLCONTROL_DATA(kicker)->unkC = func_8080009C_chstoneballcontrol(kicker);
                } else {
                    STONEBALLCONTROL_DATA(kicker)->unkC *= 0.9f;
                }
            }

            STONEBALLCONTROL_DATA(kicker)->unk10[1] = 0;

            ml_vec3f_getVecFromYaw(STONEBALLCONTROL_DATA(kicker)->unk10, kicker->rotation[1],
                          STONEBALLCONTROL_DATA(kicker)->unkC * dt);

            ml_vec3f_add(kicker->position, STONEBALLCONTROL_DATA(kicker)->unk10);

            if (kicker->unk64_29) {
                _subaddiejoy_entrypoint_3(kicker);

                if (!func_80102CF4(kicker, 8.0f)) {
                    func_80102B2C(kicker, 8.0f);
                }
            }

            func_80804304_chstoneballcontrol(kicker);
            break;

        case 12:
            if (STONEBALLCONTROL_DATA(kicker)->unkC < 150.0f) {
                func_80800B4C_chstoneballcontrol(kicker, 2);

                STONEBALLCONTROL_DATA(kicker)->unkC = func_8080009C_chstoneballcontrol(kicker);
            } else {
                STONEBALLCONTROL_DATA(kicker)->unkC *= 0.9f;
            }

            STONEBALLCONTROL_DATA(kicker)->unk10[1] = 0.0f;

            ml_vec3f_getVecFromYaw(STONEBALLCONTROL_DATA(kicker)->unk10, kicker->unk54,
                          STONEBALLCONTROL_DATA(kicker)->unkC * dt);

            ml_vec3f_add(kicker->position, STONEBALLCONTROL_DATA(kicker)->unk10);
            break;
        case 2:
            if (kicker->unk64_29) {
                kicker->unk70_10 = 10;
                kicker->unk58 = 0.0f;
            }

            if (!func_80804810_chstoneballcontrol(kicker)) {
                func_80800B4C_chstoneballcontrol(kicker, 1);
            }

            if (_sukickball_entrypoint_12(controller, kicker->unk6C_0)) {
                if (rand_f() < 0.95f) {
                    func_80800B4C_chstoneballcontrol(kicker, 5);
                } else {
                    STONEBALLCONTROL_DATA(kicker)->unk1C = rand_fBounded(0.0f, 2.5f);

                    func_80800B4C_chstoneballcontrol(kicker, 4);
                }
            }

            func_80804B60_chstoneballcontrol(kicker);

            _sukickball_entrypoint_2(kicker, func_8080009C_chstoneballcontrol(kicker),
                                     func_80800040_chstoneballcontrol(kicker));
            break;

        case 1:
            _sukickball_entrypoint_16(kicker->unk6C_0, STONEBALLCONTROL_DATA(kicker)->unk0);

            func_80804B60_chstoneballcontrol(kicker);

            _sukickball_entrypoint_2(kicker, func_8080009C_chstoneballcontrol(kicker),
                                     func_80800040_chstoneballcontrol(kicker));

            if (func_80804810_chstoneballcontrol(kicker)) {
                func_80800B4C_chstoneballcontrol(kicker, 2);
            }

            if (position_isWithinRangeOf(kicker->position, 50.0f, STONEBALLCONTROL_DATA(kicker)->unk0)) {
                func_80800B4C_chstoneballcontrol(kicker, 3);
            }
            break;

        case 3:
            if (func_80804810_chstoneballcontrol(kicker)) {
                func_80800B4C_chstoneballcontrol(kicker, 2);
            }

            _sukickball_entrypoint_14(kicker);

            _sukickball_entrypoint_2(kicker, func_8080009C_chstoneballcontrol(kicker),
                                     func_80800040_chstoneballcontrol(kicker));
            break;

        case 4:
            offset = D_8080540C_chstoneballcontrol;

            if (STONEBALLCONTROL_DATA(kicker)->unk1C > 0.0f) {
                STONEBALLCONTROL_DATA(kicker)->unk1C -= dt;
            } else {
                func_80800B4C_chstoneballcontrol(kicker, 5);
            }

            if (!_sukickball_entrypoint_12(controller, kicker->unk6C_0)) {
                func_80800B4C_chstoneballcontrol(kicker, 1);
            }

            _sukickball_entrypoint_16(kicker->unk6C_0, STONEBALLCONTROL_DATA(kicker)->unk0);

            func_800EFCD8(offset.f, _sukickball_entrypoint_15(kicker->unk6C_0), 250.0f);

            ml_vec3f_add(STONEBALLCONTROL_DATA(kicker)->unk0, offset.f);

            if (ml_vec3f_within_horizontal_distance(kicker->position, 100.0f, STONEBALLCONTROL_DATA(kicker)->unk0) ||
                _sukickball_entrypoint_12(controller, kicker->unk6C_0) == 3) {
                func_80800B4C_chstoneballcontrol(kicker, 5);
            }

            func_80804B60_chstoneballcontrol(kicker);

            _sukickball_entrypoint_2(kicker, func_8080009C_chstoneballcontrol(kicker),
                                     func_80800040_chstoneballcontrol(kicker));
            break;

        case 5:
            func_808040B8_chstoneballcontrol(kicker);
            func_80804218_chstoneballcontrol(kicker);
            func_80800B4C_chstoneballcontrol(kicker, 6);
            break;

        case 6:
            if (_sukickball_entrypoint_12(controller, kicker->unk6C_0)) {
                func_80804218_chstoneballcontrol(kicker);
            } else {
                func_80800B4C_chstoneballcontrol(kicker, 2);
            }
            break;

        case 7:
            if (STONEBALLCONTROL_DATA(kicker)->unk1C > 0.0f) {
                STONEBALLCONTROL_DATA(kicker)->unk1C -= dt;
            } else {
                func_80800B4C_chstoneballcontrol(kicker, 2);
            }

            func_80804B60_chstoneballcontrol(kicker);

            _sukickball_entrypoint_2(kicker, func_8080009C_chstoneballcontrol(kicker),
                                     func_80800040_chstoneballcontrol(kicker));
            break;

        case 9:
            slide = STONEBALLCONTROL_DATA(kicker)->unk1C;

            kicker->unk58 = 0.0f;
            kicker->rotation[1] += slide;
            kicker->unk64_20 = 0;

            if (slide > 1.0f) {
                STONEBALLCONTROL_DATA(kicker)->unk1C = slide * 0.95f;
            } else if (slide < -1.0f) {
                STONEBALLCONTROL_DATA(kicker)->unk1C = slide * 0.95f;
            } else {
                func_80800B4C_chstoneballcontrol(kicker, 2);
                STONEBALLCONTROL_DATA(kicker)->unk1C = 0.0f;
            }
    }

    if (_sukickball_entrypoint_5(kicker, data->local_2)) {
        if (kicker->unk70_10 == 8) {
            func_80800B4C_chstoneballcontrol(kicker, 2);
        } else if (!kicker->unk64_29) {
            func_80800BCC_chstoneballcontrol(kicker, 0);
        }
    } else {
        ml_vec3f_copy(data->local_2, kicker->position);
    }
}

s32 func_80803FF4_chstoneballcontrol(s32 current, s32 stage)
{
    s32 pick;

    pick = current;
    switch (stage) {
        case 0:
            if (rand_percentChance(0.1499938965f))
                return 0;
            break;
        case 1:
            if (rand_percentChance(0.2249908447f))
                return 0;
            break;
        case 2:
            if (rand_percentChance(0.299987793f))
                return 0;
    }
    while (pick == current)
        pick = rand_iBounded(1, 4);
    return pick;
}

void func_808040B8_chstoneballcontrol(Actor *kicker)
{
    Actor *controller;

    StoneballcontrolMem *data;

    controller = actorList_getFromMarker(kicker->unk3C);
    data = actor_getAdditionalMem(controller, 0);
    switch (_sukickball_entrypoint_12(controller, kicker->unk6C_0)) {
        case 1:
            _sukickball_entrypoint_4(kicker->unk6C_0,
                                     STONEBALLCONTROL_DATA(kicker)->unk0);
            return;
        case 3:
            func_8080419C_chstoneballcontrol(
                kicker,
                func_80803FF4_chstoneballcontrol(kicker->unk6C_0,
                                                 data->local_3));
            return;
        case 2:
            _sukickball_entrypoint_4(
                func_80803FF4_chstoneballcontrol(kicker->unk6C_0,
                                                 data->local_3),
                STONEBALLCONTROL_DATA(kicker)->unk0);

        case 0:
            return;
    }
}

void func_8080419C_chstoneballcontrol(Actor *kicker, s32 slot)
{
    Actor *controller;

    controller = actorList_getFromMarker(kicker->unk3C);
    if (_sukickball_entrypoint_6(controller, slot) != 0) {
        character_getCoords(slot, STONEBALLCONTROL_DATA(kicker)->unk0);
        return;
    }
    ml_vec3f_copy(STONEBALLCONTROL_DATA(kicker)->unk0,
                  actorList_getFromMarker(_sukickball_entrypoint_8(controller, slot))->position);
}

void func_80804218_chstoneballcontrol(Actor *kicker)
{
    if (_sukickball_entrypoint_12(actorList_getFromMarker(kicker->unk3C), kicker->unk6C_0) == 1) {
        _sukickball_entrypoint_4(kicker->unk6C_0, STONEBALLCONTROL_DATA(kicker)->unk0);
    }
    kicker->unk54 = func_80102D78(kicker, STONEBALLCONTROL_DATA(kicker)->unk0);
    if (!func_80102CF4(kicker, 16.0f)) {
        func_80102B2C(kicker, 16.0f);
    } else if (!func_80102CF4(kicker, 4.0f)) {
        func_80102B2C(kicker, 4.0f);
    } else {
        kicker->unk58 = rand_fBounded(10.0f, 16.0f);
        kicker->unk64_20 = 1;
        func_80800B4C_chstoneballcontrol(kicker, 2);
    }
}

void func_80804304_chstoneballcontrol(Actor *kicker)
{
    Actor *other;
    f32 *pos;
    Actor *unk_0;
    StoneballcontrolMem *data;
    s32 i;
    f32 other_pos[3];
    f32 other_speed;
    f32 other_step;
    f32 other_vel[3];
    Vec3f impulse;
    f32 player_pos[3];
    f32 own_speed;
    f32 kicker_pos[3];

    other = NULL;
    data = actor_getAdditionalMem(actorList_getFromMarker(kicker->unk3C), 0);
    for (i = 0; i < (s32) data->local_4; i++) {
        pos = kicker->position;
        if (i != kicker->unk6C_0) {
            unk_0 = actorList_getFromMarker(kicker->unk3C);

            if (_sukickball_entrypoint_7(unk_0, i) != 0) {
                other = actorList_getFromMarker(_sukickball_entrypoint_8(unk_0, i));
                other_pos[0] = other->position[0];
                other_pos[1] = other->position[1];
                other_pos[2] = other->position[2];
            } else {
                character_getCoords(i, other_pos);
            }
            if (position_isWithinRangeOf(pos, 90.0f, other_pos) != 0) {
                own_speed = ml_vec3f_magnitude(STONEBALLCONTROL_DATA(kicker)->unk10);

                if (_sukickball_entrypoint_6(unk_0, i) != 0) {
                    character_get_velocity_vec3f(i, other_vel);
                    other_speed = ml_vec3f_magnitude(other_vel);
                    other_step = time_getDelta() * other_speed;
                } else {
                    other_speed = ml_vec3f_magnitude(STONEBALLCONTROL_DATA(other)->unk10);
                    other_step = time_getDelta() * other_speed;
                }
                if (other_step < own_speed) {
                    if (_sukickball_entrypoint_6(unk_0, i) != 0) {
                        _sukickball_entrypoint_13(pos, other_pos, 60.0f);
                        func_800F8294(i, other_pos);
                        if (kicker->unk70_10 == 8) {
                            impulse = D_8080541C_chstoneballcontrol;
                            character_getCoords(i, player_pos);
                            ml_translateAngleDist(impulse.f, func_80102D78(kicker, player_pos), 150.0f);
                            func_800F7700(i, 3, pos);
                        }
                    } else {
                        _sukickball_entrypoint_13(pos, other->position, 60.0f);

                        if (kicker->unk70_10 == 8) {
                            other->unk58 = 1.5f;
                            other->unk64_20 = 1;
                            func_80800B4C_chstoneballcontrol(other, 0xC);
                            STONEBALLCONTROL_DATA(other)->unkC = STONEBALLCONTROL_DATA(kicker)->unkC * 0.75f;
                            other->unk54 = func_80102D78(kicker, other->position);
                            STONEBALLCONTROL_DATA(kicker)->unkC = STONEBALLCONTROL_DATA(kicker)->unkC * 0.5f;
                        }
                    }
                } else {
                    _sukickball_entrypoint_13(other_pos, pos, 60.0f);
                    if (rand_f() < 0.5f &&
                        _sukickball_entrypoint_12(unk_0, kicker->unk6C_0) == 0) {
                        func_80800BCC_chstoneballcontrol(kicker, other_pos);
                    }
                    if (_sukickball_entrypoint_6(unk_0, i) != 0 &&
                        func_800F52B8(i, kicker->unk0) == 2) {
                        character_getCoords(i, kicker_pos);
                        kicker->unk54 = func_800F1DF4(kicker_pos, pos);
                        func_80800B4C_chstoneballcontrol(kicker, 0xC);
                        STONEBALLCONTROL_DATA(kicker)->unkC = (other_step * 0.75f) / time_getDelta();
                    }
                    kicker->unk58 = 1.5f;
                    kicker->unk64_20 = 1;
                }
            }
        }
    }
}

void func_808046C4_chstoneballcontrol(Actor *kicker)
{
    StoneballKickerMem *data;

    data = actor_getAdditionalMem(kicker, 0);
    kicker->unk64_31 = 1;
    kicker->scale = 0.5f;
    actor_enableCollision(kicker);
    switch (map_getCurrent()) {
        case 0xC6:
            data->unk14 = 0;
            break;
        case 0xC8:
            data->unk14 = 1;
            break;
        case 0xC9:
            data->unk14 = 2;
            break;
        case 0xBB:
            data->unk14 = 3;
            break;
        case 0x17F:
            data->unk14 = 4;
            if (kicker->unk6C_0 < _gcstatusDll_entrypoint_11()) {
                kicker->unk64_29 = 1;
                kicker->unk64_27 = kicker->unk6C_0;
            }
    }
    data->local_0 = func_800BD0DC(2);
    func_800BD268(data->local_0, kicker->unk6C_0);
    func_800BD28C(data->local_0, 2);
}

void func_808047E8_chstoneballcontrol(Actor *kicker)
{
    func_800BD09C(((StoneballKickerMem *) actor_getAdditionalMem(kicker, 0))->local_0);
}

Actor *func_80804810_chstoneballcontrol(Actor *kicker)
{
    Actor *ball;
    f32 dist;
    Actor *alt;
    f32 angle;
    f32 speed;

    ball = _subaddiefind_entrypoint_0(kicker->position, PROP_155_STONE_BALL_KICKBALL_1, -1, &dist);
    if (ball == NULL) {
        ball = _subaddiefind_entrypoint_0(kicker->position, PROP_29E_STONE_BALL_KICKBALL_2, -1, &dist);
        if (ball == NULL) {
            ball = _subaddiefind_entrypoint_0(kicker->position, PROP_1B8_STONE_BALL_KICKBALL_3, -1, &dist);
            if (ball == NULL) {
                return NULL;
            }
        }
    } else if ((ball->unk70_10 == 2 &&
                !ml_vec3f_within_horizontal_distance(kicker->position, 100.0f, ball->position)) ||
               ball->unk70_10 == 6 || ball->unk70_10 == 4 || ball->unk70_10 == 3) {
        switch (ball->unk70_10) {
            case 2:
                alt = _subaddiefind_entrypoint_0(kicker->position, PROP_155_STONE_BALL_KICKBALL_1, 2, &dist);
                break;
            case 3:
                alt = _subaddiefind_entrypoint_0(kicker->position, PROP_155_STONE_BALL_KICKBALL_1, 3, &dist);
                break;
            case 6:
                alt = _subaddiefind_entrypoint_0(kicker->position, PROP_155_STONE_BALL_KICKBALL_1, 6, &dist);
                break;
            case 4:
                alt = _subaddiefind_entrypoint_0(kicker->position, PROP_155_STONE_BALL_KICKBALL_1, 4, &dist);
        }
        if (alt && (alt->unk70_10 == 1 || alt->unk70_10 == 3)) {
            ball = alt;
        }
    }
    if (ball->unk70_10 == 2) {
        angle = ball->unk54 - func_80102D78(kicker, STONEBALLCONTROL2_DATA(ball)->unk0);
        speed = 0.0f;
        angle = ml_normalizeAngle_f(angle);
        if (angle < 90.0f) {
            angle = ball->unk54 + 65.0f;
            speed = ball->unk50 * 0.006666666828f;
        } else if (angle > 270.0f) {
            angle = ball->unk54 - 65.0f;
            speed = ball->unk50 * 0.006666666828f;
        } else if (ball->unk50 > 10.0f) {
            speed = ball->unk50 * 0.002857142827f;
        }
        if (speed < 25.0f) {
            speed = 25.0f;
        }
        if (speed < 30.0f) {
            kicker->unk54 = func_80102D78(kicker, STONEBALLCONTROL2_DATA(ball)->unk0);
            if (!func_80102CF4(kicker, 45.0f) && func_80102CF4(kicker, 90.0f) &&
                rand_f() < 0.8f) {
                func_80800B4C_chstoneballcontrol(kicker, 8);
            }
        }
        func_800EFCD8(STONEBALLCONTROL_DATA(kicker)->unk0, angle, speed);
        ml_vec3f_add(STONEBALLCONTROL_DATA(kicker)->unk0, ball->position);
    } else {
        ml_vec3f_copy(STONEBALLCONTROL_DATA(kicker)->unk0, ball->position);
    }
    return ball;
}

void func_80804B60_chstoneballcontrol(Actor *actor)
{
    Mass45StoneVector_80804B60_chstoneballcontrol unk_0 =
        *&D_80805428_chstoneballcontrol;
    Actor *unk_1;

    unk_1 = actorList_getFromMarker(actor->unk3C);
    if (actor->unk70_10 != 10) {
        actor->unk54 = func_80102D78(actor, STONEBALLCONTROL_DATA(actor)->unk0);
        if (!func_80102CF4(actor, 240.0f)) {
            func_80804DA0_chstoneballcontrol(actor);
        } else {
            func_80804D40_chstoneballcontrol(actor);
        }
        if (!func_80102CF4(actor, 16.0f)) {
            func_80102B2C(actor, 16.0f);
        } else if (!func_80102CF4(actor, 4.0f)) {
            func_80102B2C(actor, 4.0f);
        }
    } else {
        if (!func_80102CF4(actor, 32.0f)) {
            func_80102B2C(actor, 32.0f);
        } else if (!func_80102CF4(actor, 16.0f)) {
            func_80102B2C(actor, 16.0f);
        } else if (!func_80102CF4(actor, 4.0f)) {
            func_80102B2C(actor, 4.0f);
        }
    }
    if (_sukickball_entrypoint_12(unk_1, actor->unk6C_0) &&
        func_80800070_chstoneballcontrol(actor) < STONEBALLCONTROL_DATA(actor)->unkC) {
        STONEBALLCONTROL_DATA(actor)->unkC = func_80800070_chstoneballcontrol(actor);
    }
    func_800EFCD8(STONEBALLCONTROL_DATA(actor)->unk10, actor->rotation[1],
                  STONEBALLCONTROL_DATA(actor)->unkC * time_getDelta());
    ml_vec3f_sum(actor->position, actor->position, STONEBALLCONTROL_DATA(actor)->unk10);
    func_80804304_chstoneballcontrol(actor);
    actor->rotation[1] = ml_normalizeAngle_f(actor->rotation[1]);
}

void func_80804D40_chstoneballcontrol(Actor *actor)
{
    if (STONEBALLCONTROL_DATA(actor)->unkC < func_80800040_chstoneballcontrol(actor)) {
        STONEBALLCONTROL_DATA(actor)->unkC += func_808000C8_chstoneballcontrol(actor);
    } else {
        STONEBALLCONTROL_DATA(actor)->unkC = func_80800040_chstoneballcontrol(actor);
    }
}

void func_80804DA0_chstoneballcontrol(Actor *actor)
{
    if (func_8080009C_chstoneballcontrol(actor) < STONEBALLCONTROL_DATA(actor)->unkC) {
        STONEBALLCONTROL_DATA(actor)->unkC -= func_808000F4_chstoneballcontrol(actor);
    }
}

ActorData* chstoneballcontrol_entrypoint_5(void)
{
    return &D_80805434_chstoneballcontrol;
}
