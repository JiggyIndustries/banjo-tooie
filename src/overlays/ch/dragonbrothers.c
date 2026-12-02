#include "common.h"
#include "ch/exploder.h"
#include "core2/1E7E9A0.h"
#include "core2/collision/dispatch.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/theme.h"
#include "core2/actorlist.h"
#include "core2/rand.h"
#include "su/expression.h"
#include "ch/introtext.h"
#include "core1/init.h"
#include "core1/joy.h"
#include "ba/activeplayer.h"
#include "core2/sprite/sprite.h"
#include "core2/particle/particle.h"
#include "core2/gc/dialog.h"
#include "core2/sfx/source.h"
#include "core2/collectable.h"
#include "core2/huditem.h"
#include "core2/model/modelRender.h"
#include "core2/nc/camera_motor2.h"
#include "core2/sprite/render.h"
#include "core2/map/gsworld.h"
#include "core2/actor_cubepropsystem.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"
#include "core2/actormodel.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actorplayer.h"
#include "core2/sfxchannel.h"
#include "core2/nc/camera_nodemanager.h"
#include "fx/egg.h"
#include "gc/dialogcamera.h"
#include "gc/frontend.h"
#include "nc/pod.h"
#include "pl/su.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedraw25d.h"
#include "su/baddiefade.h"
#include "su/baddiefind.h"
#include "su/baddieskeleton.h"
#include "su/eggmisc.h"


typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
} DragonbrothersData;

#define DRAGONBROTHERS_DATA(a) ((DragonbrothersData *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ u8 pad10[0xC];
    /* 0x1C */ f32 unk1C;
} DragonbrothersData2;

#define DRAGONBROTHERS2_DATA(a) ((DragonbrothersData2 *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ f32 unk10[3];
} DragonbrothersData3;

#define DRAGONBROTHERS3_DATA(a) ((DragonbrothersData3 *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ f32 unk10[3];
} DragonbrothersData4;

#define DRAGONBROTHERS4_DATA(a) ((DragonbrothersData4 *) (a)->actorData)

extern f32 ml_vec2f_magnitude_sq(f32 *);
// The additional memory of actor 890.
typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ f32 unk10;
} DragonEggMem;
// The additional memory of actor 887.
typedef struct {
    /* 0x00 */ u8 unk0[4];
    /* 0x04 */ u8 unk4[4];
    /* 0x08 */ s8 unk8[4];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ f32 unk24[3];
    /* 0x30 */ f32 unk30[3];
    /* 0x3C */ f32 unk3C;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 unk48;
    /* 0x4C */ u8 pad4C[8];
    /* 0x54 */ u8 unk54;
    /* 0x55 */ u8 unk55;
    /* 0x56 */ u8 pad56[2];
    /* 0x58 */ u8 unk58;
    /* 0x59 */ u8 unk59;
    /* 0x5A */ u8 unk5A;
    /* 0x5B */ u8 unk5B;
    /* 0x5C */ u8 unk5C;
    /* 0x5D */ u8 unk5D;
    /* 0x5E */ s8 unk5E;
    /* 0x5F */ u8 unk5F;
    /* 0x60 */ s8 unk60;
    /* 0x61 */ u8 unk61;
    /* 0x62 */ u8 unk62;
    /* 0x63 */ u8 unk63;
    /* 0x64 */ u8 unk64;
    /* 0x65 */ u8 pad65[3];
} DragonbrothersMem;
extern void _fxegg_entrypoint_0(s32, f32 *, f32);
extern s32 _subaddiecustomhits_entrypoint_2(Unk80132ED0 *, f32 *, f32, f32 *, s32);
void func_808012B4_chdragonbrothers(Actor *actor, s32 state);
void func_808049D4_chdragonbrothers(Actor *param_0);

void func_80802574_chdragonbrothers(Actor *actor);
void func_808034DC_chdragonbrothers(Actor *actor, GraphicsBuffers *arg);
void func_808003D8_chdragonbrothers(Actor* arg0);
void func_80800070_chdragonbrothers(Actor *actor);
s32 func_80801D40_chdragonbrothers(Actor *actor, s32 msg, s32 msg_data);
void func_808038AC_chdragonbrothers(Actor *actor);
void func_80803EFC_chdragonbrothers(Actor *actor, GraphicsBuffers *arg);
void func_808036E4_chdragonbrothers(Actor *arg0);
void func_80803574_chdragonbrothers(Actor *actor);
s32 func_80803DC4_chdragonbrothers(Actor *actor, s32 msg, s32 msg_data);
void func_808040A8_chdragonbrothers(Actor *actor);
void func_80804318_chdragonbrothers(Actor *actor, GraphicsBuffers *arg);
void func_808040A0_chdragonbrothers(Actor *arg0);
void func_80803F4C_chdragonbrothers(Actor *actor);
s32 func_80804350_chdragonbrothers(Actor *actor, s32 msg, s32 msg_data);
void func_80804AA4_chdragonbrothers(Actor *actor);
void func_80804C90_chdragonbrothers(Actor *param_0, GraphicsBuffers *param_1);
void func_808048A4_chdragonbrothers(Actor *arg0);
void func_8080449C_chdragonbrothers(Actor *actor);
s32 func_80804C6C_chdragonbrothers(Actor *param_0, s32 msg, s32 param_2);
void func_80804E1C_chdragonbrothers(Actor *actor);
void func_80804DB0_chdragonbrothers(Actor *arg0);
void func_80804CD0_chdragonbrothers(Actor *actor);

s16 D_808053A0_chdragonbrothers[8] = {19, SFX_4AD_MOVE_LOOP, 22, 18000, 1, 2000, 5000, 0};
s16 D_808053B0_chdragonbrothers[12] = {19, SFX_605_DRAGON_BROTHER_DIE, 13, 243, 268, 22, 32767, 1, 8000, 10000, 0, 0};
s16 D_808053C8_chdragonbrothers[12] = {19, SFX_630_DRAGON_BROTHER_TALK, 13, 243, 268, 22, 24000, 1, 8000, 10000, 0, 0};
s16 D_808053E0_chdragonbrothers[24] = {
    19, SFX_600_DRAGON_BROTHER_ATTACK, 13, 243, 268, 22, 24000, 1, 5000, 10000, 0, 0, 19, SFX_49E_LIP_SMACK, 13, 243, 268, 22, 18000, 1,
    5000, 7500, 0, 0
};
s16 D_80805410_chdragonbrothers[10] = {19, SFX_416_HITTING_AN_ENEMY_2, 10, 192, 22, 24000, 1, 8000, 10000, 0};
s16 D_80805424_chdragonbrothers[12] = {19, SFX_3FF_CLAW_SWIPE, 13, 204, 230, 25, 18000, 24000, 1, 5000, 10000, 0};
s16 D_8080543C_chdragonbrothers[6] = {19, SFX_686_HFP_EGG_POD_HIT, 24, 2, 0, 0};
s16 D_80805448_chdragonbrothers[12] = {19, SFX_413_EXPLOSION_1, 13, 243, 268, 22, 28000, 1, 10000, 15000, 0, 0};
s16 D_80805460_chdragonbrothers[10] = {19, SFX_601_UNKNOWN, 13, 243, 268, 24, 1, 5000, 10000, 0};
s16 D_80805474_chdragonbrothers[10] = {19, SFX_603_ICE_ROCK_THROW, 13, 243, 268, 24, 1, 5000, 10000, 0};
s16 D_80805488_chdragonbrothers[8] = {19, SFX_4CC_MOVE_STOP, 22, 12000, 1, 2500, 5000, 0};
ActorAnimation D_80805498_chdragonbrothers[24] = {
    {0.0f, 0, 0},
    {12.0f, ASSET_4B6_ANIM_DRAGON_BROTHER_IDLE, 1},
    {12.0f, ASSET_4B6_ANIM_DRAGON_BROTHER_IDLE, 1},
    {1.0f, ASSET_344_ANIM_DRAGON_BROTHER_ENTER, 68},
    {12.0f, ASSET_4B6_ANIM_DRAGON_BROTHER_IDLE, 1},
    {5.125f, ASSET_344_ANIM_DRAGON_BROTHER_ENTER, 66},
    {12.0f, ASSET_4B6_ANIM_DRAGON_BROTHER_IDLE, 1},
    {1.167f, ASSET_35C_ANIM_DRAGON_BROTHER_IDLE, 65},
    {1.291f, ASSET_334_ANIM_DRAGON_BROTHER_UNKNOWN, 66},
    {1.167f, ASSET_35C_ANIM_DRAGON_BROTHER_IDLE, 65},
    {1.167f, ASSET_35C_ANIM_DRAGON_BROTHER_IDLE, 65},
    {0.833f, ASSET_335_ANIM_DRAGON_BROTHER_HIT, 66},
    {0.833f, ASSET_335_ANIM_DRAGON_BROTHER_HIT, 2},
    {0.833f, ASSET_336_ANIM_DRAGON_BROTHER_UNKNOWN, 65},
    {1.04f, ASSET_342_ANIM_DRAGON_BROTHER_SWEEP_ENTER, 66},
    {12.0f, ASSET_346_ANIM_DRAGON_BROTHER_TALK, 65},
    {1.316f, ASSET_343_ANIM_DRAGON_BROTHER_SWEEP_START, 66},
    {0.66f, ASSET_337_ANIM_DRAGON_BROTHER_UNKNOWN, 65},
    {0.57f, ASSET_347_ANIM_DRAGON_BROTHER_SWEEP_END, 66},
    {3.23f, ASSET_351_ANIM_DRAGON_BROTHER_DEFEATED, 66},
    {11.3f, ASSET_352_ANIM_DRAGON_BROTHER_DEFEATED_TALK, 66},
    {9.67f, ASSET_353_ANIM_DRAGON_BROTHER_DEFEATED_TALK_LOOP, 65},
    {3.0f, ASSET_35F_ANIM_DRAGON_BROTHER_LEAVE, 66},
    {0.53f, ASSET_338_ANIM_DRAGON_BROTHER_UNKNOWN, 577},
};
s16 D_80805558_chdragonbrothers[12] = {19, SFX_604_DRAGON_BROTHER_HIT, 13, 243, 268, 22, 32767, 1, 8000, 10000, 0, 0};
f32 D_80805570_chdragonbrothers[3] = {0.0f, 0.0f, 3.1e+03f};
f32 D_8080557C_chdragonbrothers[3] = {0.0f, 2.5e+02f, 0.0f};
s16 D_80805588_chdragonbrothers[28] = {
    29, ASSET_9CE_SPRITE_FIRE, 22, 4608, 50, 2, 21, 0, 153, 34, 409, 512, 307, 409, 43, 166, 166, 27, 300, 600, 24,
    0, 0, 6400, 6400, 23, 128, 0
};
s16 D_808055C0_chdragonbrothers[14] = {19, SFX_483_FIRE_CRACKING, 518, 7, 22, 18000, 14, 307, 368, 384, 1, 5000, 7500, 0};
s16 D_808055DC_chdragonbrothers[22] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 22, 4608, 21, 0, 76, 34, 409, 512, 307, 409, 43, 64, 166, 27, 300, 600, 23, 128, 0, 0
};
Vec3f D_80805608_chdragonbrothers = {0.0f, 1.5e+03f, 1.4e+02f};
Vec3f D_80805614_chdragonbrothers = {0.0f, 0.0f, 3.1e+03f};
f32 D_80805620_chdragonbrothers[4] = {300.0f, 350.0f, 250.0f, 50.0f};
f32 D_80805630_chdragonbrothers[4] = {350.0f, 200.0f, 200.0f, 50.0f};
f32 D_80805640_chdragonbrothers[4] = {800.0f, 250.0f, 250.0f, 650.0f};
f32 D_80805650_chdragonbrothers[3] = {0.0f, 0.0f, 2960.0f};
f32 D_8080565C_chdragonbrothers[3] = {0.0f, 0.0f, 2960.0f};
f32 D_80805668_chdragonbrothers[4] = {0.05f, 0.2f, 0.27f, -1.0f};
s16 D_80805678_chdragonbrothers[14] = {19, SFX_602_DRAGON_BROTHER_SWEEP_LOOP, 518, 7, 22, 18000, 14, 243, 268, 64, 1, 5000, 7500, 0};
f32 D_80805694_chdragonbrothers[5] = {0.03f, 0.31f, 0.57f, 0.83f, -1.0f};
ActorData D_808056A8_chdragonbrothers = {MARKER_02E_DRAGON_BROTHER, PROP_377_DRAGON_BROTHER, ASSET_7FC_MODEL_CHILLI_BILLI, 3, D_80805498_chdragonbrothers, func_80802574_chdragonbrothers,
    func_80105834, func_808034DC_chdragonbrothers, 0, 0, 0.0f, 0, 0, {{8, 1388}},
    func_808003D8_chdragonbrothers, func_80108EE8, 0x68, 0, func_80800070_chdragonbrothers,
    actor_new, {{-32736, 2}}, func_80801D40_chdragonbrothers, NULL};
ActorAnimation D_808056F0_chdragonbrothers[10] = {
    {0.0f, 0, 0},
    {0.9375f, ASSET_332_ANIM_HFP_EGG_POD_OPEN, 68},
    {0.9375f, ASSET_332_ANIM_HFP_EGG_POD_OPEN, 68},
    {0.9375f, ASSET_332_ANIM_HFP_EGG_POD_OPEN, 74},
    {0.5f, ASSET_333_ANIM_HFP_EGG_POD_LAUNCH, 68},
    {0.15f, ASSET_333_ANIM_HFP_EGG_POD_LAUNCH, 2},
    {0.9375f, ASSET_332_ANIM_HFP_EGG_POD_OPEN, 146},
    {0.9375f, ASSET_332_ANIM_HFP_EGG_POD_OPEN, 146},
    {0.9375f, ASSET_332_ANIM_HFP_EGG_POD_OPEN, 68},
    {0.9375f, ASSET_332_ANIM_HFP_EGG_POD_OPEN, 68},
};
Vec3f D_80805740_chdragonbrothers = {0.0f, 264.0f, -118.0f};
ActorData D_8080574C_chdragonbrothers = {MARKER_02F_HFP_EGG_POD, PROP_378_HFP_EGG_POD, ASSET_801_MODEL_HFP_EGG_POD, 1, D_808056F0_chdragonbrothers, func_808038AC_chdragonbrothers,
    func_80105834, func_80803EFC_chdragonbrothers, 0, 0, 0.0f, 0, 0, {{8, 3140}},
    func_808036E4_chdragonbrothers, func_80108ED0, 0, 0, func_80803574_chdragonbrothers,
    actor_new, {{0, 0}}, func_80803DC4_chdragonbrothers, NULL};
s16 D_80805794_chdragonbrothers[10] = {19, SFX_5B8_UNKNOWN, 24, 1, 1250, 2500, 13, 307, 332, 0};
s16 D_808057A8_chdragonbrothers[28] = {
    29, ASSET_9CE_SPRITE_FIRE, 22, 4608, 50, 2, 21, 0, 153, 34, 409, 512, 307, 409, 43, 166, 166, 27, 300, 300, 24,
    0, 0, 6400, 6400, 23, 128, 0
};
s16 D_808057E0_chdragonbrothers[24] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 22, 4608, 50, 2, 21, 0, 153, 34, 409, 512, 307, 409, 43, 166, 166, 27, 300, 300, 23,
    128, 0, 0
};
s16 D_80805810_chdragonbrothers[24] = {
    29, ASSET_9E0_SPRITE_BLUE_SPARKLE, 22, 4608, 14, 96, 96, 21, 25, 153, 34, 256, 256, 102, 102, 39, -400, 400, -800, 800,
    43, 76, 153, 0
};
s16 D_80805840_chdragonbrothers[24] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 22, 4608, 14, 50, 150, 21, 64, 166, 34, 409, 512, 307, 409, 43, 64, 268, 23, 128, 45,
    100, 300, 0
};
s16 D_80805870_chdragonbrothers[28] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 22, 4608, 14, 50, 150, 21, 64, 166, 34, 409, 512, 307, 409, 43, 64, 268, 23, 128, 45,
    100, 300, 31, 16448, 16384, 0, 0
};
ActorData D_808058A8_chdragonbrothers = {MARKER_030_HFP_FIRE_ROCK, PROP_379_HFP_FIRE_ROCK, ASSET_815_MODEL_HFP_FIRE_ROCK, 1, NULL, func_808040A8_chdragonbrothers, func_80105834, func_80804318_chdragonbrothers,
    0, 0, 1.0f, 0, 0, {{0, 4100}}, func_808040A0_chdragonbrothers, func_80108EE8,
    0, 0, func_80803F4C_chdragonbrothers, actor_new, {{0, 0}}, func_80804350_chdragonbrothers,
    NULL};
s16 D_808058F0_chdragonbrothers[8] = {0x0, ASSET_9D7_SPRITE_NORMAL_EGG, ASSET_9C1_SPRITE_FIRE_EGG, ASSET_9C0_SPRITE_ICE_EGG, ASSET_9C2_SPRITE_GRENADE_EGG, ASSET_9C3_SPRITE_GOLDEN_EGG, ASSET_9C4_SPRITE_CLOCKWORK_EGG, 0x0};
s16 D_80805900_chdragonbrothers[12] = {19, SFX_407_EGGSHELL_BREAKING, 13, 294, 320, 22, 18000, 1, 10000, 15000, 0, 0};
s16 D_80805918_chdragonbrothers[36] = {
    1808, 29, ASSET_9D6_SPRITE_EXPLOSION, 21, 2, 153, 22, 512, 30, 50, 50, 14, 110, 120, 38, 0, 0, -100, 0, 0, 100, 25, 1,
    1, 34, 153, 204, 409, 512, 42, 10, 10, 128, 140, 15, 0
};
s16 D_80805960_chdragonbrothers[36] = {
    1296, 29, ASSET_9D6_SPRITE_EXPLOSION, 21, 2, 153, 22, 512, 30, 50, 50, 14, 30, 60, 38, 0, 0, -100, 0, 0, 100, 25, 0,
    0, 34, 153, 204, 512, 716, 42, 8, 8, 102, 102, 15, 0
};
s16 D_808059A8_chdragonbrothers[24] = {
    272, 29, ASSET_9D6_SPRITE_EXPLOSION, 21, 2, 204, 22, 512, 30, 50, 50, 25, 0, 0, 34, 204, 204, 896, 896, 43, 89, 89,
    282, 0
};
s16 D_808059D8_chdragonbrothers[10] = {19, SFX_413_EXPLOSION_1, 22, 26000, 13, 243, 268, 2, 0, 0};
s16 D_808059EC_chdragonbrothers[14] = {19, SFX_483_FIRE_CRACKING, 518, 7, 22, 18000, 14, 307, 368, 384, 1, 5000, 7500, 0};
ActorData D_80805A08_chdragonbrothers = {MARKER_031_DRAGON_BROTHERS_EGG, PROP_37A_DRAGON_BROTHERS_EGG, ASSET_9D7_SPRITE_NORMAL_EGG, 1, NULL, func_80804AA4_chdragonbrothers, func_80105834, func_80804C90_chdragonbrothers,
    0, 0, 1.0f, 0, 0, {{0, 1028}}, func_808048A4_chdragonbrothers, NULL, 0x14, 0,
    func_8080449C_chdragonbrothers, actor_new, {{-32768, 2}}, func_80804C6C_chdragonbrothers,
    NULL};
f32 D_80805A50_chdragonbrothers[3] = {414.0f, -460.0f, 3400.0f};
ActorData D_80805A5C_chdragonbrothers = {MARKER_033_DRAGON_BROTHERS_ARCH_GRILL, PROP_37B_DRAGON_BROTHERS_ARCH_GRILL, ASSET_8D8_MODEL_HFP_ARCH_GRILL, 3, NULL, func_80804E1C_chdragonbrothers, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{10, 3076}}, func_80804DB0_chdragonbrothers, NULL, 0, 0, func_80804CD0_chdragonbrothers,
    actor_new, {{-32768, 2050}}, NULL, NULL};

// Dragon boss: init per brother, state machine, attacks, camera, music, defeat and jiggy.
void func_80800000_chdragonbrothers(Actor *actor, s32 value)
{
    DragonbrothersMem *pod_cmd;
    s32 i;
    pod_cmd = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < 4; i++) {
        if (pod_cmd->unk0[i] != 2)
            pod_cmd->unk0[i] = value;
    }
}

void func_80800070_chdragonbrothers(Actor *actor)
{
    DragonbrothersMem *data;
    s32 unk_0;
    s32 i;

    data = actor_getAdditionalMem(actor, 0);
    unk_0 = _glcutDll_entrypoint_20();
    data->unk20 = -1;
    actor->unk74_7 = actor->unk74_7 - 0x32;
    if (map_getCurrent() == MAP_12B_HFP_CHILLI_BILLI) {
        actor->unk7A_8 = 0;
    } else {
        actor->unk7A_8 = 1;
    }
    if (actor->unk7A_8) {
        func_801032B0(actor, ASSET_7FD_MODEL_CHILLY_WILLY, actor->unk0->unk16);
    }
    for (i = 0; i < 4; i++) {
        data->unk0[i] = 0;
        data->unk4[i] = 0;
        data->unk8[i] = 0;
    }
    data->unk5C = 8;
    data->unk10 = 4;
    if (!unk_0) {
        if (flag_getValue(FLAG_1D5_HFP_CHILLY_WILLY_DEFEATED) && flag_getValue(FLAG_1D6_HFP_CHILLI_BILLI_DEFEATED)) {
            if ((actor->unk7A_8 && flag_getValue(FLAG_1D2_HFP_CHILLY_WILLY_DEFEATED_LAST)) ||
                (!actor->unk7A_8 && !flag_getValue(FLAG_1D2_HFP_CHILLY_WILLY_DEFEATED_LAST))) {
                collectable_spawnItem(JIGGY_3D_HFP_DRAGON_BROTHERS_DEFEATED, TYPE_1_JIGGY, D_80805570_chdragonbrothers, 0, actor->unk0);
            }
        }
        if ((actor->unk7A_8 && flag_getValue(FLAG_1D5_HFP_CHILLY_WILLY_DEFEATED)) ||
            (!actor->unk7A_8 && flag_getValue(FLAG_1D6_HFP_CHILLI_BILLI_DEFEATED))) {
            _chintrotext_entrypoint_2(1);
            actor_mark_delete(actor);
            return;
        }
        if (game_isReplayMinigame()) {
            if (actor->unk7A_8) {
                actor->unk64_19 = 1;
            }
        } else if ((actor->unk7A_8 && flag_getValue(FLAG_1D6_HFP_CHILLI_BILLI_DEFEATED)) ||
                   (!actor->unk7A_8 && flag_getValue(FLAG_1D5_HFP_CHILLY_WILLY_DEFEATED))) {
            actor->unk64_19 = 1;
        }
    }
    if (actor->unk64_19) {
        data->unkC = 12;
    } else {
        data->unkC = 6;
    }
    data->unk58 = 0;
    data->unk59 = 0;
    data->unk5D = 0;
    data->unk5E = 0;
    data->unk60 = 0;
    data->unk5F = 0;
    data->unk55 = 0;
    _suexpression_entrypoint_7(actor, 1, actor->unk7A_8 ? 0x75 : 0x76);
    if (unk_0) {
        func_808012B4_chdragonbrothers(actor, 1);
        return;
    }
    actor->unk64_16 = 0;
    if ((actor->unk7A_8 && flag_getValue(FLAG_1D3_HAS_ENTERED_CHILLY_WILLY_FIGHT)) || (!actor->unk7A_8 && flag_getValue(FLAG_1D4_HAS_ENTERED_CHILLI_BILLI_FIGHT))) {
        func_808012B4_chdragonbrothers(actor, 4);
    }
}

void func_808003D8_chdragonbrothers(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
int func_808003F8_chdragonbrothers(Actor *actor)
{
    switch (actor->unk70_10) {
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            return 1;
    }
    return 0;
}

int func_80800438_chdragonbrothers(Actor *actor)
{
    DragonbrothersMem *data;
    data = actor_getAdditionalMem(actor, 0);
    if (actor->unk74_29 == 0) {
        return 0;
    } else {
        _ncpod_entrypoint_17(character_getCamera(data->unk20), 0);
        actor->unk74_29 = 0;
        return 1;
    }
}

void func_808004A4_chdragonbrothers(Actor *actor, s32 mode)
{
    DragonbrothersMem *data;
    f32 cam_pos[3];
    f32 cam_rot[3];
    f32 focus_pos[3];

    data = actor_getAdditionalMem(actor, 0);
    if (mode) {
        func_800F5A2C(data->unk20, 5, focus_pos);
        ml_vec3f_copy(cam_pos, focus_pos);
        ml_vec3f_apply_scale(cam_pos, 1.25f);
        cam_pos[1] += 375.0f;
        func_800A516C(cam_rot, focus_pos, cam_pos);
    } else {
        character_getCoords(data->unk20, cam_pos);
        func_800F1EA4(cam_pos, &cam_rot[1]);
        cam_rot[2] = 0.0f;
        cam_rot[0] = 0.0f;
        func_800EEC30(cam_pos, 0.0f, cam_rot[1], 4500.0f);
        cam_rot[1] = -cam_rot[1];
    }
    func_800A5240(cam_pos);
    func_800A526C(cam_rot);
    func_800A51C0();
    func_800A5240(cam_pos);
    func_800A526C(cam_rot);
}

void func_808005A4_chdragonbrothers(f32 out[3], s32 preset)
{
    switch (preset) {
        case 0:
            out[0] = 5500.0f;
            out[1] = -10.0f;
            out[2] = 1200.0f;
            return;
        case 1:
            out[0] = 4750.0f;
            out[1] = -5.0f;
            out[2] = 650.0f;
            return;
        case 2:
            out[0] = 4000.0f;
            out[1] = 0.0f;
            out[2] = 300.0f;
    }
}

f32 func_8080063C_chdragonbrothers(Actor *actor)
{
    f32 yaw;
    f32 offset;
    f32 len;
    f32 vec[3];

    yaw = ((DragonbrothersMem *) actor_getAdditionalMem(actor, 0))->unk18;
    offset = mlDiffDegF(yaw, DRAGONBROTHERS2_DATA(actor)->unk0) * 20.0f;
    func_8008FFBC(vec);
    len = ml_vec2f_magnitude_sq(vec);
    vec[1] = len;
    offset *= ml_map_f(vec[1], 0.0f, 5000.0f, 0.0f, 1.0f);
    return yaw + offset;
}

void func_808006C8_chdragonbrothers(Actor *actor)
{
    s32 i;
    f32 pos[3];
    f32 target_yaw;
    f32 cam_pos[3];
    f32 cam_look[3];
    DragonbrothersMem *data;
    f32 dt;
    f32 yaw_diff;
    data = actor_getAdditionalMem(actor, 0);
    dt = time_getDelta();
    if (actor->unk74_29) {
        character_getCoords(data->unk20, pos);
        target_yaw = func_8080063C_chdragonbrothers(actor);
        yaw_diff = mlDiffDegF(target_yaw, data->unk3C);
        data->unk44 += (yaw_diff - data->unk44) * 0.085f;
        data->unk40 += data->unk44;
        if (!func_80016B54(0, 0) && controller_getHeldFrames(0, 3) == 1) {
            switch (data->unk55) {
                case 2:
                    data->unk55 = 1;
                    gcsfx_playWithPitch(SFX_488_CAMERA_ZOOM_MEDIUM, 1.0f, 12000);
                    break;
                case 1:
                    data->unk55 = 0;
                    gcsfx_playWithPitch(SFX_488_CAMERA_ZOOM_MEDIUM, 1.0f, 12000);
                    break;
                case 0:
                    data->unk55 = 2;
                    gcsfx_playWithPitch(SFX_487_CAMERA_ZOOM_CLOSEST, 1.0f, 12000);
            }
            func_808005A4_chdragonbrothers(data->unk30, data->unk55);
        }
        for (i = 0; i != 3; i++) {
            data->unk24[i] +=
                (data->unk30[i] - data->unk24[i]) *
                dt * 5.0f;
        }
        func_800EFCD8(cam_pos, data->unk40, data->unk24[0]);
        cam_pos[1] = data->unk24[2];
        cam_look[0] = data->unk24[1];
        cam_look[1] = data->unk40;
        cam_look[2] = 0.0f;
        _ncpod_entrypoint_8(func_80110024(character_getCamera(data->unk20)), cam_pos,
                            cam_look);
        data->unk3C = target_yaw;
    }
}

void func_808008C8_chdragonbrothers(Actor *actor)
{
    DragonbrothersMem *cam;
    f32 pos[3];

    cam = actor_getAdditionalMem(actor, 0);
    if (!actor->unk74_29) {
        character_getCoords(cam->unk20, pos);
        cam->unk3C = cam->unk40 = func_800F1DF4(D_8080557C_chdragonbrothers, pos);
        cam->unk44 = 0.0f;
        cam->unk48 = 0.0f;
        func_808005A4_chdragonbrothers(cam->unk24, cam->unk55);
        func_808005A4_chdragonbrothers(cam->unk30, cam->unk55);
        _ncpod_entrypoint_16(character_getCamera(cam->unk20), actor->unk0, 3, 0x804);
        actor->unk74_29 = 1;
        func_808006C8_chdragonbrothers(actor);
        func_800A5144();
    }
}

void func_8080098C_chdragonbrothers(Actor *actor, s32 unk_1, s32 unk_2)
{
    DragonbrothersMem *data;
    u8 phase;

    data = actor_getAdditionalMem(actor, 0);
    phase = data->unk5F;
    switch (phase) {
        case 0:
            func_80800438_chdragonbrothers(actor);
            _ncpod_entrypoint_16(character_getCamera(data->unk20), actor->unk0, 3,
                                 0);
        // fallthrough
        case 1:
            _ncpod_entrypoint_12(func_80110024(character_getCamera(data->unk20)),
                                 1);
            data->unk5F = 2;
            _gcdialogcamera_entrypoint_6(actor->unk0);
            _gcdialogcamera_entrypoint_8();
            _ncpod_entrypoint_25(func_80110024(character_getCamera(data->unk20)),
                                 0);
        // fallthrough
        case 2:
            _ncpod_entrypoint_21(character_getCamera(data->unk20), unk_1,
                                 unk_2);
    }
}

void func_80800A80_chdragonbrothers(Actor *actor, s32 unk_1, s32 unk_2, Unk80132ED0 *unk_3)
{
    DragonbrothersMem *data;

    data = actor_getAdditionalMem(actor, 0);
    switch (data->unk5F) {
        case 0:
            func_80800438_chdragonbrothers(actor);
            _ncpod_entrypoint_16(character_getCamera(data->unk20), actor->unk0, 3,
                                 0);
        // fallthrough
        case 2:
            data->unk5F = 1;
        // fallthrough
        case 1:
            _ncpod_entrypoint_20(character_getCamera(data->unk20), unk_3, unk_1,
                                 unk_2);
    }
}

void func_80800B34_chdragonbrothers(Actor *actor, s32 restart)
{
    DragonbrothersMem *state;

    state = actor_getAdditionalMem(actor, 0);
    if (state->unk5F) {
        _ncpod_entrypoint_17(character_getCamera(state->unk20), 0);
        state->unk5F = 0;
        if (restart) {
            func_808008C8_chdragonbrothers(actor);
        }
    }
}

void func_80800B9C_chdragonbrothers(DragonbrothersMem *data, s32 enable, f32 *unk_2)
{
    if (enable) {
        if (!data->unk64)
            func_80090734(1, unk_2);
    } else {
        if (data->unk64)
            func_80090708(0);
    }
    data->unk64 = enable;
}

void func_80800C08_chdragonbrothers(Actor *actor)
{
    f32 progress;
    f32 pos[3];
    progress = func_80101F24(actor);
    if (progress < 0.1f || progress > 0.9f)
        return;
    if (!actor->unk7C_12)
        return;
    if (globalTimer_getTimeMasked(7)) {
        _subaddieskeleton_entrypoint_2(actor->unk0, 4, pos);
        if (!actor->unk7A_8) {
            pos[1] += 100.0f;
            func_800BBCB8(pos, 0, actor->scale, 1, D_80805588_chdragonbrothers);
            _subaddieaudioloop_entrypoint_4(actor, pos, 1, D_808055C0_chdragonbrothers);
        } else {
            pos[1] += 200.0f;
            func_800BBCB8(pos, 0, actor->scale, 1, D_808055DC_chdragonbrothers);
        }
    }
}

void func_80800D20_chdragonbrothers(Actor *actor, s16 dialog_id, u32 flags)
{
    flags |= 6;
    gcdialog_showDialog(dialog_id, flags, actor->position, actor->unk0, 0, 0, actor->unk7A_8 ? 0x75 : 0x76);
    actor->unk74_30 = 1;
}

void func_80800D98_chdragonbrothers(Actor *actor, s32 state)
{
    DragonbrothersMem *data;
    s16 intro_dialog;
    s16 outro_dialog;

    data = actor_getAdditionalMem(actor, 0);
    if (data->unk10 == 4) {
        data->unk20 = _character_findCharOfTransform(TRANSFORM_1_BK);
    }
    data->unk10 = state;
    switch (state) {
        case 1:
            _gcfrontend_entrypoint_9(actor->unk7A_8 ? 0x29 : 0x2A);
            if (actor->unk7A_8) {
                if (!flag_getAndSetValue(FLAG_1D3_HAS_ENTERED_CHILLY_WILLY_FIGHT, 1)) {
                    if (flag_getValue(FLAG_1D6_HFP_CHILLI_BILLI_DEFEATED)) {
                        intro_dialog = ASSET_129C_DIALOG_CHILLY_WILLY_FIGHT_ENTER_BROTHER_DEFEATED;
                    } else if (flag_getValue(FLAG_1D4_HAS_ENTERED_CHILLI_BILLI_FIGHT)) {
                        intro_dialog = ASSET_129A_DIALOG_CHILLY_WILLY_FIGHT_ENTER_BROTHER_MET;
                    } else {
                        intro_dialog = ASSET_1296_DIALOG_CHILLY_WILLY_FIGHT_ENTER;
                    }
                } else {
                    intro_dialog = ASSET_1298_DIALOG_CHILLY_WILLY_FIGHT_ENTER_AGAIN;
                }
            } else {
                if (!flag_getAndSetValue(FLAG_1D4_HAS_ENTERED_CHILLI_BILLI_FIGHT, 1)) {
                    if (flag_getValue(FLAG_1D5_HFP_CHILLY_WILLY_DEFEATED)) {
                        intro_dialog = ASSET_129D_DIALOG_CHILLI_BILLI_FIGHT_ENTER_BROTHER_DEFEATED;
                    } else if (flag_getValue(FLAG_1D3_HAS_ENTERED_CHILLY_WILLY_FIGHT)) {
                        intro_dialog = ASSET_129B_DIALOG_CHILLI_BILLI_FIGHT_ENTER_BROTHER_MET;
                    } else {
                        intro_dialog = ASSET_1297_DIALOG_CHILLI_BILLI_FIGHT_ENTER;
                    }
                } else {
                    intro_dialog = ASSET_1299_DIALOG_CHILLI_BILLI_FIGHT_ENTER_AGAIN;
                }
            }
            if (intro_dialog) {
                func_80800D20_chdragonbrothers(actor, intro_dialog, 1);
            }
            break;
        case 5:
            data->unk58 = 3;
            func_80800B9C_chdragonbrothers(data, 1, actor->position);
            func_80800A80_chdragonbrothers(actor, 2, 0x420, NULL);
            break;
        case 6:
            func_80800D20_chdragonbrothers(actor, actor->unk7A_8 ? ASSET_12A5_DIALOG_CHILLY_WILLY_FIRST_ATTACK : ASSET_12A6_DIALOG_CHILLI_BILLI_FIRST_ATTACK, 1);
            func_8080098C_chdragonbrothers(actor, 2, 1);
            break;
        case 3:
            if (actor->unk7A_8) {
                if (flag_getValue(FLAG_1D6_HFP_CHILLI_BILLI_DEFEATED)) {
                    flag_setValueTrue(FLAG_1D2_HFP_CHILLY_WILLY_DEFEATED_LAST);
                    outro_dialog = ASSET_12A3_DIALOG_CHILLY_WILLY_DEFEATED_LAST;
                } else {
                    outro_dialog = ASSET_12A1_DIALOG_CHILLY_WILLY_DEFEATED;
                }
            } else if (flag_getValue(FLAG_1D5_HFP_CHILLY_WILLY_DEFEATED)) {
                flag_setValueFalse(FLAG_1D2_HFP_CHILLY_WILLY_DEFEATED_LAST);
                outro_dialog = ASSET_12A4_DIALOG_CHILLI_BILLI_DEFEATED_LAST;
            } else {
                outro_dialog = ASSET_12A2_DIALOG_CHILLI_BILLI_DEFEATED;
            }
            func_8080098C_chdragonbrothers(actor, 2, 1);
            func_80800D20_chdragonbrothers(actor, outro_dialog, 1);
            break;
        case 8:
            func_800FDC28(0);
            data->unk58 = 1;
            if (game_isReplayMinigame()) {
                func_80800A80_chdragonbrothers(actor, 0x14, 0x420, NULL);
            } else {
                func_80800A80_chdragonbrothers(actor, 0x14, 0x400, NULL);
            }
            break;
        case 11:
            actor->unk58 = 3.0f;
            break;
        case 12:
            func_80800A80_chdragonbrothers(actor, 0x1D, 0x430, NULL);
            break;
        case 13:
            func_80800B9C_chdragonbrothers(data, 1, actor->position);
            func_80800D20_chdragonbrothers(actor, actor->unk7A_8 ? ASSET_12AE_DIALOG_CHILLY_WILLY_FIRST_HIT : ASSET_12AF_DIALOG_CHILLI_BILLI_FIRST_HIT, 1);
            break;
        case 14:
        case 15:
            data->unk5B++;
        case 16:
        case 17:
            actor->unk58 = 0.0f;
    }
}

s32 func_8080110C_chdragonbrothers(Actor *actor, f32 yaw, f32 target_yaw, s32 unk_3)
{
    s32 angle;

    for (angle = 0; angle != 360; angle += 90) {
        if (func_800F2094(angle, yaw) < 10.0f) {
            return 0;
        }
    }
    if (func_800F2094(target_yaw, yaw) < 5.0f) {
        return 0;
    }
    return 1;
}

f32 func_808011C0_chdragonbrothers(Actor *actor, s32 use_target)
{
    f32 target_yaw;
    f32 start_yaw;
    f32 step;
    f32 candidate;
    s32 done;

    target_yaw = ((DragonbrothersMem *) actor_getAdditionalMem(actor, 0))->unk18;
    step = 1.0f;
    done = 0;
    start_yaw = use_target ? target_yaw : actor->rotation[1];
    do {
        if (!use_target) {
            candidate = start_yaw + step;
            if (func_8080110C_chdragonbrothers(actor, candidate, target_yaw, use_target)) {
                return candidate;
            }
        }
        candidate = start_yaw - step;
        if (func_8080110C_chdragonbrothers(actor, candidate, target_yaw, use_target)) {
            return candidate;
        }
        step += 1.0f;
    } while (!done);
    return start_yaw;
}

void func_808012B4_chdragonbrothers(Actor *actor, s32 state)
{
    DragonbrothersMem *data;
    s32 flag;
    f32 delta[3];

    data = actor_getAdditionalMem(actor, 0);
    switch (actor->unk70_10) {
        case 3:
        case 4:
            actor->unk64_16 = 1;
            break;
        case 5:
            func_80800B9C_chdragonbrothers(data, 0, actor->position);
            break;
        case 6:
            func_80800B9C_chdragonbrothers(data, 0, actor->position);
            func_80800000_chdragonbrothers(actor, 1);
            data->unk5A = 0;
            data->unk59 = 1;
            break;
        case 23:
            actor->unk64_20 = 0;
            break;
        case 15:
        case 20:
        case 21:
            data->unk5A = 0;
            break;
        case 16:
        case 17:
            data->unk54 = 0;
    }
    func_80102424(actor, state);
    switch (actor->unk70_10) {
        case 5:
            func_80800A80_chdragonbrothers(actor, 0, 0x420, NULL);
            func_800FDC28(1);
            if (actor->unk7A_8) {
                if (!flag_getValue(FLAG_1D3_HAS_ENTERED_CHILLY_WILLY_FIGHT)) {
                    _chintrotext_entrypoint_1(ASSET_18B9_DIALOG_BOSS_NAMES, 9, 1, 0);
                }
            } else if (!flag_getValue(FLAG_1D4_HAS_ENTERED_CHILLI_BILLI_FIGHT)) {
                _chintrotext_entrypoint_1(ASSET_18B9_DIALOG_BOSS_NAMES, 10, 1, 0);
            }
            break;
        case 6:
            func_80800A80_chdragonbrothers(actor, 5, 0x420, NULL);
            func_80800B9C_chdragonbrothers(data, 1, actor->position);
            func_80101EE4(actor, 0.5f);
            data->unk5A = 1;
            break;
        case 8:
            actor->unk79_4--;
            break;
        case 9:
            if (actor->unk64_19) {
                actor->unk58 = 0.0f;
            } else {
                actor->unk58 = 0.5f;
            }
            break;
        case 10:
            if (actor->unk64_19) {
                actor->unk58 = 1.0f;
            } else {
                actor->unk58 = 2.0f;
            }
            break;
        case 11:
            flag = actor->unk7A_8 ? FLAG_406_DIALOG_HFP_CHILLY_WILLY_FIRST_HIT : FLAG_407_DIALOG_HFP_CHILLI_BILLI_FIRST_HIT;
            actor->unk6C_0 = 1;
            if (actor->unk64_19) {
                actor->unk58 = 1.5f;
            } else {
                actor->unk58 = 3.0f;
            }
            data->unk5D = 1;
            if (!flag_getAndSetValue(flag, 1)) {
                func_80800D98_chdragonbrothers(actor, 0xC);
            }
        case 12:
            _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                             D_80805558_chdragonbrothers);
            break;
        case 14:
            actor_disableCollision(actor);
            func_80800000_chdragonbrothers(actor, 0);
            if (!flag_getValue(actor->unk7A_8 ? FLAG_404_DIALOG_HFP_CHILLY_WILLY_FIRST_ATTACK : FLAG_405_DIALOG_HFP_CHILLI_BILLI_FIRST_ATTACK)) {
                func_80800B9C_chdragonbrothers(data, 1, actor->position);
                func_80800A80_chdragonbrothers(actor, 0xC, 0x420, NULL);
            }
            actor->unk54 = func_808011C0_chdragonbrothers(actor, 1);
            data->unk5E = 0;
            break;
        case 16:
            actor->unk6C_0 = 0;
            actor_enableCollision(actor);
            DRAGONBROTHERS2_DATA(actor)->unkC = 0.0f;
            data->unk54 = 1;
            break;
        case 17:
            if (actor->unk64_19) {
                DRAGONBROTHERS2_DATA(actor)->unk1C = 45.0f;
            } else {
                DRAGONBROTHERS2_DATA(actor)->unk1C = 30.0f;
            }
            DRAGONBROTHERS2_DATA(actor)->unk4 = 0.0f;
            if (mlDiffDegF(actor->rotation[1], data->unk18) < 0.0f) {
                func_80800D98_chdragonbrothers(actor, 0x10);
            } else {
                func_80800D98_chdragonbrothers(actor, 0xE);
            }
            data->unk5B = 0;
            data->unk54 = 1;
            break;
        case 19:
            actor_disableCollision(actor);
            _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                             D_808053B0_chdragonbrothers);
            func_80800B9C_chdragonbrothers(data, 1, actor->position);
            func_80800A80_chdragonbrothers(actor, 9, 0x420, NULL);
            flag_setValueTrue(actor->unk7A_8 ? FLAG_1D5_HFP_CHILLY_WILLY_DEFEATED : FLAG_1D6_HFP_CHILLI_BILLI_DEFEATED);
            func_80800000_chdragonbrothers(actor, 2);
            actor->unk54 = func_808011C0_chdragonbrothers(actor, 1);
            func_80800D98_chdragonbrothers(actor, 0xA);
            break;
        case 20:
            data->unk59 = 0;
            data->unk5A = 1;
            break;
        case 15:
        case 21:
            data->unk5A = 1;
            break;
        case 22:
            actor->unk64_20 = 1;
            actor->rotation[1] = 0.0f;
            func_80800A80_chdragonbrothers(actor, 0x18, 0x420, NULL);
            break;
        case 23:
            func_80800D20_chdragonbrothers(actor, actor->unk7A_8 ? ASSET_12CA_DIALOG_CHILLY_WILLY_LEAVES : ASSET_12CB_DIALOG_CHILLI_BILLI_LEAVES, 1);
            delta[1] = 1500.0f;
            func_800EFCD8(delta, actor->rotation[1], -600.0f);
            ml_vec3f_add(actor->position, delta);
            func_80800D98_chdragonbrothers(actor, 7);
            break;
        case 2:
            actor->unk64_16 = 0;
    }
}

void func_8080183C_chdragonbrothers(Actor *actor)
{
    DragonbrothersMem *data;
    data = actor_getAdditionalMem(actor, 0);
    if (actor->unk64_19) {
        actor->unk79_4 = 3;
    } else {
        actor->unk79_4 = 3;
    }
    data->unk5E++;
    actor_enableCollision(actor);
    func_808012B4_chdragonbrothers(actor, 8);
}

void func_808018BC_chdragonbrothers(Actor *actor)
{
    DragonbrothersMem *data;

    data = actor_getAdditionalMem(actor, 0);
    data->unk14 = 0;
    if (actor->unk64_19) {
        actor->unk79_4 = 4;
    } else {
        actor->unk79_4 = 2;
    }
    func_808012B4_chdragonbrothers(actor, 14);
}

void func_80801924_chdragonbrothers(Actor *actor, Actor *egg)
{
    DragonbrothersMem *data;
    u32 hit_limit;

    data = actor_getAdditionalMem(actor, 0);
    if (actor->unk64_19) {
        hit_limit = 3;
    } else {
        hit_limit = 2;
    }
    if (actor->unk6C_0 < hit_limit) {
        data->unkC--;
        data->unk14++;
        if (data->unkC <= 0) {
            func_808012B4_chdragonbrothers(actor, 19);
            return;
        }
        data->unk4[egg->unk74_7]++;
        if (data->unk4[egg->unk74_7] >= 3) {
            data->unk0[egg->unk74_7] = 2;
        }
        switch (actor->unk70_10) {
            case 8:
            case 9:
            case 10:
                func_808012B4_chdragonbrothers(actor, 11);
                break;
            case 11:
            case 12:
            case 13:
                actor->unk6C_0++;
                func_808012B4_chdragonbrothers(actor, 12);
        }
    }
}

void func_80801A4C_chdragonbrothers(Actor *actor, f32 turn)
{
    f32 dt;
    f32 max_speed;

    dt = time_getDelta();
    if (turn > 2.0f) {
        max_speed = turn * 15.5f;
        if (max_speed < actor->unk50) {
            actor->unk50 -= ((actor->unk50 - turn) * 0.006f) * 60.0f;
        } else {
            actor->unk50 += (turn * 0.015f) * 60.0f;
            if (max_speed < actor->unk50) {
                actor->unk50 = max_speed;
            }
        }
    } else if (turn < -2.0f) {
        max_speed = turn * 15.5f;
        if (actor->unk50 < max_speed) {
            actor->unk50 -= ((actor->unk50 - turn) * 0.006f) * 60.0f;
        } else {
            actor->unk50 += (turn * 0.015f) * 60.0f;
            if (actor->unk50 < max_speed) {
                actor->unk50 = max_speed;
            }
        }
    } else {
        actor->unk50 *= 0.9f;
    }
    if (actor->unk50 > 75.0f) {
        actor->unk50 = 75.0f;
    } else if (actor->unk50 < -75.0f) {
        actor->unk50 = -75.0f;
    }
    actor->rotation[1] += actor->unk50 * dt;
}

void func_80801C44_chdragonbrothers(Actor *actor, s32 offset)
{
    f32 yaw_diff;
    f32 base_yaw;
    f32 lead = 0.0f;
    DragonbrothersMem *data;

    data = actor_getAdditionalMem(actor, 0);
    base_yaw = data->unk18 + offset;
    if (!offset)
        lead = mlDiffDegF(base_yaw, DRAGONBROTHERS2_DATA(actor)->unk0) * 10.0f;
    data->unk1C = base_yaw + lead;
    yaw_diff = mlDiffDegF(data->unk1C, actor->rotation[1]);
    actor->unk54 = base_yaw;
    func_80801A4C_chdragonbrothers(actor, yaw_diff);
}

void func_80801CEC_chdragonbrothers(Actor *actor)
{
    func_80801A4C_chdragonbrothers(
        actor, mlDiffDegF(actor->unk54, actor->rotation[1]));
    func_80801A4C_chdragonbrothers(
        actor, mlDiffDegF(actor->unk54, actor->rotation[1]));
}

s32 func_80801D40_chdragonbrothers(Actor *actor, s32 msg, s32 msg_data)
{
    DragonbrothersMem *dragon_data;
    Actor *spawned;
    Vec3f spawn_offset;
    Actor *projectile;
    s32 player;
    s16 *msg_words;
    Vec3f spawn_pos;
    f32 yaw;

    dragon_data = actor_getAdditionalMem(actor, 0);
    switch (msg) {
        default:
            return 0;
        case EVENT_96_PLAYER_RESPAWN:
            dragon_data->unk63 = 1;
            if (!game_isReplayMinigame()) {
                return 0;
            }
            func_80800D20_chdragonbrothers(actor, ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN, 0x40);
            break;
        case EVENT_9F_PLAYER_DIED:
            func_800FDC28(0);
            dragon_data->unk59 = 0;
            if (func_80800438_chdragonbrothers(actor)) {
                func_808004A4_chdragonbrothers(actor, 1);
            }
            break;
        case EVENT_3D_SPAWN_QUEUE_CALL: {
            spawn_offset = D_80805608_chdragonbrothers;
            ml_vec3f_yaw_rotate_copy(spawn_offset.f, spawn_offset.f, actor->rotation[1]);
            spawned = func_80108528(PROP_379_HFP_FIRE_ROCK, spawn_offset.f, (s32) actor->rotation[1], &actor);
            spawned->unk64_19 = actor->unk64_19;
            spawned->unk3C = actor->unk0;
            break;
        }
        case EVENT_54_DRAGON_HIT_BY_EGG: {
            projectile = actorList_getFromMarker((Unk80132ED0 *) msg_data);
            if (dragon_data->unkC <= 0) {
                return 1;
            }
            dragon_data->unk8[projectile->unk74_7]--;
            if ((projectile->unk79_4 == 2 && actor->unk7A_8) ||
                (projectile->unk79_4 == 3 && !actor->unk7A_8)) {
                func_80801924_chdragonbrothers(actor, projectile);
                return 1;
            }
            switch (actor->unk70_10) {
                case 8:
                case 9:
                case 10:
                case 13:
                    if (actor->unk7A_8) {
                        if (!flag_getAndSetValue(FLAG_1D7_DIALOG_HFP_CHILLY_WILLY_WRONG_EGG, 1)) {
                            func_80800D20_chdragonbrothers(actor, ASSET_129E_DIALOG_CHILLY_WILLY_WRONG_EGG, 1);
                        }
                    } else {
                        if (!flag_getAndSetValue(FLAG_1D8_DIALOG_HFP_CHILLI_BILLI_WRONG_EGG, 1)) {
                            func_80800D20_chdragonbrothers(actor, ASSET_129F_DIALOG_CHILLI_BILLI_WRONG_EGG, 1);
                        }
                    }
            }
            break;
        }
        case EVENT_3E_ACTOR_TOUCHED: {
            if (!actor->unk64_16) {
                break;
            }
            if ((*(Unk80132ED0 **) &msg_data)->unk24_22) {
                break;
            }
            switch (actor->unk70_10) {
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                case 16:
                case 17:
                case 18:
                    player = character_getActiveIndex();
                    if (func_800F6438(player) && !func_800F6AA4(player) &&
                        func_800F6478(player)) {
                        func_800F7B9C(player, 0x51);
                    }
            }
            break;
        }
        case EVENT_2E_ACTOR_DIALOG_ENDED: {
            msg_words = (s16 *) &msg_data;
            if (msg_words[0] == ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN) {
                if (msg_words[1] == 1) {
                    _gcfrontend_entrypoint_11();
                } else {
                    _gcfrontend_entrypoint_10();
                }
                break;
            }
            switch (dragon_data->unk10) {
                case 7:
                    return 1;
                case 1:
                    switch (msg_words[0]) {
                        case ASSET_1296_DIALOG_CHILLY_WILLY_FIGHT_ENTER:
                        case ASSET_1297_DIALOG_CHILLI_BILLI_FIGHT_ENTER:
                        case ASSET_1298_DIALOG_CHILLY_WILLY_FIGHT_ENTER_AGAIN:
                        case ASSET_1299_DIALOG_CHILLI_BILLI_FIGHT_ENTER_AGAIN:
                        case ASSET_129A_DIALOG_CHILLY_WILLY_FIGHT_ENTER_BROTHER_MET:
                        case ASSET_129B_DIALOG_CHILLI_BILLI_FIGHT_ENTER_BROTHER_MET:
                        case ASSET_129C_DIALOG_CHILLY_WILLY_FIGHT_ENTER_BROTHER_DEFEATED:
                        case ASSET_129D_DIALOG_CHILLI_BILLI_FIGHT_ENTER_BROTHER_DEFEATED:
                            if (actor->unk7A_8) {
                                func_800FDC28(8);
                            } else {
                                func_800FDC28(9);
                            }
                            func_80800B34_chdragonbrothers(actor, 1);
                            func_808012B4_chdragonbrothers(actor, 10);
                            goto dialog_done;
                        default:
                            return 1;
                    }
                case 2:
                    return 1;
                case 3:
                    switch (msg_words[0]) {
                        case ASSET_12A1_DIALOG_CHILLY_WILLY_DEFEATED:
                        case ASSET_12A2_DIALOG_CHILLI_BILLI_DEFEATED:
                            func_808012B4_chdragonbrothers(actor, 0x16);
                        case ASSET_12A3_DIALOG_CHILLY_WILLY_DEFEATED_LAST:
                        case ASSET_12A4_DIALOG_CHILLI_BILLI_DEFEATED_LAST:
                            goto dialog_done;
                        default:
                            return 1;
                    }
                case 6:
                    if (msg_words[0] == ASSET_12A5_DIALOG_CHILLY_WILLY_FIRST_ATTACK || msg_words[0] == ASSET_12A6_DIALOG_CHILLI_BILLI_FIRST_ATTACK) {
                        func_808012B4_chdragonbrothers(actor, 16);
                        func_80800B34_chdragonbrothers(actor, 1);
                        func_80800B9C_chdragonbrothers(dragon_data, 0, actor->position);
                    }
                    break;
                case 12:
                case 13:
                    if (msg_words[0] == ASSET_12AE_DIALOG_CHILLY_WILLY_FIRST_HIT || msg_words[0] == ASSET_12AF_DIALOG_CHILLI_BILLI_FIRST_HIT) {
                        func_80800B34_chdragonbrothers(actor, 1);
                        func_80800B9C_chdragonbrothers(dragon_data, 0, actor->position);
                        break;
                    }
                    return 1;
                default:
                    return 1;
            }
        dialog_done:
            func_80800D98_chdragonbrothers(actor, 0);
            actor->unk74_30 = 0;
            break;
        }
        case EVENT_2F_ACTOR_DIALOG_EVENT: {
            msg_words = (s16 *) &msg_data;
            if (msg_words[1] != 1 || game_isReplayMinigame() || collectable_isSpawned(JIGGY_3D_HFP_DRAGON_BROTHERS_DEFEATED, TYPE_1_JIGGY)) {
                break;
            }
            spawn_pos = D_80805614_chdragonbrothers;
            yaw = dragon_data->unk18;
            if (func_800F2094(0.0f, yaw) < 10.0f) {
                ml_vec3f_getVecFromYaw(spawn_pos.f, (rand_percentChance(0.5f) ? 4 : -4) + yaw, 3100.0f);
            }
            collectable_spawnItem(JIGGY_3D_HFP_DRAGON_BROTHERS_DEFEATED, TYPE_1_JIGGY, spawn_pos.f, 1, actor->unk0);
            break;
        }
        case EVENT_0D_COLLECTABLE_SPAWNED: {
            func_80800A80_chdragonbrothers(actor, 0x16, 0x400, event_getPointer());
            break;
        }
        case EVENT_0B_CAMERA_PATH_ENDED:
            switch (msg_data) {
                case 0x1A:
                    func_80800D98_chdragonbrothers(actor, 8);
                    return 4;
                case 0x14:
                    if (game_isReplayMinigame()) {
                        _gcfrontend_entrypoint_10();
                    } else {
                        func_80800B34_chdragonbrothers(actor, 0);
                        func_80800B9C_chdragonbrothers(dragon_data, 0, actor->position);
                        func_808004A4_chdragonbrothers(actor, 1);
                    }
                    return 4;
                case 0x16:
                    func_808012B4_chdragonbrothers(actor, 0x16);
                    return 4;
                default:
                    return 3;
            }
        case EVENT_52_DIALOG_CAMERA_FRAMING:
            switch (actor->unk70_10) {
                case 15: {
                    f32 cam_pos[3];

                    ml_vec3f_copy(cam_pos, actor->position);
                    ml_translateAngleDist(cam_pos, actor->rotation[1], actor->scale * 650.0f);
                    _gcdialogcamera_entrypoint_3(D_80805620_chdragonbrothers, actor->scale);
                    _gcdialogcamera_entrypoint_4(cam_pos);
                    break;
                }
                case 19: {
                    f32 cam_pos[3];

                    ml_vec3f_copy(cam_pos, actor->position);
                    ml_translateAngleDist(cam_pos, actor->rotation[1], actor->scale * 600.0f);
                    _gcdialogcamera_entrypoint_3(D_80805630_chdragonbrothers, actor->scale);
                    _gcdialogcamera_entrypoint_4(cam_pos);
                    break;
                }
                default:
                    _gcdialogcamera_entrypoint_3(D_80805640_chdragonbrothers, actor->scale);
            }
    }
    return 1;
}

int func_80802534_chdragonbrothers(Actor *actor)
{
    return func_80090248() && func_8008FA2C(-1, 0);
}

void func_80802574_chdragonbrothers(Actor *actor)
{
    f32 dt;
    DragonbrothersMem *data;
    f32 target_pos[3];
    f32 new_pos[3];
    f32 sound_pos[3];
    s32 hits_needed;
    f32 ramp_time;
    f32 loop_pos[3];
    f32 breath_pos[3];

    dt = time_getDelta();
    data = actor_getAdditionalMem(actor, 0);
    if ((s32) actor->unk70_10 >= 5 && data->unk63 == 0) {
        character_getCoords(data->unk20, target_pos);
        func_800F1EA4(target_pos, &data->unk18);
        DRAGONBROTHERS2_DATA(actor)->unk0 = DRAGONBROTHERS2_DATA(actor)->unk8;
        DRAGONBROTHERS2_DATA(actor)->unk8 = data->unk18;
        if (data->unk61) {
            if (activePlayer_includedInTransformMask(0x10000)) {
                if (data->unk62) {
                    data->unk62 = 0;
                    func_80800438_chdragonbrothers(actor);
                }
            } else if (data->unk62 == 0) {
                data->unk62 = 1;
                func_808008C8_chdragonbrothers(actor);
            }
        }
        switch (actor->unk70_10) {
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 16:
            case 17:
            case 18:
                if (target_pos[1] < -200.0f ||
                    (target_pos[1] < -10.0f && ml_vec2f_magnitude_sq(target_pos) > 10824100.0f)) {
                    if (data->unk61) {
                        data->unk61 = 0;
                        func_80800438_chdragonbrothers(actor);
                        func_808004A4_chdragonbrothers(actor, 0);
                    }
                } else if (data->unk61 == 0) {
                    data->unk61 = 1;
                    func_808008C8_chdragonbrothers(actor);
                }
                break;
        }
    }

    if (actor->unk70_10 == 23) {
        func_800EFCD8(new_pos, actor->rotation[1], 1000.0f * dt);
        new_pos[1] = 800.0f * dt;
        ml_vec3f_add(actor->position, new_pos);
    } else {
        ml_vec3f_getVecFromYaw(actor->position, actor->rotation[1], 250.0f);
        actor->position[1] = -200.0f;
    }

    if (actor->unk7A_8) {
        if (data->unk5C == 2 && !flag_getValue(FLAG_406_DIALOG_HFP_CHILLY_WILLY_FIRST_HIT)) {
            func_80800B9C_chdragonbrothers(data, 1, actor->position);
            data->unk5C = 10;
            func_800C067C(ASSET_129E_DIALOG_CHILLY_WILLY_WRONG_EGG);
        }
    } else {
        if (data->unk5C == 3 && !flag_getValue(FLAG_407_DIALOG_HFP_CHILLI_BILLI_FIRST_HIT)) {
            func_80800B9C_chdragonbrothers(data, 1, actor->position);
            data->unk5C = 10;
            func_800C067C(ASSET_129F_DIALOG_CHILLI_BILLI_WRONG_EGG);
        }
    }

    switch (actor->unk70_10) {
        case 3:
            switch (data->unk10) {
                case 4:
                    if (func_8010CB0C(D_80805650_chdragonbrothers, 0x8FC, 10, -10) &&
                        func_8008FA2C(1, 0)) {
                        func_80800D98_chdragonbrothers(actor, 5);
                    }
                    break;
                case 5:
                    if (data->unk58 == 2) {
                        func_80800D98_chdragonbrothers(actor, 0);
                        func_808012B4_chdragonbrothers(actor, 5);
                    }
                    break;
            }
            break;
        case 4:
            if (data->unk10 == 4 &&
                func_8010CB0C(D_8080565C_chdragonbrothers, 0x8FC, 10, -10) && func_8008FA2C(1, 0)) {
                data->unk58 = 3;
                func_80800D98_chdragonbrothers(actor, 1);
                func_808012B4_chdragonbrothers(actor, 6);
            }
            break;
        case 5:
            if (func_80101DDC(actor)) {
                func_80800D98_chdragonbrothers(actor, 1);
                func_808012B4_chdragonbrothers(actor, 6);
            }
            func_80801C44_chdragonbrothers(actor, 0);
            break;
        case 6:
            if (func_80101E4C(actor, D_80805668_chdragonbrothers)) {
                if (actor->unk7C_12) {
                    _subaddieskeleton_entrypoint_2(actor->unk0, 4, sound_pos);
                } else {
                    ml_vec3f_copy(sound_pos, actor->position);
                }
                _subaddieaudioquick_entrypoint_2(actor, sound_pos, D_808053C8_chdragonbrothers);
            }
            break;
        case 7:
            if (func_800F2094(actor->rotation[1], data->unk18) < 10.0f) {
                func_8080183C_chdragonbrothers(actor);
            }
            func_80801C44_chdragonbrothers(actor, 0);
            break;
        case 8:
            func_80801C44_chdragonbrothers(actor, 0);
            if (func_80101E14(actor, 0.1f)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_808053E0_chdragonbrothers);
            } else if (func_80101E14(actor, 0.25f)) {
                actor_queueSpawnCall(actor, 0);
            } else if (func_80101DDC(actor)) {
                if ((s32) actor->unk79_4 > 0) {
                    func_808012B4_chdragonbrothers(actor, 9);
                } else if (data->unk5D && data->unk5E == 3 && data->unk61) {
                    func_808018BC_chdragonbrothers(actor);
                } else {
                    func_808012B4_chdragonbrothers(actor, 10);
                }
            }
            break;
        case 9:
            if (actor->unk58 > 0.0f) {
                actor->unk58 -= time_getDelta();
            } else if (data->unk61 && data->unk63 == 0) {
                func_808012B4_chdragonbrothers(actor, 8);
            }
            func_80801C44_chdragonbrothers(actor, 0);
            break;
        case 10:
            if (actor->unk58 > 0.0f) {
                actor->unk58 -= time_getDelta();
            } else if (data->unk61 && data->unk63 == 0) {
                func_8080183C_chdragonbrothers(actor);
            }
            func_80801C44_chdragonbrothers(actor, 0);
            break;
        case 11:
        case 12:
            if (func_80101DDC(actor)) {
                if (data->unk10 == 12) {
                    func_80800D98_chdragonbrothers(actor, 13);
                }
                func_808012B4_chdragonbrothers(actor, 13);
            }
            if (data->unk10 == 0 && actor->unk58 > 0.0f) {
                actor->unk58 -= dt;
            }
            func_80801C44_chdragonbrothers(actor, 0);
            break;
        case 13:
            func_80801C44_chdragonbrothers(actor, 0);
            if (data->unk10 == 0) {
                hits_needed = actor->unk64_19 ? 3 : 2;
                if ((actor->unk6C_0 >= hits_needed || data->unk14 >= hits_needed) &&
                    (func_80802534_chdragonbrothers(actor) ||
                     flag_getValue(actor->unk7A_8 ? FLAG_404_DIALOG_HFP_CHILLY_WILLY_FIRST_ATTACK : FLAG_405_DIALOG_HFP_CHILLI_BILLI_FIRST_ATTACK))) {
                    func_808018BC_chdragonbrothers(actor);
                    break;
                }
                if (actor->unk58 > 0.0f) {
                    actor->unk58 -= dt;
                } else if (data->unk60 > 0) {
                    func_80800000_chdragonbrothers(actor, 0);
                } else if (func_80802534_chdragonbrothers(actor) ||
                           flag_getValue(actor->unk7A_8 ? FLAG_404_DIALOG_HFP_CHILLY_WILLY_FIRST_ATTACK : FLAG_405_DIALOG_HFP_CHILLI_BILLI_FIRST_ATTACK)) {
                    func_808018BC_chdragonbrothers(actor);
                }
            }
            break;
        case 14:
            if (func_80101DDC(actor)) {
                if (!flag_getAndSetValue(actor->unk7A_8 ? FLAG_404_DIALOG_HFP_CHILLY_WILLY_FIRST_ATTACK : FLAG_405_DIALOG_HFP_CHILLI_BILLI_FIRST_ATTACK, 1)) {
                    func_808012B4_chdragonbrothers(actor, 15);
                    func_80800D98_chdragonbrothers(actor, 6);
                } else {
                    func_808012B4_chdragonbrothers(actor, 16);
                }
            }
            func_80801CEC_chdragonbrothers(actor);
            break;
        case 15:
            func_80801CEC_chdragonbrothers(actor);
            break;
        case 16:
            if (func_80101DDC(actor)) {
                func_808012B4_chdragonbrothers(actor, 17);
            }
            func_80801CEC_chdragonbrothers(actor);
            break;
        case 17:
            ml_vec3f_getVecFromYaw(loop_pos, actor->rotation[1], 2300.0f);
            _subaddieaudioloop_entrypoint_4(actor, loop_pos, 1, D_80805678_chdragonbrothers);
            actor->unk58 += dt;
            actor->unk54 = data->unk18;
            switch (data->unk10) {
                case 14:
                    ramp_time = actor->unk64_19 ? 0.6499938965f : 1.299987793f;
                    DRAGONBROTHERS2_DATA(actor)->unkC = ml_map_f(
                        actor->unk58, 0.0f, ramp_time, 0.0f, DRAGONBROTHERS2_DATA(actor)->unk1C);
                    if ((actor->unk64_19 ? 1.0f : 1.5f) < actor->unk58 &&
                        mlDiffDegF(actor->rotation[1], actor->unk54) <= 0.0f) {
                        func_80800D98_chdragonbrothers(actor, 15);
                    }
                    break;
                case 15:
                    ramp_time = actor->unk64_19 ? 0.4499969482f : 0.8499908447f;
                    DRAGONBROTHERS2_DATA(actor)->unkC = ml_map_f(
                        actor->unk58, 0.0f, ramp_time, DRAGONBROTHERS2_DATA(actor)->unk1C, 0.0f);
                    if ((actor->unk64_19 ? 0.4499969482f : 0.8499908447f) < actor->unk58) {
                        func_80800D98_chdragonbrothers(actor, 16);
                    }
                    break;
                case 16:
                    ramp_time = actor->unk64_19 ? 0.6499938965f : 1.299987793f;
                    DRAGONBROTHERS2_DATA(actor)->unkC = ml_map_f(
                        actor->unk58, 0.0f, ramp_time, 0.0f, -DRAGONBROTHERS2_DATA(actor)->unk1C);
                    if ((actor->unk64_19 ? 1.0f : 1.5f) < actor->unk58 &&
                        mlDiffDegF(actor->rotation[1], actor->unk54) >= 0.0f) {
                        func_80800D98_chdragonbrothers(actor, 17);
                    }
                    break;
                case 17:
                    ramp_time = actor->unk64_19 ? 0.4499969482f : 0.8499908447f;
                    DRAGONBROTHERS2_DATA(actor)->unkC = ml_map_f(
                        actor->unk58, 0.0f, ramp_time, -DRAGONBROTHERS2_DATA(actor)->unk1C, 0.0f);
                    if ((actor->unk64_19 ? 0.4499969482f : 0.8499908447f) < actor->unk58) {
                        func_80800D98_chdragonbrothers(actor, 14);
                    }
            }
            actor->rotation[1] -= DRAGONBROTHERS2_DATA(actor)->unkC * dt;
            if ((actor->unk64_19 ? 4 : 2) < data->unk5B || data->unk63) {
                func_80800D98_chdragonbrothers(actor, 0);
                func_808012B4_chdragonbrothers(actor, 18);
            }
            break;
        case 18:
            func_80801C44_chdragonbrothers(actor, 0);
            if (func_80101E14(actor, 0.999f)) {
                func_808012B4_chdragonbrothers(actor, 7);
                func_80800000_chdragonbrothers(actor, 1);
            }
            break;
        case 19:
            func_80800C08_chdragonbrothers(actor);
            func_80801CEC_chdragonbrothers(actor);
            switch (data->unk10) {
                case 10:
                    if (func_80101E14(actor, 0.92f)) {
                        ml_vec3f_getVecFromYaw(breath_pos, actor->rotation[1], 3100.0f);
                        func_800E1610(2, 150.0f, 0.85f, breath_pos);
                        _subaddieaudioquick_entrypoint_2(actor, breath_pos,
                                                         D_80805410_chdragonbrothers);
                    } else if (func_80101DDC(actor)) {
                        func_80800D98_chdragonbrothers(actor, 3);
                    }
                    break;
                case 3:
                    if (actor->unk58 > 0.0f) {
                        actor->unk58 -= time_getDelta();
                    } else {
                        func_808012B4_chdragonbrothers(actor, 20);
                    }
            }
            break;
        case 20:
            if (func_80101DDC(actor)) {
                func_808012B4_chdragonbrothers(actor, 21);
            }
            break;
        case 22:
            if (func_80101E4C(actor, D_80805694_chdragonbrothers)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_80805424_chdragonbrothers);
            }
            if (func_80101DDC(actor)) {
                func_808012B4_chdragonbrothers(actor, 23);
                func_80800A80_chdragonbrothers(actor, 0x1A, 0x420, NULL);
            }
            break;
        case 23:
            _subaddieaudioquick_entrypoint_3(actor, actor->position,
                                             D_80805424_chdragonbrothers, 0.1f);
            switch (data->unk10) {
                case 7:
                    break;
                case 8:
                    if (data->unk58 == 0) {
                        func_80800D98_chdragonbrothers(actor, 9);
                    }
                    break;
                case 9:
                    func_808012B4_chdragonbrothers(actor, 2);
                    func_80800D98_chdragonbrothers(actor, 0);
            }
    }

    if (data->unk5A == 0) {
        _suexpression_entrypoint_9(actor_getAdditionalMem(actor, 1));
    }
    _suexpression_entrypoint_10(actor_getAdditionalMem(actor, 1), actor->unk0, 0);
    func_808006C8_chdragonbrothers(actor);
    if (data->unk59 == 1) {
        func_800D2498(actor->unk7A_8 ? 0xF9 : 0xFA, data->unkC, 0);
    }
}

void func_808034DC_chdragonbrothers(Actor *actor, GraphicsBuffers *arg)
{
    if (actor->unk64_20) {
        modelRender_setAppendageVisibility(3, 1);
        modelRender_setAppendageVisibility(4, 1);
        modelRender_setAppendageVisibility(5, 1);
    } else {
        modelRender_setAppendageVisibility(3, 0);
        modelRender_setAppendageVisibility(4, 0);
        modelRender_setAppendageVisibility(5, 0);
    }
    actor_draw(actor, arg);
}

ActorData* chdragonbrothers_entrypoint_0(void)
{
    return &D_808056A8_chdragonbrothers;
}
// Four pods around the arena: react to the player's eggs and launch the large egg on message 0x3D.
void func_80803574_chdragonbrothers(Actor *actor)
{
    s32 unk_0;
    actor->unk74_7 = actor->unk74_7 - 50;

    ml_vec3f_copy(DRAGONBROTHERS_DATA(actor)->unk0, actor->position);
    actor->position[1] = DRAGONBROTHERS_DATA(actor)->unk0[1] - 310.0f;
    if (map_getCurrent() == MAP_12B_HFP_CHILLI_BILLI)
        actor->unk7A_8 = 0;
    else
        actor->unk7A_8 = 1;
    if ((actor->unk7A_8 && flag_getValue(FLAG_1D5_HFP_CHILLY_WILLY_DEFEATED)) ||
        (!actor->unk7A_8 && flag_getValue(FLAG_1D6_HFP_CHILLI_BILLI_DEFEATED))) {
        actor_mark_delete(actor);
        return;
    }
    actor->unk3C = _subaddiefind_entrypoint_2(PROP_377_DRAGON_BROTHER, 0)->unk0;
    func_800EFCD8(actor->position, (s32) actor->unk74_7 * 90, 2700.0f);
    actor->rotation[1] = (s32) actor->unk74_7 * 90;
}

void func_808036E4_chdragonbrothers(Actor *arg0) 
{
}
void func_808036EC_chdragonbrothers(Actor *actor, s32 state)
{
    if (actor->unk70_10 == 4)
        actor_disableCollision(actor);
    func_80102424(actor, state);
    switch (actor->unk70_10) {
        case 2:
            DRAGONBROTHERS_DATA(actor)->unkC = 200.0f;
            break;
        case 4:
            actor_enableCollision(actor);
            break;
        case 5:
            actor->unk58 = 0.0f;
            break;
        case 8:
            DRAGONBROTHERS_DATA(actor)->unkC = 400.0f;
            break;
        case 9:
            DRAGONBROTHERS_DATA(actor)->unkC = 400.0f;
    }
}

void func_808037B0_chdragonbrothers(Actor *actor, MarkerId egg_id)
{
    Actor *dragon;
    DragonbrothersMem *dragon_data;

#ifndef AVOID_UB
    // Matching: empty block steers IDO's register allocation.
    if (dragon) {
    }
#endif

    dragon = actorList_getFromMarker(actor->unk3C);
    // Matching: empty blocks for IDO register allocation.
    if (1) {
    }
    dragon_data = actor_getAdditionalMem(dragon, 0);
    if (dragon_data->unk4[actor->unk74_7] + dragon_data->unk8[actor->unk74_7] < 3) {
        if (actor->unk70_10 == 4 || actor->unk70_10 == 5) {
            if (func_808003F8_chdragonbrothers(dragon)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_8080543C_chdragonbrothers);
                actor->unk79_4 = egg_id - 0x26B;
                dragon_data->unk5C = actor->unk79_4;
                func_808036EC_chdragonbrothers(actor, 5);
                dragon_data->unk8[actor->unk74_7]++;
            }
        }
    }
}

void func_808038AC_chdragonbrothers(Actor *actor)
{
    f32 dt;
    f32 unk_0;
    DragonbrothersMem *dragon_data;
    f32 low_y;
    f32 mid_y;
    s32 dragon_cmd;

    dt = time_getDelta();

    dragon_data = actor_getAdditionalMem(actorList_getFromMarker(actor->unk3C), 0);

    if (actor->position[1] <= DRAGONBROTHERS_DATA(actor)->unk0[1] - 450.0f) {
        actor->unk64_16 = 0;
    } else {
        actor->unk64_16 = 1;
    }

    if (actor->position[1] <= DRAGONBROTHERS_DATA(actor)->unk0[1] - 310.0f) {
        actor->unk64_20 = 0;
    } else {
        actor->unk64_20 = 1;
    }

    switch (actor->unk70_10) {
        case 1:
            dragon_cmd = dragon_data->unk0[actor->unk74_7];

            switch (dragon_cmd) {
                case 0:
                    break;
                case 2:
                    func_808036EC_chdragonbrothers(actor, 9);
                    break;
                case 1:
                    func_808036EC_chdragonbrothers(actor, 2);
            }
            break;

        case 2:
            if (actor->position[1] < DRAGONBROTHERS_DATA(actor)->unk0[1]) {
                actor->position[1] += DRAGONBROTHERS_DATA(actor)->unkC * dt;

                if ((DRAGONBROTHERS_DATA(actor)->unk0[1] - 40.0f) <
                    actor->position[1]) {
                    DRAGONBROTHERS_DATA(actor)->unkC *= 1.0f - (3.5f * dt);
                }

                _subaddieaudioloop_entrypoint_4(actor, actor->position, 1,
                                                D_808053A0_chdragonbrothers);
            } else {
                func_808036EC_chdragonbrothers(actor, 3);
            }
            break;

        case 3:
            if (func_80101DDC(actor)) {
                func_808036EC_chdragonbrothers(actor, 4);
            }
            break;

        case 4:
            dragon_cmd = dragon_data->unk0[actor->unk74_7];

            switch (dragon_cmd) {
                case 2:
                    func_808036EC_chdragonbrothers(actor, 9);
                    break;
                case 0:
                    func_808036EC_chdragonbrothers(actor, 6);
            }
            break;

        case 5:
            if (func_80101E14(actor, 0.5f)) {
                if (actor->unk7C_12) {
                    actor_queueSpawnCall(actor, actor->unk79_4);
                }
            }

            if (func_80101DDC(actor)) {
                if (actor->unk58 > 0.0f) {
                    actor->unk58 -= time_getDelta();
                } else {
                    func_808036EC_chdragonbrothers(actor, 4);
                }
            }
            break;

        case 6:
        case 7:
            if (func_80101DDC(actor)) {
                dragon_cmd = dragon_data->unk0[actor->unk74_7];

                switch (dragon_cmd) {
                    case 2:
                        func_808036EC_chdragonbrothers(actor, 9);
                        break;
                    case 0:
                        func_808036EC_chdragonbrothers(actor, 8);
                }
            }
            break;

        case 8:
            mid_y = DRAGONBROTHERS_DATA(actor)->unk0[1] - 310.0f;

            if (mid_y < actor->position[1]) {
                actor->position[1] -= DRAGONBROTHERS_DATA(actor)->unkC * dt;

                if ((DRAGONBROTHERS_DATA(actor)->unk0[1] - 75.0f) <
                    actor->position[1]) {
                    DRAGONBROTHERS_DATA(actor)->unkC *= 1.0f + (1.5f * dt);

                    // Matching: ^ 0 forces a fresh base, so IDO reloads 0x1C instead of reusing the compare load.
                    mid_y = DRAGONBROTHERS_DATA((Actor *) ((intptr_t) actor ^ 0))->unk0[1] - 310.f;
                }

                if (actor->position[1] < mid_y) {
                    actor->position[1] = mid_y;
                }

                _subaddieaudioloop_entrypoint_4(actor, actor->position, 1,
                                                D_808053A0_chdragonbrothers);
            }

            dragon_cmd = dragon_data->unk0[actor->unk74_7];

            switch (dragon_cmd) {
                case 2:
                    func_808036EC_chdragonbrothers(actor, 9);
                    break;
                case 1:
                    func_808036EC_chdragonbrothers(actor, 2);
            }
            break;

        case 9:
            // Matching: this case uses its own local so 450.0f stays in f14.
            low_y = DRAGONBROTHERS_DATA(actor)->unk0[1] - 450.0f;

            if (low_y < actor->position[1]) {
                actor->position[1] -= DRAGONBROTHERS_DATA(actor)->unkC * dt;

                if ((low_y - 150.0f) < actor->position[1]) {
                    DRAGONBROTHERS_DATA(actor)->unkC *= 1.0f + (1.5f * dt);

                    // Matching: reuses the local so 450.0f stays in f14.
                    low_y = DRAGONBROTHERS_DATA(actor)->unk0[1] - 450.f;
                }

                if (actor->position[1] < low_y) {
                    actor->position[1] = low_y;
                }

                _subaddieaudioloop_entrypoint_4(actor, actor->position, 1,
                                                D_808053A0_chdragonbrothers);
            }

            dragon_cmd = dragon_data->unk0[actor->unk74_7];

            switch (dragon_cmd) {
                case 1:
                    func_808036EC_chdragonbrothers(actor, 2);
                    break;
                case 0:
                    func_808036EC_chdragonbrothers(actor, 6);
            }
    }
}

s32 func_80803DC4_chdragonbrothers(Actor *actor, s32 msg, s32 msg_data)
{
    Actor *egg;
    Vec3f spawn_offset;
    Unk80132ED0 *player_egg;

    switch (msg) {
        case EVENT_3D_SPAWN_QUEUE_CALL:
            spawn_offset = D_80805740_chdragonbrothers;
            ml_vec3f_yaw_rotate_copy(spawn_offset.f, spawn_offset.f, actor->rotation[1]);
            egg = spawn_child_actor(PROP_37A_DRAGON_BROTHERS_EGG, &actor);
            egg->rotation[0] = 153.5f;
            egg->unk50 = 63.5f;
            egg->unk79_4 = actor->unk79_4;
            egg->unk74_7 = actor->unk74_7;
            ml_vec3f_sum(egg->position, actor->position, spawn_offset.f);
            return 1;
        case EVENT_3E_ACTOR_TOUCHED:
            player_egg = (Unk80132ED0 *) *(s32 *) &msg_data;
            if (_sueggmisc_entrypoint_0(player_egg)) {
                event_sendToActorByMarker(player_egg, EVENT_2C_REMOVE, 0);
                func_808037B0_chdragonbrothers(actor, player_egg->unk24_22);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80803EFC_chdragonbrothers(Actor *actor, GraphicsBuffers *arg)
{
    modelRender_setAppendageVisibility(1, actor->unk64_20);
    actor_draw(actor, arg);
}

ActorData* chdragonbrothers_entrypoint_1(void)
{
    return &D_8080574C_chdragonbrothers;
}
// Fire/ice ball aimed at the player: flight, floor impact with debris, player damage.
void func_80803F4C_chdragonbrothers(Actor *actor)
{
    Actor *dragon = actorList_getFromMarker(actor->unk3C);
    DragonbrothersMem *dragon_data =actor_getAdditionalMem(dragon, 0);
    f32 target_pos[3];

    actor->unk74_7 = actor->unk74_7 - 0x32;
    character_getCoords(dragon_data->unk20, target_pos);
    target_pos[1] += 30.0f;
    actor->rotation[0] = func_800F1828(actor->position, target_pos);
    func_800EEBF0(DRAGONBROTHERS4_DATA(actor)->unk10, actor->rotation,
                  actor->unk64_19 ? 6000.0f : 4000.0f);
    if (map_getCurrent() == MAP_12B_HFP_CHILLI_BILLI)
        actor->unk7A_8 = 0;
    else
        actor->unk7A_8 = 1;
    if (actor->unk7A_8)
        func_801032B0(actor, ASSET_814_MODEL_HFP_ICE_ROCK, actor->unk0->unk16);
    DRAGONBROTHERS4_DATA(actor)->unk0[0] = rand_fBounded(50.0f, 100.0f);
    DRAGONBROTHERS4_DATA(actor)->unk0[1] = rand_fBounded(5.0f, 10.0f);
    DRAGONBROTHERS4_DATA(actor)->unk0[2] = rand_fBounded(5.0f, 10.0f);
}

void func_808040A0_chdragonbrothers(Actor *arg0) 
{
}
void func_808040A8_chdragonbrothers(Actor *actor)
{
    f32 dt;
    CollisionTri *hit;
    f32 step[3];
    f32 next_pos[3];
    f32 unk_0[3];
    // Matching: empty block steers IDO's register allocation.
    if (1) {
    }

    dt = time_getDelta();
    actor->unk58 = actor->unk58 + dt;
    if ((actor)->unk70_10 == 1) {
        ml_getScaledVec3f(step, DRAGONBROTHERS4_DATA(actor)->unk10, dt);
        ml_vec3f_sum(next_pos, actor->position, step);
        hit = func_800C6A7C(actor->position, next_pos, unk_0, 0x20020);
        ml_vec3f_copy(actor->position, next_pos);
        if (hit != NULL) {
            _chexploder_entrypoint_3(actor, next_pos, 8);
            func_800E1610(2, 100.0f, 0.85f, next_pos);
            if (actor->unk7A_8) {
                _subaddieaudioquick_entrypoint_2(actor, 0, D_80805794_chdragonbrothers);
            } else {
                _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80805448_chdragonbrothers);
            }
        } else {
            if (actor->position[1] < -400.0f) {
                _subaddiefade_entrypoint_3(actor);
            }
        }
        ml_getScaledVec3f(next_pos, DRAGONBROTHERS4_DATA(actor)->unk0, dt);
        ml_vec3f_add(actor->rotation, DRAGONBROTHERS4_DATA(actor)->unk0);
        if (0.25f < actor->unk58) {
            if (!actor->unk7A_8) {
                func_800BBCB8(actor->position, 0, actor->scale, 1,
                              D_808057A8_chdragonbrothers);
                if (!(actor)->unk64_20) {
                    if (0.3f < actor->unk58) {
                        _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                         D_80805460_chdragonbrothers);
                        (actor)->unk64_20 = 1;
                    }
                }
            } else {
                func_800BBCB8(actor->position, 0, actor->scale, 1,
                              D_808057E0_chdragonbrothers);
                func_800BBCB8(actor->position, 0, actor->scale, 2,
                              D_80805810_chdragonbrothers);
                if (!(actor)->unk64_20) {
                    if (0.3f < actor->unk58) {
                        _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                         D_80805474_chdragonbrothers);
                        (actor)->unk64_20 = 1;
                    }
                }
            }
        }
    }
}

void func_80804318_chdragonbrothers(Actor *actor, GraphicsBuffers *arg)
{
    modelRender_setAppendageVisibility(1, 1);
    actor_draw(actor, arg);
}

s32 func_80804350_chdragonbrothers(Actor *actor, s32 msg, s32 msg_data)
{
    Actor *parent;

    switch (msg) {
        case EVENT_0F_SKELETON_EXPLODE_CREATED:
        case EVENT_90_EXPLODER_CREATED:
            parent = actorList_getFromMarker(event_getPointer());
            _chexploder_entrypoint_9(parent, 1, 2);
            _chexploder_entrypoint_13(parent, 6);
            if (actor->unk7A_8)
                _chexploder_entrypoint_15(parent, 2, 1.0f);
            else
                _chexploder_entrypoint_15(parent, 4, 1.0f);
            if (actor->unk7A_8)
                func_800BBCB8(actor->position, actor->position, actor->scale, 6,
                              D_80805840_chdragonbrothers);
            else
                func_800BBCB8(actor->position, actor->position, actor->scale, 6,
                              D_80805870_chdragonbrothers);
            break;
        case EVENT_3E_ACTOR_TOUCHED:
            if ((*(Unk80132ED0 **) &msg_data)->unk24_22 == 0)
                func_800F7B9C(character_getActiveIndex(), 0x51);
            break;
        default:
            return 0;
    }
    return 1;
}

ActorData* chdragonbrothers_entrypoint_2(void)
{
    return &D_808058A8_chdragonbrothers;
}
// Large egg projectile: ballistic flight, egg-type trails, hit test against the dragon, impact.
void func_8080449C_chdragonbrothers(Actor *actor)
{
    Actor *dragon;
    DragonEggMem *state;
    DragonbrothersMem *dragon_state;
    state = actor_getAdditionalMem(actor, 0);
    func_800EEBF0(DRAGONBROTHERS3_DATA(actor)->unk10, actor->rotation, 2500.0f);
    actor->unk58 = 0.5f;
    actor_enableCollision(actor);
    actor->unk0->unk28_10 = 1;
    dragon = _subaddiefind_entrypoint_2(PROP_377_DRAGON_BROTHER, 0);
    dragon_state = actor_getAdditionalMem(dragon, 0);
    actor->unk3C = dragon->unk0;
    if (map_getCurrent() == MAP_12B_HFP_CHILLI_BILLI)
        actor->unk7A_8 = 0;
    else
        actor->unk7A_8 = 1;
    actor->unk0->unk14 = D_808058F0_chdragonbrothers[actor->unk79_4];
    DRAGONBROTHERS3_DATA(actor)->unk0[0] = rand_fBounded(50.0f, 100.0f);
    DRAGONBROTHERS3_DATA(actor)->unk0[1] = rand_fBounded(5.0f, 10.0f);
    DRAGONBROTHERS3_DATA(actor)->unk0[2] = rand_fBounded(5.0f, 10.0f);
    state->unk4 = 0.0f;
    state->unkC = func_800AF5A0(func_800EC3E8(actor->unk0));
    actor->unk64_20 = 1;
    actor->scale = 1.5f;
    dragon_state->unk60++;
}

// Advances the frame counter of the model.
void func_80804610_chdragonbrothers(Actor *actor)
{
    DragonEggMem *frame_state;

    frame_state = actor_getAdditionalMem(actor, 0);
    frame_state->unk4 =
        ml_remainder_f(time_getDelta() * 30.0f + frame_state->unk4, (f32) frame_state->unkC);
    actor->unk0->unk0->unkA_11 = (s32) frame_state->unk4 % frame_state->unkC;
}

void func_808046CC_chdragonbrothers(Actor *actor)
{
    DragonEggMem *state;
    f32 pos[3];
    f32 interval;
    Emitter *trail;
    f32 velocity[3];

    state = actor_getAdditionalMem(actor, 0);
    state->unk10 -= time_getDelta();
    interval = ml_map_f(state->unk8, 0.0, 2.0f, 0.03330000117f, 0.1f);
    while (state->unk10 <= 0.0f) {
        state->unk10 += interval;
        trail = NULL;
        ml_vec3f_copy(pos, actor->position);
        switch (actor->unk79_4) {
            case 1:
            case 3:
            case 5:
                if (rand_f() < 0.5f) {
                    trail = _fxegg_entrypoint_2(pos, actor->scale);
                } else {
                    trail = _fxegg_entrypoint_1(pos, actor->scale);
                }
                break;
            case 7:
                ml_getScaledVec3f(velocity, DRAGONBROTHERS3_DATA(actor)->unk10, 0.5f);
                trail = _fxegg_entrypoint_6(actor->position, actor->scale, velocity);
                break;
            case 4:
                trail = _fxegg_entrypoint_5(actor->position, DRAGONBROTHERS3_DATA(actor)->unk10,
                                              actor->scale);
        }
        if (trail != NULL) {
            func_800BA5A8(trail, 0x200);
        }
    }
    if (actor->unk79_4 == 2 && !globalTimer_getTimeMasked(1)) {
        _fxegg_entrypoint_3(actor->position, actor->scale);
    }
}

void func_808048A4_chdragonbrothers(Actor *arg0) 
{
}
s32 func_808048AC_chdragonbrothers(Actor *actor)
{
    f32 hit_pos[3];
    f32 delta[3];
    Actor *dragon;
    DragonbrothersMem *dragon_state;

    if (_subaddiecustomhits_entrypoint_2(actor->unk3C, actor->position, 90.0f, hit_pos, 0)) {
        dragon = actorList_getFromMarker(actor->unk3C);
        dragon_state = actor_getAdditionalMem(dragon, 0);
        ml_vec3f_sum(delta, actor->position, DRAGONBROTHERS3_DATA(actor)->unk10);
        func_808049D4_chdragonbrothers(actor);
        actor->unk64_20 = 0;
        dragon_state->unk60--;
        _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80805900_chdragonbrothers);
        actor_mark_delete(actor);
        switch (dragon->unk70_10) {
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
                event_sendToActorByMarker(actor->unk3C, EVENT_54_DRAGON_HIT_BY_EGG, (s32) actor->unk0);
                return 1;
            default:
                if (dragon_state->unk8[actor->unk74_7] > 0) {
                    dragon_state->unk8[actor->unk74_7]--;
                }
                return 1;
        }
    }
    return 0;
}

void func_808049D4_chdragonbrothers(Actor *actor)
{
    f32 *pos = actor->position;

    switch (actor->unk79_4) {
        case 4:
            func_800BABB8(NULL, pos, NULL, actor->scale, D_80805918_chdragonbrothers);
            func_800BABB8(NULL, pos, NULL, actor->scale, D_80805960_chdragonbrothers);
            func_800BABB8(NULL, pos, NULL, actor->scale, D_808059A8_chdragonbrothers);
            func_8010D930(6, -1, pos, D_808059D8_chdragonbrothers);
            break;
        default:
            _fxegg_entrypoint_0(actor->unk79_4, pos, actor->scale);
    }
}

void func_80804AA4_chdragonbrothers(Actor *actor)
{
    DragonEggMem *state;
    f32 dt;
    f32 *pos;
    f32 step[3];
    f32 next_pos[3];
    f32 hit_normal[3];
    f32 *data_vec;

    state = actor_getAdditionalMem(actor, 0);
    dt = time_getDelta();
    state->unk8 += dt;
    if (actor->unk70_10 != 1)
        return;
    if (!(actor->unk58 > 0.0f) && func_808048AC_chdragonbrothers(actor))
        return;
    data_vec = DRAGONBROTHERS3_DATA(actor)->unk0;
    pos = actor->position;
    ml_vec3f_copy(data_vec, pos);
    ml_getScaledVec3f(step, DRAGONBROTHERS3_DATA(actor)->unk10, dt);
    ml_vec3f_sum(next_pos, pos, step);
    DRAGONBROTHERS3_DATA(actor)->unk10[1] -= 25.0f;
    if (actor->unk58 > 0.0f) {
        actor->unk58 -= dt;
    } else if (func_800C6A7C(pos, next_pos, hit_normal, 0x20020)) {
        func_808049D4_chdragonbrothers(actor);
        actor_mark_delete(actor);
    }
    ml_vec3f_copy(pos, next_pos);
    ml_getScaledVec3f(next_pos, data_vec, dt);
    ml_vec3f_add(actor->rotation, data_vec);
    func_80804610_chdragonbrothers(actor);
    func_808046CC_chdragonbrothers(actor);
    if (actor->unk79_4 == 2) {
        _subaddieaudioloop_entrypoint_4(actor, pos, 1, D_808059EC_chdragonbrothers);
    }
    if (actor->position[1] < -1000.0f) {
        state = actor_getAdditionalMem(actorList_getFromMarker(actor->unk3C), 0);
        actor->unk64_20 = 0;
        ((DragonbrothersMem *) state)->unk60--;
        _subaddiefade_entrypoint_3(actor);
    }
}

s32 func_80804C6C_chdragonbrothers(Actor *param_0, s32 msg, s32 param_2)
{
    if (msg != EVENT_0F_SKELETON_EXPLODE_CREATED)
        return FALSE;
    return TRUE;
}

void func_80804C90_chdragonbrothers(Actor *param_0, GraphicsBuffers *param_1)
{
    func_800E24D8(1);
    _subaddiedraw25d_entrypoint_2(param_0, param_1);
}

ActorData* chdragonbrothers_entrypoint_3(void)
{
    return &D_80805A08_chdragonbrothers;
}
// Platform that lowers and raises with the dragon's phase byte (+0x58).
void func_80804CD0_chdragonbrothers(Actor *actor)
{
    ml_vec3f_assign_value(actor->position, 0.0f, -500.0f, 3150.0f);
    actor->rotation[2] = 180.0f;
    actor->scale = 1.68f;
    if (map_getCurrent() == MAP_12B_HFP_CHILLI_BILLI)
        actor->unk7A_8 = 0;
    else
        actor->unk7A_8 = 1;
    if ((actor->unk7A_8 && !flag_getValue(FLAG_1D5_HFP_CHILLY_WILLY_DEFEATED)) ||
        (!actor->unk7A_8 && !flag_getValue(FLAG_1D6_HFP_CHILLI_BILLI_DEFEATED))) {
        actor->unk3C = _subaddiefind_entrypoint_2(PROP_377_DRAGON_BROTHER, NULL)->unk0;
        func_80103110(actor, 1);
    }
}

void func_80804DB0_chdragonbrothers(Actor *arg0) 
{
}
void func_80804DB8_chdragonbrothers(Actor *actor, s32 state)
{
    switch ((*(Actor **) &actor)->unk70_10) {
        case 1:
            break;
        case 2:
        case 4:
            _subaddieaudioquick_entrypoint_2(actor, D_80805A50_chdragonbrothers,
                                             D_80805488_chdragonbrothers);
    }
    func_80101FDC(actor, state);
}

void func_80804E1C_chdragonbrothers(Actor *actor)
{
    Actor *boss;
    DragonbrothersMem *boss_state;
    f32 dt;
    dt = time_getDelta();
    if (actor->unk3C) {
        boss = actorList_getFromMarker(actor->unk3C);
        boss_state = actor_getAdditionalMem(boss, 0);
        switch ((s32) actor->unk70_10) {
            case 1:
                if (boss_state->unk58 == 1) {
                    func_80804DB8_chdragonbrothers(actor, 2);
                }
                break;
            case 2:
                if (actor->position[1] > -500.0f) {
                    actor->position[1] -= 150.0f * dt;
                    _subaddieaudioloop_entrypoint_4(actor, D_80805A50_chdragonbrothers,
                                                    1, D_808053A0_chdragonbrothers);
                } else {
                    func_80804DB8_chdragonbrothers(actor, 3);
                    boss_state->unk58 = 0;
                }
                break;
            case 3:
                if (boss_state->unk58 == 3) {
                    func_80804DB8_chdragonbrothers(actor, 4);
                }
                break;
            case 4:
                if (actor->position[1] < -200.0f) {
                    actor->position[1] += 150.0f * dt;
                    _subaddieaudioloop_entrypoint_4(actor, D_80805A50_chdragonbrothers,
                                                    1, D_808053A0_chdragonbrothers);
                } else {
                    func_80804DB8_chdragonbrothers(actor, 1);
                    boss_state->unk58 = 2;
                }
        }
    }
}

ActorData* chdragonbrothers_entrypoint_4(void)
{
    return &D_80805A5C_chdragonbrothers;
}
