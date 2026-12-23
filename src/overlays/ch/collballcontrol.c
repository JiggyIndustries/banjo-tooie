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
} CollballcontrolData;

#define COLLBALLCONTROL_DATA(a) ((CollballcontrolData *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
} CollballcontrolData2;

#define COLLBALLCONTROL2_DATA(a) ((CollballcontrolData2 *) (a)->actorData)

// The additional memory of actor 414 (the controller).
typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ u8 pad8[2];
    /* 0x0A */ u8 unkA[4];
    /* 0x0E */ u8 padE[2];
    /* 0x10 */ ActorMarker *unk10[4];
    /* 0x20 */ s32 unk20[4];
    /* 0x30 */ u8 unk30[4];
    /* 0x34 */ u8 unk34[4];
    /* 0x38 */ u8 pad38[1];
    /* 0x39 */ u8 unk39;
    /* 0x3A */ u8 unk3A;
    /* 0x3B */ u8 unk3B;
    /* 0x3C */ u8 unk3C;
    /* 0x3D */ u8 pad3D[3];
} CollballcontrolMem;
// The additional memory of actors 417, 418 and 419 (the balls).
typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8[3];
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ u8 unk20;
    /* 0x21 */ u8 pad21[3];
} CollballBallMem;
// The additional memory of actor 415 (a kicker).
typedef struct {
    /* 0x00 */ unkfunc_800BCE84 *unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8[3];
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 pad15[3];
} CollballKickerMem;
extern ActorMarker *_sukickball_entrypoint_8(Actor *, s32);
extern s32 _sukickball_entrypoint_6(Actor *, s32);
extern f32 _sukickball_entrypoint_15(s32);
typedef struct {
    s32 local_0[6];
} CollballCountRecord;
extern void _sukickball_entrypoint_11(Actor *, s32);
extern int _sukickball_entrypoint_13(f32 *, f32 *, f32);
extern int func_800CEB54(s32, f32);
extern f32 func_800EFBFC(f32 *, f32 *);
extern void _chcollballcontrol_entrypoint_1(ActorMarker *, s32, u32, s32);
extern s32 _sukickball_entrypoint_5(Actor *, f32 *);
extern void _sukickball_entrypoint_2(Actor *, f32, f32);
void func_80801108_chcollballcontrol(Actor *actor, s32 player);
void func_80801350_chcollballcontrol(Actor *actor, CollballCountRecord *counts);
void func_80801500_chcollballcontrol(Actor *actor, s32 action);
void func_808015D4_chcollballcontrol(Actor *actor, s32 player, s32 action);
void func_80801650_chcollballcontrol(Actor *actor);
void func_808021D4_chcollballcontrol(Actor *actor);
void func_80802264_chcollballcontrol(Actor *actor, s32 kind);
void func_80802324_chcollballcontrol(f32 *target);
void func_808028D0_chcollballcontrol(Actor *ball, Actor *other);
void func_80802964_chcollballcontrol(Actor *ball, s32 player_idx);
void func_808029D8_chcollballcontrol(Actor *ball, Actor *other);
void func_808030D0_chcollballcontrol(Actor *ball);
void func_8080324C_chcollballcontrol(Actor *actor, s32 new_state);
void func_80803EF4_chcollballcontrol(Actor *kicker, s32 slot);
void func_80804A48_chcollballcontrol(Actor *kicker);
void func_80804AA8_chcollballcontrol(Actor *ball);
void func_808020F4_chcollballcontrol(Actor *actor);
int func_8080237C_chcollballcontrol(Actor *actor);
void func_808023FC_chcollballcontrol(Actor *ball, s32 side);
void func_80802A50_chcollballcontrol(Actor *ball);
void func_80802CE0_chcollballcontrol(Actor *ball);
Actor *func_8080451C_chcollballcontrol(Actor *kicker);
void func_808011E8_chcollballcontrol(Actor *actor);
void func_808008FC_chcollballcontrol(Actor *actor);
void func_80802764_chcollballcontrol(Actor *ball);
void func_808022F0_chcollballcontrol(f32 *target);
void func_808020B0_chcollballcontrol(Actor *actor);
void func_80802AF8_chcollballcontrol(Actor *ball, s32 side);
void func_8080486C_chcollballcontrol(Actor *kicker);
void func_8080405C_chcollballcontrol(Actor *kicker);
void func_80803F70_chcollballcontrol(Actor *kicker);
void func_80803E18_chcollballcontrol(Actor *kicker);
extern void _sukickball_entrypoint_0(Actor *, GraphicsBuffers *);
extern void _sukickball_entrypoint_1(Actor *, GraphicsBuffers *);

void func_80801764_chcollballcontrol(Actor *actor, s32 new_state);
void func_80800000_chcollballcontrol(Actor *actor, s32 text_id, s32 flags);
f32 func_80800040_chcollballcontrol(Actor *actor);
f32 func_80800070_chcollballcontrol(Actor *actor);
f32 func_8080009C_chcollballcontrol(Actor *actor);
f32 func_808000C8_chcollballcontrol(Actor *actor);
s32 func_80800114_chcollballcontrol(s32 mode, s32 kind);
int func_80800138_chcollballcontrol(s32 mode);
void func_8080014C_chcollballcontrol(Actor *actor);
void func_808001B8_chcollballcontrol(Actor *controller, s32 kind);
s32 func_808002B8_chcollballcontrol(Actor *actor, s32 msg, s32 arg);
void func_808006FC_chcollballcontrol(Actor *actor);
void func_80800B5C_chcollballcontrol(Actor *ball);
void func_80800BF0_chcollballcontrol(Actor *actor, f32 *pos);
void func_80800CF8_chcollballcontrol(s32 player, s32 mode);
void func_80800D60_chcollballcontrol(Actor *actor, s32 show_intro, s32 mode);
void func_80800DD8_chcollballcontrol(Actor *actor);
void func_80801038_chcollballcontrol(Actor *actor);
void func_808010B8_chcollballcontrol(Actor *actor, s32 player);
int func_808010F8_chcollballcontrol(Actor *actor);
void func_80801578_chcollballcontrol(ActorMarker *info, s32 action);
void func_80801920_chcollballcontrol(Actor *actor);
void func_80801964_chcollballcontrol(Actor *actor);
void func_80801A20_chcollballcontrol(Actor *actor);
void chcollballcontrol_entrypoint_1(ActorMarker *handle, s32 msg, u32 value, s32 unk_3);
void func_808032CC_chcollballcontrol(Actor *kicker, f32 *other_pos);
s32 func_80803420_chcollballcontrol(Actor *actor, s32 msg, s32 data);
void func_80803484_chcollballcontrol(Actor *kicker);
s32 func_80803D54_chcollballcontrol(s32 current, s32 mode);
void func_80804420_chcollballcontrol(Actor *actor);
void func_808044F4_chcollballcontrol(Actor *actor);
f32 func_808000F4_chcollballcontrol(Actor *actor);
void func_80803208_chcollballcontrol(Actor *arg0);

s16 D_80804C50_chcollballcontrol[10] = {19, SFX_4B1_TWINKLY_POP, 10, 166, 22, 20000, 1, 500, 5000, 0};
s16 D_80804C64_chcollballcontrol[8] = {19, SFX_413_EXPLOSION_1, 24, 1, 500, 5000, 0, 0};
s16 D_80804C74_chcollballcontrol[8] = {19, SFX_4F4_SMASH, 22, 20000, 1, 500, 5000, 0};
s16 D_80804C84_chcollballcontrol[10] = {19, SFX_482_BANJO_LANDING_10, 10, 256, 22, 32000, 1, 500, 5000, 0};
s16 D_80804C98_chcollballcontrol[14] = {19, SFX_53C_KICKBALL_KICK, 10, 256, 22, 32000, 1, 0, 2, 1, 500, 5000, 0, 0};
f32 D_80804CB4_chcollballcontrol[5] = {1.5e+02f, 225.0f, 3e+02f, 0.0f, 4e+02f};
f32 D_80804CC8_chcollballcontrol[5][2] = {1.0f,  0.0f,    0.75f,   1.0f,    0.75f,
                                          0.75f, 0.3333f, 0.6666f, 0.3333f, 0.6666f};
s32 D_80804CF0_chcollballcontrol[5][6] = {0x3, 0x0, 0x0, 0x0, 0x0, 0x0, 0x4, 0x0, 0x1, 0x0,
                                          0x1, 0x0, 0x5, 0x1, 0x1, 0x0, 0x1, 0x1, 0x4, 0x0,
                                          0x0, 0x2, 0x0, 0x0, 0x5, 0x1, 0x0, 0x1, 0x0, 0x1};
s32 D_80804D68_chcollballcontrol[5] = {0x2D, 0x2D, 0x2D, 0x0, 0x3C};
s32 D_80804D7C_chcollballcontrol[5] = {0x4, 0x4, 0x4, 0x1, 0x4};
CollballCountRecord D_80804D90_chcollballcontrol = {0x0, 0x0, 0x0, 0x0, 0x0, 0x0};
ActorData D_80804DA8_chcollballcontrol = {MARKER_03F_COLL_BALL_CONTROL, PROP_19E_COLL_BALL_CONTROL, ASSET_637_MODEL_SHADOW_1, 1, NULL, func_808006FC_chcollballcontrol, func_80105834, func_8010A730,
    0, 0, 0.0f, 0, 0, {{8, 4}}, func_80801038_chcollballcontrol, NULL, 0x40, 0, func_80800DD8_chcollballcontrol,
    actor_new, {{-32768, 514}}, func_808002B8_chcollballcontrol, NULL};
u8 D_80804DF0_chcollballcontrol[4] = {255, 255, 255, 200};
u8 D_80804DF4_chcollballcontrol[20] = {255, 255, 255, 200, 0, 0, 0, 255, 0, 0, 0, 255, 0, 0, 0, 255, 0, 0, 0, 200};
s16 D_80804E08_chcollballcontrol[34] = {
    2576, 10, -50, 0, -50, 50, 50, 50, 44, -125, 75, -125, 125, 150, 125, 27, -250, -350, 39, -720,
    -720, 720, 720, 34, 256, 384, 128, 256, 42, 128, 256, 768, 1024, 0
};
s16 D_80804E4C_chcollballcontrol[36] = {
    29, ASSET_9E2_SPRITE_GOLD_SPARKLE, 27, -250, -250, 21, 102, 204, 34, 64, 76, 7, 7, 39, 0, 200, 0, 240, 22, 4096, 12, 15,
    44, 0, 100, 0, 0, 250, 0, 42, 128, 256, 768, 1024, 0, 0
};
s16 D_80804E94_chcollballcontrol[40] = {
    29, ASSET_678_MODEL_KICKBALL_3_PIECE, 21, 102, 204, 10, -5, 0, -5, 5, 0, 5, 44, -250, 100, -250, 300, 250, 300, 27, -150,
    -300, 34, 128, 128, 256, 768, 39, -720, -720, 720, 720, 22, 4096, 42, 128, 256, 768, 1024, 0
};
s16 D_80804EE4_chcollballcontrol[36] = {
    29, ASSET_9DC_SPRITE_SMOKE_2, 25, 1, 6, 8962, 10, -5, 25, -15, 5, 50, 15, 44, 0, 96, 0, 0, 216, 0, 34, 266, 768,
    512, 1280, 42, 0, 2, 1024, 1792, 21, 76, 179, 22, 4, 0
};
s32 D_80804F2C_chcollballcontrol[4] = {0, 2, 1, 3};

// Match controller: difficulty tables, ball spawning, round flow, scores, end-of-round warp.
void func_80800000_chcollballcontrol(Actor *actor, s32 text_id, s32 flags)
{
    _subaddiedialog_entrypoint_11(actor->unk0, text_id, flags | 0xE, actor->position, ZOOMBOX_SPRITE_33_FRIENDLY_STONY_KICKBALL);
}

f32 func_80800040_chcollballcontrol(Actor *actor)
{
    return D_80804CB4_chcollballcontrol[((CollballKickerMem *) actor_getAdditionalMem(actor, 0))->unk14];
}

f32 func_80800070_chcollballcontrol(Actor *actor)
{
    return func_80800040_chcollballcontrol(actor) * 0.75f;
}

f32 func_8080009C_chcollballcontrol(Actor *actor)
{
    return func_80800040_chcollballcontrol(actor) * 0.33f;
}

f32 func_808000C8_chcollballcontrol(Actor *actor)
{
    return func_80800040_chcollballcontrol(actor) * 0.05f;
}

f32 func_808000F4_chcollballcontrol(Actor *actor)
{
    return func_808000C8_chcollballcontrol(actor);
}

s32 func_80800114_chcollballcontrol(s32 mode, s32 kind)
{
    return D_80804CF0_chcollballcontrol[mode][kind];
}

int func_80800138_chcollballcontrol(s32 mode)
{
    return D_80804D68_chcollballcontrol[mode];
}

void func_8080014C_chcollballcontrol(Actor *actor)
{
    s32 i;
    CollballcontrolMem *data;

    data = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < data->unk3A; i++) {
        if (data->unk39 == 1) {
            data->unk20[i] = 0x32;
        } else {
            data->unk20[i] = 0;
        }
    }

}

// Spawns a ball of the given kind at a random arena position.
void func_808001B8_chcollballcontrol(Actor *controller, s32 kind)
{
    Actor *ball;

    switch (kind) {
        case 1:
        case 6:
            ball = spawn_child_actor(PROP_1A1_COLL_BALL_KICKBALL_1, &controller);
            break;
        case 5:
            ball = spawn_child_actor(PROP_1A1_COLL_BALL_KICKBALL_1, &controller);
            ball->unk64_19 = 1;
            break;
        case 3:
            ball = spawn_child_actor(PROP_1A3_COLL_BALL_KICKBALL_3, &controller);
            break;
        case 2:
            ball = spawn_child_actor(PROP_1A2_COLL_BALL_KICKBALL_2, &controller);
            break;
        case 4:
            ball = spawn_child_actor(PROP_1A2_COLL_BALL_KICKBALL_2, &controller);
            ball->unk64_19 = 1;
    }

    ball->position[0] = rand_fBounded(-470.0f, 470.0f);
    ball->position[2] = rand_fBounded(-470.0f, 470.0f);
    ball->unk3C = controller->unk0;
}

s32 func_808002B8_chcollballcontrol(Actor *actor, s32 msg, s32 arg)
{
    CollballcontrolMem *data;
    f32 prob;
    s32 unk_0;
    s32 unk_1;
    s16 *words;
    data = actor_getAdditionalMem(actor, 0);
    words = (s16 *) &arg;

    switch (msg) {
        case EVENT_0B_CAMERA_PATH_ENDED:
            actor->unk79_4 = 2;
            return 3;
        case EVENT_0E_CAMERA_UPDATE:
            switch (data->unk39) {
                case 0:
                    prob = 0.5f;
                    break;
                case 1:
                    prob = 0.5f;
                    break;
                case 2:
                    prob = 0.5f;
            }
            if (_capod_entrypoint_17(prob)) {
                _subaddiedialog_entrypoint_11(
                    actor->unk0, data->unk39 + 0x12C7, 6,
                    actorList_getFromMarker(data->unk10[data->unk39 + 1])->position, 0);
                actor->unk64_20 = 1;
            }
            return 3;
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            switch (words[0]) {
                case ASSET_12CC_DIALOG_KICKBALL_STONY_HFP_REPLAY_WIN:
                case ASSET_12CD_DIALOG_KICKBALL_STONY_HFP_REPLAY_LOSE:
                    if (minigameRecords_submit(1, data->unk39 + RECORD_91_COLOSSEUM_KICKBALL_QUARTERFINAL_SCORE, data->unk20[0] + 0x3E80) ==
                        1) {
                        func_80800000_chcollballcontrol(actor, ASSET_12D4_DIALOG_KICKBALL_STONY_HFP_NEW_BEST_SCORE, 0x200);
                        break;
                    }
                case ASSET_127F_DIALOG_KICKBALL_STONY_HFP_LOSE:
                case ASSET_1280_DIALOG_KICKBALL_STONY_HFP_LOSE_LAST:
                case ASSET_12D4_DIALOG_KICKBALL_STONY_HFP_NEW_BEST_SCORE:
                    func_80800000_chcollballcontrol(actor, ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN, 0x240);
                    break;
                case ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN:
                    if (game_isReplayMinigame()) {
                        if (words[1] == 1) {
                            _gcfrontend_entrypoint_11();
                        } else {
                            _gcfrontend_entrypoint_10();
                        }
                    } else if (words[1] == 1) {
                        _gcgoto_entrypoint_1(map_getCurrent(), 1);
                    } else {
                        _gcgoto_entrypoint_1(0x12D, 5);
                    }
                    break;
                case ASSET_127A_DIALOG_KICKBALL_STONY_HFP_MATCH_START:
                    func_800FDC28(0xF);
                    func_8080014C_chcollballcontrol(actor);
                    unk_1 = func_80800138_chcollballcontrol(data->unk39);
                    unk_0 = func_80800138_chcollballcontrol(data->unk39);
                    func_800CE8D8(0, unk_1, unk_0);
                    func_800CE88C(0, 1);
                    func_80801500_chcollballcontrol(actor, 0);
                    actor->unk70_10 = 4;
                    break;
                case ASSET_12D1_DIALOG_KICKBALL_STONY_HFP_MULTIPLAYER_WINNER:
                case ASSET_12D2_DIALOG_KICKBALL_STONY_HFP_MULTIPLAYER_DRAW:
                    _gcfrontend_entrypoint_10();
                    break;
                case ASSET_12C7_DIALOG_KICKBALL_OPPONENT_HFP_QUARTERFINAL_TAUNT:
                case ASSET_12C8_DIALOG_KICKBALL_OPPONENT_HFP_SEMIFINAL_TAUNT:
                case ASSET_12C9_DIALOG_KICKBALL_OPPONENT_HFP_FINAL_TAUNT:
                    actor->unk64_20 = 0;
            }
            break;
        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            switch (words[0]) {
                case ASSET_12D1_DIALOG_KICKBALL_STONY_HFP_MULTIPLAYER_WINNER:
                    return data->unk3B;
                case ASSET_12D4_DIALOG_KICKBALL_STONY_HFP_NEW_BEST_SCORE:
                    return minigameRecords_get(data->unk39 + RECORD_91_COLOSSEUM_KICKBALL_QUARTERFINAL_SCORE) - 0x3E80;
            }
            break;
        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_808001B8_chcollballcontrol(actor, arg);
            break;
        case EVENT_49_MAP_LOADED:
            switch (data->unk39) {
                case 0:
                case 1:
                case 2:
                    if (!game_isReplayMinigame()) {
                        if (!flag_getAndSetValue(data->unk39 + FLAG_41F_HFP_COLOSSEUM_KICKBALL_QUARTERFINAL_INTRO_CUTSCENE, 1)) {
                            _capod_entrypoint_13(actor->unk0, 0, 1, 0x2020);
                            actor->unk79_4 = 1;
                            break;
                        }
                    }
                    func_800A54F8(0);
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

void func_808006FC_chcollballcontrol(Actor *actor)
{
    CollballcontrolMem *data;
    f32 dt;
    s32 kind;

    data = actor_getAdditionalMem(actor, 0);
    dt = time_getDelta();
    data->unk0 -= dt;
    data->unk4 -= dt;

    switch (actor->unk70_10) {
        case 1:
            _sukickball_entrypoint_17(actor);
            if (!flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTRO_TEXT) && actor->unk79_4 != 1 && !actor->unk64_20) {
                if (actor->unk79_4 == 2) {
                    _capod_entrypoint_14();
                }
                kind = data->unk39;
                if (kind == 0 || kind == 1 || kind == 2) {
                    func_800A54F8(0);
                }
                func_80800000_chcollballcontrol(actor, ASSET_127A_DIALOG_KICKBALL_STONY_HFP_MATCH_START, 0);
                actor->unk70_10 = 3;
            }
            break;
        case 3:
            _sukickball_entrypoint_17(actor);
            return;
        case 6:
            _sukickball_entrypoint_19(actor, 1, data->unk3A);
            return;
        case 4:
            _sukickball_entrypoint_19(actor, 0, data->unk3A);
            func_808011E8_chcollballcontrol(actor);
            if (func_800CEB54(0, 6.0f)) {
                func_800FDC28(0x10);
                return;
            }
            if (func_800CEAD0(0)) {
                func_808008FC_chcollballcontrol(actor);
            }
            break;
        case 7:
            func_808011E8_chcollballcontrol(actor);
            return;
        case 8:
            _sukickball_entrypoint_19(actor, 1, data->unk3A);
            if (actor->unk58 > 0.0f) {
                actor->unk58 -= time_getDelta();
            } else {
                _gcgoto_entrypoint_1(0x12D, 5);
            }
    }
}

// Round end: scores the match and starts the result dialog.
void func_808008FC_chcollballcontrol(Actor *actor)
{
    CollballcontrolMem *state;
    s32 ranks[4];
    s32 score_result;
    s32 ties[4];
    s32 text_id;
    s32 i;

    state = actor_getAdditionalMem(actor, 0);
    actor->unk70_10 = 6;
    func_80801500_chcollballcontrol(actor, 1);
    func_800FDC28(0);
    score_result = _sumultiscore_entrypoint_2(state->unk20, ranks, ties, 1, state->unk3A);

    if (state->unk39 < 4) {
        if (actor->unk64_19) {
            switch (ranks[0]) {
                case 1:
                    if (ties[0] == 0) {
                        comusic_playTrack(0x16);
                        func_80800000_chcollballcontrol(actor, ASSET_12CC_DIALOG_KICKBALL_STONY_HFP_REPLAY_WIN, 0x200);
                        break;
                    }
                case 2:
                case 3:
                case 4:
                    func_80800000_chcollballcontrol(actor, ASSET_12CD_DIALOG_KICKBALL_STONY_HFP_REPLAY_LOSE, 0x200);
                    comusic_playTrack(0x17);
            }
        } else {
            switch (ranks[0]) {
                case 1:
                    if (ties[0] == 0) {
                        minigameRecords_submit(1, state->unk39 + RECORD_91_COLOSSEUM_KICKBALL_QUARTERFINAL_SCORE, state->unk20[0] + 16000);
                        flag_setValueTrue(FLAG3_A17_HFP_COLOSSEUM_KICKBALL_ROUND_WON);
                        comusic_playTrack(0x16);
                        func_80101FDC(actor, 8);
                        actor->unk58 = 2.5f;
                        break;
                    }
                case 2:
                case 3:
                    func_80800000_chcollballcontrol(actor, ASSET_127F_DIALOG_KICKBALL_STONY_HFP_LOSE, 0x200);
                    comusic_playTrack(0x17);
                    break;
                case 4:
                    func_80800000_chcollballcontrol(actor, ASSET_1280_DIALOG_KICKBALL_STONY_HFP_LOSE_LAST, 0x200);
                    comusic_playTrack(0x17);
            }
        }
    } else {
        func_800AA200(1);
        for (i = 0; i < state->unk3A; i++) {
            if (ranks[i] == 1)
                state->unk30[i] = 1;
            else
                state->unk30[i] = 0;
        }
        if (score_result != 0) {
            text_id = ASSET_12D1_DIALOG_KICKBALL_STONY_HFP_MULTIPLAYER_WINNER;
            state->unk3B = score_result;
        } else {
            text_id = ASSET_12D2_DIALOG_KICKBALL_STONY_HFP_MULTIPLAYER_DRAW;
        }
        comusic_playTrack(0x10);
        func_80800000_chcollballcontrol(actor, text_id, 0);
    }
}

void func_80800B5C_chcollballcontrol(Actor *ball)
{
    COLLBALLCONTROL_DATA(ball)->unkC = func_8080009C_chcollballcontrol(ball);
    COLLBALLCONTROL_DATA(ball)->unk1C = rand_fBounded(0.9f, 1.1f) * 45.0f;
    if (rand_f() < 0.5f) {
        COLLBALLCONTROL_DATA(ball)->unk1C = -COLLBALLCONTROL_DATA(ball)->unk1C;
    }
    func_8080324C_chcollballcontrol(ball, 9);
    ball->unk64_20 = 1;
}

void func_80800BF0_chcollballcontrol(Actor *actor, f32 *pos)
{
    CollballcontrolMem *data;
    Actor *ball;
    f32 player_pos[3];
    s32 i;

    data = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < data->unk3A; i++) {
        if (_sukickball_entrypoint_6(actor, i)) {
            character_getCoords(i, player_pos);

            if (ml_vec3f_within_horizontal_distance(player_pos, 200.0f, pos)) {
                func_800F7B9C(i, 0x38);
            }
        } else {
            ball = actorList_getFromMarker(_sukickball_entrypoint_8(actor, i));

            if (ml_vec3f_within_horizontal_distance(ball->position, 200.0f, pos)) {
                func_80800B5C_chcollballcontrol(ball);
            }
        }
    }
}

void func_80800CF8_chcollballcontrol(s32 player, s32 mode)
{
    switch (mode) {
        case 0:
            func_800F82D4(player, 0);
            break;

        case 1:
            func_800F82D4(player, 2);
            _baattach_entrypoint_6(character_getPlayerState(player), 3, 0, 0);
    }
}

void func_80800D60_chcollballcontrol(Actor *actor, s32 show_intro, s32 mode)
{
    if (show_intro || game_isReplayMinigame()) {
        actor->unk64_19 = 1;
        _chintrotext_entrypoint_1(ASSET_18B5_DIALOG_HFP_MAP_NAMES, mode + 0xe, 0, 0);
    } else {
        actor->unk64_19 = 0;
        _chintrotext_entrypoint_2(1);
    }
}

void func_80800DD8_chcollballcontrol(Actor *actor)
{
    CollballcontrolMem *data;
    CollballcontrolMem *base;
    s32 i;
    s32 j;
    Actor *ball;

    data = actor_getAdditionalMem(actor, 0);
    data->unk3C = 0;
    if (!activePlayer_includedInTransformMask(0x80)) {
        actor_mark_delete(actor);
        return;
    }
    flag_setValue(FLAG2_65A_KICKBALL_ACTIVE, 1);
    data->unk39 = _sukickball_entrypoint_3();
    data->unk3A = D_80804D7C_chcollballcontrol[data->unk39];
    switch (data->unk39) {
        case 0:
            func_80800D60_chcollballcontrol(actor, flag_getValue(FLAG_368_HFP_COLOSSEUM_KICKBALL_QUARTERFINAL_WON), data->unk39);
            break;
        case 1:
            func_80800D60_chcollballcontrol(actor, flag_getValue(FLAG_369_HFP_COLOSSEUM_KICKBALL_SEMIFINAL_WON), data->unk39);
            break;
        case 2:
            func_80800D60_chcollballcontrol(actor, collectable_isSpawned(JIGGY_44_HFP_COLOSSEUM_KICKBALL, TYPE_1_JIGGY), data->unk39);
            break;
        case 4:
            for (i = 0; i < 8; i++) {
                if (func_800F6438(i))
                    func_800F4CEC(i, 0);
            }
            data->unk3A = _gcstatusDll_entrypoint_11();
    }
    for (j = 0; j < data->unk3A; j++) {
        base = actor_getAdditionalMem(actor, 0);
        base->unk34[j] = 0;
        base->unk10[j] = NULL;
    }
    if (data->unk39 == 4)
        data->unkA[0] = 1;
    else
        data->unkA[0] = 2;
    data->unkA[1] = 1;
    data->unkA[2] = 1;
    data->unkA[3] = 1;
    for (j = 0; j < data->unk3A; j++) {
        switch (data->unkA[j]) {
            case 2:
                break;
            case 1:
                ball = spawn_child_actor(PROP_19F_COLL_BALL_YELLOW_STONY, &actor);
                data->unk10[j] = ball->unk0;
                ball->unk3C = actor->unk0;
        }
        func_80801108_chcollballcontrol(actor, j);
    }
    _sukickball_entrypoint_18(actor);
    data->unk3C = 1;
}

void func_80801038_chcollballcontrol(Actor *actor)
{
    CollballcontrolMem *data;
    s32 i;
    data = actor_getAdditionalMem(actor, 0);
    if (data->unk3C != 0) {
        flag_setValue(FLAG2_65A_KICKBALL_ACTIVE, 0);
        if (data->unk39 == 4) {
            for (i = 0; i < 8; i++) {
                if (func_800F6438(i)) {
                    func_800F4CC0(i);
                }
            }
        }
    }
}

void func_808010B8_chcollballcontrol(Actor *actor, s32 player)
{
    actor->unk6C_0 = player;
    if (player == 2) {
        actor->unk64_24 = 1;
    } else {
        actor->unk64_24 = 0;
    }
}

int func_808010F8_chcollballcontrol(Actor *actor)
{
    return actor->unk6C_0;
}

void func_80801108_chcollballcontrol(Actor *actor, s32 player)
{
    CollballcontrolMem *data;
    Actor *ball;
    f32 pos[3];

    data = (CollballcontrolMem *) actor_getAdditionalMem(actor, 0);
    switch (data->unkA[player]) {
        case 1:
            ball = actorList_getFromMarker(data->unk10[player]);
            _sukickball_entrypoint_16(player, ball->position);
            ball->rotation[1] = _sukickball_entrypoint_15(player);
            ball->unk54 = ball->rotation[1];
            func_808010B8_chcollballcontrol(ball, player);
            break;
        case 2:
            func_800F82D4(player, 2);
            pos[0] = 0.0f;
            pos[1] = _sukickball_entrypoint_15(player);
            pos[2] = 0.0f;
            character_setRotation(player, pos);
            _sukickball_entrypoint_16(player, pos);
            func_800F8294(player, pos);
    }
}

void func_808011E8_chcollballcontrol(Actor *actor)
{
    s32 spawn_kind;
    CollballCountRecord counts;
    CollballcontrolMem *data;

    data = actor_getAdditionalMem(actor, 0);
    counts = D_80804D90_chcollballcontrol;
    spawn_kind = -1;
    func_80801350_chcollballcontrol(actor, &counts);
    if (counts.local_0[1] < func_80800114_chcollballcontrol(data->unk39, 1))
        spawn_kind = 1;
    else if (counts.local_0[2] < func_80800114_chcollballcontrol(data->unk39, 2))
        spawn_kind = 2;
    else if (counts.local_0[3] < func_80800114_chcollballcontrol(data->unk39, 3))
        spawn_kind = 3;
    else if (counts.local_0[4] < func_80800114_chcollballcontrol(data->unk39, 4))
        spawn_kind = 4;
    else if (counts.local_0[5] < func_80800114_chcollballcontrol(data->unk39, 5))
        spawn_kind = 5;
    if (spawn_kind >= 0) {
        actor_queueSpawnCall(actor, spawn_kind);
        return;
    }
    if (counts.local_0[0] < func_80800114_chcollballcontrol(data->unk39, 0)) {
        func_80801650_chcollballcontrol(actor);
    }
}

void func_80801350_chcollballcontrol(Actor *actor, CollballCountRecord *counts)
{
    s32 i;
    Cube **cell;
    ActorMarker_2 *entry;
    ActorMarker_2 *end;

    for (i = 0; i < 6; i++) {
        counts->local_0[i] = 0;
    }
    cell = func_800BE444(actor->position);
    for (; *cell; cell++) {
        entry = func_800E9E88(*cell);
        end = func_800E9EB4(*cell);
        for (; entry < end; entry++) {
            if (entry->unkA_0) {
                switch (entry->unk0->unk24_22) {
                    case MARKER_044_COLL_BALL_KICKBALL_1:
                        if (actorList_getFromMarker(entry->unk0)->unk64_19) {
                            counts->local_0[5]++;
                        } else {
                            counts->local_0[1]++;
                        }
                        break;
                    case MARKER_043_COLL_BALL_KICKBALL_2:
                        if (actorList_getFromMarker(entry->unk0)->unk64_19) {
                            counts->local_0[4]++;
                        } else {
                            counts->local_0[2]++;
                        }
                        break;
                    case MARKER_042_COLL_BALL_KICKBALL_3:
                        counts->local_0[3]++;
                }
            }
        }
    }
    counts->local_0[0] = counts->local_0[1] + counts->local_0[2] + counts->local_0[3] + counts->local_0[4] + counts->local_0[5];
}

void func_80801500_chcollballcontrol(Actor *actor, s32 action)
{
    CollballcontrolMem *data;
    s32 i;

    data = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < (s32) data->unk3A; i++) {
        func_808015D4_chcollballcontrol(actor, i, action);
    }
}

void func_80801578_chcollballcontrol(ActorMarker *info, s32 action)
{
    Actor *ball;
    ball = actorList_getFromMarker(info);
    switch (action) {
        case 0:
            func_8080324C_chcollballcontrol(ball, 2);
            break;

        case 1:
            func_8080324C_chcollballcontrol(ball, 0xB);
    }
}

void func_808015D4_chcollballcontrol(Actor *actor, s32 player, s32 action)
{
    CollballcontrolMem *data;

    data = actor_getAdditionalMem(actor, 0);
    switch (data->unkA[player]) {
        case 0:
            break;
        case 2:
            func_80800CF8_chcollballcontrol(player, action);
            break;
        case 1:
            func_80801578_chcollballcontrol(data->unk10[player], action);
    }
}

void func_80801650_chcollballcontrol(Actor *actor)
{
    CollballcontrolMem *data;
    f32 roll;
    s32 kind;

    data = actor_getAdditionalMem(actor, 0);
    roll = rand_f();
    if (map_getCurrent() == MAP_12D_HFP_COLOSSEUM_KICKBALL_LOBBY && actor->unk70_10 == 1) {
        return;
    }
    if (roll < D_80804CC8_chcollballcontrol[data->unk39][0] && data->unk39 != 1) {
        kind = rand_percentChance(0.5f) || !data->unk39 ? 1 : 5;
    } else if (roll < D_80804CC8_chcollballcontrol[data->unk39][1]) {
        kind = rand_percentChance(0.5f) ? 2 : 4;
    } else {
        kind = 3;
    }
    actor_queueSpawnCall(actor, kind);
}

ActorData* chcollballcontrol_entrypoint_0(void)
{
    return &D_80804DA8_chcollballcontrol;
}
// Kickball actor: rises in, is carried and kicked, bursts in goal particles.
void func_80801764_chcollballcontrol(Actor *actor, s32 new_state)
{
    CollballBallMem *data;
    data = actor_getAdditionalMem(actor, 0);
    if (actor->unk70_10 == 2 && new_state != actor->unk70_10) {
        if (actor->unk3C) {
            if (_sukickball_entrypoint_6(actorList_getFromMarker(actor->unk3C), data->unk20))
                func_800F4F98(data->unk20, actor->unk0);
            _sukickball_entrypoint_11(actorList_getFromMarker(actor->unk3C), data->unk20);
        }
    }
    if (actor->unk70_10 == 3 && new_state == 2 && actor->unk0->unk24_22 == MARKER_042_COLL_BALL_KICKBALL_3) {
        data->unk14 = 20.0f;
        data->unk18 = 2.0f;
        _subaddiefade_entrypoint_3(actor);
        func_808021D4_chcollballcontrol(actor);
        new_state = 4;
    }
    func_80101FDC(actor, new_state);
    if (actor->unk70_10 == 6) {
        func_808021D4_chcollballcontrol(actor);
        _subaddiefade_entrypoint_3(actor);
        func_800B4470(actor->position, 0, D_80804DF0_chcollballcontrol, 1, 0.75f, 0.0f, 125, 250,
                      0);
        switch (actor->unk0->unk24_22) {
            case MARKER_044_COLL_BALL_KICKBALL_1:
                func_80802264_chcollballcontrol(actor, 1);
                break;
            case MARKER_043_COLL_BALL_KICKBALL_2:
                func_80802264_chcollballcontrol(actor, 2);
                break;
        }
    }
}

void func_80801920_chcollballcontrol(Actor *actor)
{
    CollballBallMem *data;
    // Matching: `0 * 0` and `.0f` are needed for the match.
    data = actor_getAdditionalMem(actor, 0 * 0);
    data->unk20 = 0x7F;
    data->unk4 = 0.0f;
    data->unk0 = .0f;
    COLLBALLCONTROL2_DATA(actor)->unkC = 0.0f;
}

void func_80801964_chcollballcontrol(Actor *actor)
{
    CollballBallMem *data;

    data = actor_getAdditionalMem(actor, 0);
    actor->unk74_17 = 0;
    actor_enableCollision(actor);
    actor->scale = 1.5f;
    actor->rotation[0] = rand_fBounded(0.0f, 45.0f);
    actor->rotation[2] = rand_fBounded(0.0f, 45.0f);
    func_80801920_chcollballcontrol(actor);
    if (actor->unk64_19) {
        data->unk14 = 20.0f;
        data->unk18 = 8.0f;
    }
    actor->alpha = 0;
    actor->position[1] = -75.0f;
}

void func_80801A20_chcollballcontrol(Actor *actor)
{
    CollballBallMem *data;
    Actor *controller;
    f32 player_pos[3];
    f32 prev_pos[3];
    f32 unk_0[3];
    Actor *carrier;
    Actor *holder;
    f32 tilt_x;
    f32 tilt_z;

    data = actor_getAdditionalMem(actor, 0);
    controller = actorList_getFromMarker(actor->unk3C);
    switch (actor->unk70_10) {
        case 5:
            if (actor->position[1] < 25.0f)
                actor->position[1] += 5.0f;
            if ((f32) (u32) actor->alpha < 240.0f) {
                actor->alpha = (u32) ((f32) (u32) actor->alpha + 15.0f);
            } else if (actor->position[1] >= 25.0f) {
                actor->unk70_10 = 1;
                actor->alpha = 0xFF;
            }
            break;
        case 1:
            func_80802CE0_chcollballcontrol(actor);
            func_80802764_chcollballcontrol(actor);
            func_808020B0_chcollballcontrol(actor);
            break;
        case 2:
            ml_vec3f_copy(prev_pos, actor->position);
            func_80802764_chcollballcontrol(actor);
            if (_sukickball_entrypoint_6(controller, data->unk20)) {
                character_getCoords(data->unk20, player_pos);
                actor->unk54 = character_getYaw(data->unk20);
                actor->position[1] = 0.0f;
                func_800EFCD8(actor->position, actor->unk54, 60.0f);
                ml_vec3f_add(actor->position, player_pos);
                character_get_velocity_vec3f(data->unk20, unk_0);
                actor->unk50 = unk_0[0] * unk_0[0] + unk_0[2] * unk_0[2];
                ml_vec3f_copy(COLLBALLCONTROL2_DATA(actor)->unk0, player_pos);
            } else {
                carrier = actorList_getFromMarker(_sukickball_entrypoint_8(controller, data->unk20));
                actor->position[1] = 0.0f;
                func_800EFCD8(actor->position, carrier->rotation[1], 60.0f);
                ml_vec3f_add(actor->position, carrier->position);
                actor->unk54 = carrier->rotation[1];
                actor->unk50 = COLLBALLCONTROL_DATA(carrier)->unkC * COLLBALLCONTROL_DATA(carrier)->unkC;
                ml_vec3f_copy(COLLBALLCONTROL2_DATA(actor)->unk0, carrier->position);
            }
            if (func_800EFBFC(prev_pos, actor->position) > 25.0f) {
                if (rand_f() < 0.1f) {
                    func_800B4470(prev_pos, 0, D_80804DF4_chcollballcontrol, 1, 0.75f, 0.0f, 75, 150, 0);
                }
            }
            timer_reachedZero(&data->unk0);
            func_80802CE0_chcollballcontrol(actor);
            if (_sukickball_entrypoint_7(controller, data->unk20)) {
                holder = actorList_getFromMarker(_sukickball_entrypoint_8(controller, data->unk20));

                if (holder->unk64_20 == 1) {
                    func_808030D0_chcollballcontrol(actor);
                    holder->unk58 = 0.0f;
                    holder->unk64_20 = 0;
                }
            }
            func_808020B0_chcollballcontrol(actor);
            break;
        case 3:
            func_80802764_chcollballcontrol(actor);
            ml_translateAngleDist(actor->position, actor->rotation[1],
                                  COLLBALLCONTROL2_DATA(actor)->unkC * time_getDelta());
            COLLBALLCONTROL2_DATA(actor)->unkC -= 6.0f;
            if (actor->unk0->unk24_22 == MARKER_042_COLL_BALL_KICKBALL_3) {
                if (COLLBALLCONTROL2_DATA(actor)->unkC < 600.0f) {
                    data->unk14 += data->unk18;
                    data->unk18 += 0.5f;
                }
            }
            if (COLLBALLCONTROL2_DATA(actor)->unkC <= 0.0f) {
                func_80801764_chcollballcontrol(actor, 1);
                func_808021D4_chcollballcontrol(actor);
            }
            func_80802CE0_chcollballcontrol(actor);
            if (rand_f() < 0.15f && COLLBALLCONTROL2_DATA(actor)->unkC > 120.0f) {
                func_800B4470(actor->position, 0, D_80804DF4_chcollballcontrol, 1, 0.75f, 0.0f, 50, 100, 0);
            }
            func_808020B0_chcollballcontrol(actor);
            break;
        case 4:
            func_80802764_chcollballcontrol(actor);
            func_808020F4_chcollballcontrol(actor);
            break;
        case 6:
            COLLBALLCONTROL2_DATA(actor)->unkC -= 15.0f;
            func_808020F4_chcollballcontrol(actor);
    }
    if (COLLBALLCONTROL2_DATA(actor)->unkC > 30.0f) {
        tilt_x = ml_cosf_deg(actor->rotation[1]);
        tilt_z = ml_cachedSinf();
        actor->rotation[0] += ((tilt_x * COLLBALLCONTROL2_DATA(actor)->unkC) +
                               (tilt_x * COLLBALLCONTROL2_DATA(actor)->unkC)) /
                              30.0f;
        actor->rotation[2] -= ((tilt_z * COLLBALLCONTROL2_DATA(actor)->unkC) +
                               (tilt_z * COLLBALLCONTROL2_DATA(actor)->unkC)) /
                              30.0f;
    }
    if (actor->unk0->unk24_22 == MARKER_042_COLL_BALL_KICKBALL_3) {
        if (actor->unk70_10 != 4 && actor->unk70_10 != 6 && actor->unk7C_12) {
            if (rand_f() < 0.1f)
                func_808022F0_chcollballcontrol(data->unk8);
        }
    }
    if (actor->unk64_19)
        data->unk14 += data->unk18;
    if (data->unk1C > 0.0f)
        data->unk1C -= time_getDelta();
}

void func_808020B0_chcollballcontrol(Actor *actor)
{
    s32 edge;

    edge = func_8080237C_chcollballcontrol(actor);
    actor->position[1] = 30.0f;
    if (edge != -1) {
        func_808023FC_chcollballcontrol(actor, edge);
    }
}

void func_808020F4_chcollballcontrol(Actor *actor)
{
    f32 alpha_f;
    u8 alpha;
    alpha = actor->alpha;
    actor->position[1] = actor->position[1] - 5.0f;
    // Matching: no-op `+= 0` is needed for the match.
    alpha += 0;
    alpha_f = (f32) alpha;

    actor->alpha = (u8) (u32) (alpha_f * 0.7f);
    actor->scale = actor->scale * 0.95f;
}

void func_808021D4_chcollballcontrol(Actor *actor)
{
    Actor *controller;

    controller = actorList_getFromMarker(actor->unk3C);
    if (actor->unk0->unk24_22 == MARKER_042_COLL_BALL_KICKBALL_3) {
        func_80802324_chcollballcontrol(actor->position);
        func_80802A50_chcollballcontrol(actor);
        _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80804C64_chcollballcontrol);
        _subaddiefade_entrypoint_3(actor);
        func_80801764_chcollballcontrol(actor, 4);
        func_80800BF0_chcollballcontrol(controller, actor->position);
    }
}

void func_80802264_chcollballcontrol(Actor *actor, s32 kind)
{
    Emitter *emitter;

    emitter = func_800BABB8(0, actor->position, NULL, 1.0f, D_80804E08_chcollballcontrol);
    func_800BA670(emitter, kind == 1 ? ASSET_679_MODEL_KICKBALL_PIECE : ASSET_67A_MODEL_KICKBALL_2_PIECE);
    func_800BA22C(emitter, 10);
    _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80804C74_chcollballcontrol);
}

void func_808022F0_chcollballcontrol(f32 *target)
{
    func_800BBCB8(target, 0, 1.0f, 2, D_80804E4C_chcollballcontrol);
}

void func_80802324_chcollballcontrol(f32 *target)
{
    func_800BBCB8(target, 0, 1.0f, 10, D_80804E94_chcollballcontrol);
    func_800BBCB8(target, 0, 1.0f, 5, D_80804EE4_chcollballcontrol);
}

// Returns which arena edge the position is past (0..3), or -1 if inside.
int func_8080237C_chcollballcontrol(Actor *actor)
{
    if (actor->position[0] < -675.0f) {
        return 2;
    }
    if (actor->position[0] > 675.0f) {
        return 0;
    }
    if (actor->position[2] < -675.0f) {
        return 3;
    }
    if (actor->position[2] > 675.0f) {
        return 1;
    }
    return -1;
}

void func_808023FC_chcollballcontrol(Actor *ball, s32 side)
{
    switch (side) {
        case 0:
            if (-183.0f < ball->position[2] && ball->position[2] < 183.0f) {
                if (ball->unk70_10 != 4 && 720.0f < ball->position[0]) {
                    func_80802AF8_chcollballcontrol(ball, 0);
                }

                if (801.0f < ball->position[0]) {
                    ball->position[0] = 846.0f;
                    COLLBALLCONTROL2_DATA(ball)->unkC = 0.0f;
                }
            } else {
                ball->position[0] = 720.0f;
                COLLBALLCONTROL2_DATA(ball)->unkC = 0.0f;
                func_80801764_chcollballcontrol(ball, 6);
            }
            break;
        case 1:
            if (ball->position[0] < 183.0f && -183.0f < ball->position[0]) {
                if (ball->unk70_10 != 4 && 720.0f < ball->position[2]) {
                    func_80802AF8_chcollballcontrol(ball, 1);
                }

                if (801.0f < ball->position[2]) {
                    ball->position[2] = 846.0f;
                    COLLBALLCONTROL2_DATA(ball)->unkC = 0.0f;
                }
            } else {
                ball->position[2] = 720.0f;
                COLLBALLCONTROL2_DATA(ball)->unkC = 0.0f;
                func_80801764_chcollballcontrol(ball, 6);
            }
            break;
        case 2:
            if (ball->position[2] < 183.0f && -183.0f < ball->position[2]) {
                if (ball->unk70_10 != 4 && ball->position[0] < -720.0f) {
                    func_80802AF8_chcollballcontrol(ball, 2);
                }

                if (ball->position[0] < -801.0f) {
                    ball->position[0] = -846.0f;
                    COLLBALLCONTROL2_DATA(ball)->unkC = 0.0f;
                }
            } else {
                ball->position[0] = -720.0f;
                COLLBALLCONTROL2_DATA(ball)->unkC = 0.0f;
                func_80801764_chcollballcontrol(ball, 6);
            }
            break;
        case 3:
            if (-183.0f < ball->position[0] && ball->position[0] < 183.0f) {
                if (ball->unk70_10 != 4 && ball->position[2] < -720.0f) {
                    func_80802AF8_chcollballcontrol(ball, 3);
                }

                if (ball->position[2] < -801.0f) {
                    ball->position[2] = -846.0f;
                    COLLBALLCONTROL2_DATA(ball)->unkC = 0.0f;
                }
            } else {
                ball->position[2] = -720.0f;
                COLLBALLCONTROL2_DATA(ball)->unkC = 0.0f;
                func_80801764_chcollballcontrol(ball, 6);
            }
    }
}

void func_80802764_chcollballcontrol(Actor *ball)
{
    Cube **cell;
    ActorMarker_2 *entry;
    ActorMarker_2 *entry_end;
    ActorMarker *other_info;

    cell = func_800BE3F8(ball->position);
    while (*cell) {
        entry = func_800E9E88(*cell);
        entry_end = func_800E9EB4(*cell);
        while (entry < entry_end) {
            if (entry->unkA_0) {
                other_info = entry->unk0;
                if (other_info != ball->unk0) {
                    if (MARKER_044_COLL_BALL_KICKBALL_1 == other_info->unk24_22 ||
                        MARKER_042_COLL_BALL_KICKBALL_3 == other_info->unk24_22 ||
                        MARKER_043_COLL_BALL_KICKBALL_2 == other_info->unk24_22) {
                        func_808028D0_chcollballcontrol(ball, actorList_getFromMarker(other_info));
                    }
                    if (other_info->unk24_22 == 0) {
                        func_80802964_chcollballcontrol(
                            ball, other_info->unk18_5);
                    }
                    if (MARKER_040_COLL_BALL_YELLOW_STONY == other_info->unk24_22) {
                        func_808029D8_chcollballcontrol(ball, actorList_getFromMarker(other_info));
                    }
                }
            }

            entry++;
        }
        cell++;
    }
}

void func_808028D0_chcollballcontrol(Actor *ball, Actor *other)
{
    CollballBallMem *state;

    state = actor_getAdditionalMem(ball, 0);
    if (_sukickball_entrypoint_13(ball->position, other->position, 60.0f)) {
        if (state->unk1C <= 0.0f) {
            _subaddieaudioquick_entrypoint_2(ball, ball->position,
                                             D_80804C84_chcollballcontrol);
            state->unk1C = 0.75f;
        }
    }
}

void func_80802964_chcollballcontrol(Actor *ball, s32 player_idx)
{
    Actor *controller;
    f32 player_pos[3];

    controller = actorList_getFromMarker(ball->unk3C);
    if ((ball->unk70_10 != 2) &&
        (_sukickball_entrypoint_12(controller, player_idx) != 0)) {
        character_getCoords(player_idx, player_pos);
        _sukickball_entrypoint_13(player_pos, ball->position, 62.999996185302734f);
    }
}

void func_808029D8_chcollballcontrol(Actor *ball, Actor *other)
{
    Actor *controller;

    controller = actorList_getFromMarker(ball->unk3C);
    if (ball->unk70_10 != 2) {
        if (_sukickball_entrypoint_12(controller, func_808010F8_chcollballcontrol(other)) != 0) {
            _sukickball_entrypoint_13(other->position, ball->position, 62.999996185302734f);
        }
    }
}

// Releases the player slot this ball was targeting.
void func_80802A50_chcollballcontrol(Actor *ball)
{
    CollballBallMem *state;
    Actor *controller;

    state = actor_getAdditionalMem(ball, 0);
    controller = actorList_getFromMarker(ball->unk3C);
    if (state->unk20 != 0x7F) {
        if (_sukickball_entrypoint_6(controller, state->unk20)) {
            func_800F4F98(state->unk20, ball->unk0);
            _sukickball_entrypoint_11(controller, state->unk20);
        } else {
            _sukickball_entrypoint_11(controller, state->unk20);
        }
        state->unk20 = 0x7F;
        state->unk0 = 10000000.0f;
    }
}

void func_80802AF8_chcollballcontrol(Actor *ball, s32 side)
{
    Actor *controller;
    controller = actorList_getFromMarker(ball->unk3C);
    func_80802A50_chcollballcontrol(ball);
    switch (ball->unk0->unk24_22) {
        case MARKER_044_COLL_BALL_KICKBALL_1:
            if (ball->unk64_19)
                _sukickball_entrypoint_9(controller, D_80804F2C_chcollballcontrol[side], 5);
            else
                _sukickball_entrypoint_9(controller, D_80804F2C_chcollballcontrol[side], 1);
            break;
        case MARKER_042_COLL_BALL_KICKBALL_3:
            _sukickball_entrypoint_9(controller, D_80804F2C_chcollballcontrol[side], 3);
            break;
        case MARKER_043_COLL_BALL_KICKBALL_2:
            if (ball->unk64_19)
                _sukickball_entrypoint_9(controller, D_80804F2C_chcollballcontrol[side], 4);
            else
                _sukickball_entrypoint_9(controller, D_80804F2C_chcollballcontrol[side], 2);
    }
    ball->unk70_10 = 4;
    _subaddiefade_entrypoint_3(ball);
}

void chcollballcontrol_entrypoint_1(ActorMarker *handle, s32 msg, u32 value, s32 unk_3)
{
    Actor *ball;
    CollballBallMem *state;

    ball = actorList_getFromMarker(handle);
    state = actor_getAdditionalMem(ball, 0);
    switch (msg) {
        case 3:
            func_80801764_chcollballcontrol(ball, 1);
            break;
        case 1:
            state->unk4 = time_getDelta() * value;
            func_808030D0_chcollballcontrol(ball);
    }
}

void func_80802CE0_chcollballcontrol(Actor *ball)
{
    CollballBallMem *state = actor_getAdditionalMem(ball, 0);
    f32 distances[4] = {1e+07f, 1e+07f, 1e+07f, 1e+07f};
    Actor *controller;
    CollballcontrolMem *players;
    s32 i;
    s32 best;
    f32 best_dist;

    controller = actorList_getFromMarker(ball->unk3C);
    players = actor_getAdditionalMem(controller, 0);
    if ((controller->unk70_10 == 4 || controller->unk70_10 == 7) &&
        (state->unk0 == 0.0f || ball->unk70_10 == 1)) {
        best = 0x7F;
        best_dist = 10000000.0f;
        for (i = 0; i < players->unk3A; i++) {
            if ((ball->unk70_10 != 2 || i != state->unk20) &&
                !_sukickball_entrypoint_12(controller, i)) {
                f32 player_pos[3] = {0.0f, 0.0f, 0.0f};

                if (_sukickball_entrypoint_6(controller, i)) {
                    if (character_isStable(i) && character_getTransform(i) == TRANSFORM_8_STONY) {
                        character_getCoords(i, player_pos);
                        if (position_isWithinRangeOf(ball->position, 65.0f, player_pos)) {
                            distances[i] =
                                ml_vec3f_distance_sq(ball->position, player_pos);
                        }
                    }
                } else {
                    ml_vec3f_copy(
                        player_pos,
                        actorList_getFromMarker(_sukickball_entrypoint_8(controller, i))->position);
                    if (position_isWithinRangeOf(ball->position, 65.0f, player_pos)) {
                        distances[i] =
                            ml_vec3f_distance_sq(ball->position, player_pos);
                    }
                }
            }
        }
        for (i = 0; i < players->unk3A; i++) {
            if (ball->unk70_10 != 2 || i != state->unk20) {
                if (distances[i] < best_dist) {
                    best_dist = distances[i];
                    best = i;
                }
            }
        }
        if (best != 0x7F) {
            if (state->unk20 != 0x7F) {
                if (_sukickball_entrypoint_7(controller, state->unk20)) {
                    _sukickball_entrypoint_11(controller, state->unk20);
                } else {
                    func_800F4F98(state->unk20, ball->unk0);
                    _sukickball_entrypoint_11(controller, state->unk20);
                }
            }

            state->unk20 = best;
            state->unk0 = 1.5f;

            if (_sukickball_entrypoint_6(controller, state->unk20)) {
                func_800F4950(state->unk20, ball->unk0, _chcollballcontrol_entrypoint_1);
            } else {
                Actor *target = actorList_getFromMarker(_sukickball_entrypoint_8(controller, state->unk20));

                target->unk64_20 = 0;
            }
            switch (ball->unk0->unk24_22) {
                case MARKER_044_COLL_BALL_KICKBALL_1:
                    _sukickball_entrypoint_10(controller, state->unk20, 1);
                    break;
                case MARKER_042_COLL_BALL_KICKBALL_3:
                    _sukickball_entrypoint_10(controller, state->unk20, 3);
                    break;
                case MARKER_043_COLL_BALL_KICKBALL_2:
                    _sukickball_entrypoint_10(controller, state->unk20, 2);
                default:
                    break;
            }
            func_80801764_chcollballcontrol(ball, 2);
            COLLBALLCONTROL2_DATA(ball)->unkC = 0.0f;
        }
    }
}

ActorData D_80804F58_chcollballcontrol = {MARKER_044_COLL_BALL_KICKBALL_1, PROP_1A1_COLL_BALL_KICKBALL_1, ASSET_670_MODEL_KICKBALL_1, 5, NULL, func_80801A20_chcollballcontrol, func_80105834, _sukickball_entrypoint_0,
    0, 0, 0.0f, 0, 0, {{0, 4}}, func_80803208_chcollballcontrol, NULL, 0x24, 0, func_80801964_chcollballcontrol,
    actor_new, {{-32768, 2}}, NULL, NULL};
ActorData D_80804FA0_chcollballcontrol = {MARKER_042_COLL_BALL_KICKBALL_3, PROP_1A3_COLL_BALL_KICKBALL_3, ASSET_677_MODEL_KICKBALL_3, 5, NULL, func_80801A20_chcollballcontrol, func_80105834, _sukickball_entrypoint_0,
    0, 0, 0.0f, 0, 0, {{0, 6}}, func_80803208_chcollballcontrol, NULL, 0x24, 0, func_80801964_chcollballcontrol,
    actor_new, {{-32768, 2}}, NULL, NULL};
ActorData D_80804FE8_chcollballcontrol = {MARKER_043_COLL_BALL_KICKBALL_2, PROP_1A2_COLL_BALL_KICKBALL_2, ASSET_672_MODEL_KICKBALL_2, 5, NULL, func_80801A20_chcollballcontrol, func_80105834, _sukickball_entrypoint_0,
    0, 0, 0.0f, 0, 0, {{0, 4}}, func_80803208_chcollballcontrol, NULL, 0x24, 0, func_80801964_chcollballcontrol,
    actor_new, {{-32768, 2}}, NULL, NULL};
ActorAnimation D_80805030_chcollballcontrol[13] = {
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
Vec3f D_80805098_chcollballcontrol = {0.0f, 0.0f, 0.0f};
Vec3f D_808050A4_chcollballcontrol = {0.0f, 0.0f, 0.0f};
u8 D_808050B0_chcollballcontrol[4] = {255, 255, 255, 200};
Vec3f D_808050B4_chcollballcontrol = {{0.0f, 0.0f, 0.0f}};

void func_808030D0_chcollballcontrol(Actor *ball)
{
    f32 kick_speed;
    Actor *controller;
    Actor *carrier;
    CollballBallMem *state;

    state = actor_getAdditionalMem(ball, 0);
    controller = actorList_getFromMarker(ball->unk3C);
    if (_sukickball_entrypoint_6(controller, state->unk20)) {
        ball->rotation[1] = character_getYaw(state->unk20);
        kick_speed = ml_map_f(state->unk4, 0.0f, 1.0f, 450.0f, 900.0f);
        COLLBALLCONTROL2_DATA(ball)->unkC = kick_speed;
        func_800F4F98(state->unk20, ball->unk0);
        _sukickball_entrypoint_11(controller, state->unk20);
    } else {
        carrier = actorList_getFromMarker(_sukickball_entrypoint_8(controller, state->unk20));
        ball->rotation[1] = carrier->rotation[1];
        kick_speed = ml_map_f(carrier->unk58, 8.0f, 16.0f, 450.0f, 900.0f);
        COLLBALLCONTROL2_DATA(ball)->unkC = kick_speed;
        carrier->unk58 = 0.0f;
        _sukickball_entrypoint_11(controller, state->unk20);
    }
    ball->unk70_10 = 3;
    state->unk20 = 0x7F;
    state->unk0 = 0.0f;
    _subaddieaudioquick_entrypoint_2(ball, ball->position, D_80804C98_chcollballcontrol);
}

void func_80803208_chcollballcontrol(Actor *arg0)
{
    func_80801764_chcollballcontrol(arg0,0);
}

ActorData* chcollballcontrol_entrypoint_2(void)
{
    return &D_80804F58_chcollballcontrol;
}
ActorData* chcollballcontrol_entrypoint_3(void)
{
    return &D_80804FA0_chcollballcontrol;
}
ActorData* chcollballcontrol_entrypoint_4(void)
{
    return &D_80804FE8_chcollballcontrol;
}
// AI kicker: wanders the arena, finds the nearest ball, chases it and kicks it toward a goal.
void func_8080324C_chcollballcontrol(Actor *actor, s32 new_state)
{
    func_80102424(actor, new_state);
    switch (actor->unk70_10) {
        case 2:
            if (actor->unk64_29) {
                actor->unk70_10 = 10;
                actor->unk58 = 0.0f;
            }
            break;
        case 8:
            actor->unk50 = 0.0f;
    }
}

void func_808032CC_chcollballcontrol(Actor *kicker, f32 *other_pos)
{
    Vec3f dir;
    f32 angle;
    f32 angle_to_other;

    dir = D_80805098_chcollballcontrol;
    if (other_pos == NULL) {
        angle = rand_fBounded(110.0f, 250.0f);
        angle += kicker->rotation[1];
    } else {
        angle_to_other = func_80102D78(kicker, other_pos);
        angle = rand_fBounded(110.0f, 250.0f) + angle_to_other;
    }
    func_800EFCD8(dir.f, angle, 500.0f);
    ml_vec3f_sum(COLLBALLCONTROL_DATA(kicker)->unk0, kicker->position, dir.f);
    COLLBALLCONTROL_DATA(kicker)->unkC = func_8080009C_chcollballcontrol(kicker);
    if (COLLBALLCONTROL_DATA(kicker)->unk0[0] > 720.0f) {
        COLLBALLCONTROL_DATA(kicker)->unk0[0] = 720.0f;
    }
    if (COLLBALLCONTROL_DATA(kicker)->unk0[2] > 720.0f) {
        COLLBALLCONTROL_DATA(kicker)->unk0[2] = 720.0f;
    }
    if (COLLBALLCONTROL_DATA(kicker)->unk0[0] < -720.0f) {
        COLLBALLCONTROL_DATA(kicker)->unk0[0] = -720.0f;
    }
    if (COLLBALLCONTROL_DATA(kicker)->unk0[2] < -720.0f) {
        COLLBALLCONTROL_DATA(kicker)->unk0[2] = -720.0f;
    }
    COLLBALLCONTROL_DATA(kicker)->unk1C = rand_fBounded(0.25f, 1.0f);
    func_8080324C_chcollballcontrol(kicker, 7);
}

s32 func_80803420_chcollballcontrol(Actor *actor, s32 msg, s32 data)
{
    CollballKickerMem *state;

    state = actor_getAdditionalMem(actor, 0);
    switch (msg) {
        case EVENT_01_EVIL_SPIRIT_POSSESS:
            func_800BD268(state->unk0, actor->unk64_27);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80803484_chcollballcontrol(Actor *kicker)
{
    extern Vec3f D_808050A4_chcollballcontrol;
    extern u8 D_808050B0_chcollballcontrol[4];

    CollballKickerMem *state;
    Actor *controller;
    f32 dt;
    Vec3f move_dir;
    f32 turn;

    state = actor_getAdditionalMem(kicker, 0);
    dt = time_getDelta();
    controller = actorList_getFromMarker(kicker->unk3C);

    func_800BD2D0(state->unk0);
    state->unk4 -= dt;

    switch (kicker->unk70_10) {
        case 10:
            COLLBALLCONTROL_DATA(kicker)->unk10[1] = 0.0f;
            COLLBALLCONTROL_DATA(kicker)->unkC = _subaddiejoy_entrypoint_3(kicker);

            if (_sukickball_entrypoint_12(controller, kicker->unk6C_0)) {
                COLLBALLCONTROL_DATA(kicker)->unkC =
                    ml_map_f(COLLBALLCONTROL_DATA(kicker)->unkC, 0.0f, 1.0f, 0.0f,
                             func_80800070_chcollballcontrol(kicker));
            } else {
                COLLBALLCONTROL_DATA(kicker)->unkC =
                    ml_map_f(COLLBALLCONTROL_DATA(kicker)->unkC, 0.0f, 1.0f, 0,
                             func_80800040_chcollballcontrol(kicker));
            }

            if (_sukickball_entrypoint_12(controller, kicker->unk6C_0)) {
                if (func_800BCFC4(state->unk0, BUTTON_Z)) {
                    kicker->unk58 =
                        ml_map_f((f32) func_800BCD78(state->unk0, BUTTON_Z, 1) * time_getDelta(),
                                 0.0f, 1.0f, 450.0f, 900.0f);

                    kicker->unk64_20 = 1;
                }
            }

            func_8080486C_chcollballcontrol(kicker);

            _sukickball_entrypoint_2(kicker, func_8080009C_chcollballcontrol(kicker),
                                     func_80800040_chcollballcontrol(kicker));

            if (func_800BD030(state->unk0, BUTTON_B)) {
                func_8080324C_chcollballcontrol(kicker, 8);
            }
            break;

        case 8:
            if (kicker->unk50 == 0) {
                if (func_80101E14(kicker, 0.3077f)) {
                    anctrl_setPlaybackType(func_80104248(kicker), 3);

                    kicker->unk50 = 1.0f;
                    COLLBALLCONTROL_DATA(kicker)->unkC = 1050.0f;

                    func_800B4470(kicker->position, 0, D_808050B0_chcollballcontrol, 1, 0.75f,
                                  0.0f, 125, 250, 0);
                }
            } else if (kicker->unk50 != 0) {
                kicker->unk50 += dt;

                if (kicker->unk50 > 2.5f ||
                    COLLBALLCONTROL_DATA(kicker)->unkC < 150.0f) {
                    func_8080324C_chcollballcontrol(kicker, 2);

                    COLLBALLCONTROL_DATA(kicker)->unkC = func_8080009C_chcollballcontrol(kicker);
                } else {
                    COLLBALLCONTROL_DATA(kicker)->unkC *= 0.9f;
                }
            }

            COLLBALLCONTROL_DATA(kicker)->unk10[1] = 0;

            ml_vec3f_getVecFromYaw(COLLBALLCONTROL_DATA(kicker)->unk10, kicker->rotation[1],
                                   COLLBALLCONTROL_DATA(kicker)->unkC * dt);

            ml_vec3f_add(kicker->position, COLLBALLCONTROL_DATA(kicker)->unk10);

            if (kicker->unk64_29) {
                _subaddiejoy_entrypoint_3(kicker);

                if (!func_80102CF4(kicker, 8.0f)) {
                    func_80102B2C(kicker, 8.0f);
                }
            }

            func_8080405C_chcollballcontrol(kicker);
            break;

        case 12:
            if (COLLBALLCONTROL_DATA(kicker)->unkC < 150.0f) {
                func_8080324C_chcollballcontrol(kicker, 2);

                COLLBALLCONTROL_DATA(kicker)->unkC = func_8080009C_chcollballcontrol(kicker);
            } else {
                COLLBALLCONTROL_DATA(kicker)->unkC *= 0.9f;
            }

            COLLBALLCONTROL_DATA(kicker)->unk10[1] = 0.0f;

            ml_vec3f_getVecFromYaw(COLLBALLCONTROL_DATA(kicker)->unk10, kicker->unk54,
                                   COLLBALLCONTROL_DATA(kicker)->unkC * dt);

            ml_vec3f_add(kicker->position, COLLBALLCONTROL_DATA(kicker)->unk10);
            break;
        case 2:
            if (kicker->unk64_29) {
                func_8080324C_chcollballcontrol(kicker, 0xA);
                kicker->unk58 = 0.0f;
            }

            if (!func_8080451C_chcollballcontrol(kicker)) {
                func_8080324C_chcollballcontrol(kicker, 1);
            }

            if (_sukickball_entrypoint_12(controller, kicker->unk6C_0)) {
                if (rand_f() < 0.95f) {
                    func_8080324C_chcollballcontrol(kicker, 5);
                } else {
                    COLLBALLCONTROL_DATA(kicker)->unk1C = rand_fBounded(0.0f, 2.5f);

                    func_8080324C_chcollballcontrol(kicker, 4);
                }
            }

            func_8080486C_chcollballcontrol(kicker);

            _sukickball_entrypoint_2(kicker, func_8080009C_chcollballcontrol(kicker),
                                     func_80800040_chcollballcontrol(kicker));
            break;

        case 1:
            _sukickball_entrypoint_16(kicker->unk6C_0, COLLBALLCONTROL_DATA(kicker)->unk0);

            func_8080486C_chcollballcontrol(kicker);

            _sukickball_entrypoint_2(kicker, func_8080009C_chcollballcontrol(kicker),
                                     func_80800040_chcollballcontrol(kicker));

            if (func_8080451C_chcollballcontrol(kicker)) {
                func_8080324C_chcollballcontrol(kicker, 2);
            }

            if (position_isWithinRangeOf(kicker->position, 50.0f, COLLBALLCONTROL_DATA(kicker)->unk0)) {
                func_8080324C_chcollballcontrol(kicker, 3);
            }
            break;

        case 3:
            if (func_8080451C_chcollballcontrol(kicker)) {
                func_8080324C_chcollballcontrol(kicker, 2);
            }

            _sukickball_entrypoint_14(kicker);

            _sukickball_entrypoint_2(kicker, func_8080009C_chcollballcontrol(kicker),
                                     func_80800040_chcollballcontrol(kicker));
            break;

        case 4:
            move_dir = D_808050A4_chcollballcontrol;

            if (COLLBALLCONTROL_DATA(kicker)->unk1C > 0.0f) {
                COLLBALLCONTROL_DATA(kicker)->unk1C -= dt;
            } else {
                func_8080324C_chcollballcontrol(kicker, 5);
            }

            if (!_sukickball_entrypoint_12(controller, kicker->unk6C_0)) {
                func_8080324C_chcollballcontrol(kicker, 1);
            }

            _sukickball_entrypoint_16(kicker->unk6C_0, COLLBALLCONTROL_DATA(kicker)->unk0);

            func_800EFCD8(move_dir.f, _sukickball_entrypoint_15(kicker->unk6C_0), 250.0f);

            ml_vec3f_add(COLLBALLCONTROL_DATA(kicker)->unk0, move_dir.f);

            if (ml_vec3f_within_horizontal_distance(kicker->position, 100.0f, COLLBALLCONTROL_DATA(kicker)->unk0) ||
                _sukickball_entrypoint_12(controller, kicker->unk6C_0) == 3) {
                func_8080324C_chcollballcontrol(kicker, 5);
            }

            func_8080486C_chcollballcontrol(kicker);

            _sukickball_entrypoint_2(kicker, func_8080009C_chcollballcontrol(kicker),
                                     func_80800040_chcollballcontrol(kicker));
            break;

        case 5:
            func_80803E18_chcollballcontrol(kicker);
            func_80803F70_chcollballcontrol(kicker);
            func_8080324C_chcollballcontrol(kicker, 6);
            break;

        case 6:
            if (_sukickball_entrypoint_12(controller, kicker->unk6C_0)) {
                func_80803F70_chcollballcontrol(kicker);
            } else {
                func_8080324C_chcollballcontrol(kicker, 2);
            }
            break;

        case 7:
            if (COLLBALLCONTROL_DATA(kicker)->unk1C > 0.0f) {
                COLLBALLCONTROL_DATA(kicker)->unk1C -= dt;
            } else {
                func_8080324C_chcollballcontrol(kicker, 2);
            }

            func_8080486C_chcollballcontrol(kicker);

            _sukickball_entrypoint_2(kicker, func_8080009C_chcollballcontrol(kicker),
                                     func_80800040_chcollballcontrol(kicker));
            break;

        case 9:
            turn = COLLBALLCONTROL_DATA(kicker)->unk1C;

            kicker->unk58 = 0.0f;
            kicker->rotation[1] += turn;
            kicker->unk64_20 = 0;

            if (turn > 1.0f) {
                COLLBALLCONTROL_DATA(kicker)->unk1C = turn * 0.95f;
            } else if (turn < -1.0f) {
                COLLBALLCONTROL_DATA(kicker)->unk1C = turn * 0.95f;
            } else {
                func_8080324C_chcollballcontrol(kicker, 2);
                COLLBALLCONTROL_DATA(kicker)->unk1C = 0.0f;
            }
    }

    if (_sukickball_entrypoint_5(kicker, state->unk8)) {
        if (kicker->unk70_10 == 8) {
            func_8080324C_chcollballcontrol(kicker, 2);
        } else if (!kicker->unk64_29) {
            func_808032CC_chcollballcontrol(kicker, 0);
        }
    } else {
        ml_vec3f_copy(state->unk8, kicker->position);
    }
}

s32 func_80803D54_chcollballcontrol(s32 current, s32 mode)
{
        s32 choice;

        choice = current;
        switch (mode) {
            case 0:
                if (rand_percentChance(0.1999969482f))
                    return 0;
                break;
            case 1:
                if (rand_percentChance(0.2249908447f))
                    return 0;
                break;
            case 2:
                if (rand_percentChance(0.3299865723f))
                    return 0;
        }
        while (choice == current)
            choice = rand_iBounded(1, 4);
        return choice;
    }

void func_80803E18_chcollballcontrol(Actor *kicker)
    {
        CollballKickerMem *state;
        s32 status;

        state = actor_getAdditionalMem(kicker, 0);
        status = _sukickball_entrypoint_12(actorList_getFromMarker(kicker->unk3C),
                                            kicker->unk6C_0);
        switch (status) {
            case 2:
                _sukickball_entrypoint_4(kicker->unk6C_0, COLLBALLCONTROL_DATA(kicker)->unk0);
                return;
            case 3:
                func_80803EF4_chcollballcontrol(
                    kicker,
                    func_80803D54_chcollballcontrol(kicker->unk6C_0,
                                                    state->unk14));
                return;
            case 1:
                _sukickball_entrypoint_4(
                    func_80803D54_chcollballcontrol(kicker->unk6C_0,
                                                    state->unk14),
                    COLLBALLCONTROL_DATA(kicker)->unk0);

            case 0:
                return;
        }
    }

void func_80803EF4_chcollballcontrol(Actor *kicker, s32 slot)
{
        Actor *controller;

        controller = actorList_getFromMarker(kicker->unk3C);
        if (_sukickball_entrypoint_6(controller, slot) != 0) {
            character_getCoords(slot, COLLBALLCONTROL_DATA(kicker)->unk0);
            return;
        }
        ml_vec3f_copy(COLLBALLCONTROL_DATA(kicker)->unk0,
                      actorList_getFromMarker(_sukickball_entrypoint_8(controller, slot))->position);
    }

void func_80803F70_chcollballcontrol(Actor *kicker)
    {
        if (_sukickball_entrypoint_12(actorList_getFromMarker(kicker->unk3C), kicker->unk6C_0) == 2) {
            _sukickball_entrypoint_4(kicker->unk6C_0, COLLBALLCONTROL_DATA(kicker)->unk0);
        }
        kicker->unk54 = func_80102D78(kicker, COLLBALLCONTROL_DATA(kicker)->unk0);
        if (!func_80102CF4(kicker, 16.0f)) {
            func_80102B2C(kicker, 16.0f);
        } else if (!func_80102CF4(kicker, 4.0f)) {
            func_80102B2C(kicker, 4.0f);
        } else {
            kicker->unk58 = rand_fBounded(10.0f, 16.0f);
            kicker->unk64_20 = 1;
            func_8080324C_chcollballcontrol(kicker, 2);
        }
    }

void func_8080405C_chcollballcontrol(Actor *kicker)
{
    Actor *controller;
    Actor *other;
    s32 i;
    CollballcontrolMem *state;
    f32 target_pos[3];
    f32 other_speed;
    f32 other_dist;
    f32 other_vel[3];
    Vec3f push_dir;
    f32 player_pos[3];
    f32 own_speed;
    f32 player_pos_2[3];

    other = 0;
    controller = actorList_getFromMarker(kicker->unk3C);
    state = actor_getAdditionalMem(controller, 0);
    for (i = 0; i < (s32) state->unk3A; i++) {
        if (i != kicker->unk6C_0) {
            if (_sukickball_entrypoint_7(controller, i) != 0) {
                other = actorList_getFromMarker(_sukickball_entrypoint_8(controller, i));
                target_pos[0] = other->position[0];
                target_pos[1] = other->position[1];
                target_pos[2] = other->position[2];
            } else {
                character_getCoords(i, target_pos);
            }
            if (position_isWithinRangeOf(kicker->position, 90.0f, target_pos) != 0) {
                own_speed = ml_vec3f_magnitude(COLLBALLCONTROL_DATA(kicker)->unk10);

                if (_sukickball_entrypoint_6(controller, i) != 0) {
                    character_get_velocity_vec3f(i, other_vel);
                    other_speed = ml_vec3f_magnitude(other_vel);
                    other_dist = time_getDelta() * other_speed;
                } else {
                    other_speed = ml_vec3f_magnitude(COLLBALLCONTROL_DATA(other)->unk10);
                    other_dist = time_getDelta() * other_speed;
                }
                if (other_dist <= own_speed) {
                    if (_sukickball_entrypoint_6(controller, i) != 0) {
                        _sukickball_entrypoint_13(kicker->position, target_pos, 60.0f);
                        func_800F8294(i, target_pos);
                        if (kicker->unk70_10 == 8) {
                            push_dir = *&D_808050B4_chcollballcontrol;
                            character_getCoords(i, player_pos);
                            ml_vec3f_getVecFromYaw(push_dir.f, func_80102D78(kicker, player_pos), 150.0f);
                            ml_vec3f_add(push_dir.f, player_pos);
                            func_800F7700(i, 3, kicker->position);
                        }
                    } else {
                        _sukickball_entrypoint_13(kicker->position, other->position, 60.0f);

                        if (kicker->unk70_10 == 8) {
                            other->unk58 = 1.5f;
                            other->unk64_20 = 1;
                            func_8080324C_chcollballcontrol(other, 0xC);
                            COLLBALLCONTROL_DATA(other)->unkC = COLLBALLCONTROL_DATA(kicker)->unkC * 0.75f;
                            other->unk54 = func_80102D78(kicker, other->position);
                            COLLBALLCONTROL_DATA(kicker)->unkC = COLLBALLCONTROL_DATA(kicker)->unkC * 0.5f;
                        }
                    }
                } else {
                    _sukickball_entrypoint_13(target_pos, kicker->position, 60.0f);
                    if (rand_f() < 0.5f &&
                        _sukickball_entrypoint_12(controller, kicker->unk6C_0) == 0) {
                        func_808032CC_chcollballcontrol(kicker, target_pos);
                    }
                    if (_sukickball_entrypoint_6(controller, i) != 0 && func_800F52B8(i, kicker->unk0) == 2) {
                        character_getCoords(i, player_pos_2);
                        kicker->unk54 = func_800F1DF4(player_pos_2, kicker->position);
                        func_8080324C_chcollballcontrol(kicker, 0xC);
                        COLLBALLCONTROL_DATA(kicker)->unkC = (other_dist * 0.75f) / time_getDelta();
                    }
                    kicker->unk58 = 1.5f;
                    kicker->unk64_20 = 1;
                }
            }
        }
    }
}

void func_80804420_chcollballcontrol(Actor *actor)
{
    CollballKickerMem *state;

    state = actor_getAdditionalMem(actor, 0);
    actor->unk64_31 = 1;
    actor->scale = 0.5f;
    actor_enableCollision(actor);
    state->unk14 = _sukickball_entrypoint_3();
    if (state->unk14 == 4 && actor->unk6C_0 < _gcstatusDll_entrypoint_11()) {
        actor->unk64_29 = 1;
        actor->unk64_27 = actor->unk6C_0;
    }
    state->unk0 = func_800BD0DC(2);
    func_800BD268(state->unk0, actor->unk6C_0);
    func_800BD28C(state->unk0, 2);
}

void func_808044F4_chcollballcontrol(Actor *actor)
{
    func_800BD09C(((CollballKickerMem *) actor_getAdditionalMem(actor, 0))->unk0);
}

Actor *func_8080451C_chcollballcontrol(Actor *kicker)
{
    Actor *ball;
    f32 dist;
    Actor *alt_ball;
    f32 target_angle;
    f32 target_speed;

    ball = _subaddiefind_entrypoint_0(kicker->position, PROP_1A1_COLL_BALL_KICKBALL_1, -1, &dist);
    if (ball == NULL) {
        ball = _subaddiefind_entrypoint_0(kicker->position, PROP_1A2_COLL_BALL_KICKBALL_2, -1, &dist);
        if (ball == NULL) {
            ball = _subaddiefind_entrypoint_0(kicker->position, PROP_1A3_COLL_BALL_KICKBALL_3, -1, &dist);
            if (ball == NULL) {
                return NULL;
            }
        }
    } else if ((ball->unk70_10 == 2 &&
                !ml_vec3f_within_horizontal_distance(kicker->position, 100.0f, ball->position)) ||
               ball->unk70_10 == 6 || ball->unk70_10 == 4 || ball->unk70_10 == 3) {
        switch (ball->unk70_10) {
            case 2:
                alt_ball = _subaddiefind_entrypoint_0(kicker->position, PROP_1A1_COLL_BALL_KICKBALL_1, 2, &dist);
                break;
            case 3:
                alt_ball = _subaddiefind_entrypoint_0(kicker->position, PROP_1A1_COLL_BALL_KICKBALL_1, 3, &dist);
                break;
            case 6:
                alt_ball = _subaddiefind_entrypoint_0(kicker->position, PROP_1A1_COLL_BALL_KICKBALL_1, 6, &dist);
                break;
            case 4:
                alt_ball = _subaddiefind_entrypoint_0(kicker->position, PROP_1A1_COLL_BALL_KICKBALL_1, 4, &dist);
        }
        if (alt_ball && (alt_ball->unk70_10 == 1 || alt_ball->unk70_10 == 3)) {
            ball = alt_ball;
        }
    }
    if (ball->unk70_10 == 2) {
        target_angle = ball->unk54 - func_80102D78(kicker, COLLBALLCONTROL_DATA(ball)->unk0);
        target_speed = 0.0f;
        target_angle = ml_normalizeAngle_f(target_angle);
        if (target_angle < 90.0f) {
            target_angle = ball->unk54 + 65.0f;
            target_speed = ball->unk50 * 0.006666666828f;
        } else if (target_angle > 270.0f) {
            target_angle = ball->unk54 - 65.0f;
            target_speed = ball->unk50 * 0.006666666828f;
        } else if (ball->unk50 > 10.0f) {
            target_speed = ball->unk50 * 0.002857142827f;
        }
        if (target_speed < 25.0f) {
            target_speed = 25.0f;
        }
        if (target_speed < 30.0f) {
            kicker->unk54 = func_80102D78(kicker, COLLBALLCONTROL_DATA(ball)->unk0);
            if (!func_80102CF4(kicker, 45.0f) && func_80102CF4(kicker, 90.0f) &&
                rand_f() < 0.8f) {
                func_8080324C_chcollballcontrol(kicker, 8);
            }
        }
        func_800EFCD8(COLLBALLCONTROL_DATA(kicker)->unk0, target_angle, target_speed);
        ml_vec3f_add(COLLBALLCONTROL_DATA(kicker)->unk0, ball->position);
    } else {
        ml_vec3f_copy(COLLBALLCONTROL_DATA(kicker)->unk0, ball->position);
    }
    return ball;
}

void func_8080486C_chcollballcontrol(Actor *kicker)
{
    f32 unk_0[3] = {0.0f, 0.0f, 0.0f};
    Actor *controller;

    controller = actorList_getFromMarker(kicker->unk3C);
    if (kicker->unk70_10 != 10) {
        kicker->unk54 = func_80102D78(kicker, COLLBALLCONTROL_DATA(kicker)->unk0);
        if (!func_80102CF4(kicker, 240.0f)) {
            func_80804AA8_chcollballcontrol(kicker);
        } else {
            func_80804A48_chcollballcontrol(kicker);
        }
        if (!func_80102CF4(kicker, 16.0f)) {
            func_80102B2C(kicker, 16.0f);
        } else if (!func_80102CF4(kicker, 4.0f)) {
            func_80102B2C(kicker, 4.0f);
        }
    } else {
        if (!func_80102CF4(kicker, 32.0f)) {
            func_80102B2C(kicker, 32.0f);
        } else if (!func_80102CF4(kicker, 16.0f)) {
            func_80102B2C(kicker, 16.0f);
        } else if (!func_80102CF4(kicker, 4.0f)) {
            func_80102B2C(kicker, 4.0f);
        }
    }
    if (_sukickball_entrypoint_12(controller, kicker->unk6C_0) &&
        func_80800070_chcollballcontrol(kicker) < COLLBALLCONTROL_DATA(kicker)->unkC) {
        COLLBALLCONTROL_DATA(kicker)->unkC = func_80800070_chcollballcontrol(kicker);
    }
    func_800EFCD8(COLLBALLCONTROL_DATA(kicker)->unk10, kicker->rotation[1],
                  COLLBALLCONTROL_DATA(kicker)->unkC * time_getDelta());
    ml_vec3f_add(kicker->position, COLLBALLCONTROL_DATA(kicker)->unk10);
    func_8080405C_chcollballcontrol(kicker);
    kicker->rotation[1] = ml_normalizeAngle_f(kicker->rotation[1]);
}

ActorData D_808050CC_chcollballcontrol = {MARKER_040_COLL_BALL_YELLOW_STONY, PROP_19F_COLL_BALL_YELLOW_STONY, ASSET_66A_MODEL_YELLOW_STONY, 11, D_80805030_chcollballcontrol, func_80803484_chcollballcontrol,
    func_80105834, _sukickball_entrypoint_1, 0, 0, 0.0f, 0, 0, {{0, 4}}, func_808044F4_chcollballcontrol,
    NULL, 0x18, 0, func_80804420_chcollballcontrol, actor_new, {{-32768, 3}},
    func_80803420_chcollballcontrol, NULL};

void func_80804A48_chcollballcontrol(Actor *kicker)
{
    if (COLLBALLCONTROL_DATA(kicker)->unkC < func_80800040_chcollballcontrol(kicker)) {
        COLLBALLCONTROL_DATA(kicker)->unkC += func_808000C8_chcollballcontrol(kicker);
    } else {
        COLLBALLCONTROL_DATA(kicker)->unkC = func_80800040_chcollballcontrol(kicker);
    }
}

void func_80804AA8_chcollballcontrol(Actor *ball)
{
    if (func_8080009C_chcollballcontrol(ball) < COLLBALLCONTROL_DATA(ball)->unkC) {
        COLLBALLCONTROL_DATA(ball)->unkC -= func_808000F4_chcollballcontrol(ball);
    }
}

ActorData* chcollballcontrol_entrypoint_5(void)
{
    return &D_808050CC_chcollballcontrol;
}
