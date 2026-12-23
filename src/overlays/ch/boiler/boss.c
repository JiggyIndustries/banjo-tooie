#include "common.h"
#include "ca/pod.h"
#include "ch/baddiesetup.h"
#include "ch/exploder.h"
#include "ch/introtext.h"
#include "core1/trig.h"
#include "core1/bamotor.h"
#include "core2/1E7EAB0.h"
#include "core2/anim/anim_defrag.h"
#include "core2/model/modelbin.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particle.h"
#include "core2/gc/dialog.h"
#include "core2/sfx/source.h"
#include "core2/collider.h"
#include "core2/hudtimer.h"
#include "core2/collectable.h"
#include "core2/huditem.h"
#include "core2/gamestate.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/model/modelRender.h"
#include "core2/nc/camera_motor2.h"
#include "core2/actor_cubepropsystem.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/character.h"
#include "core2/theme.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"
#include "core2/actormodel.h"
#include "core2/actorspline.h"
#include "core2/actorlist.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/nc/camera_nodemanager.h"
#include "core2/nc/camaim.h"
#include "core2/rand.h"
#include "db/morph.h"
#include "gc/cubesearch.h"
#include "gc/dialogcamera.h"
#include "gc/frontend.h"
#include "gl/cutDll.h"
#include "pl/camera.h"
#include "su/baddieDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/baddiefind.h"
#include "su/baddieskeleton.h"
#include "su/expression.h"
#include "ch/boiler/id.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ f32 unk10;
    /* 0x14 */ s32 unk14;
} BoilerBossData;

#define BOILERBOSS_DATA(a) ((BoilerBossData *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC[3];
    /* 0x18 */ f32 unk18[3];
    /* 0x24 */ f32 unk24[3];
    /* 0x30 */ f32 unk30[3];
    /* 0x3C */ f32 unk3C[3];
    /* 0x48 */ f32 timer;
    /* 0x4C */ f32 unk4C;
    /* 0x50 */ f32 unk50;
    /* 0x54 */ u8 used;
    /* 0x55 */ u8 phase;
    /* 0x56 */ u8 unk56;
    /* 0x57 */ u8 unk57;
    /* 0x58 */ u8 unk58;
    /* 0x59 */ u8 unk59;
    /* 0x5A */ u8 pad5A[2];
    /* 0x5C */ f32 unk5C;
    /* 0x60 */ s32 unk60;
    /* 0x64 */ s16 unk64;
    /* 0x66 */ s16 unk66;
    /* 0x68 */ f32 unk68[2][3];
} BoilerBossMem;
extern f32 func_8010203C(Actor *, s32);
extern f32 func_80105AC4(Actor *);
extern s32 _plcamera_entrypoint_10(s32);
typedef struct {
    f32 a;
    f32 b;
} BoilerPair;
typedef union {
    f32 local_0;
    s32 local_1;
} BoilerSpawnWord1506;
void func_80801B88_chboilerboss(Actor *actor, Unk80132ED0 *src);
void func_80802098_chboilerboss(Actor *actor);
void func_8080221C_chboilerboss(Actor *param_0, s32 param_1, f32 param_2);
void func_8080238C_chboilerboss(Actor *actor, s32 text_id, s32 flags);
void func_80802538_chboilerboss(Actor *actor);
void func_808025DC_chboilerboss(Actor *actor);
void func_808026F0_chboilerboss(Actor *actor);
void func_80802730_chboilerboss(Actor *actor, s32 arg_a, s32 arg_b);
void func_808027E4_chboilerboss(Actor *actor, s32 arg_a, s32 arg_b, Unk80132ED0 *target);
void func_80800D50_chboilerboss(Actor *actor, Unk80132ED0 *arg);
void func_80800F34_chboilerboss(Actor *actor, s32 phase);
void func_808010F4_chboilerboss(Actor *actor);
void func_80801628_chboilerboss(Actor *actor);
void func_808017F0_chboilerboss(Actor *actor);
void func_80801D80_chboilerboss(Actor *actor, s32 text_id, s32 choice);
s32 func_808023C8_chboilerboss(Actor *actor);
void func_80802114_chboilerboss(Actor *actor);
void func_80801CE8_chboilerboss(Actor *actor);
void func_80801C24_chboilerboss(Actor *actor);
void func_808014F4_chboilerboss(Actor *param_0, f32 *param_1, f32 param_2);
void func_80801464_chboilerboss(Actor *param_0, f32 *param_1, f32 param_2);
void func_808013C4_chboilerboss(Actor *actor);
void func_808012C8_chboilerboss(Actor *actor);
void func_808024DC_chboilerboss(Actor *actor);
void func_808022BC_chboilerboss(Actor *actor);
void func_80801584_chboilerboss(Actor *actor, PropId spawn_id);
void func_80800E90_chboilerboss(Actor *actor, Unk80132ED0 *src);
void func_80800B94_chboilerboss(Actor *actor, ModelBin *morph_id);
void func_80802594_chboilerboss(Actor *actor);
void func_80801EB4_chboilerboss(Actor *actor);
void func_80801A08_chboilerboss(Actor *actor, f32 *pos);
void func_808019C8_chboilerboss(Actor *actor, f32 *pos);
void func_80801B00_chboilerboss(Actor *actor, f32 *pos);
void func_80801A74_chboilerboss(Actor *actor, f32 *start, f32 *end, s32 variant);
void func_80802414_chboilerboss(Actor *actor);

void func_808024B8_chboilerboss(Actor *arg0);
void func_80800030_chboilerboss(Actor *actor);
void func_80800324_chboilerboss(Actor *actor);
s32 func_808008B0_chboilerboss(Actor *actor, s32 msg, s32 arg);
void func_80800E64_chboilerboss(Actor *actor);
void func_80801B44_chboilerboss(Actor *actor, f32 *pos);
void func_80801F10_chboilerboss(Actor *actor);
void func_80801F44_chboilerboss(Actor *actor);
int func_80802690_chboilerboss(Actor *actor, s32 dialog_id, s32 dialog_arg);
void func_80800304_chboilerboss(Actor* arg0);

f32 D_80802AA0_chboilerboss[4] = {380.0f, 600.0f, 200.0f, 180.0f};
s16 D_80802AB0_chboilerboss[14] = {29, ASSET_792_MODEL_OLD_KING_COAL_UNKNOWN, 20, 34, 46, 64, 38, 43, 45, 400, 600, 12, 75, 0};
s16 D_80802ACC_chboilerboss[30] = {29, ASSET_9DD_SPRITE_SMOKE_1, 22, 512, 32, -19276, -19264, 43, 256, 307, 34, 51, 76, 384, 512, 21, 0, 204,
                                   25, 0, 7, 44, 0, 100, 0, 0, 200, 0, 0, 0};
s16 D_80802B08_chboilerboss[6] = {19, SFX_4F8_UNKNOWN, 24, 2, 0, 0};
s16 D_80802B14_chboilerboss[6] = {19, SFX_4B5_MOTOR_RUCKUS, 24, 2, 0, 0};
s16 D_80802B20_chboilerboss[10] = {19, SFX_417_HITTING_AN_ENEMY_3, 22, 14000, 13, 192, 217, 2, 0, 0};
s16 D_80802B34_chboilerboss[6] = {19, SFX_4F5_OLD_KING_COAL_OW_1, 24, 2, 0, 0};
s16 D_80802B40_chboilerboss[6] = {19, SFX_4F6_OLD_KING_COAL_OW_2, 24, 2, 0, 0};
f32 D_80802B4C_chboilerboss[3] = {300.0f, 400.0f, 500.0f};
f32 D_80802B58_chboilerboss = 6e+02f;
BoilerPair D_80802B5C_chboilerboss[4] = {14.0f, 16.0f, 12.0f, 14.0f, 1e+01f, 12.0f, 8.0f, 1e+01f};
ActorAnimation D_80802B7C_chboilerboss[18] = {
    {0.0f, 0, 0},
    {1.0f, ASSET_C5_ANIM_OLD_KING_COAL_INTRO, 68},
    {4.6f, ASSET_C5_ANIM_OLD_KING_COAL_INTRO, 2},
    {1.7f, ASSET_2C5_ANIM_OLD_KING_COAL_INTRO_2, 2},
    {1.2f, ASSET_2C6_ANIM_OLD_KING_COAL_IDLE, 1},
    {0.75f, ASSET_C6_ANIM_OLD_KING_COAL_WALK, 1},
    {0.75f, ASSET_C7_ANIM_OLD_KING_COAL_HIT, 2},
    {3.0f, ASSET_C3_ANIM_OLD_KING_COAL_DAMAGED, 2},
    {3.0f, ASSET_C2_ANIM_OLD_KING_COAL_DAMAGED_2, 2},
    {3.0f, ASSET_BF_ANIM_OLD_KING_COAL_DAMAGED_3, 2},
    {3.0f, ASSET_C4_ANIM_OLD_KING_COAL_STOKE, 2},
    {1.2f, ASSET_2C6_ANIM_OLD_KING_COAL_IDLE, 1},
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {1.5f, ASSET_C1_ANIM_OLD_KING_COAL_LEFT_ARM_UNKNOWN, 2},
    {1.5f, ASSET_C0_ANIM_OLD_KING_COAL_RIGHT_ARM_UNKNOWN, 2},
    {1.6f, ASSET_BE_ANIM_OLD_KING_COAL_HEAD_UNKNOWN, 2},
    {1.2f, ASSET_2C6_ANIM_OLD_KING_COAL_IDLE, 1},
};
ActorData D_80802C0C_chboilerboss = {MARKER_007_OLD_KING_COAL, PROP_118_OLD_KING_COAL, ASSET_650_MODEL_OLD_KING_COAL, 1, D_80802B7C_chboilerboss, func_80102EC0, func_80800324_chboilerboss,
    actor_drawWithPreDrawEvent, 0, 0, 0.0f, 0, 0, {{1, 5480}}, func_80800304_chboilerboss, func_80108ED0,
    0x80, 0, func_80800030_chboilerboss, actor_new, {{-32768, 1058}}, func_808008B0_chboilerboss,
    NULL};
ActorData D_80802C54_chboilerboss = {MARKER_02B_OLD_KING_COAL_LEFT_ARM, PROP_223_OLD_KING_COAL_LEFT_ARM, ASSET_64D_MODEL_OLD_KING_COAL_LEFT_ARM, 14, D_80802B7C_chboilerboss, func_80801F44_chboilerboss, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{0, 1036}}, NULL, NULL, 0, 0, func_80801F10_chboilerboss,
    actor_new, {{-32768, 2}}, NULL, NULL};
ActorData D_80802C9C_chboilerboss = {MARKER_02C_OLD_KING_COAL_RIGHT_ARM, PROP_224_OLD_KING_COAL_RIGHT_ARM, ASSET_64C_MODEL_OLD_KING_COAL_RIGHT_ARM, 15, D_80802B7C_chboilerboss, func_80801F44_chboilerboss, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{0, 1036}}, NULL, NULL, 0, 0, func_80801F10_chboilerboss,
    actor_new, {{-32768, 2}}, NULL, NULL};
ActorData D_80802CE4_chboilerboss = {MARKER_02D_OLD_KING_COAL_HEAD, PROP_225_OLD_KING_COAL_HEAD, ASSET_64F_MODEL_OLD_KING_COAL_HEAD, 16, D_80802B7C_chboilerboss, func_80801F44_chboilerboss, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{0, 1036}}, NULL, NULL, 0, 0, func_80801F10_chboilerboss,
    actor_new, {{-32768, 2}}, NULL, NULL};
s16 D_80802D2C_chboilerboss[6] = {19, SFX_4F7_UNKNOWN, 24, 2, 0, 0};
s16 D_80802D38_chboilerboss[20] = {29, ASSET_792_MODEL_OLD_KING_COAL_UNKNOWN, 20, 34, 46, 64, 38, 43, 45, 400, 600, 10, -150, 20, -150, 150, 20, 150, 0, 0};
s16 D_80802D60_chboilerboss[4] = {19, SFX_4A9_UNKNOWN, 2, 0};
s16 D_80802D68_chboilerboss[16] = {44, 0, 50, 0, 0, 100, 0, 10, -150, 0, -150, 150, 0, 150, 282, 0};
s16 D_80802D88_chboilerboss[14] = {4112, 29, ASSET_792_MODEL_OLD_KING_COAL_UNKNOWN, 20, 34, 46, 64, 25, 38, 45, 400, 600, 0, 0};
s16 D_80802DA4_chboilerboss[6] = {11, 45, 55, 10, 0, 0};
s16 D_80802DB0_chboilerboss[6] = {11, 100, 130, 50, 30, 0};
s16 D_80802DBC_chboilerboss[34] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 22, 512, 32, -26986, -26956, 43, 256, 307, 34, 51, 76, 384, 512, 21, 0, 204, 25, 0, 7,
    44, 0, 50, 0, 0, 100, 0, 11, 180, 180, 10, -5, 0
};
s16 D_80802E00_chboilerboss[34] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 22, 512, 32, -26986, -26956, 43, 256, 307, 34, 51, 76, 384, 512, 21, 0, 204, 25, 0, 7,
    44, 0, 50, 0, 0, 100, 0, 11, 100, 100, 10, -5, 0
};
s16 D_80802E44_chboilerboss[20] = {29, ASSET_792_MODEL_OLD_KING_COAL_UNKNOWN, 20, 5, 30, 43, 307, 384, 34, 46, 64, 38, 43, 45, 200, 400, 14, 35, 45, 0};
s16 D_80802E6C_chboilerboss[28] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 22, 512, 32, -19276, -19264, 43, 256, 307, 34, 51, 76, 384, 512, 21, 0, 204, 25, 0, 7,
    45, 100, 200, 14, 10, 20, 0
};
s16 D_80802EA4_chboilerboss[6] = {19, SFX_4F9_UNKNOWN, 24, 2, 0, 0};
s16 D_80802EB0_chboilerboss[10] = {19, SFX_416_HITTING_AN_ENEMY_2, 22, 15000, 13, 243, 268, 2, 0, 0};
f32 D_80802EC4_chboilerboss[3] = {0.35f, 0.7f, -1.0f};
f32 D_80802ED0_chboilerboss[5] = {0.3f, 0.5f, 0.67f, 0.75f, -1.0f};
s16 D_80802EE4_chboilerboss[10] = {19, SFX_4DC_SIZZLING_NOISE, 22, 15000, 21, 0, 768, 51, 20, 0};
s16 D_80802EF8_chboilerboss[52] = {
    2064, 29, ASSET_9DD_SPRITE_SMOKE_1, 22, 512, 43, 2048, 2560, 34, 512, 640, 1536, 2048, 21, 0, 38, 25, 0, 7, 45, 160,
    200, 32, -16192, -16256, 10, -200, 75, -200, 200, 150, 200, 2074, 4112, 29, ASSET_792_MODEL_OLD_KING_COAL_UNKNOWN, 20, 45, 900,
    1100, 34, 76, 102, 51, 64, 30, 20, 20, 13, 75, 4122, 0
};
s16 D_80802F60_chboilerboss[8] = {19, SFX_413_EXPLOSION_1, 24, 2, 0, 0, 0, 0};

ActorData* chboilerboss_entrypoint_0(void)
{
    return &D_80802C0C_chboilerboss;
}
ActorData* chboilerboss_entrypoint_1(void)
{
    return &D_80802C54_chboilerboss;
}
ActorData* chboilerboss_entrypoint_2(void)
{
    return &D_80802C9C_chboilerboss;
}
ActorData* chboilerboss_entrypoint_3(void)
{
    return &D_80802CE4_chboilerboss;
}
void func_80800030_chboilerboss(Actor *actor)
{
    BoilerBossMem *boss;
    Prop *markers[2];
    s32 i;
    s32 j;
    s32 marker_count;
    s32 player;
    boss = actor_getAdditionalMem(actor, 0);
    flag_setValueFalse(FLAG2_670_GGM_OLD_KING_COAL_MAXIMUM_TEMPERATURE);
    if (flag_getValue(FLAG_086_GGM_OLD_KING_COAL_DEFEATED) && !_glcutDll_entrypoint_20()) {
        _chintrotext_entrypoint_2(1);
        actor_mark_delete(actor);
        return;
    }
    actor->unk5C[2] = (BOILERBOSS_DATA(actor)->unk14 = 0x32);
    BOILERBOSS_DATA(actor)->unk10 = actor->rotation[1];
    actor->unk0->unk28_11 = 1;
    actor->unk0->unk28_13 = actor->unk0->unk28_12 =
        actor->unk0->unk28_11;
    func_80105A9C(actor, D_80802B4C_chboilerboss[0]);
    func_80105BAC(actor);
    func_80109FE8(actor, 0);
    _suexpression_entrypoint_7(actor, 1, 0x42);
    marker_count = _gccubesearch_entrypoint_9(PROP_3DA_BOSS_PLAYER_START, markers, 2);
    for (i = 0; i < marker_count; i++) {
        for (j = 0; j < marker_count; j++) {
            if (markers[j]->unk6_7 - 0x32 == i) {
                break;
            }
        }
        ml_vec3s_to_vec3f(boss->unk68[i], markers[j]->position);
    }
    player = character_getActiveIndex();
    if (_glcutDll_entrypoint_20()) {
        func_80102424(actor, 0x11);
        return;
    }
    if (flag_getValue(FLAG_179_HAS_ENTERED_OLD_KING_COAL_FIGHT)) {
        boss->unk60 = 1;
        boss->unk66 = 1;
        boss->unk56 = 1;
        func_800F608C(player, 1);
        func_800F8294(player, boss->unk68[1]);
        func_800F497C(player);
        func_8080238C_chboilerboss(actor, ASSET_F9E_DIALOG_OLD_KING_COAL_GGM_RETURN, 0x10F);
        func_80800F34_chboilerboss(actor, 4);
        func_808024B8_chboilerboss(actor);
        func_80802730_chboilerboss(actor, 2, 1);
        return;
    }
    boss->unk60 = 0;
    func_800F608C(player, 1);
    func_800F8294(player, boss->unk68[0]);
    func_800F497C(player);
    func_800F49A8(player, 1);
    func_800F49D4(player, &actor_sendGotoDone, actor->unk0);
    func_800F4A58(player, boss->unk68[1], 300.0f);
    _chintrotext_entrypoint_2(1);
    func_8080238C_chboilerboss(actor, ASSET_FA8_DIALOG_OLD_KING_COAL_GGM_ARENA_ENTER, 0x40);
    func_808027E4_chboilerboss(actor, 0x13, 0x20, 0);
}

void func_80800304_chboilerboss(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
void func_80800324_chboilerboss(Actor *actor)
{
    BoilerBossMem *boss;
    s32 parts_left;
    f32 effect_pos_a[3];
    f32 effect_pos_b[3];
    f32 effect_pos_c[3];

    boss = actor_getAdditionalMem(actor, 0);
    _suexpression_entrypoint_10(actor_getAdditionalMem(actor, 1), actor->unk0, 0);
    _subaddieskeleton_entrypoint_3(actor->unk0, 4, boss->unk0);
    _subaddieskeleton_entrypoint_3(actor->unk0, 5, boss->unkC);
    _subaddieskeleton_entrypoint_3(actor->unk0, 6, boss->unk18);
    _subaddieskeleton_entrypoint_3(actor->unk0, 7, boss->unk3C);
    _subaddieskeleton_entrypoint_3(actor->unk0, 8, boss->unk30);
    _subaddieskeleton_entrypoint_3(actor->unk0, 9, boss->unk24);
    func_808012C8_chboilerboss(actor);
    func_80801628_chboilerboss(actor);
    func_80802114_chboilerboss(actor);
    func_808023C8_chboilerboss(actor);
    switch (actor->unk70_10) {
        case 1:
        case 13:
            break;
        case 2:
            func_808017F0_chboilerboss(actor);
            if (func_80101DDC(actor)) {
                func_80800F34_chboilerboss(actor, 3);
            }
            func_80801C24_chboilerboss(actor);
            break;
        case 3:
            if (func_80101DDC(actor)) {
                func_800F82D4(character_getActiveIndex(), 0);
                func_8080238C_chboilerboss(actor, ASSET_F97_DIALOG_OLD_KING_COAL_GGM_INTRO, 0x10E);
                func_80800F34_chboilerboss(actor, 4);
            }
            break;
        case 5:
            func_80105834(actor);
            func_808013C4_chboilerboss(actor);
            func_80801CE8_chboilerboss(actor);
            break;
        case 6:
            func_80105834(actor);
            func_80801CE8_chboilerboss(actor);
            if (func_80101E14(actor, 0.2f)) {
                _subaddieaudioquick_entrypoint_2(actor, boss->unk3C,
                                                 rand_percentChance(0.5f) ? D_80802B34_chboilerboss
                                                                     : D_80802B40_chboilerboss);
            }
            if (func_80101DDC(actor)) {
                func_80800F34_chboilerboss(actor, 5);
            }
            break;
        case 10:
            if (func_80101DDC(actor)) {
                func_80800F34_chboilerboss(actor, 5);
            }
            if (func_80101E14(actor, 0.8f)) {
                parts_left = 3 - actor->unk0->unk28_11 -
                          actor->unk0->unk28_12 - actor->unk0->unk28_13;
                if (func_800CEAD0(0)) {
                    flag_setValueTrue(FLAG2_670_GGM_OLD_KING_COAL_MAXIMUM_TEMPERATURE);
                    func_8080221C_chboilerboss(actor, 1, 1e10f);
                } else {
                    func_8080221C_chboilerboss(actor, 1, 5.0f);
                }
                boss->timer = rand_fBounded(D_80802B5C_chboilerboss[parts_left].a,
                                                          D_80802B5C_chboilerboss[parts_left].b);
            }
            _subaddieaudioquick_entrypoint_3(actor, boss->unk3C, D_80802D2C_chboilerboss,
                                             0.2f);
            break;
        case 7:
            _suexpression_entrypoint_9(actor_getAdditionalMem(actor, 1));
            if (func_80101E14(actor, 0.5f)) {
                func_80801464_chboilerboss(actor, effect_pos_a, 40.0f);
                func_800BBCB8(effect_pos_a, boss->unk18, actor->scale, 8,
                              D_80802AB0_chboilerboss);
                _subaddieaudioquick_entrypoint_2(actor, effect_pos_a, D_80802B14_chboilerboss);
                actor_queueSpawnCall(actor, PROP_223_OLD_KING_COAL_LEFT_ARM);
            }
            if (func_80101DDC(actor)) {
                func_80800F34_chboilerboss(actor, 5);
            }
            _subaddieaudioquick_entrypoint_3(actor, boss->unk3C, D_80802B08_chboilerboss,
                                             0.2f);
            break;
        case 8:
            _suexpression_entrypoint_9(actor_getAdditionalMem(actor, 1));
            if (func_80101E14(actor, 0.5f)) {
                func_808014F4_chboilerboss(actor, effect_pos_b, 40.0f);
                func_800BBCB8(effect_pos_b, boss->unk18, actor->scale, 8,
                              D_80802AB0_chboilerboss);
                _subaddieaudioquick_entrypoint_2(actor, effect_pos_b, D_80802B14_chboilerboss);
                actor_queueSpawnCall(actor, PROP_224_OLD_KING_COAL_RIGHT_ARM);
            }
            if (func_80101DDC(actor)) {
                func_80800F34_chboilerboss(actor, 5);
            }
            _subaddieaudioquick_entrypoint_3(actor, boss->unk3C, D_80802B08_chboilerboss,
                                             0.2f);
            break;
        case 9:
            _suexpression_entrypoint_9(actor_getAdditionalMem(actor, 1));
            if (func_80101E14(actor, 0.3f)) {
                ml_vec3f_copy(effect_pos_c, boss->unk18);
                effect_pos_c[1] -= 120.0f;
                func_800BBCB8(boss->unk18, effect_pos_c, actor->scale, 0x10,
                              D_80802D38_chboilerboss);
                _subaddieaudioquick_entrypoint_2(actor, boss->unk18, D_80802B14_chboilerboss);
                actor_queueSpawnCall(actor, PROP_225_OLD_KING_COAL_HEAD);
            }
            if (func_80101DDC(actor)) {
                func_80800F34_chboilerboss(actor, 5);
            }
            _subaddieaudioquick_entrypoint_3(actor, boss->unk3C, D_80802B08_chboilerboss,
                                             0.0f);
            break;
        case 11:
            func_800F4EC8(character_getActiveIndex(), actor->position, 340.0f, 0.0f, 300.0f);
            _subaddieDll_entrypoint_7(actor, 8);
            _subaddieaudioloop_entrypoint_4(actor, actor->position, 1, D_80802D60_chboilerboss);
    }
    func_808025DC_chboilerboss(actor);
}

s32 func_808008B0_chboilerboss(Actor *actor, s32 msg, s32 arg)
{
    BoilerBossMem *boss;
    s16 *halves;

    boss = actor_getAdditionalMem(actor, 0);

    switch (msg) {
        case EVENT_3F_ACTOR_HIT:
            func_80800D50_chboilerboss(actor, (Unk80132ED0 *) arg);
            return 1;

        case EVENT_40_ACTOR_KILLED:
            func_80800E90_chboilerboss(actor, (Unk80132ED0 *) arg);
            return 1;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            halves = (s16 *) &arg;
            func_80801D80_chboilerboss(actor, halves[0], halves[1]);
            return 1;

        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_80801584_chboilerboss(actor, arg);
            return 1;

        case EVENT_90_EXPLODER_CREATED:
            func_808022BC_chboilerboss(actor);
            return 1;

        case EVENT_32_PLAYER_GOTO_DONE:
            boss->unk64 = 1;
            func_800F8300(character_getActiveIndex(), 2, actor->position);
            return 1;

        case EVENT_1F_ACTOR_PRE_DRAW:
            halves = (s16 *) &arg;
            func_80800B94_chboilerboss(actor, *(ModelBin **) halves);
            return 1;

        case EVENT_0B_CAMERA_PATH_ENDED:
            switch (arg) {
                case 8:
                    if (game_isReplayMinigame()) {
                        func_808026F0_chboilerboss(actor);
                        _gcfrontend_entrypoint_10();
                    } else {
                        func_808027E4_chboilerboss(actor, 0x14, 0x30, 0);
                        event_sendToActorsOfType(PROP_46D_OLD_KING_COAL_DOOR, EVENT_07_ACTIVATE, 0);
                    }
                    return 4;

                case 0x14:
                    func_808026F0_chboilerboss(actor);
                    actor_mark_delete(actor);
                    return 4;

                case 0x13:
                    func_808026F0_chboilerboss(actor);
                    func_808024DC_chboilerboss(actor);
                    return 4;
            }
            return 3;

        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_80802AA0_chboilerboss,
                                         actor->scale);
            return 1;

        case EVENT_57_DIALOG_CAMERA_REQUEST:
            return func_80802690_chboilerboss(actor, arg & 0xFFFF,
                                              (arg & 0xFFFF0000) >> 16);

        case EVENT_95_ACTOR_SPAWNED:
            if (boss->unk56 != 0) {
                func_800FDC28(1);
                boss->unk56 = 0;
            }
            break;

        case EVENT_96_PLAYER_RESPAWN:
            if (!game_isReplayMinigame()) {
                return 0;
            }

            func_8080238C_chboilerboss(actor, ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN, 0x4A);
            return 1;

        case EVENT_9F_PLAYER_DIED:
            func_800FDC28(0);
            func_80800F34_chboilerboss(actor, 4);
            func_8080221C_chboilerboss(actor, 0, 5.0f);
            boss->phase = 0;
            break;
        default:
            return 0;
    }

    return 1;
}

void func_80800B94_chboilerboss(Actor *actor, ModelBin *morph_id)
{
    u32 bit13;
    u32 bit12;
    u32 bit11;
    DbMorph *unk_0;
    VertexList *unk_1;
    VertexList *unk_2;

    bit13 = actor->unk0->unk28_13;
    bit12 = actor->unk0->unk28_12;
    bit11 = actor->unk0->unk28_11;
    actor_predrawMethod(actor);
    func_808010F4_chboilerboss(actor);
    modelRender_setAppendageVisibility(3, bit11 ? (bit13 ? 0 : 1) : 0);
    modelRender_setAppendageVisibility(4, bit13);
    modelRender_setAppendageVisibility(5, bit13);
    modelRender_setAppendageVisibility(6, bit11 ? (bit12 ? 0 : 1) : 0);
    modelRender_setAppendageVisibility(7, bit12);
    modelRender_setAppendageVisibility(8, bit12);
    modelRender_setAppendageVisibility(9, bit11 ? 0 : 1);
    modelRender_setAppendageVisibility(10, bit11);
    modelRender_setAppendageVisibility(11, bit11);
    if (actor->unk0->unk28_11) {
        unk_0 = modelbin_getMorph(morph_id);
        unk_1 = actor_getCurrentVertexList(actor, morph_id);
        unk_2 = modelbin_getVtxList(morph_id);
        if (func_800AE0E8(actor->unk0->unk10)) {
            _dbmorph_entrypoint_4(unk_0, unk_1, unk_2, 1,
                                  func_800AE080(actor->unk0->unk10));
        }
        modelRender_setEnvColor(actor->unk98, actor->unk99, actor->unk9A,
                      255);
    }
}

void func_80800D50_chboilerboss(Actor *actor, Unk80132ED0 *arg)
{
    BoilerBossMem *boss;
    boss = actor_getAdditionalMem(actor, 0);
    func_80801B88_chboilerboss(actor, arg);
    if ((s32) actor->unk70_10 < 5 || (s32) actor->unk70_10 >= 11)
        return;
    if (func_800CB854(0) == 7) {
        boss->unk5C = 1.5f;
        func_80109EEC(actor, 0x40);
    }
    switch (actor->unk70_10) {
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            break;
        default:
            if (actor->unk0->unk28_11)
                func_80800F34_chboilerboss(actor, 6);
            else
                sfx_playCommandList(boss->unk3C, rand_percentChance(0.5f) ? D_80802B34_chboilerboss
                                                                  : D_80802B40_chboilerboss);
            break;
    }
}

void func_80800E64_chboilerboss(Actor *actor)
{
    func_800D2498(0xC7, actor->unk5C[2], 0);
}

void func_80800E90_chboilerboss(Actor *actor, Unk80132ED0 *src)
{
    func_80801B88_chboilerboss(actor, src);
    if (func_800CEAA8(0) != 0) {
        func_800CE88C(0, 0);
    }
    ((BoilerBossMem *) actor_getAdditionalMem(actor, 0))->phase = 0;
    func_8080238C_chboilerboss(actor, ASSET_F98_DIALOG_OLD_KING_COAL_GGM_DEFEAT, 2);
    func_808027E4_chboilerboss(actor, 0x1F, 0x430, 0);
    func_80800F34_chboilerboss(actor, 0xB);
    actor_disableCollision(actor);
    actor->unk5C[2] = 0;
    func_80800E64_chboilerboss(actor);
    func_8080221C_chboilerboss(actor, 0, 5.0f);
}

void func_80800F34_chboilerboss(Actor *actor, s32 phase)
{
    BoilerBossMem *boss;
    s32 camera_flag;

    boss = actor_getAdditionalMem(actor, 0);
    camera_flag = 0;
    func_80102424(actor, phase);
    func_80802594_chboilerboss(actor);

    switch (phase) {
        case 7:
            func_808027E4_chboilerboss(actor, 2, 0x30, 0);
            func_8080238C_chboilerboss(actor, ASSET_F99_DIALOG_OLD_KING_COAL_GGM_DAMAGED_1, 0x40);
            func_80109FE8(actor, 0);
            break;
        case 8:
            func_808027E4_chboilerboss(actor, 4, 0x30, 0);
            func_8080238C_chboilerboss(actor, ASSET_F9A_DIALOG_OLD_KING_COAL_GGM_DAMAGED_2, 0x40);
            func_80109FE8(actor, 0);
            break;
        case 9:
            func_808027E4_chboilerboss(actor, 6, 0x30, 0);
            func_8080238C_chboilerboss(actor, ASSET_F9B_DIALOG_OLD_KING_COAL_GGM_DAMAGED_3, 0x40);
            func_80109FE8(actor, 0);
            break;
        case 5:
            func_80801EB4_chboilerboss(actor);
            camera_flag = 1;
            break;
        case 10:
            camera_flag = 1;
            break;
        case 2:
            func_800187B4(0, 1.6f, 0.25f, 2.0f);
            func_808024B8_chboilerboss(actor);
            func_808027E4_chboilerboss(actor, 0, 0x20, 0);
            _chintrotext_entrypoint_1(ASSET_18B9_DIALOG_BOSS_NAMES, 0, 1, 0);
            boss->unk60 = 1;
            break;
        case 6:
            camera_flag = 1;
            break;
        case 12:
            actor->unk64_16 = 0;
    }

    boss->unk58 = (s8) camera_flag;
    func_808024DC_chboilerboss(actor);
}

void func_808010F4_chboilerboss(Actor *actor)
{
    BoilerBossMem *boss;
    ModelBin *model;
    f32 progress;
    f32 value;
    VertexList *vtx;
    DbMorph *target;

    if (actor->unk0->unk28_11 && actor->unk64_16) {
        boss = actor_getAdditionalMem(actor, 0);
        model = actor_getModel(actor->unk0);
        progress = func_80101F24(actor);
        switch (actor->unk70_10) {
            case 2:
                if (progress < 0.15f) {
                    boss->unk4C = 6.6666665f * progress;
                } else {
                    boss->unk4C = 1.0f;
                }
                boss->unk50 = boss->unk4C;
                break;
            case 6:
                if (progress < 0.5f) {
                    boss->unk4C = progress + progress;
                } else {
                    boss->unk4C = (1.0f - progress) + (1.0f - progress);
                }
                boss->unk50 = boss->unk4C;
                break;
            case 7:
            case 8:
            case 9:
                if (progress < 0.15f) {
                    boss->unk4C = 6.6666665f * progress;
                } else {
                    boss->unk4C = 1.0f;
                }
                boss->unk50 = boss->unk4C;
                break;
            default:
                value = ml_max_f(boss->unk4C - 0.2f, 0.0f);
                boss->unk4C = value;
                boss->unk50 = value;
        }
        target = modelbin_getMorph(model);
        vtx = func_80103CB8(actor, model);
        _dbmorph_entrypoint_3(target, vtx, modelbin_getVtxList(model), 1,
                              &boss->unk4C);
    }
}

void func_808012C8_chboilerboss(Actor *actor)
{
    if ((s32) actor->unk70_10 < 11) {
        if ((s32) actor->unk70_10 >= 5)
            func_80800E64_chboilerboss(actor);
        if (actor->unk70_10 != 7 && actor->unk70_10 != 8 && actor->unk70_10 != 9) {
            if (actor->unk5C[2] < BOILERBOSS_DATA(actor)->unk14) {
                BOILERBOSS_DATA(actor)->unk14 = actor->unk5C[2];
                if (actor->unk0->unk28_13 &&
                    BOILERBOSS_DATA(actor)->unk14 < 41) {
                    func_80800F34_chboilerboss(actor, 7);
                } else if (actor->unk0->unk28_12 &&
                           BOILERBOSS_DATA(actor)->unk14 < 31) {
                    func_80800F34_chboilerboss(actor, 8);
                } else if (actor->unk0->unk28_11 &&
                           BOILERBOSS_DATA(actor)->unk14 < 16) {
                    func_80800F34_chboilerboss(actor, 9);
                }
            }
        }
    }
}

void func_808013C4_chboilerboss(Actor *actor)
{
    BoilerBossMem *boss;
    boss = actor_getAdditionalMem(actor, 0);

    if (boss->phase != 3 && boss->timer == 0.0f && !gcdialog_hasCurrentTextId()) {
        func_80800F34_chboilerboss(actor, 10);
        if (!boss->used) {
            func_8080238C_chboilerboss(actor, ASSET_F9C_DIALOG_OLD_KING_COAL_GGM_HEAT_UP, 0);
            boss->used++;
        }
    }
}

void func_80801464_chboilerboss(Actor *actor, f32 *out, f32 distance)
{
    ml_vec3f_copy(out, ((BoilerBossMem *) actor_getAdditionalMem(actor, 0))->unk0);
    ml_translateAngleDist(out, ml_normalizeAngle_f(actor->rotation[1] + 90.0f), 15.0f);
    ml_translateAngleDist(out, actor->rotation[1], distance);
    out[1] -= 10.0f;
}

void func_808014F4_chboilerboss(Actor *actor, f32 *out, f32 distance)
{
    ml_vec3f_copy(out, ((BoilerBossMem *) actor_getAdditionalMem(actor, 0))->unkC);
    ml_translateAngleDist(out, ml_normalizeAngle_f(actor->rotation[1] - 90.0f), 15.0f);
    ml_translateAngleDist(out, actor->rotation[1], distance);
    out[1] -= 10.0f;
}

void func_80801584_chboilerboss(Actor *actor, PropId spawn_id)
{
    Actor *spawned;
    s32 parts_left;
    spawned = spawn_child_actor(spawn_id, &actor);
    spawned->unk3C = actor->unk0;
    func_80102424(spawned, spawned->unk70_10);
    func_80102FDC(spawned, actor->scale);
    parts_left = 3 - actor->unk0->unk28_11 -
              actor->unk0->unk28_12 -
              actor->unk0->unk28_13;
    func_80105A9C(actor, D_80802B4C_chboilerboss[parts_left]);
}

void func_80801628_chboilerboss(Actor *actor)
{
    BoilerBossMem *boss;
    u32 bit13;
    u32 bit12;
    u32 bit11;
    f32 pos[3];

    boss = actor_getAdditionalMem(actor, 0);
    bit13 = actor->unk0->unk28_13;
    bit12 = actor->unk0->unk28_12;
    bit11 = actor->unk0->unk28_11;

    if ((s32) actor->unk70_10 < 11) {
        // Matching: empty blocks steer IDO's register allocation.
        if (1) {
        }
        if (1) {
        }
        if (bit11 && !bit13) {
            if (actor->unk70_10 == 5) {
                if (rand_percentChance(0.5f)) {
                    func_80801464_chboilerboss(actor, pos, 75.0f);
                    func_808019C8_chboilerboss(actor, pos);
                }
            } else if (rand_percentChance(0.15f)) {
                func_80801464_chboilerboss(actor, pos, 75.0f);
                func_808019C8_chboilerboss(actor, pos);
            }
        }
        if (bit11 && !bit12) {
            if (actor->unk70_10 == 5) {
                if (rand_percentChance(0.5f)) {
                    func_808014F4_chboilerboss(actor, pos, 75.0f);
                    func_808019C8_chboilerboss(actor, pos);
                }
            } else if (rand_percentChance(0.15f)) {
                func_808014F4_chboilerboss(actor, pos, 75.0f);
                func_808019C8_chboilerboss(actor, pos);
            }
        }
        if (!bit11 && actor->unk70_10 != 9 && rand_percentChance(0.4f)) {
            ml_vec3f_copy(pos, boss->unk18);
            ml_translateAngleDist(pos, actor->rotation[1], 75.0f);
            func_80801A08_chboilerboss(actor, pos);
        }
    }
}

void func_808017F0_chboilerboss(Actor *actor)
{
    BoilerBossMem *boss;
    f32 pos[3];
    f32 part_pos[3];

    boss = actor_getAdditionalMem(actor, 0);

    if (func_80101F24(actor) < 0.7f && rand_percentChance(0.4f)) {
        ml_vec3f_copy(pos, actor->position);
        pos[1] += 30.0f;
        func_80801B00_chboilerboss(actor, pos);
    }

    if (func_80101E14(actor, 0.0f)) {
        ml_vec3f_copy(pos, actor->position);
        pos[1] -= 250.0f;
        func_80801A74_chboilerboss(actor, actor->position, pos, 0);
    }

    if (func_80101E14(actor, 0.45f)) {
        ml_vec3f_copy(part_pos, boss->unk24);
        part_pos[1] = actor->position[1];
        ml_vec3f_copy(pos, part_pos);
        pos[1] -= 100.0f;
        func_80801A74_chboilerboss(actor, part_pos, pos, 1);
    }

    if (func_80101E14(actor, 0.65f)) {
        ml_vec3f_copy(part_pos, boss->unk30);
        part_pos[1] = actor->position[1];
        ml_vec3f_copy(pos, part_pos);
        pos[1] -= 100.0f;
        func_80801A74_chboilerboss(actor, part_pos, pos, 1);
    }

    if (func_80101E14(actor, 0.85f)) {
        ml_vec3f_copy(part_pos, boss->unk30);
        part_pos[1] = actor->position[1] + 25.0f;
        func_80801B44_chboilerboss(actor, part_pos);
    }
}

void func_808019C8_chboilerboss(Actor *actor, f32 *pos)
{
    func_800BBCB8(pos, 0, 1.0f, 1, D_80802ACC_chboilerboss);
}

void func_80801A08_chboilerboss(Actor *actor, f32 *pos)
{
    Emitter *effect;
    effect = func_800B53A4(1);
    func_800BABB8(effect, pos, 0, 1.0f, D_80802ACC_chboilerboss);
    func_800BABB8(effect, pos, 0, 1.0f, D_80802D68_chboilerboss);
}

void func_80801A74_chboilerboss(Actor *actor, f32 *start, f32 *end, s32 variant)
{
    Emitter *effect;
    effect = func_800BABB8(0, start, end, actor->scale, D_80802D88_chboilerboss);
    func_800BABB8(effect, start, end, actor->scale,
                  variant ? D_80802DA4_chboilerboss : D_80802DB0_chboilerboss);
    func_800BA22C(effect, 16);
}

void func_80801B00_chboilerboss(Actor *actor, f32 *pos)
{
    func_800BBCB8(pos, 0, actor->scale, 4, D_80802DBC_chboilerboss);
}

void func_80801B44_chboilerboss(Actor *actor, f32 *pos)
{
    func_800BBCB8(pos, 0, actor->scale, 8, D_80802E00_chboilerboss);
}

void func_80801B88_chboilerboss(Actor *actor, Unk80132ED0 *src)
{
    f32 start[3];
    f32 end[3];
    f32 dir[2];

    func_800EC398(src, start);
    func_800F18FC(start, actor->position, dir);
    func_800EEBF0(end, dir, 40.0f);
    ml_vec3f_add(end, start);
    func_800BBCB8(start, end, 0.7f, 6, D_80802E44_chboilerboss);
    func_800BBCB8(start, end, 1.0f, 3, D_80802E6C_chboilerboss);
}

void func_80801C24_chboilerboss(Actor *actor)
{
    BoilerBossMem *boss;

    boss = actor_getAdditionalMem(actor, 0);

    if (!_subaddieaudioquick_entrypoint_3(actor, boss->unk3C, D_80802EA4_chboilerboss,
                                          0.1f)) {
        if (_subaddieaudioquick_entrypoint_3(actor, boss->unk24, D_80802B20_chboilerboss,
                                             0.65f) ||
            _subaddieaudioquick_entrypoint_3(actor, boss->unk30, D_80802B20_chboilerboss,
                                             0.88f)) {
            func_800E1610(0, 10.0f, 0.9f, actor->position);
            func_80018820(0, 1.0f, 0.3f);
        }
    }
}

void func_80801CE8_chboilerboss(Actor *actor)
{
    BoilerBossMem *boss;
    boss = actor_getAdditionalMem(actor, 0);

    if (_subaddieaudioquick_entrypoint_3(actor, boss->unk24, D_80802B20_chboilerboss,
                                         0.0f) != 0 ||
        _subaddieaudioquick_entrypoint_3(actor, boss->unk30, D_80802B20_chboilerboss,
                                         0.5f) != 0) {
        func_800E1610(0, 15.0f, 0.6f, actor->position);
        func_80018820(0, 0.5f, 0.2f);
    }
}

void func_80801D80_chboilerboss(Actor *actor, s32 text_id, s32 choice)
{
    BoilerSpawnWord1506 spawn_y;

    switch (text_id) {
        case ASSET_F97_DIALOG_OLD_KING_COAL_GGM_INTRO:
        case ASSET_F9E_DIALOG_OLD_KING_COAL_GGM_RETURN:
            func_80802414_chboilerboss(actor);
            break;
        case ASSET_F99_DIALOG_OLD_KING_COAL_GGM_DAMAGED_1:
        case ASSET_F9A_DIALOG_OLD_KING_COAL_GGM_DAMAGED_2:
        case ASSET_F9B_DIALOG_OLD_KING_COAL_GGM_DAMAGED_3:
            func_80109FE8(actor, 1);
            func_808026F0_chboilerboss(actor);
            func_808024DC_chboilerboss(actor);
            break;
        case ASSET_F98_DIALOG_OLD_KING_COAL_GGM_DEFEAT:
            spawn_y.local_0 = actor->position[1] + 200.0f;
            _chbaddiesetup_entrypoint_5(
                (void (*)()) _chbaddiesetup_entrypoint_10, 5, *(s32 *) &actor->position[0], spawn_y.local_1,
                *(s32 *) &actor->position[2], *(s32 *) &actor->rotation[1]);
            _chexploder_entrypoint_5(actor, 0x795, actor->position, actor->rotation[1],
                                     actor->scale, 3);
            func_800FDC28(0);
            func_80800F34_chboilerboss(actor, 12);
            break;
        case ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN:
            if (choice > 0)
                _gcfrontend_entrypoint_11();
            else
                _gcfrontend_entrypoint_10();
    }
}

void func_80801EB4_chboilerboss(Actor *actor)
{
    f32 ratio;
    f32 value = func_8010203C(actor, actor->unk70_10);
    ratio = D_80802B58_chboilerboss / func_80105AC4(actor);
    func_80101CDC(actor, value * ratio);
}

void func_80801F10_chboilerboss(Actor *actor)
{
    if (flag_getValue(FLAG_086_GGM_OLD_KING_COAL_DEFEATED) != 0) {
        actor_mark_delete(actor);
    }
}

void func_80801F44_chboilerboss(Actor *actor)
{
    Actor *parent;

    if (!actor->unk64_20) {
        parent = actorList_getFromMarker(actor->unk3C);
        switch (actor->unk6C_9) {
            case PROP_223_OLD_KING_COAL_LEFT_ARM:
                parent->unk0->unk28_13 = 0;
                parent->unk0->unk18_1 = (u8) (parent->unk0->unk18_1 | 1);
                break;
            case PROP_224_OLD_KING_COAL_RIGHT_ARM:
                parent->unk0->unk28_12 = 0;
                parent->unk0->unk18_1 = (u8) (parent->unk0->unk18_1 | 2);
                break;
            case PROP_225_OLD_KING_COAL_HEAD:
                parent->unk0->unk28_11 = 0;
                parent->unk0->unk18_1 = (u8) (parent->unk0->unk18_1 | 4);
        }
        actor->unk64_20 = 1;
    }

    if (func_80101DDC(actor))
        _subaddiefade_entrypoint_3(actor);
    func_80802098_chboilerboss(actor);
}

void func_80802098_chboilerboss(Actor *actor)
{
    switch (actor->unk6C_9) {
        case PROP_223_OLD_KING_COAL_LEFT_ARM:
        case PROP_224_OLD_KING_COAL_RIGHT_ARM:
            _subaddieaudioquick_entrypoint_4(actor, actor->position, D_80802EB0_chboilerboss,
                                             D_80802EC4_chboilerboss);
            break;
        case PROP_225_OLD_KING_COAL_HEAD:
            _subaddieaudioquick_entrypoint_4(actor, actor->position, D_80802EB0_chboilerboss,
                                             D_80802ED0_chboilerboss);
    }
}

void func_80802114_chboilerboss(Actor *actor)
{
    BoilerBossMem *boss;

    boss = actor_getAdditionalMem(actor, 0);

    if (timer_reachedZero(&boss->unk5C)) {
        func_80109EF4(actor, 0x40);
    }

    timer_reachedZero(&boss->timer);

    switch (boss->phase) {
        case 0:
            if (func_800CEAA8(0)) {
                func_800CE88C(0, 0);
            }
            break;
        case 1:
            func_800CE8D8(0, 150.0f, 150);
            func_800CE88C(0, 1);
            boss->phase = 2;
            break;
        case 2:
            if (func_800CEAD0(0)) {
                boss->phase = 3;
                sfx_playCommandList(0, D_80802EE4_chboilerboss);
                func_80800F34_chboilerboss(actor, 0xA);
                func_8080238C_chboilerboss(actor, ASSET_F9D_DIALOG_OLD_KING_COAL_GGM_MAXIMUM_TEMPERATURE, 0);
            }
    }
}

void func_8080221C_chboilerboss(Actor *actor, s32 stoke, f32 arg)
{
    Actor *furnace;
    f32 *pos;
    pos = actor->position;

    if (!actor->unk3C) {
        furnace = _subaddiefind_entrypoint_0(pos, PROP_321_BOILER_ID, -1, 0);
        if (!furnace) {
            return;
        }
        actor->unk3C = furnace->unk0;
    }

    furnace = actorList_getFromMarker(actor->unk3C);

    if (stoke) {
        _chboilerid_entrypoint_6(furnace, arg);
    }

    else {
        _chboilerid_entrypoint_5(furnace);
    }
    ml_vec3f_copy(BOILERBOSS_DATA(furnace)->unk0, pos);
}

void func_808022BC_chboilerboss(Actor *actor)
{
    Actor *target;
    f32 *pos;

    target = actorList_getFromMarker(event_getPointer());
    _chexploder_entrypoint_12(actorList_getFromMarker(event_getPointer()), 0x4B);
    func_808027E4_chboilerboss(actor, 8, 0x30, target->unk0);
    pos = actor->position;
    _subaddieaudioquick_entrypoint_2(actor, pos, D_80802F60_chboilerboss);
    func_800BABB8(0, pos, pos, actor->scale, D_80802EF8_chboilerboss);

    if (game_isReplayMinigame() == 0) {
        collectable_spawnItem(JIGGY_B_GGM_BOSS_OLD_KING_COAL, TYPE_1_JIGGY, pos, 1, 0);
    }

    flag_setValueTrue(FLAG_086_GGM_OLD_KING_COAL_DEFEATED);
    flag_setValueFalse(FLAG2_670_GGM_OLD_KING_COAL_MAXIMUM_TEMPERATURE);
}

void func_8080238C_chboilerboss(Actor *actor, s32 text_id, s32 flags)
{
    flags |= 0x104;
    _subaddiedialog_entrypoint_11(actor->unk0, text_id, flags, actor->position, ZOOMBOX_SPRITE_42_OLD_KING_COAL);
}

s32 func_808023C8_chboilerboss(Actor *actor)
{
    BoilerBossMem *boss;

    boss = actor_getAdditionalMem(actor, 0);

    if ((boss->unk60 == 0) && (boss->unk64 != 0)) {
        func_80800F34_chboilerboss(actor, 2);
    }

    return 0;
}

void func_80802414_chboilerboss(Actor *actor)
{
    BoilerBossMem *boss;
    boss = actor_getAdditionalMem(actor, 0);
    func_808026F0_chboilerboss(actor);
    func_800A51C0();
    func_80800F34_chboilerboss(actor, 5);
    func_80109FE8(actor, 1);
    boss->phase = 1;
    boss->timer = D_80802B5C_chboilerboss[0].a * 0.5f;
    boss->unk60 = 2;
    flag_setValueTrue(FLAG_179_HAS_ENTERED_OLD_KING_COAL_FIGHT);
    _gcfrontend_entrypoint_9(0x24);
    actor_enableCollision(actor);
    func_800FDC28(3);
}

void func_808024B8_chboilerboss(Actor *arg0)
{
    func_800FDC28(0x1);
}

void func_808024DC_chboilerboss(Actor *actor)
{
    BoilerBossMem *boss;
    boss = actor_getAdditionalMem(actor, 0);

    if (boss->unk57 == 0 && boss->unk58 != 0 && boss->unk59 == 0) {
        func_80802538_chboilerboss(actor);
        boss->unk58 = 0;
    }
}

void func_80802538_chboilerboss(Actor *actor)
{
    BoilerBossMem *boss;
    boss = actor_getAdditionalMem(actor, 0);

    if (boss->unk57 == 0) {
        func_800F4AF4(character_getActiveIndex(), 0x14);
        boss->unk57 = 1;
    }

    func_808025DC_chboilerboss(actor);
}

void func_80802594_chboilerboss(Actor *actor)
{
    BoilerBossMem *state;

    state = actor_getAdditionalMem(actor, 0);

    if (state->unk57 != 0) {
        func_800F4B20(character_getActiveIndex());
        state->unk57 = 0;
    }
}

void func_808025DC_chboilerboss(Actor *actor)
{
    BoilerBossMem *state;
    f32 cam_pos[3];

    state = actor_getAdditionalMem(actor, 0);

    if (state->unk57) {
        if (_plcamera_entrypoint_10(character_getActiveIndex()) != 20) {
            state->unk57 = 0;
            return;
        }
        ml_vec3f_copy(cam_pos, actor->position);
        cam_pos[1] += 400.0f;
        _plcamera_entrypoint_9(character_getActiveIndex(), cam_pos, 0.0f);
        func_80116088(func_80110014(character_getCamera(character_getActiveIndex())), cam_pos);
    }
}

int func_80802690_chboilerboss(Actor *actor, s32 dialog_id, s32 dialog_arg)
{
    if (_gcdialogcamera_entrypoint_0(dialog_id, dialog_arg) != 0) {
        if (((BoilerBossMem *) actor_getAdditionalMem(actor, 0))->unk59 != 2) {
            func_80802730_chboilerboss(actor, 2, 1);
        }
        return 2;
    }

    return 1;
}

void func_808026F0_chboilerboss(Actor *actor)
{
    BoilerBossMem *state;

    state = actor_getAdditionalMem(actor, 0);

    if (state->unk59 != 0) {
        _capod_entrypoint_3(0);
        state->unk59 = 0;
    }
}

void func_80802730_chboilerboss(Actor *actor, s32 arg_a, s32 arg_b)
{
    BoilerBossMem *state;

    state = actor_getAdditionalMem(actor, 0);

    switch (state->unk59) {
        case 0:
            _capod_entrypoint_2(actor->unk0, 20, 0);
        case 1:
            _capod_entrypoint_8(1);
            state->unk59 = 2;
            _gcdialogcamera_entrypoint_3(D_80802AA0_chboilerboss, actor->scale);
            _gcdialogcamera_entrypoint_4(actor->position);
            _gcdialogcamera_entrypoint_5(actor->rotation);
            _gcdialogcamera_entrypoint_8();
        case 2:
            _capod_entrypoint_7(arg_a, arg_b);
    }
}

void func_808027E4_chboilerboss(Actor *actor, s32 arg_a, s32 arg_b, Unk80132ED0 *target)
{
    BoilerBossMem *state;
    state = actor_getAdditionalMem(actor, 0);
    if (target == NULL)
        target = actor->unk0;

    switch (state->unk59) {
        case 0:
            _capod_entrypoint_2(actor->unk0, 0x14, arg_b);
        case 2:
            state->unk59 = 1;
        case 1:
            _capod_entrypoint_6(target, arg_a, arg_b);
    }
}
