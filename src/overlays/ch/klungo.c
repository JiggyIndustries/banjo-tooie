#include "common.h"
#include "core2/collision/dispatch.h"
#include "core2/gc/bound.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/musicplayer.h"
#include "core2/theme.h"
#include "core2/rand.h"
#include "su/baddierouteDll.h"
#include "su/deflect.h"
#include "su/expression.h"
#include "ch/baddiesetup.h"
#include "ch/introtext.h"
#include "core1/bamotor.h"
#include "ba/activeplayer.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particle.h"
#include "core2/sfx/source.h"
#include "core2/model/modelRender.h"
#include "core2/nc/camera_motor2.h"
#include "core2/map/gsworld.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actorrotation.h"
#include "core2/1EDC7B0.h"
#include "core2/actormodel.h"
#include "core2/actorfloor.h"
#include "core2/actorspline.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actorlayer.h"
#include "core2/actormove.h"
#include "core2/actorplayer.h"
#include "core2/nc/camera_nodemanager.h"
#include "core2/nc/camaim.h"
#include "gc/dialogcamera.h"
#include "gc/frontend.h"
#include "gl/cutDll.h"
#include "gl/splinefind.h"
#include "pl/camera.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/baddiefind.h"
#include "su/baddiemarker.h"
#include "su/baddieskeleton.h"
#include "su/subgame.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
} KlungoData_;

#define KLUNGO_DATA(a) ((KlungoData_ *) (a)->actorData)

extern void _susubgame_entrypoint_1(Actor *, SubGame *, s32);
typedef struct {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 unk4;
} KlungoFightEntry;
// size: 0x84
typedef struct {
    /* 0x00 */ s16 map_id;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ KlungoFightEntry unk8[10];
    /* 0x58 */ f32 unk58;
    /* 0x5C */ f32 unk5C;
    /* 0x60 */ f32 unk60;
    /* 0x64 */ f32 unk64;
    /* 0x68 */ f32 unk68;
    /* 0x6C */ f32 unk6C;
    /* 0x70 */ f32 unk70;
    /* 0x74 */ s16 unk74;
    /* 0x76 */ s16 unk76;
    /* 0x78 */ s16 unk78;
    /* 0x7A */ s16 unk7A;
    /* 0x7C */ s16 unk7C;
    /* 0x7E */ u8 unk7E[4];
    /* 0x82 */ u8 pad82[2];
} KlungoFight;
typedef union {
    f32 local_0[3];
    s32 local_1[3];
} KlungoPositionWords;
extern s32 _plcamera_entrypoint_10(s32);
extern f32 func_8010203C(Actor *, s32);
typedef struct {
    f32 position[3];
    s16 distance;
} KlungoPathPoint;
typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ u8 padA[2];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 pad13[1];
    /* 0x14 */ f32 unk14;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ s16 unk28;
    /* 0x2A */ s16 unk2A;
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ u8 pad2E[2];
    /* 0x30 */ f32 unk30[3];
    /* 0x3C */ f32 unk3C;
    /* 0x40 */ s16 unk40;
    /* 0x42 */ s16 unk42;
    /* 0x44 */ s16 unk44;
    /* 0x46 */ s16 unk46;
    /* 0x48 */ u8 unk48;
    /* 0x49 */ u8 unk49;
    /* 0x4A */ u8 pad4A[2];
    /* 0x4C */ MarkerRecord unk4C;
    /* 0x64 */ MarkerRecord unk64;
    /* 0x7C */ RouteResult unk7C;
    /* 0x88 */ SubGame unk88;
} KlungoData;
typedef union {
    s32 i;
    struct {
        s16 a;
        s16 b;
    } h;
} KlungoArg;
int func_80802480_chklungo(Actor *actor, u32 id);
void func_80802634_chklungo(Actor *actor);
void func_8080305C_chklungo(Actor *actor);
void func_80801910_chklungo(Actor *actor);
void func_808020F0_chklungo(Actor *actor, s32 fade_state);
int func_8080242C_chklungo(void);
s32 func_80802558_chklungo(Actor *actor);
void func_80802588_chklungo(Actor *actor, s32 unk_0, s32 unk_1);
void func_8080299C_chklungo(Actor *actor);
u8 func_80802DF4_chklungo(Actor *actor);
void func_80802FCC_chklungo(Actor *actor);
void func_808030A4_chklungo(Actor *actor);
int func_80803158_chklungo(Actor *actor, s32 text_id, s32 unk_0);
void func_80803208_chklungo(Actor *actor);
int func_80803304_chklungo(Actor *actor, f32 *pos);
KlungoPathPoint *func_80803390_chklungo(Actor *actor, f32 *pos);
void func_80803464_chklungo(Actor *owner, KlungoPathPoint *point, f32 *target, f32 *out);
void func_80801680_chklungo(Actor *actor, s32 unk_1);
void func_80801744_chklungo(Actor *actor, s32 dialog_id, s32 choice);
void func_80801964_chklungo(Actor *actor, s32 new_state);
void func_8080220C_chklungo(Actor *actor);
void func_80802B84_chklungo(Actor *actor, s32 kind);
s32 func_808034CC_chklungo(Actor *actor);
f32 func_808031E4_chklungo(Actor *actor);
void func_8080318C_chklungo(Actor *actor);
void func_80802B10_chklungo(Actor *actor);
void func_80802940_chklungo(Actor *actor);
void func_80802914_chklungo(Actor *actor);
void func_808028E8_chklungo(Actor *actor);
void func_80802864_chklungo(Actor *actor);
void func_80802798_chklungo(Actor *actor);
void func_808026CC_chklungo(Actor *actor);
void func_808025CC_chklungo(Actor *actor, s32 index);
void func_808018D4_chklungo(Actor *actor);
void func_80801888_chklungo(Actor *this);
s32 func_80801848_chklungo(Actor *actor, s32 arg_lo, s32 arg_hi);
void func_8080322C_chklungo(Actor *param_0, f32 param_1);
void func_80803000_chklungo(Actor *actor);
void func_80802F30_chklungo(Actor *actor);
void func_80802F58_chklungo(Actor *actor);
s32 func_808023A4_chklungo(Actor *param_0, f32 param_1, f32 param_2);
s32 func_8080231C_chklungo(Actor *param_0, f32 param_1, f32 param_2);

void func_808002D0_chklungo(Actor *actor);
void func_8080101C_chklungo(Actor *actor);
void func_808011B4_chklungo(Actor *actor, GraphicsBuffers *unk_1);
void func_8080162C_chklungo(Actor *actor);
void func_8080000C_chklungo(Actor *actor);
s32 func_80801220_chklungo(Actor *actor, s32 msg, s32 arg);

KlungoFight D_808038A0_chklungo[3] = {
    {MAP_141_SM_DIGGER_TUNNEL, FLAG_0C1_HAS_ENTERED_KLUNGO_1_FIGHT, 0x20, ASSET_707_MODEL_KLUNGO,
     {{0x12, 0x10030}, {-1, 0}, {2, 0x30}, {5, 0x10438}, {8, 0x438},
      {4, 0x438}, {0x14, 0x438}, {0xA, 0x438}, {0xC, 0x30}, {5, 0x438}},
     1.2f, 0.0f, 15.0f, 20.0f, 3.0f, 4.0f, 300.0f, ASSET_1622_DIALOG_KLUNGO_FIGHT_1_INTRO, ASSET_1623_DIALOG_KLUNGO_FIGHT_1_RETRY, ASSET_1627_DIALOG_KLUNGO_FIGHT_1_DEFEATED, ASSET_1635_DIALOG_KLUNGO_FIGHT_1_LEAVE, 4000, {222, 167, 113, 192}},
    {MAP_15B_IOH_ANOTHER_DIGGER_TUNNEL, FLAG_1BA_HAS_ENTERED_KLUNGO_2_FIGHT, 0x21, ASSET_90C_MODEL_KLUNGO_FIGHT_2,
     {{0x11, 0x10030}, {-1, 0}, {2, 0x30}, {5, 0x10438}, {8, 0x438},
      {4, 0x438}, {0x14, 0x438}, {0xA, 0x438}, {0xC, 0x30}, {5, 0x438}},
     1.0f, 0.4f, 15.0f, 20.0f, 2.0f, 3.0f, 400.0f, ASSET_1628_DIALOG_KLUNGO_FIGHT_2_INTRO, ASSET_1629_DIALOG_KLUNGO_FIGHT_2_RETRY, ASSET_162A_DIALOG_KLUNGO_FIGHT_2_DEFEATED, ASSET_1636_DIALOG_KLUNGO_FIGHT_2_LEAVE, 3000, {222, 167, 113, 192}},
    {MAP_15E_CK_GATEHOUSE, FLAG_0B7_HAS_ENTERED_KLUNGO_3_FIGHT, 0x22, ASSET_90D_MODEL_KLUNGO_FIGHT_3,
     {{0x12, 0x10030}, {0x14, 0x10031}, {2, 0x30}, {3, 0x10438}, {5, 0x438},
      {7, 0x438}, {0xB, 0x438}, {0xD, 0x438}, {0xF, 0x30}, {3, 0x438}},
     0.8f, 0.8f, 15.0f, 20.0f, 1.0f, 2.0f, 500.0f, ASSET_162B_DIALOG_KLUNGO_FIGHT_3_INTRO, ASSET_162C_DIALOG_KLUNGO_FIGHT_3_RETRY, ASSET_162D_DIALOG_KLUNGO_FIGHT_3_DEFEATED, ASSET_1637_DIALOG_KLUNGO_FIGHT_3_LEAVE, 2500, {128, 192, 192, 192}}};
s16 D_80803A2C_chklungo[8] = {19, SFX_614_UNKNOWN, 13, 179, 204, 24, 2, 0};
f32 D_80803A3C_chklungo[4] = {180.0f, 250.0f, 275.0f, 100.0f};
ActorAnimation D_80803A4C_chklungo[36] = {
    {0.0f, 0, 0},
    {7.67f, ASSET_25C_ANIM_KLUNGO_IDLE, 1},
    {0.5f, ASSET_4B2_ANIM_KLUNGO_FALL, 1},
    {0.5f, ASSET_4B2_ANIM_KLUNGO_FALL, 1},
    {0.6f, ASSET_4B3_ANIM_KLUNGO_LAND, 2},
    {7.67f, ASSET_25C_ANIM_KLUNGO_IDLE, 1},
    {7.67f, ASSET_25C_ANIM_KLUNGO_IDLE, 1},
    {7.67f, ASSET_25C_ANIM_KLUNGO_IDLE, 1},
    {7.67f, ASSET_25C_ANIM_KLUNGO_IDLE, 1},
    {5.47f, ASSET_25D_ANIM_KLUNGO_DRINK_POTION, 2},
    {7.67f, ASSET_25C_ANIM_KLUNGO_IDLE, 1},
    {2.5f, ASSET_25E_ANIM_KLUNGO_GROW, 2},
    {7.67f, ASSET_267_ANIM_KLUNGO_GROWN_IDLE, 1},
    {1.2f, ASSET_25F_ANIM_KLUNGO_GROWN_JUMP, 2},
    {0.43f, ASSET_260_ANIM_KLUNGO_GROWN_HIT, 2},
    {1.5f, ASSET_268_ANIM_KLUNGO_SHRINK, 2},
    {7.67f, ASSET_25C_ANIM_KLUNGO_IDLE, 1},
    {0.7f, ASSET_264_ANIM_KLUNGO_WALK, 1},
    {0.43f, ASSET_266_ANIM_KLUNGO_HIT, 2},
    {0.7f, ASSET_264_ANIM_KLUNGO_WALK, 1},
    {7.67f, ASSET_25C_ANIM_KLUNGO_IDLE, 1},
    {1.23f, ASSET_265_ANIM_KLUNGO_CLONE_LEFT, 66},
    {1.23f, ASSET_26A_ANIM_KLUNGO_CLONE_RIGHT, 66},
    {0.7f, ASSET_264_ANIM_KLUNGO_WALK, 0x401},
    {0.43f, ASSET_266_ANIM_KLUNGO_HIT, 2},
    {7.67f, ASSET_25C_ANIM_KLUNGO_IDLE, 0x401},
    {7.67f, ASSET_25C_ANIM_KLUNGO_IDLE, 0x401},
    {7.67f, ASSET_25C_ANIM_KLUNGO_IDLE, 1},
    {1.17f, ASSET_261_ANIM_KLUNGO_THROW, 1},
    {3.03f, ASSET_262_ANIM_KLUNGO_DEFEATED, 2},
    {3.03f, ASSET_262_ANIM_KLUNGO_DEFEATED, 132},
    {3.03f, ASSET_262_ANIM_KLUNGO_DEFEATED, 132},
    {0.5f, ASSET_263_ANIM_KLUNGO_DEFEATED_EXIT, 2},
    {7.67f, ASSET_25C_ANIM_KLUNGO_IDLE, 1},
    {7.67f, ASSET_25C_ANIM_KLUNGO_IDLE, 1},
    {0.7f, ASSET_264_ANIM_KLUNGO_WALK, 1},
};
ActorData D_80803B6C_chklungo = {MARKER_0B3_KLUNGO, PROP_41E_KLUNGO, 0xFFFF, 1, D_80803A4C_chklungo, func_808002D0_chklungo, func_8080101C_chklungo,
    func_808011B4_chklungo, 0, 0, 2.0f, 0, 0, {{4, 1377}}, func_8080162C_chklungo,
    func_80108ED0, 0xA0, 0, func_8080000C_chklungo, actor_new, {{-32736, 5124}},
    func_80801220_chklungo, NULL};
s16 D_80803BB4_chklungo[6] = {19, SFX_567_GRUNTLING_NOISE_1, 10, 179, 2, 0};
s16 D_80803BC0_chklungo[8] = {19, SFX_615_KLUNGO_GROWN_JUMP, 13, 243, 268, 24, 2, 0};
s16 D_80803BD0_chklungo[8] = {19, SFX_4F8_UNKNOWN, 10, 179, 24, 2, 0, 0};
s16 D_80803BE0_chklungo[6] = {19, SFX_4A2_SHWOOP, 24, 2, 0, 0};
s16 D_80803BEC_chklungo[8] = {19, SFX_49C_CROC_BITE, 10, 179, 24, 2, 0, 0};
s16 D_80803BFC_chklungo[8] = {19, SFX_434_GULPING, 10, 179, 24, 2, 0, 0};
s16 D_80803C0C_chklungo[8] = {19, SFX_5BA_TWINKLY_DEATH, 13, 243, 268, 24, 2, 0};
f32 D_80803C1C_chklungo[4] = {0.43f, 0.5f, 0.6f, -1.0f};
f32 D_80803C2C_chklungo[4] = {0.81f, 0.88f, 0.95f, -1.0f};
s16 D_80803C3C_chklungo[12] = {19, SFX_417_HITTING_AN_ENEMY_3, 22, 18000, 13, 243, 268, 1, 800, 7500, 0, 0};
f32 D_80803C54_chklungo[6] = {0.06f, 0.15f, 0.24f, 0.53f, 0.61f, -1.0f};
s16 D_80803C6C_chklungo[4] = {19, SFX_417_HITTING_AN_ENEMY_3, 2, 0};
s16 D_80803C74_chklungo[8] = {19, SFX_614_UNKNOWN, 10, 179, 24, 2, 0, 0};
s16 D_80803C84_chklungo[10] = {774, 19, SFX_4F7_UNKNOWN, 13, 140, 166, 24, 2, 17, 0};
s16 D_80803C98_chklungo[8] = {19, SFX_4F8_UNKNOWN, 13, 192, 217, 24, 2, 0};
s16 D_80803CA8_chklungo[8] = {19, SFX_4ED_APPEAR, 13, 192, 217, 2, 0, 0};
s16 D_80803CB8_chklungo[4] = {19, SFX_417_HITTING_AN_ENEMY_3, 2, 0};
s16 D_80803CC0_chklungo[26] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 43, 384, 512, 34, 384, 512, 896, 1024, 21, 0, 153, 39, -100, -100, 100, 100, 25, 0, 7,
    45, 250, 350, 282, 0
};
s16 D_80803CF4_chklungo[8] = {19, SFX_413_EXPLOSION_1, 24, 13, 192, 217, 2, 0};
u8 D_80803D04_chklungo[6][3] = {{1, 2, 3}, {1, 3, 2}, {2, 1, 3}, {2, 3, 1}, {3, 2, 1}, {3, 1, 2}};
s16 D_80803D18_chklungo[8] = {19, SFX_5FF_DISAPPEAR, 13, 217, 243, 24, 2, 0};
s16 D_80803D28_chklungo[8] = {19, SFX_4B0_XMAS_LIGHTS_FLICKERING, 13, 243, 268, 2, 0, 0};
f32 D_80803D38_chklungo[6] = {0.0f, 0.5f, -1.0f, 0.0f, 0.0f, 0.0f};

ActorData* chklungo_entrypoint_0(void)
{
    return &D_80803B6C_chklungo;
}
// Spawn: picks the fight from the map, skips it if already defeated
void func_8080000C_chklungo(Actor *actor)
{
    KlungoData *state;
    s32 player;
    state = actor_getAdditionalMem(actor, 0);
    state->unk8 = func_8080242C_chklungo();
    if (flag_getValue(state->unk8 + FLAG_318_KLUNGO_1_DEFEATED) != 0) {
        actor_mark_delete(actor);
        return;
    }
    if (_glcutDll_entrypoint_20() != 0) {
        func_801032B0(actor, ASSET_90C_MODEL_KLUNGO_FIGHT_2, 0);
        func_80801964_chklungo(actor, 0xA);
        return;
    }
    func_80109FE8(actor, 0);
    _subaddierouteDll_entrypoint_3(actor, &state->unk7C, actor->position);
    _susubgame_entrypoint_0(actor, (&state->unk88), 0);
    _susubgame_entrypoint_12((&state->unk88), D_80803A3C_chklungo);
    _susubgame_entrypoint_1(actor, (&state->unk88), 0xC);
    func_808020F0_chklungo(actor, 0);
    KLUNGO_DATA(actor)->unkC =
        D_808038A0_chklungo[state->unk8].unk70;
    state->unk2 = 1;
    state->unk4 = 0;
    state->unk0 = state->unk2;
    state->unk10 = func_80802DF4_chklungo(actor);
    if (state->unk8 == 0) {
        state->unk22 = 0;
    } else {
        state->unk22 = 1;
    }
    if (actor->unk78_5) {
        actor->unk70_24 = 1;
        state->unk2C = _glsplinefind_entrypoint_0(PROP_3A1_LEAVE_PATH_START, state->unk30);
        _subaddiemarker_entrypoint_0(actor, PROP_3A1_LEAVE_PATH_START, &state->unk4C, 1);
        _subaddiemarker_entrypoint_0(actor, PROP_154_POINT_A_UNKNOWN, (&state->unk64), 1);
        if (flag_getValue(D_808038A0_chklungo[state->unk8].unk2) !=
            0) {
            player = character_getActiveIndex();
            state->unk2A = 1;
            func_800F608C(player, 1);
            func_800F8294(player, state->unk64.position);
            func_800F497C(player);
            _plcamera_entrypoint_8(player);
            func_80802588_chklungo(actor, 2, 1);
            func_80803158_chklungo(
                actor, D_808038A0_chklungo[state->unk8].unk76,
                0xE);
            func_80801964_chklungo(actor, 8);
            state->unk42 = 1;
            return;
        }
        if (game_isReplayMinigame() != 0) {
            if (state->unk8 == 2) {
                func_80803158_chklungo(actor, ASSET_1633_DIALOG_KLUNGO_FIGHT_3_EMPTY_ROOM, 0x44);
                func_80801964_chklungo(actor, 2);
            }
            func_80801964_chklungo(actor, 5);
            return;
        }
        _chintrotext_entrypoint_2(1);
        if (state->unk8 == 2) {
            func_80801964_chklungo(actor, 2);
        }
    }
}

// Update: per-state behaviour, state in actor->unk70_10
void func_808002D0_chklungo(Actor *actor)
{
    extern s16 D_80803BB4_chklungo[6];

    KlungoData *state;
    ExpressionState *expression;
    f32 dt;
    f32 home_y;
    f32 progress;
    f32 scale;
    f32 blend;
    f32 target[3];
    f32 unk_0;
    f32 angle;

    state = actor_getAdditionalMem(actor, 0);
    expression = actor_getAdditionalMem(actor, 1);

    timer_reachedZero(&state->unkC);
    func_8080220C_chklungo(actor);

    switch (actor->unk70_10) {
        case 1:
            func_80801888_chklungo(actor);
            func_80801910_chklungo(actor);
            func_808026CC_chklungo(actor);

            if (func_8010CA74(actor->position, D_808038A0_chklungo[state->unk8].unk7C)) {
                if (character_includedInTransformMask(character_getActiveIndex(), 1)) {
                    func_80801964_chklungo(actor, 5);
                }
            }
            break;

        case 2:
            func_80801888_chklungo(actor);

            if (func_8010CA74(actor->position, D_808038A0_chklungo[state->unk8].unk7C)) {
                if (character_includedInTransformMask(character_getActiveIndex(), 1)) {
                    func_80803158_chklungo(actor, ASSET_1633_DIALOG_KLUNGO_FIGHT_3_EMPTY_ROOM, 0x44);
                    func_80801964_chklungo(actor, 5);
                }
            }
            break;

        case 3:
            dt = time_getDelta();

            KLUNGO_DATA(actor)->unk1C -= dt * 1000.0f;

            actor->position[1] += dt * KLUNGO_DATA(actor)->unk1C;

            home_y = state->unk3C;

            if (actor->position[1] < home_y) {
                actor->position[1] = home_y;
                func_80801964_chklungo(actor, 4);
                func_80802940_chklungo(actor);
            }
            break;

        case 4:
            if (func_80101DDC(actor)) {
                func_80801964_chklungo(actor, 8);
            }
            break;

        case 5:
            if (state->unk40 != 0) {
                break;
            }

        case 6:
        case 8:
            func_80801888_chklungo(actor);
            func_808026CC_chklungo(actor);
            break;

        case 27:
            func_808026CC_chklungo(actor);
            break;

        case 7:
            func_80801888_chklungo(actor);
            func_808026CC_chklungo(actor);

            if (!flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTRO_TEXT)) {
                func_80802588_chklungo(actor, 3, 1);

                func_80803158_chklungo(
                    actor,
                    D_808038A0_chklungo[state->unk8].unk74, 0xE);

                func_80801964_chklungo(actor, 8);
            }
            break;

        case 9:
            func_80802634_chklungo(actor);

            if (func_80101DDC(actor)) {
                func_800FDC28(0xB);

                flag_setValueTrue(
                    D_808038A0_chklungo[state->unk8].unk2);

                _gcfrontend_entrypoint_9(
                    D_808038A0_chklungo[state->unk8].unk4);

                flag_setValueTrue(state->unk10 - 1 + GFLAG_C08_KLUNGO_GROWTH_POTION_SEEN);

                switch (state->unk10) {
                    case 1:
                        func_80801964_chklungo(actor, 0xB);
                        func_80803158_chklungo(actor, ASSET_1624_DIALOG_KLUNGO_GROWTH_POTION, 4);
                        break;
                    case 2:
                        func_80801964_chklungo(actor, 0x10);
                        func_80803158_chklungo(actor, ASSET_1625_DIALOG_KLUNGO_INVISIBILITY_POTION, 4);
                        break;
                    case 3:
                        func_80801964_chklungo(actor, 0x14);
                        func_80803158_chklungo(actor, ASSET_1626_DIALOG_KLUNGO_CLONE_POTION, 4);
                }
            }
            break;

        case 10:
            func_808026CC_chklungo(actor);
            break;

        case 11:
            progress = func_80101F24(actor);

            scale = func_800F12D4(progress, 0.0f, 1.0f, 1.0f, 2.5f);

            scale *= actor->scale;

            func_8008FB58(actor->position, scale * 80.0f, scale * 100.0f);

            func_80802864_chklungo(actor);

            if (func_80101DDC(actor)) {
                state->unkC = rand_fBounded(
                    D_808038A0_chklungo[state->unk8].unk60,
                    D_808038A0_chklungo[state->unk8].unk64);

                func_80802558_chklungo(actor);
                func_80801964_chklungo(actor, 0xC);
            }
            break;

        case 12:
            func_80801888_chklungo(actor);
            func_808026CC_chklungo(actor);

            if (state->unkC == 0.0f) {
                func_808018D4_chklungo(actor);
                func_80801964_chklungo(actor, 0xF);

                if (state->unk49 == 0) {
                    state->unk49 = 1;
                    func_808025CC_chklungo(actor, 4);
                }
            } else if (timer_reachedZero(&actor->unk58)) {
                func_80801964_chklungo(actor, 0xD);
            }
            break;

        case 13:
            progress = func_80101F24(actor);

            blend = func_800F12D4(progress, 0.0f, 0.5f, 0.0f, 1.0f);

            ml_vec3f_interpolate(actor->position, KLUNGO_DATA(actor)->unk10, KLUNGO_DATA(actor)->unk0,
                          blend);

            func_80802B10_chklungo(actor);

            if (func_80101DDC(actor)) {
                if (state->unkC == 0.0f) {
                    func_808018D4_chklungo(actor);
                    func_80801964_chklungo(actor, 0xF);

                    if (state->unk49 == 0) {
                        state->unk49 = 1;
                        func_808025CC_chklungo(actor, 4);
                    }
                } else {
                    func_80801964_chklungo(actor, 0xC);
                }
            }
            break;

        case 14:
            if (func_80101DDC(actor)) {
                func_80801964_chklungo(actor, 0xF);
            }
            break;

        case 15:
            func_808028E8_chklungo(actor);

            if (state->unk12 != 0) {
                func_80801910_chklungo(actor);
            }

            if (func_80101DDC(actor)) {
                if (state->unk12 != 0) {
                    func_80801964_chklungo(actor, 0x1D);
                } else {
                    if (state->unk22 != 0) {
                        func_80802558_chklungo(actor);
                    }

                    func_80801964_chklungo(actor, 0x1C);
                }
            }
            break;

        case 16:
            func_808026CC_chklungo(actor);

            if (_subaddiefade_entrypoint_0(actor) == 0) {
                func_80802558_chklungo(actor);

                state->unkC = rand_fBounded(
                    D_808038A0_chklungo[state->unk8].unk60,
                    D_808038A0_chklungo[state->unk8].unk64);

                func_80801964_chklungo(actor, 0x11);
            }
            break;

        case 17:
            func_8080318C_chklungo(actor);
            func_80803208_chklungo(actor);

            if (state->unkC == 0.0f) {
                func_808020F0_chklungo(actor, 5);
                func_80801964_chklungo(actor, 0x1C);
            }

            unk_0 = func_808031E4_chklungo(actor);

            _subaddierouteDll_entrypoint_7(actor, &state->unk7C,
                                           actor->rotation[1],
                                           actor->unk54, unk_0, 0x4802);

            _subaddierouteDll_entrypoint_6(actor, &state->unk7C, state->unk7C.flags, 0x3F,
                                           0.7f, 0x28, 0x64);

            _subaddierouteDll_entrypoint_5(actor, &state->unk7C, state->unk7C.flags,
                                           0.15f, 4.0f, 120.0f);

            func_8010B990(actor, 0x1305);
            break;

        case 18:
            if (func_80101DDC(actor)) {
                if (state->unk12 != 0) {
                    func_80801964_chklungo(actor, 0x1D);
                } else {
                    func_80802558_chklungo(actor);
                    func_80801964_chklungo(actor, 0x1C);
                }
            }
            break;

        case 19:
            ml_vec3f_clear(target);

            actor->unk54 = func_80102D78(actor, target);

            _subaddierouteDll_entrypoint_5(actor, &state->unk7C, 0, 0.15f, 4.0f, 120.0f);

            func_8010B990(actor, 0x1305);
            func_80803208_chklungo(actor);

            if (func_808034CC_chklungo(actor)) {
                func_80109FE8(actor, 1);
                func_80801964_chklungo(actor, 0x14);
            }
            break;

        case 20:
            func_808026CC_chklungo(actor);
            break;

        case 21:
        case 22:
            func_80802914_chklungo(actor);

            if (func_80101DDC(actor)) {
                if (!_subaddieskeleton_entrypoint_0(actor, 3, actor->position) ||
                    func_800CBD84(actor->position) == -1) {
                    if (actor->unk70_10 == 0x15) {
                        angle = 90.0f;
                    } else {
                        angle = -90.0f;
                    }

                    ml_translateAngleDist(actor->position,
                                  actor->rotation[1] + angle, 150.0f);
                }

                event_sendToActorsOfType(PROP_41E_KLUNGO, EVENT_0A_TRIGGER, 0);
                func_80801964_chklungo(actor, 0x17);
            }
            break;

        case 23:
            func_8080318C_chklungo(actor);
            func_80803208_chklungo(actor);

            if (state->unkC == 0.0f && state->unk1A == 0) {
                event_sendToActorsOfType(PROP_41E_KLUNGO, EVENT_2C_REMOVE, 0);
            }

            unk_0 = func_808031E4_chklungo(actor);

            _subaddierouteDll_entrypoint_7(actor, &state->unk7C,
                                           actor->rotation[1],
                                           actor->unk54, unk_0, 0x4802);

            _subaddierouteDll_entrypoint_6(actor, &state->unk7C, state->unk7C.flags, 0x3F,
                                           0.6f, 0x28, 0x3C);

            _subaddierouteDll_entrypoint_5(actor, &state->unk7C, state->unk7C.flags,
                                           0.15f, 4.0f, 120.0f);

            func_8010B990(actor, 0x1325);
            break;

        case 24:
            if (func_80101DDC(actor)) {
                func_80801964_chklungo(actor, state->unk12 ? 0x1D : 0x1A);
            }
            break;

        case 26:
            func_80801888_chklungo(actor);
            func_808026CC_chklungo(actor);

            if (_subaddiefind_entrypoint_9(PROP_41E_KLUNGO) == 1) {
                func_80109FE8(actor, 1);
                func_80801964_chklungo(actor, 0x1C);
            }
            break;

        case 28:
            func_80801888_chklungo(actor);

            if (func_80101E14(actor, 0.75f)) {
                actor_queueSpawnCall(actor, 0);
            }

            if (state->unk6 == 1) {
                state->unk6 = state->unk6 + 1;
            }

            if (func_80101E14(actor, 0.999f)) {
                state->unk2 = state->unk2 - 1;

                if (state->unk2 == 0) {
                    switch (state->unk10) {
                        case 1:
                            func_80801964_chklungo(actor, 0xB);
                            break;
                        case 2:
                            func_80801964_chklungo(actor, 0x10);
                            break;
                        case 3:
                            func_80801964_chklungo(actor,
                                                   func_808034CC_chklungo(actor) ? 0x14 : 0x13);
                    }

                    event_sendToActorsOfType(PROP_421_KLUNGO_FORCE_FIELD, EVENT_2C_REMOVE, 0);
                    state->unk44 = 0;
                }

                state->unk6 = 0;
            }
            break;

        case 29:
            func_80801910_chklungo(actor);
            func_80802798_chklungo(actor);

            if (func_80101DDC(actor)) {
                func_80801964_chklungo(actor, 0x1E);
            }
            break;

        case 31:
            func_80801910_chklungo(actor);

            if (timer_reachedZero(&actor->unk58)) {
                func_80801964_chklungo(actor, 0x20);
            }
            break;

        case 32:
            func_80801910_chklungo(actor);

            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80803BB4_chklungo,
                                             0.2f);

            if (func_80101DDC(actor)) {
                func_80801964_chklungo(actor, 0x21);
            }
            break;

        case 33:
            func_80801910_chklungo(actor);
            func_808026CC_chklungo(actor);

            if (timer_reachedZero(&actor->unk58)) {
                func_80801964_chklungo(actor, 0x22);
            }
            break;

        case 34:
            func_808026CC_chklungo(actor);
            func_80801910_chklungo(actor);
            break;

        case 35:
            func_80801910_chklungo(actor);

            state->unk20 = state->unk20 + 1;

            if (state->unk20 == 1) {
                angle = state->unk4C.rotation;

                actor->unk54 = angle;
                actor->rotation[1] = angle;

                ml_vec3f_copy(actor->position, state->unk30);

                func_801058C4(actor, state->unk2C, 3e+02f, 1);

                func_80105BAC(actor);
            }
    }

    func_808030A4_chklungo(actor);

    if (expression != 0) {
        if (func_801022E4(actor) != 0x264) {
            _suexpression_entrypoint_18(expression, 1);
        }

        _suexpression_entrypoint_10(expression, actor->unk0, 0);
    }
}

// Free: on defeat, leaves via the replay menu or starts the Cauldron Keep cutscene
void func_8080101C_chklungo(Actor *actor)
{
    ExpressionState *expression;

    expression = actor_getAdditionalMem(actor, 1);
    func_80105834(actor);
    func_80803208_chklungo(actor);
    func_80801910_chklungo(actor);
    if (func_80105A5C(actor)) {
        func_80802558_chklungo(actor);
        if (game_isReplayMinigame()) {
            _gcfrontend_entrypoint_10();
        } else if (((KlungoData *) actor_getAdditionalMem(actor, 0))->unk8 == 2) {
            _glcutDll_entrypoint_6(0x15D, 0x5B);
        }
        actor_mark_delete(actor);
    }
    if (expression)
        _suexpression_entrypoint_10(expression, actor->unk0, 0);
}

// Extra draw effects (fade overlay)
void func_808010E0_chklungo(Actor *actor, s32 unk_1)
{
    KlungoData *state;

    state = actor_getAdditionalMem(actor, 0);
    actor_predrawMethod(actor);
    switch (actor->unk70_10) {
        case 9:
            modelRender_setAppendageVisibility(3, state->unk10);
            break;
        case 0x1C:
            modelRender_setAppendageVisibility(3, state->unk6 == 2 ? 0 : 4);
            break;
        default:
            modelRender_setAppendageVisibility(3, 0);
            break;
    }
    if (state->unk1A) {
        modelRender_setEnvColor(0xE0, 0xE0, 0xFF, _subaddiefade_entrypoint_0(actor));
    }
}

void func_808011B4_chklungo(Actor *actor, GraphicsBuffers *unk_1)
{
    switch (actor->unk70_10) {
        case 0xD:
        case 0x15:
        case 0x16:
            func_800DF440(0);
            break;
        default:
            func_800DF440(1);
    }
    actor_drawWithPreDraw(actor, actor_sendPreDrawEvent);
}

// Message handler: returns 1 if handled, 0 if not
s32 func_80801220_chklungo(Actor *actor, s32 msg, s32 arg)
{
    KlungoData *state;
    ExpressionState *expression;
    KlungoArg *arg_ptr;

    state = actor_getAdditionalMem(actor, 0);
    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            arg_ptr = (KlungoArg *) &arg;
            func_80801744_chklungo(actor, arg_ptr->h.a, arg_ptr->h.b);
            break;
        case EVENT_0B_CAMERA_PATH_ENDED:
            switch (func_80802480_chklungo(actor, arg)) {
                case 2:
                    func_80801964_chklungo(actor, 9);
                    return 4;
                case 6:
                    func_80801964_chklungo(actor, 0x1F);
                    return 4;
            }
            return 3;
        case EVENT_40_ACTOR_KILLED:
            arg_ptr = (KlungoArg *) &arg;
            func_80801680_chklungo(actor, arg_ptr->i);
            break;
        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_80802B84_chklungo(actor, arg);
            break;
        case EVENT_2C_REMOVE:
            if (state->unk1A) {
                func_80801964_chklungo(actor, 0x19);
                break;
            }
            func_8010A800(actor, 0);
            if (arg) {
                break;
            }
            if (state->unk28 == 0) {
                state->unk28 = 1;
                func_80803158_chklungo(actor, ASSET_1631_DIALOG_KLUNGO_INVISIBILITY_TAUNT, 0x44);
            }
            func_80801964_chklungo(actor, 0x1A);
            break;
        case EVENT_0A_TRIGGER:
            if (state->unk1A) {
                return 0;
            }
            if (state->unk1C == 0) {
                func_80802558_chklungo(actor);
                func_80801964_chklungo(actor, 0x17);
                func_8010A800(actor, 0);
                return 0;
            }
            state->unk1C--;
            actor_queueSpawnCall(actor, 2);
            break;
        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_80803A3C_chklungo, actor->scale);
            break;
        case EVENT_32_PLAYER_GOTO_DONE:
            if (state->unk40 == 0) {
                func_80801964_chklungo(actor, 7);
            }
            break;
        case EVENT_57_DIALOG_CAMERA_REQUEST:
            return func_80801848_chklungo(actor, arg & 0xFFFF,
                                          (arg & 0xFFFF0000) >> 16);
        case EVENT_95_ACTOR_SPAWNED:
            func_801032B0(actor, D_808038A0_chklungo[state->unk8].unk6, 0);
            if (state->unk2A) {
                func_800FDC28(1);
                state->unk2A = 0;
            }
            _subaddierouteDll_entrypoint_1(actor);
            break;
        case EVENT_29_MODEL_LOADED:
            if (state->unk1A == 0) {
                expression = _suexpression_entrypoint_7(actor, 1, 0xAB);
                _suexpression_entrypoint_12(expression, 70.0f, 30.0f);
                _suexpression_entrypoint_17(expression, 1000);
            }
            break;
        case EVENT_2A_MODEL_UNLOADED:
            if (state->unk1A == 0) {
                _suexpression_entrypoint_8(actor, 1);
            }
            break;
        case EVENT_1F_ACTOR_PRE_DRAW:
            arg_ptr = (KlungoArg *) &arg;
            func_808010E0_chklungo(actor, arg_ptr->i);
            break;
        case EVENT_96_PLAYER_RESPAWN:
            if (state->unk1A || !game_isReplayMinigame()) {
                return 0;
            }
            func_80803158_chklungo(actor, ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN, 0x4E);
            break;
        case EVENT_9F_PLAYER_DIED:
            if (state->unk1A) {
                func_80801964_chklungo(actor, 0x19);
                return 0;
            }
            func_800FDC28(0);
            func_80801964_chklungo(actor, 8);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_8080162C_chklungo(Actor *actor)
{
    KlungoData *state;

    state = actor_getAdditionalMem(actor, 0);
    func_80802FCC_chklungo(actor);
    func_80802558_chklungo(actor);
    if (state->unk1A == 0) {
        _suexpression_entrypoint_8(actor, 1);
    }
}

void func_80801680_chklungo(Actor *actor, s32 unk_1)
{
    KlungoData *state;

    state = actor_getAdditionalMem(actor, 0);
    switch (actor->unk70_10) {
        case 12:
        case 13:
            func_80801964_chklungo(actor, 14);
            break;
        case 16:
        case 17:
            func_80801964_chklungo(actor, 18);
            break;
        case 23:
            if (state->unk1A == 0) {
                func_80801964_chklungo(actor, 24);
                comusic_playTrack(14);
                event_sendToActorsOfType(PROP_41E_KLUNGO, EVENT_2C_REMOVE, 1);
            } else {
                comusic_playTrack(15);
                event_sendToActorsOfType(PROP_41E_KLUNGO, EVENT_2C_REMOVE, 0);
            }
    }
}

// Dialog finished: switches state depending on the dialog id
void func_80801744_chklungo(Actor *actor, s32 dialog_id, s32 choice)
{
    switch (dialog_id) {
        case 0x1622:
        case 0x1623:
        case 0x1628:
        case 0x1629:
        case 0x162B:
        case 0x162C:
            func_80801964_chklungo(actor, 6);
            break;
        case 0x1627:
        case 0x162A:
        case 0x162D:
            func_80801964_chklungo(actor, 35);
            break;
        case 0x162F:
            func_80802558_chklungo(actor);
            func_80801964_chklungo(actor, 28);
            break;
        case 0x1633:
            func_80803158_chklungo(actor, ASSET_1634_DIALOG_KLUNGO_FIGHT_3_APPEAR, 0x4E);
            func_808025CC_chklungo(actor, 1);
            func_80801964_chklungo(actor, 3);
            break;
        case 0x1634:
            func_80801964_chklungo(actor, 7);
            break;
        case 0xCEB:
            if (choice > 0)
                _gcfrontend_entrypoint_11();
            else
                _gcfrontend_entrypoint_10();
        case 0x1624:
        case 0x1625:
        case 0x1626:
        case 0x1630:
        case 0x1631:
        case 0x1632:
        case 0x1635:
        case 0x1636:
        case 0x1637:
            break;
        default:
            func_80801964_chklungo(actor, 1);
    }
}

s32 func_80801848_chklungo(Actor *actor, s32 arg_lo, s32 arg_hi)
{
    KlungoData *state = actor_getAdditionalMem(actor, 0);
    return _susubgame_entrypoint_3(actor, &state->unk88, arg_lo, arg_hi);
}

void func_80801888_chklungo(Actor *this)
{
    f32 target[3];

    func_8010D600(target);
    this->unk54 = func_80102D78(this, target);
    func_80102BF8(this, 0.15f, 4.0f, 200.0f);
}

void func_808018D4_chklungo(Actor *actor)
{
    f32 target[3];
    f32 yaw;

    ml_vec3f_clear(target);
    yaw = func_80102D78(actor, target);
    actor->unk54 = yaw;
    actor->rotation[1] = yaw;
}

void func_80801910_chklungo(Actor *actor)
{
    _sudeflect_entrypoint_0(actor->position, actor->scale * 100.0f,
                            actor->scale * 130.0f, 2);
}

// Enters new_state and runs its entry actions.
void func_80801964_chklungo(Actor *actor, s32 new_state)
{
    extern s16 D_80803A2C_chklungo[8];
    extern s16 D_80803BC0_chklungo[8];
    extern s16 D_80803BD0_chklungo[8];

    s32 prev_state;
    s32 unk_0;
    s32 unk_1;
    KlungoData *data;
    s32 camera;
    f32 side;

    prev_state = actor->unk70_10;
    unk_0 = 0;
    unk_1 = 0;

    data = actor_getAdditionalMem(actor, 0);

    func_80102424(actor, new_state);
    func_8080305C_chklungo(actor);

    switch (new_state) {
        case 2:
            data->unk3C = actor->position[1];
            data->unk40 = 1;
            actor->position[1] += 2500.0f;
            break;

        case 5:
            camera = character_getActiveIndex();

            func_808025CC_chklungo(actor, 0);
            func_800F497C(camera);
            func_800F49A8(camera, 1);

            func_800F49D4(camera, actor_sendGotoDone,
                          actor->unk0);

            func_800F4A58(camera, &data->unk64, data->unk40 ? 0xDC : 0x12C);

            func_800FDC28(1);
            break;

        case 6:
            if (data->unk42 != 0) {
                func_80801964_chklungo(actor, 9);
            } else {
                func_808025CC_chklungo(actor, 2);
            }

            event_sendToActorsOfType(PROP_41F_KLUNGO_FIGHT_DOOR_1, EVENT_08_DEACTIVATE, 0);
            break;

        case 7:
            _chintrotext_entrypoint_1(ASSET_18B9_DIALOG_BOSS_NAMES, data->unk8 + 0xB, 1, 0);
            break;

        case 9:
            func_808025CC_chklungo(actor, 3);
            break;

        case 12:
            actor->unk58 =
                rand_fBounded(D_808038A0_chklungo[data->unk8].unk68,
                              D_808038A0_chklungo[data->unk8].unk6C);

            if (prev_state == 0xB) {
                actor->unk58 = 1.0f;
            }

            unk_0 = 1;
            break;

        case 13:
            side = 0.0f;
            switch (data->unk8) {
                case 0:
                    side = -1.0f;
                    break;
                case 1:
                    break;
                case 2:
                    side = 1.0f;
                    break;
            }

            _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80803BC0_chklungo);

            func_8080322C_chklungo(actor, side);

            ml_vec3f_copy(KLUNGO_DATA(actor)->unk10, actor->position);

            unk_0 = 1;
            break;

        case 14:
            data->unk4 = data->unk4 + 1;

            if (data->unk4 == 3) {
                data->unk12 = 1;
            }

            if (data->unk49 == 0 || data->unk12 != 0) {
                data->unk49 = 1;
                func_808018D4_chklungo(actor);
                func_808025CC_chklungo(actor, 4);
            }

            func_80802FCC_chklungo(actor);

            _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80803A2C_chklungo);
            break;

        case 15:
            if (prev_state != 0xE && data->unk26 == 0) {
                func_80803158_chklungo(actor, ASSET_1632_DIALOG_KLUNGO_POTION_WEAR_OFF, 0x44);

                data->unk26 = 1;
            }
            break;

        case 16:
            func_80802F30_chklungo(actor);
            func_808020F0_chklungo(actor, 1);
            break;

        case 17:
            KLUNGO_DATA(actor)->unkC =
                D_808038A0_chklungo[data->unk8].unk70;

            actor->unk54 = actor->rotation[1];

            unk_0 = 1;
            break;

        case 18:
            data->unk4 = data->unk4 + 1;

            if (data->unk4 == 3) {
                data->unk12 = 1;
            }

            func_80802FCC_chklungo(actor);

            _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80803A2C_chklungo);

            func_808020F0_chklungo(actor, 5);
            break;

        case 19:
        case 26:
            func_80109FE8(actor, 0);
            break;

        case 20:
            switch (data->unk4) {
                case 0:
                    data->unk1C = 1;
                    break;
                case 1:
                    data->unk1C = 2;
                    break;
                case 2:
                    data->unk1C = 3;
                    break;
            }

            data->unk1C = data->unk1C - 1;

            actor_queueSpawnCall(actor, 2);
            func_8010A800(actor, 2);
            break;

        case 23:
            data->unkC =
                rand_fBounded(D_808038A0_chklungo[data->unk8].unk60,
                              D_808038A0_chklungo[data->unk8].unk64);

            unk_0 = 1;
            break;

        case 24:
            data->unk4 = data->unk4 + 1;

            if (data->unk4 == 3) {
                data->unk12 = 1;
            }

            func_80802FCC_chklungo(actor);

            _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80803A2C_chklungo);
            break;

        case 25:
            actor_disableCollision(actor);
            _subaddiefade_entrypoint_3(actor);
            func_8010A800(actor, 2);
            break;

        case 28:
            if (data->unk22 == 0) {
                func_80801964_chklungo(actor, 0x1B);
                func_808025CC_chklungo(actor, 9);

                func_80803158_chklungo(actor, ASSET_162F_DIALOG_KLUNGO_MAGIC_SHIELD, 0xE);

                actor_queueSpawnCall(actor, 1);

                data->unk22 = 1;
            } else {
                unk_1 = 1;

                if (!flag_getValue(FLAG2_685_ANTI_TAMPER_KLUNGO_3)) {
                    switch (data->unk4) {
                        case 0:
                            data->unk0 = data->unk2 = 3;
                            break;
                        case 1:
                            data->unk0 = data->unk2 = 5;
                            break;
                        case 2:
                            data->unk0 = data->unk2 = 7;
                    }
                } else {
                    data->unk2 = 10000;
                    data->unk0 = data->unk2;
                }

                data->unk6 = 0;

                if (data->unk44 == 0) {
                    actor_queueSpawnCall(actor, 1);
                }
            }
            break;

        case 29:
            func_800FDC28(0);
            func_80802FCC_chklungo(actor);

            _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80803BD0_chklungo);

            func_808018D4_chklungo(actor);
            func_808025CC_chklungo(actor, 5);
            actor_disableCollision(actor);

            event_sendToActorsOfType(PROP_423_KLUNGO_PHIAL_TRAIL, EVENT_4F_FINISHED, 0);

            flag_setValueTrue(data->unk8 + FLAG_318_KLUNGO_1_DEFEATED);
            break;

        case 30:
            func_808025CC_chklungo(actor, 6);
            event_sendToActorsOfType(PROP_41F_KLUNGO_FIGHT_DOOR_1, EVENT_07_ACTIVATE, 0);
            event_sendToActorsOfType(PROP_420_KLUNGO_FIGHT_DOOR_2, EVENT_07_ACTIVATE, 0);
            break;

        case 31:
            func_808025CC_chklungo(actor, 7);
            actor->unk58 = 1.4f;
            break;

        case 33:
            actor->unk58 = 3.0f;
            break;

        case 34:
            func_80802588_chklungo(actor, 3, 1);

            func_80803158_chklungo(
                actor, D_808038A0_chklungo[data->unk8].unk78, 0xE);
            break;

        case 35:
            func_808025CC_chklungo(actor, 8);

            func_80803158_chklungo(
                actor, D_808038A0_chklungo[data->unk8].unk7A, 0x44);
    }

    func_80109FE8(actor, unk_0);

    if (unk_1 != 0) {
        func_80803000_chklungo(actor);
    }
}

// Sets the fade state; states 2 and 4 pick a random wait time.
void func_808020F0_chklungo(Actor *actor, s32 fade_state)
{
    KlungoData *data;
    data = actor_getAdditionalMem(actor, 0);
    data->unk18 = fade_state;

    switch (fade_state) {
        case 0:
            _subaddiefade_entrypoint_1(actor, 255);
            break;
        case 2:
            switch (data->unk8) {
                case 0:
                    data->unk14 = rand_fBounded(1.0f, 2.0f);
                    break;
                case 1:
                    data->unk14 = rand_fBounded(2.0f, 3.0f);
                    break;
                case 2:
                    data->unk14 = rand_fBounded(3.0f, 4.0f);
                    break;
            }
            break;
        case 4:
            data->unk14 = rand_fBounded(1.5f, 2.0f);
    }
}

// Fade cycle: out, wait, partly in, wait; state 5 fades fully in.
void func_8080220C_chklungo(Actor *actor)
{
    KlungoData *data;
    data = actor_getAdditionalMem(actor, 0);

    switch (data->unk18) {
        case 0:
            break;
        case 1:
            if (func_8080231C_chklungo(actor, 0.0f, 150.0f))
                func_808020F0_chklungo(actor, 2);
            break;
        case 2:
            if (timer_reachedZero(&data->unk14)) {
                func_80802F58_chklungo(actor);
                func_808020F0_chklungo(actor, 3);
            }
            break;
        case 3:
            if (func_808023A4_chklungo(actor, 48.0f, 150.0f))
                func_808020F0_chklungo(actor, 4);
            break;
        case 4:
            if (timer_reachedZero(&data->unk14))
                func_808020F0_chklungo(actor, 1);
            break;
        case 5:
            if (func_808023A4_chklungo(actor, 255.0f, 150.0f))
                func_808020F0_chklungo(actor, 0);
    }
}

// Fades alpha down to target_alpha; returns 1 when reached.
s32 func_8080231C_chklungo(Actor *actor, f32 target_alpha, f32 speed)
{
    s32 reached;
    f32 alpha;

    reached = 0;
    alpha = (f32) _subaddiefade_entrypoint_0(actor);
    alpha -= time_getDelta() * speed;

    if (alpha < target_alpha) {
        alpha = target_alpha;
        reached = 1;
    }

    _subaddiefade_entrypoint_1(actor, (s32) alpha);
    return reached;
}

// Fades alpha up to target_alpha; returns 1 when reached.
s32 func_808023A4_chklungo(Actor *actor, f32 target_alpha, f32 speed)
{
    s32 reached;
    f32 alpha;

    reached = 0;
    alpha = (f32) _subaddiefade_entrypoint_0(actor);
    alpha += time_getDelta() * speed;

    if (target_alpha < alpha) {
        alpha = target_alpha;
        reached = 1;
    }

    _subaddiefade_entrypoint_1(actor, (s32) alpha);
    return reached;
}

// Returns the fight index (0..2) for the current map, or -1.
int func_8080242C_chklungo(void)
{
    s32 map_id;
    s32 fight;
    map_id = map_getCurrent();
    for (fight = 0; fight < 3; fight++) {
        if (map_id == D_808038A0_chklungo[fight].map_id) {
            return fight;
        }
    }
    return -1;
}

// Returns the index of id in the current fight's entry table, or -1.
int func_80802480_chklungo(Actor *actor, u32 id)
{
    KlungoData *data;

    s32 i;

    data = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < 10; i++) {
        if (id ==
            D_808038A0_chklungo[data->unk8].unk8[i].unk0) {
            return i;
        }
    }
    return -1;
}

s32 func_80802558_chklungo(Actor *actor)
{
    KlungoData *data;

    data = actor_getAdditionalMem(actor, 0);
    return _susubgame_entrypoint_4(actor, &data->unk88);
}

void func_80802588_chklungo(Actor *actor, s32 unk_0, s32 unk_1)
{
    KlungoData *data;

    data = actor_getAdditionalMem(actor, 0);
    _susubgame_entrypoint_5(actor, &data->unk88, unk_0, unk_1, 0);
}

// Passes entry `index` of the current fight's table to the boss framework.
void func_808025CC_chklungo(Actor *actor, s32 index)
{
    KlungoData *data;
    s32 id;
    s32 arg;

    data = actor_getAdditionalMem(actor, 0);
    arg = D_808038A0_chklungo[data->unk8].unk8[index].unk4;
    id = D_808038A0_chklungo[data->unk8].unk8[index].unk0;
    _susubgame_entrypoint_6(actor, &data->unk88, id, arg, 0);
}

void func_80802634_chklungo(Actor *actor)
{
    _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80803BE0_chklungo, 0.2f);
    _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80803BEC_chklungo, 0.78f);
    _subaddieaudioquick_entrypoint_4(actor, actor->position, D_80803C0C_chklungo,
                                     D_80803C2C_chklungo);
    _subaddieaudioquick_entrypoint_4(actor, actor->position, D_80803BFC_chklungo,
                                     D_80803C1C_chklungo);
}

void func_808026CC_chklungo(Actor *actor)
{
    if (func_80101E4C(actor, D_80803C54_chklungo)) {
        func_80018820(0, 0.8f, 0.3f);
        func_800E15CC(0, 5.0f, 0.7f);
        _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80803C3C_chklungo);
        return;
    }
    if (func_80101E14(actor, 0.7f)) {
        func_80018820(0, 1.0f, 0.4f);
        func_800E15CC(0, 10.0f, 0.8f);
        _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80803C3C_chklungo);
    }
}

void func_80802798_chklungo(Actor *actor)
{
    KlungoPositionWords spawn_pos;

    _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80803C74_chklungo, 0.7f);
    if (_subaddieaudioquick_entrypoint_3(actor, actor->position, D_80803C6C_chklungo, 0.8f)) {
        ml_vec3f_copy(spawn_pos.local_0, actor->position);
        spawn_pos.local_0[1] += 80.0f;
        _chbaddiesetup_entrypoint_5((void (*)()) _chbaddiesetup_entrypoint_10, 5, spawn_pos.local_1[0],
                                    spawn_pos.local_1[1], spawn_pos.local_1[2],
                                    *(s32 *) &actor->rotation[1]);
        func_80018820(0, 1.0f, 0.4f);
        func_800E15CC(0, 10.0f, 0.8f);
    }
}

void func_80802864_chklungo(Actor *actor)
{
    KlungoData *data;

    if (func_80101E14(actor, 0.0f)) {
        data = actor_getAdditionalMem(actor, 0);

        if (data->unk48 == 0) {
            data->unk48 = _subaddieaudioquick_entrypoint_1(actor, actor->position);
        }

        sfxsource_runCommandList(data->unk48, actor->position, D_80803C84_chklungo);
        func_800C3BDC(data->unk48);
    }
}

void func_808028E8_chklungo(Actor *actor)
{
    _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80803C98_chklungo, 0.0f);
}

void func_80802914_chklungo(Actor *actor)
{
    _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80803CA8_chklungo, 0.0f);
}

void func_80802940_chklungo(Actor *actor)
{
    func_8080299C_chklungo(actor);
    func_80018820(0, 1.0f, 0.4f);
    func_800E15CC(0, 10.0f, 0.8f);
    _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80803CB8_chklungo);
}

// Emits a ring of 8 particles around the actor.
void func_8080299C_chklungo(Actor *actor)
{
    Emitter *emitter;
    s32 i;
    f32 offset[3];
    KlungoData *data;
    data = actor_getAdditionalMem(actor, 0);
    emitter = func_800B53A4(8);
    func_800BAB80(emitter, D_808038A0_chklungo[data->unk8].unk7E);
    for (i = 0; i < 8; i++) {
        ml_vec3f_getVecFromYaw(offset, i * 45.0f, rand_fBounded(120.0f, 160.0f));
        ml_vec3f_add(offset, actor->position);
        offset[1] += rand_fBounded(10.0f, 50.0f);
        func_800BABB8(emitter, offset, actor->position, 1.0f, D_80803CC0_chklungo);
    }
}

void func_80802B10_chklungo(Actor *actor)
{
    if (func_80101E14(actor, 0.8f)) {
        func_8080299C_chklungo(actor);
        func_800E15CC(0, 30.0f, 0.9f);
        func_80018820(0, 1.5f, 0.6f);
        _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80803CF4_chklungo);
    }
}

void func_80802B84_chklungo(Actor *actor, s32 kind)
{
    KlungoData *data;
    Actor *projectile;
    f32 hand_pos[3];
    s32 pad;
    f32 spawn_pos[3];
    Actor *other;
    data = actor_getAdditionalMem(actor, 0);
    switch (kind) {
        case 0:
            if (!_subaddieskeleton_entrypoint_2(actor->unk0, 4, hand_pos)) {
                func_80103DFC(actor, hand_pos);
            }

            projectile = func_80108528(PROP_422_KLUNGO_POTION, hand_pos, (s32) actor->rotation[1], &actor);
            projectile->rotation[0] = 180.0f;

            if (flag_getValue(FLAG2_683_ANTI_TAMPER_KLUNGO_1)) {
                KLUNGO_DATA(projectile)->unkC =
                    D_808038A0_chklungo[data->unk8].unk58;
            } else {
                KLUNGO_DATA(projectile)->unkC = 0.3f;
            }
            if (!flag_getValue(FLAG2_684_ANTI_TAMPER_KLUNGO_2)) {
                projectile->unk58 =
                    D_808038A0_chklungo[data->unk8].unk5C;
            } else {
                projectile->unk58 = 0.2f;
            }
            func_80102FDC(projectile, actor->scale);
            data->unk6 = 1;
            return;
        case 1:
            func_80103DFC(actor, spawn_pos);
            func_80102FDC(func_80108528(PROP_421_KLUNGO_FORCE_FIELD, spawn_pos, 0, &actor), actor->scale * 1.4f);
            data->unk44 = 1;
            return;
        case 2: {
            KlungoData *other_data;

            if (actor->unk70_10 != 0x14) {
                func_8010A800(actor, 0);
                return;
            }

            other = spawn_child_actor(PROP_41E_KLUNGO, &actor);

            if (other->unk70_25 == 0) {
                actor_mark_delete(other);
                event_sendToActorsOfType(PROP_41E_KLUNGO, EVENT_0A_TRIGGER, 0);
                return;
            }

            other_data = actor_getAdditionalMem(other, 0);
            data->unk1E ^= 1;
            other_data->unk1A = 1;
            func_80100120(other);
            func_80102FDC(other, actor->scale);
            func_80801964_chklungo(other, data->unk1E == 0 ? 0x16 : 0x15);
        }
    }
}

// Returns the saved variant (1..6) for this fight, choosing and saving one if unset.
u8 func_80802DF4_chklungo(Actor *actor)
{
    s32 fight;
    s32 variant;
    s32 pick;
    s32 i;
    s32 seen;
    s32 slot;
    u8 result;

    fight = ((KlungoData *) actor_getAdditionalMem(actor, 0))->unk8;
    variant = flag_getMultipleValue(FLAG_315_KLUNGO_POTION_ORDER, 3);
    if (variant == 0) {
        if (game_isReplayMinigame()) {
            pick = rand_iBounded(0, flag_countTrue(GFLAG_C08_KLUNGO_GROWTH_POTION_SEEN, 3));
            i = 0;
            seen = 0;
            for (; i < 3; i++) {
                if (flag_getValue(i + GFLAG_C08_KLUNGO_GROWTH_POTION_SEEN)) {
                    if (seen == pick)
                        break;
                    seen++;
                }
            }
            slot = i + 1;
            for (i = 0; i < 6; i++) {
                if (slot == D_80803D04_chklungo[i][fight]) {
                    variant = i + 1;
                    break;
                }
            }
            flag_setMultipleValue(FLAG_315_KLUNGO_POTION_ORDER, variant, 3);
        } else {
            variant = rand_iBounded(0, 6) + 1;
            flag_setMultipleValue(FLAG_315_KLUNGO_POTION_ORDER, variant, 3);
        }
    }
    // Matching: result temporary is needed for the match.
    result = D_80803D04_chklungo[variant - 1][fight];
    return result;
}

void func_80802F30_chklungo(Actor *actor)
{
    _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80803D18_chklungo);
}

void func_80802F58_chklungo(Actor *actor)
{
    KlungoData *data;

    data = actor_getAdditionalMem(actor, 0);
    _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80803D28_chklungo);
    if ((data->unk24 == 0) && (gcdialog_hasCurrentTextId() == 0)) {
        func_80803158_chklungo(actor, ASSET_1630_DIALOG_KLUNGO_INVISIBILITY_GIVE_AWAY, 0x44);
        data->unk24 = 1;
    }
}

void func_80802FCC_chklungo(Actor *actor)
{
    KlungoData *data = actor_getAdditionalMem(actor, 0);
    data->unk48 = _subaddieaudioloop_entrypoint_3(data->unk48);
}

void func_80803000_chklungo(Actor *actor)
{
    KlungoData *data;
    data = actor_getAdditionalMem(actor, 0);
    if (data->unk46 == 0) {
        func_800F4AF4(character_getActiveIndex(), 0x14);
        data->unk46 = 1;
    }
    func_808030A4_chklungo(actor);
}

void func_8080305C_chklungo(Actor *actor)
{
    KlungoData *data = actor_getAdditionalMem(actor, 0);
    if (data->unk46 != 0) {
        s32 camera = character_getActiveIndex();
        func_800F4B20(camera);
        data->unk46 = 0;
    }
}

void func_808030A4_chklungo(Actor *actor)
{
    KlungoData *data;
    f32 cam_target[3];

    data = actor_getAdditionalMem(actor, 0);
    if (data->unk46) {
        if (_plcamera_entrypoint_10(character_getActiveIndex()) != 20) {
            data->unk46 = 0;
            return;
        }
        ml_vec3f_copy(cam_target, actor->position);
        cam_target[1] += 400.0f;
        _plcamera_entrypoint_9(character_getActiveIndex(), cam_target, 0.0f);
        func_80116088(func_80110014(character_getCamera(character_getActiveIndex())), cam_target);
    }
}

// Starts dialog text_id for the actor.
int func_80803158_chklungo(Actor *actor, s32 text_id, s32 unk_0)
{
    ActorMarker *actor_id;
    actor_id = actor->unk0;
    return _subaddiedialog_entrypoint_11(actor_id, text_id, unk_0, actor->position, ZOOMBOX_SPRITE_AB_KLUNGO);
}

void func_8080318C_chklungo(Actor *actor)
{
    f32 speed_scale = 300.0f / KLUNGO_DATA(actor)->unkC;
    func_80101CDC(actor, func_8010203C(actor, actor->unk70_10) * speed_scale);
}

f32 func_808031E4_chklungo(Actor *actor)
{
    float ratio;
    ratio = KLUNGO_DATA(actor)->unkC / 300.0f;
    return 400.0f * ratio;
}

void func_80803208_chklungo(Actor *actor)
{
    func_80105230(actor, D_80803D38_chklungo);
}

void func_8080322C_chklungo(Actor *actor, f32 offset)
{
    f32 target_pos[3];
    KlungoPathPoint *point;

    func_8010D09C(character_getActiveIndex(), target_pos, offset);
    if (func_80803304_chklungo(actor, target_pos) != 0) {
        if (func_800CC338(target_pos, actor->unk70_25 - 1,
                          actor->unk70_4 - 1) != -1) {
            ml_vec3f_copy(KLUNGO_DATA(actor)->unk0, target_pos);
            return;
        }
    }
    point = func_80803390_chklungo(actor, target_pos);
    func_80803464_chklungo(actor, point, target_pos, KLUNGO_DATA(actor)->unk0);
    if (func_80803304_chklungo(actor, KLUNGO_DATA(actor)->unk0) == 0) {
        ml_vec3f_copy(KLUNGO_DATA(actor)->unk0, actor->position);
    }
}

// Casts a vertical probe at pos; on a hit stores the height in pos[1] and returns 1.
int func_80803304_chklungo(Actor *actor, f32 *pos)
{
    f32 top[3];
    f32 bottom[3];
    f32 hit[3];
    ml_vec3f_copy(top, pos);
    ml_vec3f_copy(bottom, pos);
    top[1] = actor->position[1] + 500.0f;
    bottom[1] = actor->position[1] - 500.0f;
    if (!func_800C6A7C(top, bottom, hit, 0x20020))
        return 0;
    pos[1] = bottom[1];
    return 1;
}

// Returns the point of the actor's zone closest to pos.
KlungoPathPoint *func_80803390_chklungo(Actor *actor, f32 *pos)
{
    s32 count;
    s32 i;
    KlungoPathPoint *nearest;
    KlungoPathPoint *point;

    count = func_800CC5F4(actor->unk70_25 - 1);
    nearest = NULL;
    for (i = 0; i < count; i++) {
        point = func_800CC63C(actor->unk70_25 - 1, i);
        if (nearest == NULL || ml_vec3f_distance_sq(point->position, pos) < ml_vec3f_distance_sq(nearest->position, pos)) {
            nearest = point;
        }
    }
    return nearest;
}

// Sets out to point moved by its distance toward target.
void func_80803464_chklungo(Actor *owner, KlungoPathPoint *point, f32 *target,
                            f32 *out)
{
    f32 angle;

    angle = func_800F1DF4(point->position, target);
    ml_vec3f_copy(out, point->position);
    ml_translateAngleDist(out, angle, (f32) point->distance);
}

s32 func_808034CC_chklungo(Actor *actor)
{
    f32 side_a[3];
    f32 side_b[3];
    f32 *pos;

    pos = actor->position;
    ml_vec3f_copy(side_a, pos);
    ml_translateAngleDist(side_a, actor->rotation[1] + 90.0f, 1.5e+02f);
    if (func_800CBD84(side_a) == -1)
        return 0;
    ml_vec3f_copy(side_b, pos);
    ml_translateAngleDist(side_b, actor->rotation[1] - 90.0f, 150.0f);
    if (func_800CBD84(side_b) == -1)
        return 0;
    return 1;
}
