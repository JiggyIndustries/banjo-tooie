#include "common.h"
#include "core1/trig.h"
#include "core2/gc/bound.h"
#include "core2/hudtimer.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "core2/musicplayer.h"
#include "core2/theme.h"
#include "core2/actorlist.h"
#include "core2/rand.h"
#include "gc/statusDll.h"
#include "su/baddierouteDll.h"
#include "ch/introtext.h"
#include "ch/light/fader.h"
#include "ba/model.h"
#include "core2/health.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particle.h"
#include "core2/vtx/gclights.h"
#include "core2/collectable.h"
#include "core2/minigamerecords.h"
#include "core2/huditem.h"
#include "core2/map/gsworld.h"
#include "ba/playerapi.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actoranim.h"
#include "core2/actorrotation.h"
#include "core2/1EDC7B0.h"
#include "core2/actormodel.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actormove.h"
#include "core2/sfxchannel.h"
#include "gc/frontend.h"
#include "gc/goto.h"
#include "su/baddieDll.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/baddiefind.h"
#include "su/baddiejoy.h"
#include "su/subgame.h"
#include "ch/scorepoints.h"
#include "su/baddiemulti.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ f32 unk18;
} FactoryTwinkliesData;

#define FACTORYTWINKLIES_DATA(a) ((FactoryTwinkliesData *) (a)->actorData)

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
} FactoryTwinkliesBoxData;

#define FACTORYTWINKLIESBOX_DATA(a) ((FactoryTwinkliesBoxData *) (a)->actorData)

typedef struct {
    /* 0x00 */ RouteResult unk0;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C[3];
} FactoryTwinklyMem;

typedef struct {
    /* 0x00 */ s32 total[8];
    /* 0x20 */ s32 unk20[8];
    /* 0x40 */ s32 count[8][3];
    /* 0xA0 */ s32 unkA0;
    /* 0xA4 */ s32 unkA4;
    /* 0xA8 */ s32 unkA8;
    /* 0xAC */ SubGame unkAC;
} FactoryTwinkliesMem;
extern void func_800F849C(s32, f32);
void func_80801108_chfactorytwinklies(Actor *actor, s32 dialog_id, s32 choice);
int func_80801174_chfactorytwinklies(Actor *actor, s32 dialog_id, s32 choice);
void func_80801DD8_chfactorytwinklies(Actor *actor, s32 player);
void func_80800D00_chfactorytwinklies(Actor *actor);
s32 func_80800B80_chfactorytwinklies(Actor *actor, s32 *dialog_arg);
void func_80800A84_chfactorytwinklies(Actor *actor, s32 colour);
s32 func_808009EC_chfactorytwinklies(Actor *actor, s32 dialog_id, s32 unused);
void func_80800748_chfactorytwinklies(Actor *actor, s32 dialog_id, s32 choice);
void func_808013BC_chfactorytwinklies(Actor *actor, s32 show_winner);
void func_808011B0_chfactorytwinklies(Actor *actor);
f32 func_80801FAC_chfactorytwinklies(Actor *actor);
f32 func_80801ED0_chfactorytwinklies(Actor *actor);
s32 func_8080207C_chfactorytwinklies(Actor *twinkly);
s32 func_80802020_chfactorytwinklies(Actor *twinkly);
f32 func_80801F5C_chfactorytwinklies(Actor *twinkly);

void func_808001A0_chfactorytwinklies(Actor *actor);
void func_8080064C_chfactorytwinklies(Actor *actor);
void func_80800048_chfactorytwinklies(Actor *actor);
s32 func_8080040C_chfactorytwinklies(Actor *actor, s32 event, s32 arg);
void func_80800E9C_chfactorytwinklies(Actor *actor);
void func_80800DE0_chfactorytwinklies(Actor *actor);
s32 func_8080105C_chfactorytwinklies(Actor *actor, s32 event, s32 arg);
void func_808014B0_chfactorytwinklies(Actor *actor);
void func_8080145C_chfactorytwinklies(Actor *twinkly);
s32 func_80801608_chfactorytwinklies(Actor *actor, s32 event, s32 arg);
void func_808018A0_chfactorytwinklies(Actor *twinkly);
void func_80801D58_chfactorytwinklies(Actor *twinkly);
void func_8080171C_chfactorytwinklies(Actor *actor);
s32 func_80801D94_chfactorytwinklies(Actor *actor, s32 event, s32 arg);

Vec2f D_808021C0_chfactorytwinklies[5] = {{0.0f, 0.5f}, {0.25f, 0.0f}, {0.5f, 0.5f}, {0.75f, 1.0f}, {1.0f, 0.5f}};
ActorAnimation D_808021E8_chfactorytwinklies[6] = {
    {0.0f, 0, 0},
    {0.54f, ASSET_360_ANIM_TWINKLY_IDLE, 0},
    {0.54f, ASSET_360_ANIM_TWINKLY_IDLE, 0},
    {0.54f, ASSET_360_ANIM_TWINKLY_IDLE, 0},
    {0.54f, ASSET_360_ANIM_TWINKLY_IDLE, 0},
    {0.54f, ASSET_360_ANIM_TWINKLY_IDLE, 0},
};
ActorData D_80802218_chfactorytwinklies = {MARKER_158_GENERIC, PROP_442_TWINKLIES_PACKING_CONTROLLER, 0, 1, NULL, func_808001A0_chfactorytwinklies, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 1}}, func_8080064C_chfactorytwinklies, NULL, 0xC4, 0,
    func_80800048_chfactorytwinklies, actor_new, {{-32768, 1538}}, func_8080040C_chfactorytwinklies,
    NULL};
ActorData D_80802260_chfactorytwinklies = {MARKER_158_GENERIC, PROP_44D_TWINKLIES_PACKING_MP_CONTROLLER, 0, 1, NULL, func_80800E9C_chfactorytwinklies, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 1}}, func_8080064C_chfactorytwinklies, NULL, 0xC4, 0,
    func_80800DE0_chfactorytwinklies, actor_new, {{-32768, 1538}}, func_8080105C_chfactorytwinklies,
    NULL};
ActorData D_808022A8_chfactorytwinklies = {MARKER_158_GENERIC, PROP_446_TWINKLIES_PACKING_BOX, 0, 1, NULL, func_808014B0_chfactorytwinklies, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 0}}, NULL, NULL, 0, 0, func_8080145C_chfactorytwinklies,
    actor_new, {{-32768, 1026}}, func_80801608_chfactorytwinklies, NULL};
ActorData D_808022F0_chfactorytwinklies = {MARKER_1AB_TWINKLY, PROP_443_TWINKLY_BLUE, ASSET_7C5_MODEL_TWINKLY_BLUE, 1, D_808021E8_chfactorytwinklies, func_808018A0_chfactorytwinklies,
    func_80105834, actor_draw, 0, 0, 1.0f, 0, 0, {{6, 300}}, func_80801D58_chfactorytwinklies,
    func_80108ED0, 0x28, 0, func_8080171C_chfactorytwinklies, actor_new, {{-32768,
    4097}}, func_80801D94_chfactorytwinklies, NULL};
ActorData D_80802338_chfactorytwinklies = {MARKER_1AB_TWINKLY, PROP_444_TWINKLY_GREEN, ASSET_7C6_MODEL_TWINKLY_GREEN, 1, D_808021E8_chfactorytwinklies, func_808018A0_chfactorytwinklies,
    func_80105834, actor_draw, 0, 0, 1.0f, 0, 0, {{6, 300}}, func_80801D58_chfactorytwinklies,
    func_80108ED0, 0x28, 0, func_8080171C_chfactorytwinklies, actor_new, {{-32768,
    4097}}, func_80801D94_chfactorytwinklies, NULL};
ActorData D_80802380_chfactorytwinklies = {MARKER_1AB_TWINKLY, PROP_445_TWINKLY_RED, ASSET_7C7_MODEL_TWINKLY_RED, 1, D_808021E8_chfactorytwinklies, func_808018A0_chfactorytwinklies,
    func_80105834, actor_draw, 0, 0, 1.0f, 0, 0, {{6, 300}}, func_80801D58_chfactorytwinklies,
    func_80108ED0, 0x28, 0, func_8080171C_chfactorytwinklies, actor_new, {{-32768,
    4097}}, func_80801D94_chfactorytwinklies, NULL};
s32 D_808023C8_chfactorytwinklies[3][3] = {{0, 0, 0xFF}, {0, 0xFF, 0}, {0xFF, 0, 0}};
s16 D_808023EC_chfactorytwinklies[10] = {19, SFX_61D_TWINKLY_APPEAR, 13, 358, 384, 1, 500, 2000, 0, 0};
s16 D_80802400_chfactorytwinklies[10] = {19, SFX_43A_BANJO_HUIII, 13, 243, 268, 1, 500, 2000, 0, 0};
s16 D_80802414_chfactorytwinklies[10] = {19, SFX_3F0_BOING, 13, 307, 332, 1, 500, 2000, 0, 0};
s16 D_80802428_chfactorytwinklies[10] = {19, SFX_61E_UNKNOWN, 13, 243, 268, 1, 500, 2000, 0, 0};
s16 D_8080243C_chfactorytwinklies[22] = {
    22, 4608, 21, 0, 204, 43, 192, 256, 34, 76, 89, 38, 51, 45, 400, 600, 13, 20, 27, -800, -600, 0
};
s16 D_80802468_chfactorytwinklies[8] = {19, SFX_4FC_UNKNOWN, 2, 24, 13, 243, 268, 0};
s16 D_80802478_chfactorytwinklies[4] = {ASSET_9E0_SPRITE_BLUE_SPARKLE, ASSET_9E8_SPRITE_DARK_GREEN_SPARKLE, ASSET_9E4_SPRITE_RED_SPARKLE, 0x0};

ActorData* chfactorytwinklies_entrypoint_0(void)
{
    return &D_80802218_chfactorytwinklies;
}
ActorData* chfactorytwinklies_entrypoint_1(void)
{
    return &D_80802260_chfactorytwinklies;
}
ActorData* chfactorytwinklies_entrypoint_2(void)
{
    return &D_808022A8_chfactorytwinklies;
}
ActorData* chfactorytwinklies_entrypoint_3(void)
{
    return &D_808022F0_chfactorytwinklies;
}
ActorData* chfactorytwinklies_entrypoint_4(void)
{
    return &D_80802338_chfactorytwinklies;
}
ActorData* chfactorytwinklies_entrypoint_5(void)
{
    return &D_80802380_chfactorytwinklies;
}
void func_80800048_chfactorytwinklies(Actor *actor)
{
    FactoryTwinkliesMem *state = actor_getAdditionalMem(actor, 0);
    s32 i;
    s32 player = character_getActiveIndex();

    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
        state->total[i] = 0;
        state->count[i][0] = 0;
        state->count[i][1] = 0;
        state->count[i][2] = 0;
    }
    func_800946C4(character_getPlayerState(player), 1);
    _susubgame_entrypoint_0(actor, &state->unkAC, 0);
    _susubgame_entrypoint_11(0);
    func_800A16BC(1);
    switch (character_getTransform(player)) {
        case 10:
            func_800D2748(0xEF, 0x57);
            break;
        case 11:
            func_800D2748(0xEF, 0x58);
            break;
        case 13:
            func_800D2748(0xEF, 0x59);
            break;
        case 7:
            func_800D2748(0xEF, 0x5A);
            break;
        default:
            func_800D2748(0xEF, 0x5B);
            break;
    }
}

void func_808001A0_chfactorytwinklies(Actor *actor)
{
    FactoryTwinkliesMem *state;
    s32 colour;
    s32 player;
    f32 roll;
    s32 i;

    state = actor_getAdditionalMem(actor, 0);
    switch (actor->unk70_10) {
        case 3:
            player = character_getActiveIndex();
            func_800D2498(0xEF, state->total[player], 0);
            for (i = 0; i < 3; i++) {
                func_800D2498(i + 0xF0, state->count[player][i], 0);
            }
            func_80800D00_chfactorytwinklies(actor);
            if (func_800CEAD0(0)) {
                state->unkA4 =
                    func_80800B80_chfactorytwinklies(actor, &state->unkA8);
                character_statetimer_set(character_getActiveIndex(), 3, 0.0f);
                func_800F8300(character_getActiveIndex(), 2, 0);
                func_80101FDC(actor, 4);
                return;
            }
            // Pick a random colour for the next twinkly.
            if (timer_reachedZeroRepeating(&actor->unk58, rand_fBounded(1.0f, 1.199996948f))) {
                roll = rand_f();
                if (roll < 0.1666f)
                    colour = 0;
                else if (roll < 0.5f)
                    colour = 1;
                else
                    colour = 2;
                actor_queueSpawnCall(actor, colour);
            }
        case 1:
            return;
        case 4:
            if (_susubgame_entrypoint_9()) {
                _susubgame_entrypoint_5(actor, &state->unkAC, 5, 1, 0);
                _subaddiedialog_entrypoint_11(actor->unk0, state->unkA4,
                                              state->unkA8, 0, ZOOMBOX_SPRITE_A3_MR_TANNOY);
                func_80101FDC(actor, 5);
            }
            break;
        case 7:
            if (collectable_isCollected(JIGGY_3B_GI_PACKING_ROOM, TYPE_1_JIGGY)) {
                func_800F8300(character_getActiveIndex(), 2, 0);
                state->unkA4 = ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN;
                state->unkA8 = 0x46;
                func_80101FDC(actor, 4);
            }
    }
}

s32 func_8080040C_chfactorytwinklies(Actor *actor, s32 event, s32 arg)
{
    FactoryTwinkliesMem *state;

    state = actor_getAdditionalMem(actor, 0);
    switch (event) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80800748_chfactorytwinklies(actor, ((s16 *) &arg)[0], ((s16 *) &arg)[1]);
            return 1;
        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            return func_808009EC_chfactorytwinklies(actor, ((s16 *) &arg)[0],
                                                    ((s16 *) &arg)[1]);
        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_80800A84_chfactorytwinklies(actor, arg);
            return 1;
        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg == 0x15) {
                func_800F82D4(character_getActiveIndex(), 0);
                func_80101FDC(actor, 7);
                _susubgame_entrypoint_4(actor, &state->unkAC);
                return 4;
            }
            return 3;
        case EVENT_49_MAP_LOADED:
            if (_susubgame_entrypoint_10(actor, 1, PROP_320_POINT_B_UNKNOWN, FLAG_1C8_DIALOG_GI_TWINKLIES_PACKING_INSTRUCTIONS)) {
                _susubgame_entrypoint_6(actor, &state->unkAC, 0, 0x20, 0);
                _chintrotext_entrypoint_2(1);
                return 1;
            }
            _chmrtannoy_entrypoint_0();
            _susubgame_entrypoint_5(actor, &state->unkAC, 5, 1, 0);
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN, 7, actor->position, ZOOMBOX_SPRITE_A3_MR_TANNOY);
            func_800F82D4(character_getActiveIndex(), 2);
            return 1;
        case EVENT_57_DIALOG_CAMERA_REQUEST:
            return _susubgame_entrypoint_3(actor, &state->unkAC, arg & 0xFFFF,
                                           (arg & 0xFFFF0000) >> 16);
        case EVENT_32_PLAYER_GOTO_DONE:
            _chmrtannoy_entrypoint_0();
            _subaddiedialog_entrypoint_11(actor->unk0, game_isReplayMinigame() ? ASSET_1385_DIALOG_MR_TANNOY_TWINKLIES_PACKING_REPLAY_INTRO : ASSET_1344_DIALOG_MR_TANNOY_TWINKLIES_PACKING_INTRO, 0x46,
                                          actor->position, ZOOMBOX_SPRITE_A3_MR_TANNOY);
            func_800F82D4(character_getActiveIndex(), 2);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_8080064C_chfactorytwinklies(Actor *actor)
{
    FactoryTwinkliesMem *state;

    state = actor_getAdditionalMem(actor, 0);
    func_800A16BC(0);
    if (func_800CEAA8(0)) {
        func_800CE88C(0, 0);
    }
    if (_susubgame_entrypoint_2(actor, &state->unkAC)) {
        _susubgame_entrypoint_4(actor, &state->unkAC);
    }
    func_800FDC28(0);
}

void func_808006C0_chfactorytwinklies(Actor *actor)
{
    f32 duration = 60.0f;
    _subaddiemulti_entrypoint_2();
    func_80101FDC(actor, 3);
    func_800CE8D8(0, duration, (s32) duration);
    func_800CE88C(0, 1);
    actor->unk58 = 0.01f;
    if (flag_getValue(FLAG2_6A7_EVIL_SPIRIT_ACTIVE))
        _subaddiemulti_entrypoint_4(0x17);
    func_800FDC28(12);
}

void func_80800748_chfactorytwinklies(Actor *actor, s32 dialog_id, s32 choice)
{
    FactoryTwinkliesMem *state;
    Actor *found;

    state = actor_getAdditionalMem(actor, 0);
    switch (dialog_id) {
        case ASSET_1344_DIALOG_MR_TANNOY_TWINKLIES_PACKING_INTRO:
        case ASSET_1385_DIALOG_MR_TANNOY_TWINKLIES_PACKING_REPLAY_INTRO:
            if (choice > 0) {
                _susubgame_entrypoint_6(actor, &state->unkAC, 6, 0x20, 0);
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1345_DIALOG_MR_TANNOY_TWINKLIES_PACKING_INSTRUCTIONS, 0x44, 0, ZOOMBOX_SPRITE_A3_MR_TANNOY);
                actor_queueSpawnCall(actor, 0);
            } else {
                _susubgame_entrypoint_5(actor, &state->unkAC, 5, 1, 0);
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN, 7, 0, ZOOMBOX_SPRITE_A3_MR_TANNOY);
            }
            _gcfrontend_entrypoint_9(0x6D);
            return;
        case ASSET_1345_DIALOG_MR_TANNOY_TWINKLIES_PACKING_INSTRUCTIONS:
            _susubgame_entrypoint_5(actor, &state->unkAC, 5, 1, 0);
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN, 7, 0, ZOOMBOX_SPRITE_A3_MR_TANNOY);
            return;
        case ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN:
            func_800F82D4(character_getActiveIndex(), 0);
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
                _gcgoto_entrypoint_1(0x10A, 1);
                return;
            }
            found = _subaddiefind_entrypoint_2(PROP_21A_TURBO_TRAINERS, 0);
            if (found != 0) {
                _subaddiefade_entrypoint_3(found);
                actor_disableCollision(found);
            }
            _susubgame_entrypoint_4(actor, &state->unkAC);
            return;
        case ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN:
            _susubgame_entrypoint_4(actor, &state->unkAC);
            func_808006C0_chfactorytwinklies(actor);
            return;
        case ASSET_1346_DIALOG_MR_TANNOY_TWINKLIES_PACKING_WIN:
            _susubgame_entrypoint_6(actor, &state->unkAC, 0x15, 0x10, 0);
            collectable_spawnItem(JIGGY_3B_GI_PACKING_ROOM, TYPE_1_JIGGY, 0, 1, 0);
            return;
        case ASSET_1347_DIALOG_MR_TANNOY_TWINKLIES_PACKING_NEW_RECORD:
        case ASSET_1374_DIALOG_MR_TANNOY_TWINKLIES_PACKING_LOSE:
        case ASSET_1375_DIALOG_MR_TANNOY_TWINKLIES_PACKING_RECORD_NOT_BEATEN:
        case ASSET_1376_DIALOG_MR_TANNOY_TWINKLIES_PACKING_RECORD_EQUALED:
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN, 0x46, 0, ZOOMBOX_SPRITE_A3_MR_TANNOY);
    }
}

s32 func_808009EC_chfactorytwinklies(Actor *actor, s32 dialog_id, s32 unused)
{
    FactoryTwinkliesMem *scores;
    scores = actor_getAdditionalMem(actor, 0);
    switch (dialog_id) {
        case ASSET_1347_DIALOG_MR_TANNOY_TWINKLIES_PACKING_NEW_RECORD:
            return scores->total[character_getActiveIndex()];
        case ASSET_1345_DIALOG_MR_TANNOY_TWINKLIES_PACKING_INSTRUCTIONS:
            return 0x28;
        case ASSET_1375_DIALOG_MR_TANNOY_TWINKLIES_PACKING_RECORD_NOT_BEATEN:
        case ASSET_1385_DIALOG_MR_TANNOY_TWINKLIES_PACKING_REPLAY_INTRO:
            return minigameRecords_get(RECORD_83_TWINKLIES_PACKING_SCORE);
    }
    return 0;
}

// Spawn a twinkly of the given colour.
void func_80800A84_chfactorytwinklies(Actor *actor, s32 colour)
{
    FactoryTwinkliesMem *state;
    Actor *twinkly;
    f32 pos[3];
    s32 angle;

    switch (colour) {
        case 0:
        case 1:
        case 2:
            state = actor_getAdditionalMem(actor, 0);
            if (_susubgame_entrypoint_2(actor, &state->unkAC)) {
                ml_vec3f_copy(pos, actor->position);
            } else {
                func_800CD08C(actor->unk70_25 - 1, pos);
            }
            pos[1] = 0.0f;
            angle = rand_iBounded(0, 359);
            twinkly = func_80108528(colour + 0x443, pos, angle, &actor);
            twinkly->unk3C = actor->unk0;
            FACTORYTWINKLIES_DATA(twinkly)->unk14 = colour;
            twinkly->unk0->unk28_13 =
                _susubgame_entrypoint_2(actor, &state->unkAC);
    }
}

s32 func_80800B80_chfactorytwinklies(Actor *actor, s32 *dialog_arg)
{
    FactoryTwinkliesMem *scores;
    s32 score;
    s32 dialog_id;
    s32 beat_record;
    s32 score_ok;
    u32 won_jiggy;
    s32 has_jiggy;
    s32 is_replay;
    s32 record_result;

    scores = actor_getAdditionalMem(actor, 0);
    score = scores->total[character_getActiveIndex()];
    has_jiggy = collectable_isSpawned(JIGGY_3B_GI_PACKING_ROOM, TYPE_1_JIGGY);
    is_replay = game_isReplayMinigame();
    record_result = minigameRecords_submit(0, RECORD_83_TWINKLIES_PACKING_SCORE, score);
    beat_record = record_result == 1 && (has_jiggy || is_replay);
    score_ok = score >= 40;
    won_jiggy = score_ok && !has_jiggy && !is_replay;
    func_800FDC28(0);
    comusic_playTrack((won_jiggy || beat_record) ? 0x16 : 0x17);
    *dialog_arg = 6;
    if (won_jiggy) {
        dialog_id = ASSET_1346_DIALOG_MR_TANNOY_TWINKLIES_PACKING_WIN;
    } else if (beat_record) {
        dialog_id = ASSET_1347_DIALOG_MR_TANNOY_TWINKLIES_PACKING_NEW_RECORD;
    } else if (!game_isReplayMinigame()) {
        if (has_jiggy) {
            if (record_result == 0)
                dialog_id = ASSET_1376_DIALOG_MR_TANNOY_TWINKLIES_PACKING_RECORD_EQUALED;
            else
                dialog_id = ASSET_1375_DIALOG_MR_TANNOY_TWINKLIES_PACKING_RECORD_NOT_BEATEN;
        } else {
            dialog_id = ASSET_1374_DIALOG_MR_TANNOY_TWINKLIES_PACKING_LOSE;
        }
    } else {
        dialog_id = ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN;
        *dialog_arg = 0x46;
    }
    return dialog_id;
}

void func_80800D00_chfactorytwinklies(Actor *actor)
{
    FactoryTwinkliesMem *state;
    s32 i;
    s32 total;

    state = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
        total = state->count[i][0] + state->count[i][1] +
                  state->count[i][2];
        func_800F849C(i, ml_map_f((f32) total, 0.0f, 10.0f, 1.0f, 0.6f));
    }
}

void func_80800DE0_chfactorytwinklies(Actor *actor)
{
    FactoryTwinkliesMem *state;
    s32 i;
    state = actor_getAdditionalMem(actor, 0);
    func_800A16BC(1);
    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
        state->total[i] = 0;
        state->count[i][0] = 0;
        state->count[i][1] = 0;
        state->count[i][2] = 0;
        func_800946C4(character_getPlayerState(i), 1);
        func_800D2748(i + 0xC3, i + 0x5B);
    }
    _subaddiemulti_entrypoint_3(10);
}

void func_80800E9C_chfactorytwinklies(Actor *actor)
{
    s32 unk_0;
    s32 colour;
    s32 phase;
    s32 alive_444;
    f32 roll;
    f32 delay;
    phase = actor->unk70_10;
    switch (phase) {
        case 1:
            if (!func_800C954C() && !flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTRO_TEXT)) {
                _chmrtannoy_entrypoint_0();
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN, 7, 0, ZOOMBOX_SPRITE_A3_MR_TANNOY);
                func_80101FDC(actor, 2);
            }
            break;
        case 3:
            func_808013BC_chfactorytwinklies(actor, 0);
            func_80800D00_chfactorytwinklies(actor);
            if (func_800CEAD0(0)) {
                func_808011B0_chfactorytwinklies(actor);
                break;
            }
            alive_444 = _subaddiefind_entrypoint_9(PROP_444_TWINKLY_GREEN);
            phase = _subaddiefind_entrypoint_9(PROP_443_TWINKLY_BLUE);
            if (_subaddiefind_entrypoint_9(PROP_445_TWINKLY_RED) + phase + alive_444 < 4) {
                delay = rand_fBounded(1.0f, 1.199997f);
                if (timer_reachedZeroRepeating(&actor->unk58, delay / _gcstatusDll_entrypoint_11())) {
                    roll = rand_f();
                    if (roll < 0.25f)
                        colour = 0;
                    else if (roll < 0.6f)
                        colour = 1;
                    else
                        colour = 2;
                    actor_queueSpawnCall(actor, colour);
                }
            }
            break;
        case 5:
        case 6:
            func_808013BC_chfactorytwinklies(actor, 1);
            break;
    }
}

s32 func_8080105C_chfactorytwinklies(Actor *actor, s32 event, s32 arg)
{
    switch (event) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80801108_chfactorytwinklies(actor, ((s16 *) &arg)[0], ((s16 *) &arg)[1]);
            break;
        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            return func_80801174_chfactorytwinklies(actor, ((s16 *) &arg)[0], ((s16 *) &arg)[1]);
        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_80800A84_chfactorytwinklies(actor, arg);
            break;
        case EVENT_95_ACTOR_SPAWNED:
            _subaddiemulti_entrypoint_1(0, 0);
            _subaddiemulti_entrypoint_4(0);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80801108_chfactorytwinklies(Actor *actor, s32 dialog_id, s32 choice)
{
    switch (dialog_id) {
        case ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN:
            func_808006C0_chfactorytwinklies(actor);
            break;

        case ASSET_1348_DIALOG_MR_TANNOY_TWINKLIES_PACKING_MULTIPLAYER_WINNER:

        case ASSET_1349_DIALOG_MR_TANNOY_TWINKLIES_PACKING_MULTIPLAYER_DRAW:

            _subaddiemulti_entrypoint_2();
            func_80101FDC(actor, 6);
            _gcfrontend_entrypoint_10();
    }
}

int func_80801174_chfactorytwinklies(Actor *actor, s32 dialog_id, s32 choice)
{
    if (dialog_id == ASSET_1348_DIALOG_MR_TANNOY_TWINKLIES_PACKING_MULTIPLAYER_WINNER) {
        return ((FactoryTwinkliesMem *) actor_getAdditionalMem(actor, 0))->unkA0 + 1;
    }
    return 0;
}

void func_808011B0_chfactorytwinklies(Actor *actor)
{
    FactoryTwinkliesMem *state;
    s32 sorted[8];
    s32 i;
    s32 j;
    s32 swap;
    s32 best;
    s32 dialog_id;
    s32 k;

    state = actor_getAdditionalMem(actor, 0);
    best = -1;
    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
        sorted[i] = state->total[i];
        if (best < sorted[i]) {
            best = sorted[i];
        }
        func_800AA20C(i, sorted[i]);
    }
    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
        if (best == sorted[i]) {
            state->unk20[i] = 1;
        }
    }
    for (k = 1; k < _gcstatusDll_entrypoint_11(); k++) {
        for (j = k; j > 0 && sorted[j - 1] < sorted[j]; j--) {
            swap = sorted[j];
            sorted[j] = sorted[j - 1];
            sorted[j - 1] = swap;
        }
    }
    comusic_playTrack(0x16);
    if (sorted[0] != sorted[1]) {
        for (j = 0; state->total[j] != sorted[0]; j++) {
        }
        state->unkA0 = j;
        dialog_id = ASSET_1348_DIALOG_MR_TANNOY_TWINKLIES_PACKING_MULTIPLAYER_WINNER;
    } else {
        dialog_id = ASSET_1349_DIALOG_MR_TANNOY_TWINKLIES_PACKING_MULTIPLAYER_DRAW;
    }
    _subaddiemulti_entrypoint_1(0, 0);
    func_80101FDC(actor, 5);
    _subaddiedialog_entrypoint_11(actor->unk0, dialog_id, 6, 0, ZOOMBOX_SPRITE_A3_MR_TANNOY);
}

void func_808013BC_chfactorytwinklies(Actor *actor, s32 show_winner)
{
    FactoryTwinkliesMem *scores;
    s32 i;
    scores = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
        func_800D24E8(i + 0xC3, scores->total[i], 0);
        if (show_winner && scores->unk20[i])
            func_800D28A0(i + 0xC3);
    }
}

void func_8080145C_chfactorytwinklies(Actor *twinkly)
{
    s32 colour = twinkly->unk74_7 - 0x32;
    FACTORYTWINKLIESBOX_DATA(twinkly)->unk14 = colour;

    switch (colour) {
        case 0:
            FACTORYTWINKLIESBOX_DATA(twinkly)->unk10 = 0x20000000;
            break;
        case 1:
            FACTORYTWINKLIESBOX_DATA(twinkly)->unk10 = 0x10000000;
            break;
        case 2:
            FACTORYTWINKLIESBOX_DATA(twinkly)->unk10 = 0x8000000;
    }
}

// Packing box: deliver the carried twinklies of this colour for (3 - colour) points each.
void func_808014B0_chfactorytwinklies(Actor *actor)
{
    s32 *p;
    s32 pts;
    FactoryTwinkliesMem *data;
    s32 n;
    f32 pos[3];
    s32 i;
    data = actor_getAdditionalMem(actorList_getFromMarker(actor->unk3C), 0);

    if (func_800CEAA8(0) && !func_800CEAD0(0)) {
        for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
            if (character_isStable(i) && (character_getFloorProperties(i) & actor->actorData[4])) {
                n = data->count[i][FACTORYTWINKLIESBOX_DATA(actor)->unk14];
                if (n > 0) {
                    pts = (3 - FACTORYTWINKLIESBOX_DATA(actor)->unk14) * n;
                    p = &data->total[i];
                    *p += pts;
                    data->count[i][FACTORYTWINKLIESBOX_DATA(actor)->unk14] = 0;
                    func_800F5A2C(i, 5, pos);
                    _chscorepoints_entrypoint_2(pts, i, pos, 1);
                    actor_queueSpawnCall(actor, i);
                }
            }
        }
    }
}

s32 func_80801608_chfactorytwinklies(Actor *actor, s32 event, s32 arg)
{
    FactoryTwinklyMem *twinkly_data;
    Actor *twinkly;
    f32 pos[3];
    Actor *owner;

    switch (event) {
        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_800F5A2C(arg, 5, pos);
            twinkly = func_80108528(FACTORYTWINKLIESBOX_DATA(actor)->unk14 + 0x443, pos,
                                    rand_iBounded(0, 0x167), &actor);
            twinkly_data = actor_getAdditionalMem(twinkly, 0);
            ml_vec3f_copy(twinkly_data->unk1C, actor->position);
            ml_vec3f_copy(twinkly_data->unk10, pos);
            func_80101FDC(twinkly, 5);
            func_80102FDC(twinkly, 0.2f);
            break;
        case EVENT_95_ACTOR_SPAWNED:
            if (map_getCurrent() == MAP_17D_MP_PACKING_GAME)
                owner = _subaddiefind_entrypoint_2(PROP_44D_TWINKLIES_PACKING_MP_CONTROLLER, 0);
            else
                owner = _subaddiefind_entrypoint_2(PROP_442_TWINKLIES_PACKING_CONTROLLER, 0);
            actor->unk3C = owner->unk0;
            break;
        default:
            return 0;
    }

    return 1;
}

void func_8080171C_chfactorytwinklies(Actor *actor)
{
    FactoryTwinklyMem *route;
    route = actor_getAdditionalMem(actor, 0);
    func_8010A3E8(actor, 0.3f);

    if (actor->unk70_10 == 1) {
        actor->position[1] -= 250.0f;
        FACTORYTWINKLIES_DATA(actor)->unk10 = 0.6f;
        FACTORYTWINKLIES_DATA(actor)->unk18 = func_80801ED0_chfactorytwinklies(actor);
        actor->unk58 = func_80801FAC_chfactorytwinklies(actor);
        _subaddieDll_entrypoint_1(actor);
        _subaddierouteDll_entrypoint_3(actor, &route->unk0, actor->position);
        _subaddierouteDll_entrypoint_1(actor);
        route->unkC = 0;
        actor->unk50s = light_createNew();
        func_800C8E54(actor->unk50s, 500.0f, 800.0f);
        light_setColors(actor->unk50s,
                      D_808023C8_chfactorytwinklies[FACTORYTWINKLIES_DATA(actor)->unk14]);
        if (actor->unk0->unk28_13) {
            actor->unk64_24 = 0;
            actor->unk58 = 5.5f;
        }
        func_8010D930(4, actor->unk70_0, actor->position,
                      D_808023EC_chfactorytwinklies);
    } else {
        func_8010D930(4, actor->unk70_0, actor->position,
                      D_80802400_chfactorytwinklies);
        actor_disableCollision(actor);
        actor->unk58 = 1.2f;
        actor->unk64_24 = 0;
    }
}

void func_808018A0_chfactorytwinklies(Actor *twinkly)
{
    FactoryTwinklyMem *route;
    f32 dt;
    f32 unk_0;
    f32 unk_1;
    f32 tmp;
    s32 done;
    f32 blend;
    f32 pos[3];
    route = actor_getAdditionalMem(twinkly, 0);
    dt = time_getDelta();
    if (twinkly->unk70_10 != 4) {
        if (func_800CEAD0(0) != 0 && !twinkly->unk0->unk28_13) {
            if (twinkly->unk50s != 0) {
                twinkly->unk50s =
                    _chlightfader_entrypoint_1(twinkly->unk50s, 0.65f, 2);
            }
            actor_disableCollision(twinkly);
            func_80101FDC(twinkly, 4);
            _subaddiefade_entrypoint_3(twinkly);
        }
    }
    switch (twinkly->unk70_10) {
        case 1:
            if (func_80802020_chfactorytwinklies(twinkly) != 0) {
                func_80101FDC(twinkly, 2);
            }

            break;

        case 2:
            unk_0 = func_800F3780(func_80101F24(twinkly), D_808021C0_chfactorytwinklies, 5);

            if (func_80101E14(twinkly, 0.25f) != 0) {
                func_8010D930(2, twinkly->unk70_0, twinkly->position,
                              D_80802414_chfactorytwinklies);
            }

            if (twinkly->unk64_29) {
                unk_1 = _subaddiejoy_entrypoint_9(twinkly, &twinkly->unk54, 3);
                FACTORYTWINKLIES_DATA(twinkly)->unkC = func_80801F5C_chfactorytwinklies(twinkly) * 1.4f;
                func_80102BF8(twinkly, 0.2f, 8.0f, 600.0f);
                func_8010C3A8(twinkly, 0x201025, unk_1 * unk_0);
            } else {
                if (_subaddierouteDll_entrypoint_4(twinkly) != 0) {
                    _subaddierouteDll_entrypoint_7(twinkly, &route->unk0, twinkly->rotation[1],
                                                   twinkly->unk54, 400.0f, 0x4802);
                    route->unkC = (s32) route->unk0.flags;
                }

                _subaddierouteDll_entrypoint_6(
                    twinkly, &route->unk0, route->unkC, 0x3F, 0.4f, 20, 40);
                _subaddierouteDll_entrypoint_5(twinkly, &route->unk0,
                                               route->unkC, 0.2f, 4.0f,
                                               200.0f);
                FACTORYTWINKLIES_DATA(twinkly)->unkC = func_800F15F8(
                    FACTORYTWINKLIES_DATA(twinkly)->unkC, FACTORYTWINKLIES_DATA(twinkly)->unk18, dt * 800.0f);

                if (!twinkly->unk0->unk28_13) {
                    func_8010C3A8(twinkly, 0x1325, unk_0);
                }
            }
            if (timer_reachedZero(&twinkly->unk58) != 0) {
                if (twinkly->unk50s != 0) {
                    twinkly->unk50s =
                        _chlightfader_entrypoint_1(twinkly->unk50s, 1.0f, 2);
                }

                func_80101FDC(twinkly, 3);
                FACTORYTWINKLIES_DATA(twinkly)->unk10 = 0.6f;
                twinkly->unk64_24 = 0;
            }
            break;

        case 3:
            if (!twinkly->unk64_19) {
                tmp = ml_map_f(FACTORYTWINKLIES_DATA(twinkly)->unk10, 0.0f, 0.6f, 1.0f, 0.0f);

                if (0.3f < tmp) {
                    twinkly->unk74_20 = 0;
                    func_8010D930(5, twinkly->unk70_0, twinkly->position,
                                  D_80802428_chfactorytwinklies);
                    twinkly->unk64_19 = 1;
                }
            }
            if (func_8080207C_chfactorytwinklies(twinkly) != 0) {
                actor_mark_delete(twinkly);
            }

        case 4:
            break;

        case 5:
            done = timer_reachedZero(&twinkly->unk58);
            blend = func_800F12D4(twinkly->unk58, 0.0f, 1.2f, 1.0f, 0.0f);
            twinkly->rotation[0] += time_getDelta() * 100.0f;
            twinkly->rotation[1] += time_getDelta() * 60.0f;
            tmp = time_getDelta();
            twinkly->scale =
                func_800F15F8(twinkly->scale, 1.0f, tmp + tmp);
            ml_vec3f_interpolate(twinkly->position, route->unk10, route->unk1C, blend);
            twinkly->position[1] += 80.0f * ml_sin_deg(blend * 180.0f);
            if (done != 0) {
                actor_mark_delete(twinkly);
            }
    }
    if (twinkly->unk50s != 0) {
        func_80103DFC(twinkly, pos);
        pos[1] = pos[1] + 100.0f;
        light_setPosition(twinkly->unk50s, pos);
    }
}

void func_80801D58_chfactorytwinklies(Actor *twinkly)
{
    s32 light;

    light = twinkly->unk50s;
    if (light != 0) {
        twinkly->unk50s = _chlightfader_entrypoint_1(light, 1.0f, 2);
    }
}

s32 func_80801D94_chfactorytwinklies(Actor *actor, s32 event, s32 arg)
{
    switch (event) {
        case EVENT_3E_ACTOR_TOUCHED:
            func_80801DD8_chfactorytwinklies(actor,
                                             (*(ActorMarker **) &arg)->unk18_5);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80801DD8_chfactorytwinklies(Actor *actor, s32 player)
{
    Actor *owner;
    FactoryTwinkliesMem *owner_data;
    Emitter *sfx;
    f32 pos[3];

    owner = actorList_getFromMarker(actor->unk3C);
    owner_data = actor_getAdditionalMem(owner, 0);
    sfx = func_800B53A4(12);
    func_80103DFC(actor, pos);
    func_800BABB8(sfx, pos, pos, 1.0f, D_8080243C_chfactorytwinklies);
    func_800BA3FC(sfx, D_80802478_chfactorytwinklies[FACTORYTWINKLIES_DATA(actor)->unk14]);
    func_800BA22C(sfx, 12);
    owner_data->count[player][FACTORYTWINKLIES_DATA(actor)->unk14]++;
    func_8010D930(1, actor->unk70_0, actor->position,
                  D_80802468_chfactorytwinklies);
    actor_mark_delete(actor);
}

f32 func_80801ED0_chfactorytwinklies(Actor *actor)
{
    switch (FACTORYTWINKLIES_DATA(actor)->unk14) {
        case 0:
            return rand_fBounded(800.0f, 900.0f);
        case 1:
            return rand_fBounded(600.0f, 700.0f);
        default:
            return rand_fBounded(400.0f, 500.0f);
    }
}

f32 func_80801F5C_chfactorytwinklies(Actor *twinkly)
{
    s32 colour;

    colour = FACTORYTWINKLIES_DATA(twinkly)->unk14;
    switch (colour) {
        case 0:
            return 900.0f;
        case 1:
            return 700.0f;
        default:
            return 500.0f;
    }
}

f32 func_80801FAC_chfactorytwinklies(Actor *actor)
{
    switch (FACTORYTWINKLIES_DATA(actor)->unk14) {
        case 0:
            return rand_fBounded(4.0f, 4.0f);
        case 1:
            return rand_fBounded(4.0f, 4.0f);
        default:
            return rand_fBounded(4.0f, 4.0f);
    }
}

s32 func_80802020_chfactorytwinklies(Actor *twinkly)
{
    s32 done = timer_reachedZero(&FACTORYTWINKLIES_DATA(twinkly)->unk10);
    twinkly->position[1] = func_800F12D4(FACTORYTWINKLIES_DATA(twinkly)->unk10, 0.0f, 0.6f, 0.0f, -250.0f);
    return done;
}

s32 func_8080207C_chfactorytwinklies(Actor *twinkly)
{
    s32 done = timer_reachedZero(&FACTORYTWINKLIES_DATA(twinkly)->unk10);
    twinkly->position[1] = func_800F12D4(FACTORYTWINKLIES_DATA(twinkly)->unk10, 0.0f, 0.6f, -250.0f, 0.0f);
    return done;
}
