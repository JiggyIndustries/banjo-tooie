#include "common.h"
#include "ch/exploder.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/anim/animtexturecache.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/theme.h"
#include "core2/actorlist.h"
#include "core2/rand.h"
#include "ml/wave.h"
#include "su/deflect.h"
#include "ca/pod.h"
#include "ch/bad/shad.h"
#include "ch/baddiesetup.h"
#include "ch/electricfence.h"
#include "ch/introtext.h"
#include "core1/init.h"
#include "core1/bamotor.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particle.h"
#include "core2/map/mapModel.h"
#include "core2/gc/dialog.h"
#include "core2/sfx/source.h"
#include "core2/vtx/gclights.h"
#include "core2/huditem.h"
#include "core2/asset.h"
#include "core2/model/modelRender.h"
#include "core2/nc/camera_motor2.h"
#include "ba/playerapi.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actorrotation.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actorplayer.h"
#include "core2/nc/camera_nodemanager.h"
#include "core2/nc/camaim.h"
#include "gc/frontend.h"
#include "gl/cutDll.h"
#include "gl/id.h"
#include "pl/camera.h"
#include "su/baddieDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiefind.h"
#include "su/baddielink.h"
#include "su/baddiemarker.h"
#include "su/baddieskeleton.h"
#include "su/eggmisc.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
} WeldarbossData;

#define WELDARBOSS_DATA(a) ((WeldarbossData *) (a)->actorData)

extern f32 ml_vec2f_magnitude_sq(f32 *);
extern void _chweldarboss_entrypoint_2(s32, Vtx *, Vtx *, s32, Unk80132ED0 *);
// The additional memory of actor 1125.
typedef struct {
    /* 0x00 */ MarkerRecord unk0;
    /* 0x18 */ MarkerRecord unk18;
    /* 0x30 */ BaddieLink unk30;
    /* 0x38 */ f32 unk38[3];
    /* 0x44 */ f32 unk44[3];
    /* 0x50 */ f32 unk50[3];
    /* 0x5C */ f32 unk5C;
    /* 0x60 */ u8 unk60;
    /* 0x61 */ u8 unk61;
    /* 0x62 */ u8 unk62;
    /* 0x63 */ u8 unk63;
    /* 0x64 */ u8 unk64;
    /* 0x65 */ u8 unk65;
    /* 0x66 */ u8 unk66;
    /* 0x67 */ u8 unk67;
    /* 0x68 */ u8 unk68[8];
    /* 0x70 */ u8 unk70;
    /* 0x71 */ u8 pad71[1];
    /* 0x72 */ s16 unk72;
    /* 0x74 */ s16 unk74;
    /* 0x76 */ s16 unk76;
    /* 0x78 */ s16 unk78;
    /* 0x7A */ u8 unk7A;
    /* 0x7B */ u8 unk7B;
    /* 0x7C */ u8 unk7C;
    /* 0x7D */ u8 unk7D;
    /* 0x7E */ u8 unk7E;
    /* 0x7F */ u8 unk7F;
    /* 0x80 */ f32 unk80;
    /* 0x84 */ s32 unk84;
    /* 0x88 */ MlWave unk88;
    /* 0xA4 */ f32 unkA4;
    /* 0xA8 */ f32 unkA8;
    /* 0xAC */ s16 unkAC;
    /* 0xAE */ s16 unkAE;
    /* 0xB0 */ u8 unkB0;
    /* 0xB1 */ u8 unkB1;
    /* 0xB2 */ u8 unkB2;
    /* 0xB3 */ u8 padB3[1];
    /* 0xB4 */ f32 unkB4;
} WeldarMem;
// The additional memory of actor 1128.
typedef struct {
    /* 0x0 */ BaddieLink unk0;
    /* 0x8 */ f32 unk8;
    /* 0xC */ s32 unkC;
} WeldarLightMem;
int func_80802214_chweldarboss(Actor *actor, s32 text_id, s32 unk_0);
void func_80802F14_chweldarboss(Actor *actor, s32 all_players);
void func_80803080_chweldarboss(Actor *actor, s32 player);
s32 func_80803184_chweldarboss(Actor *actor, s32 player);
void func_808034A0_chweldarboss(Actor *actor);
void func_80803CF0_chweldarboss(Actor *actor, u32 pod_id, u32 flags);
void func_808041C4_chweldarboss(Actor *light, s32 new_state);
void func_80801AA0_chweldarboss(Actor *actor, s32 state);
void func_808023F8_chweldarboss(Actor *actor);
void func_8080247C_chweldarboss(Actor *actor);
void func_808026BC_chweldarboss(Actor *actor);
void func_80803528_chweldarboss(Actor *actor, f32 *player_pos);
s32 func_808038F8_chweldarboss(Actor *this);
s32 func_80803DD8_chweldarboss(Actor *boss);
void func_80801F30_chweldarboss(Actor *actor, s32 dialog_id, s32 answer);
int func_80802100_chweldarboss(Actor *param_0, s32 param_1);
void func_8080227C_chweldarboss(Actor *param_0, s32 param_1);
void func_80802ABC_chweldarboss(Actor *param_0, f32 param_1);
void func_80802B1C_chweldarboss(Actor *param_0);
f32 func_80802C9C_chweldarboss(Actor *param_0, s32 param_1);
void func_80802D2C_chweldarboss(Actor *param_0, s32 param_1, s32 param_2);
void func_80802E80_chweldarboss(Actor *actor);
void func_80802FE4_chweldarboss(Actor *param_0, s32 param_1);
void func_808032A8_chweldarboss(Actor *param_0);
f32 func_80803378_chweldarboss(Actor *param_0);
int func_808033D8_chweldarboss(Actor *param_0);
void func_8080340C_chweldarboss(Actor *this);
void func_80803460_chweldarboss(Actor *param_0);
void func_808035D0_chweldarboss(Actor *param_0);
void func_80803624_chweldarboss(Actor *param_0);
void func_8080367C_chweldarboss(Actor *param_0);
void func_808036C8_chweldarboss(Actor *param_0);
void func_8080373C_chweldarboss(Actor *param_0);
void func_80803770_chweldarboss(Actor *param_0);
s32 func_80803B48_chweldarboss(s32 param_0);
void func_80803C18_chweldarboss(Actor *param_0);
void func_80803D64_chweldarboss(Actor *actor);
s32 func_80803D98_chweldarboss(Actor *param_0);
void func_80804230_chweldarboss(Actor *light);

void func_8080030C_chweldarboss(Actor *actor);
void func_80801944_chweldarboss(Actor *actor, GraphicsBuffers *unk_0);
void func_808002BC_chweldarboss(Actor *actor);
void func_80800018_chweldarboss(Actor *actor);
s32 func_808014CC_chweldarboss(Actor *actor, s32 msg, s32 arg);
void func_80803EA4_chweldarboss(Actor *light);
void func_8080412C_chweldarboss(Actor *light, GraphicsBuffers *arg);
void func_80803E50_chweldarboss(Actor *light);
s32 func_808040F4_chweldarboss(Actor *light, s32 msg, s32 arg);

f32 B_80804AE0_chweldarboss[3];
ActorAnimation D_808045F0_chweldarboss[52] = {
    {0.0f, 0, 0},
    {3.3f, ASSET_371_ANIM_WELDAR_ENTER, 68},
    {3.3f, ASSET_371_ANIM_WELDAR_ENTER, 68},
    {3.3f, ASSET_371_ANIM_WELDAR_ENTER, 9},
    {1.75f, ASSET_372_ANIM_WELDAR_ARRIVE, 10},
    {4.0f, ASSET_36F_ANIM_WELDAR_IDLE, 9},
    {4.0f, ASSET_36F_ANIM_WELDAR_IDLE, 9},
    {0.8f, ASSET_375_ANIM_WELDAR_MOVE, 9},
    {0.8f, ASSET_375_ANIM_WELDAR_MOVE, 73},
    {0.45f, ASSET_376_ANIM_WELDAR_ATTACK, 10},
    {1.2f, ASSET_370_ANIM_WELDAR_SUCK_ENTER, 10},
    {0.22f, ASSET_374_ANIM_WELDAR_SUCK, 9},
    {0.22f, ASSET_374_ANIM_WELDAR_SUCK, 9},
    {1.2f, ASSET_370_ANIM_WELDAR_SUCK_ENTER, 146},
    {2.5f, ASSET_373_ANIM_WELDAR_OW, 10},
    {4.0f, ASSET_36F_ANIM_WELDAR_IDLE, 9},
    {3.2f, ASSET_3E7_ANIM_WELDAR_SPIT, 10},
    {4.0f, ASSET_36F_ANIM_WELDAR_IDLE, 9},
    {0.8f, ASSET_375_ANIM_WELDAR_MOVE, 73},
    {0.45f, ASSET_376_ANIM_WELDAR_ATTACK, 10},
    {4.0f, ASSET_36F_ANIM_WELDAR_IDLE, 9},
    {1.2f, ASSET_370_ANIM_WELDAR_SUCK_ENTER, 10},
    {0.22f, ASSET_374_ANIM_WELDAR_SUCK, 9},
    {0.22f, ASSET_374_ANIM_WELDAR_SUCK, 9},
    {1.2f, ASSET_370_ANIM_WELDAR_SUCK_ENTER, 146},
    {2.5f, ASSET_373_ANIM_WELDAR_OW, 10},
    {3.2f, ASSET_3E7_ANIM_WELDAR_SPIT, 10},
    {4.0f, ASSET_36F_ANIM_WELDAR_IDLE, 9},
    {0.75f, ASSET_3E5_ANIM_WELDAR_JUMP, 74},
    {0.75f, ASSET_3E5_ANIM_WELDAR_JUMP, 2},
    {0.75f, ASSET_3E5_ANIM_WELDAR_JUMP, 2},
    {0.75f, ASSET_3E6_ANIM_WELDAR_LAND, 74},
    {0.8f, ASSET_375_ANIM_WELDAR_MOVE, 9},
    {0.75f, ASSET_3E5_ANIM_WELDAR_JUMP, 74},
    {0.75f, ASSET_3E5_ANIM_WELDAR_JUMP, 2},
    {0.75f, ASSET_3E5_ANIM_WELDAR_JUMP, 2},
    {0.75f, ASSET_3E6_ANIM_WELDAR_LAND, 74},
    {1.2f, ASSET_370_ANIM_WELDAR_SUCK_ENTER, 10},
    {0.22f, ASSET_374_ANIM_WELDAR_SUCK, 9},
    {0.22f, ASSET_374_ANIM_WELDAR_SUCK, 9},
    {1.2f, ASSET_370_ANIM_WELDAR_SUCK_ENTER, 146},
    {2.5f, ASSET_373_ANIM_WELDAR_OW, 10},
    {3.2f, ASSET_3E7_ANIM_WELDAR_SPIT, 10},
    {4.0f, ASSET_36F_ANIM_WELDAR_IDLE, 9},
    {4.0f, ASSET_36F_ANIM_WELDAR_IDLE, 9},
    {4.0f, ASSET_36F_ANIM_WELDAR_IDLE, 9},
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {4.0f, ASSET_36F_ANIM_WELDAR_IDLE, 9},
    {4.0f, ASSET_36F_ANIM_WELDAR_IDLE, 9},
};
ActorAnimation D_80804790_chweldarboss[5] = {{0.0f, 0, 0}, {0.16f, ASSET_37A_ANIM_WELDAR_LIGHT_IDLE, 1}, {0.16f, ASSET_37A_ANIM_WELDAR_LIGHT_IDLE, 1}, {0.16f, ASSET_37A_ANIM_WELDAR_LIGHT_IDLE, 1}, {0.16f, ASSET_37A_ANIM_WELDAR_LIGHT_IDLE, 1}};
s16 D_808047B8_chweldarboss[6] = {19, SFX_41D_PULLING_NOISE, 13, 192, 217, 0};
ActorData D_808047C4_chweldarboss = {MARKER_2F8_WELDAR, PROP_465_WELDAR, ASSET_817_MODEL_WELDAR, 1, D_808045F0_chweldarboss, func_8080030C_chweldarboss, func_80105834,
    func_80801944_chweldarboss, 0, 0, 0.0f, 0, 0, {{0, 1384}}, func_808002BC_chweldarboss,
    func_80108ED0, 0xB8, 0, func_80800018_chweldarboss, actor_new, {{-32255,
    1152}}, func_808014CC_chweldarboss, NULL};
ActorData D_8080480C_chweldarboss = {MARKER_158_GENERIC, PROP_468_WELDAR_TORCH_LIGHT, ASSET_86B_MODEL_WELDAR_TORCH_LIGHT, 1, D_80804790_chweldarboss, func_80803EA4_chweldarboss, func_80105834,
    func_8080412C_chweldarboss, 0, 0, 0.0f, 0, 0, {{2, 1024}}, NULL, NULL, 0x10,
    0, func_80803E50_chweldarboss, actor_new, {{-32768, 1026}}, func_808040F4_chweldarboss,
    NULL};
s16 D_80804854_chweldarboss[8] = {19, SFX_61C_WELDAR_SPIT, 24, 13, 243, 268, 2, 0};
s16 D_80804864_chweldarboss[8] = {19, SFX_612_UNKNOWN, 24, 10, 192, 2, 0, 0};
s16 D_80804874_chweldarboss[6] = {19, SFX_413_EXPLOSION_1, 24, 2, 0, 0};
s16 D_80804880_chweldarboss[26] = {
    29, ASSET_78F_SPRITE_PARTICLE_UNKNOWN, 21, 25, 102, 22, 4608, 50, 2, 30, 30, 30, 24, 0, 0, 3840, 3840, 34, 256, 256, 1024,
    1024, 43, 256, 256, 0
};
s16 D_808048B4_chweldarboss[28] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 43, 2048, 2560, 34, 1024, 1280, 2176, 2560, 21, 0, 102, 25, 0, 7, 45, 100, 200, 32,
    -16192, -16256, 11, 60, 120, 180, -180, 0
};
Vec3f D_808048EC_chweldarboss = {-1.8e+03f, 1.2e+03f, -2.2e+03f};
s16 D_808048F8_chweldarboss[8] = {19, SFX_4FE_UNKNOWN, 24, 2, 10, 140, 0, 0};
s16 D_80804908_chweldarboss[8] = {19, SFX_606_UNKNOWN, 10, 307, 22, 16000, 2, 0};
s16 D_80804918_chweldarboss[8] = {19, SFX_4A4_UNKNOWN, 13, 174, 184, 2, 0, 0};
s16 D_80804928_chweldarboss[36] = {
    29, ASSET_9E2_SPRITE_GOLD_SPARKLE, 22, 512, 5, 0, 4, 153, 7, 4, 21, 0, 204, 43, 384, 512, 34, 76, 89, 38, 51, 45, 250,
    400, 10, -100, 10, -100, 100, 10, 100, 27, -1600, -1200, 0, 0
};
s16 D_80804970_chweldarboss[8] = {19, SFX_609_UNKNOWN, 13, 243, 268, 2, 0, 0};
s16 D_80804980_chweldarboss[8] = {19, SFX_60A_WELDAR_ENTER, 13, 243, 268, 2, 0, 0};
s16 D_80804990_chweldarboss[10] = {19, SFX_608_UNKNOWN, 13, 243, 268, 2, 22, 28000, 0, 0};
s16 D_808049A4_chweldarboss[8] = {19, SFX_607_UNKNOWN, 13, 243, 268, 2, 24, 0};
s16 D_808049B4_chweldarboss[20] = {29, ASSET_9DD_SPRITE_SMOKE_1, 22, -0x8000, 45, 600, 800, 275, 34, 243, 268, 64, 89, 21, 38, 153, 43, 76, 102, 0};
s16 D_808049DC_chweldarboss[8] = {19, SFX_60B_WELDAR_SUCK_LOOP, 13, 243, 268, 2, 24, 0};
s16 D_808049EC_chweldarboss[8] = {19, SFX_4A0_METAL_BREAK, 13, 153, 166, 2, 0, 0};
s16 D_808049FC_chweldarboss[10] = {19, SFX_4A0_METAL_BREAK, 13, 153, 166, 22, 28000, 2, 0, 0};
s16 D_80804A10_chweldarboss[30] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 43, 384, 512, 34, 384, 512, 896, 1024, 21, 0, 153, 39, -100, -100, 100, 100, 25, 0, 7,
    45, 250, 350, 32, -16192, -16192, 282, 0, 0
};
Vec2f D_80804A4C_chweldarboss[3] = {{0.2f, 0.0f}, {0.4f, 1.0f}, {0.65f, 0.0f}};
Vec2f D_80804A64_chweldarboss[3] = {{0.0f, 0.0f}, {0.4f, 1.0f}, {0.75f, 0.0f}};
Vec2f D_80804A7C_chweldarboss[3] = {{0.0f, 1.0f}, {0.4f, 0.0f}, {0.75f, 1.0f}};
s16 D_80804A94_chweldarboss[8] = {19, SFX_49C_CROC_BITE, 24, 13, 102, 128, 2, 0};
s16 D_80804AA4_chweldarboss[8] = {19, SFX_61C_WELDAR_SPIT, 24, 13, 243, 268, 2, 0};
s16 D_80804AB4_chweldarboss[4] = {19, SFX_4A9_UNKNOWN, 2, 0};
s32 D_80804ABC_chweldarboss[3] = {0x80, 0xC0, 0xFF};
s32 D_80804AC8_chweldarboss[3] = {0xFF, 0xFF, 0xFF};

ActorData* chweldarboss_entrypoint_0(void)
{
    return &D_808047C4_chweldarboss;
}
ActorData* chweldarboss_entrypoint_1(void)
{
    return &D_8080480C_chweldarboss;
}
// Init: skips spawning if Weldar is already dead or retry is not allowed.
void func_80800018_chweldarboss(Actor *actor)
{
    WeldarMem *data;
    s32 player;
    s32 i;

    data = actor_getAdditionalMem(actor, 0);
    if (_glcutDll_entrypoint_19(0x8A)) {
        actor_mark_delete(actor);
        return;
    }
    if (!_glcutDll_entrypoint_20()) {
        if (flag_getValue(FLAG_18C_GI_WELDAR_DEFEATED)) {
            _chintrotext_entrypoint_2(1);
            actor_mark_delete(actor);
            return;
        }
        if (flag_getValue(FLAG_174_HAS_ENTERED_WELDAR_FIGHT)) {
            s32 retry_player;
            retry_player = character_getActiveIndex();
            if (func_800F6438(retry_player) && !character_includedInTransformMask(retry_player, 1)) {
                actor_mark_delete(actor);
                return;
            }
        }
    }
    _subaddiemarker_entrypoint_1(actor, PROP_154_POINT_A_UNKNOWN, 0x32, &data->unk0, 1);
    _subaddiemarker_entrypoint_1(actor, PROP_154_POINT_A_UNKNOWN, 0x33, &data->unk18, 1);
    actor->rotation[1] = func_80102D78(actor, data->unk0.position);
    ml_vec3f_copy(data->unk38, actor->position);
    _subaddielink_entrypoint_0(&data->unk30);
    actor_queueSpawnCall(actor, 0);
    func_80109EEC(actor, 0x40);
    data->unkAC = 1;
    func_800BF744(3, 0);
    for (i = 0; i < 6; i++) {
        data->unk68[i] = 1;
    }
    data->unk68[7] = 6;
    data->unk76 = -1;
    data->unk78 = -1;
    data->unkB4 = 0.25f;
    player = character_getActiveIndex();
    if (_glcutDll_entrypoint_20()) {
        ml_vec3f_copy(actor->position, data->unk0.position);
        func_80102424(actor, 0x33);
        actor->unk7A_6 = 1;
    } else if (flag_getValue(FLAG_174_HAS_ENTERED_WELDAR_FIGHT)) {
        ml_vec3f_copy(actor->position, data->unk0.position);
        func_800F608C(player, 1);
        func_800F8294(player, data->unk18.position);
        func_800F497C(player);
        _plcamera_entrypoint_8(player);
        func_80801AA0_chweldarboss(actor, 6);
        func_80802214_chweldarboss(actor, ASSET_1356_DIALOG_WELDAR_INTRO_RETRY, 15);
        func_80803CF0_chweldarboss(actor, 0x11, 0x30);
        data->unk61 = 1;
        actor->unk7A_6 = 1;
    } else if (game_isReplayMinigame()) {
        func_80801AA0_chweldarboss(actor, 2);
    } else {
        _chintrotext_entrypoint_2(1);
        actor->unk64_16 = 0;
    }
}

void func_808002BC_chweldarboss(Actor *actor)
{
    WeldarMem *data;
    data = actor_getAdditionalMem(actor, 0);
    data->unkB0 =
        _subaddieaudioloop_entrypoint_3(data->unkB0);
    data->unkB1 =
        _subaddieaudioloop_entrypoint_3(data->unkB1);
    data->unkB2 =
        _subaddieaudioloop_entrypoint_3(data->unkB2);
}

// Per-frame boss state machine.
void func_8080030C_chweldarboss(Actor *actor)
{
    extern s16 D_808047B8_chweldarboss[6];
    extern s16 D_80804854_chweldarboss[8];
    extern s16 D_80804864_chweldarboss[8];
    extern s16 D_80804874_chweldarboss[6];
    extern s16 D_80804880_chweldarboss[26];
    extern s16 D_808048B4_chweldarboss[28];

    WeldarMem *data;
    s32 deflect;
    f32 player_pos[3];

    data = actor_getAdditionalMem(actor, 0);
    deflect = 0;

    data->unk78 = func_80803D98_chweldarboss(actor);

    func_8080367C_chweldarboss(actor);

    character_getCoords(data->unk78, player_pos);

    switch (actor->unk70_10) {
        case 1:
            if (func_8010CA74(actor->position, 0x1B58)) {
                if (func_80803B48_chweldarboss(character_getActiveIndex())) {
                    if (character_includedInTransformMask(character_getActiveIndex(), 1)) {
                        func_80801AA0_chweldarboss(actor, 2);
                    }
                }
            }
            break;

        case 2:
            if (data->unk70 == 0) {
                data->unk70 = 1;
                event_sendToActorsOfType(PROP_431_GI_WELDAR_BASEMENT_DOOR, EVENT_08_DEACTIVATE, 0);
            }
            break;

        case 3: {
            f32 speed;
            speed = func_80802C9C_chweldarboss(actor, 0) * 500.0f;
            ml_translateAngleDist(actor->position, actor->rotation[1], time_getDelta() * speed);
            if (timer_reachedZero(&data->unkB4)) {
                func_80802214_chweldarboss(actor, ASSET_1366_DIALOG_WELDAR_SPOTTED, 0x44);
            }
            if (ml_vec3f_within_horizontal_distance(actor->position, 200.0f, data->unk0.position)) {
                func_80801AA0_chweldarboss(actor, 4);
            }
            break;
        }

        case 4:
            if (func_80101DDC(actor)) {
                func_80801AA0_chweldarboss(actor, 5);
            }
            break;

        case 5:
            if (!flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTRO_TEXT)) {
                func_80802214_chweldarboss(actor, ASSET_1355_DIALOG_WELDAR_INTRO, 6);

                func_80801AA0_chweldarboss(actor, 6);
            }
            break;

        case 7: {
            s32 at_target;
            f32 dt;
            f32 forward_speed;
            f32 turn_speed;

            at_target = ml_vec3f_within_horizontal_distance(actor->position, 200.0f, B_80804AE0_chweldarboss);

            func_80802F14_chweldarboss(actor, 0);

            if (at_target == 0) {
                dt = time_getDelta();

                forward_speed = func_80802C9C_chweldarboss(actor, 1) * 700.0f;

                turn_speed = func_80802C9C_chweldarboss(actor, 2) * 100.0f;

                actor->unk54 = func_80102D78(actor, B_80804AE0_chweldarboss);

                func_80102B2C(actor, turn_speed * dt);

                ml_translateAngleDist(actor->position, actor->rotation[1], forward_speed * dt);
            } else if (func_80101E14(actor, 0.999f)) {
                func_80801AA0_chweldarboss(actor, 8);

                data->unk63 = func_808033D8_chweldarboss(actor);
            }
            break;
        }

        case 8: {
            f32 dt;
            f32 turn_speed;

            dt = time_getDelta();

            turn_speed = func_80802C9C_chweldarboss(actor, 2) * 100.0f;

            actor->unk54 = func_8010CD50(actor, data->unk78);

            func_80102B2C(actor, turn_speed * dt);

            func_80802F14_chweldarboss(actor, 0);

            if (func_80102CF4(actor, 10.0f) && func_80101E14(actor, 0.999f)) {
                func_80801AA0_chweldarboss(actor, 9);
            }
            break;
        }

        case 9:
            func_80802F14_chweldarboss(actor, 0);

            if (func_80101E14(actor, 0.3f)) {
                actor_queueSpawnCall(actor, 1);
            }

            if (func_80101DDC(actor)) {
                data->unk63--;

                if (data->unk63 == 0) {
                    func_80801AA0_chweldarboss(actor, 0xA);
                } else {
                    func_80801AA0_chweldarboss(actor, 8);
                }
            }
            break;

        case 10:
            func_80802E80_chweldarboss(actor);

            if (func_80101DDC(actor)) {
                func_80801AA0_chweldarboss(actor, 0xB);
            }
            break;

        case 11:
            func_80802D2C_chweldarboss(actor, 0x10, 0xC);
            break;

        case 12:
            func_80802FE4_chweldarboss(actor, 0xD);
            break;

        case 13:
            func_80802F14_chweldarboss(actor, 0);

            if (func_80101DDC(actor)) {
                func_80801AA0_chweldarboss(actor, 8);

                data->unk63 = func_808033D8_chweldarboss(actor);
            }
            break;

        case 14:
            if (func_80101DDC(actor)) {
                if (data->unk7C == 0) {
                    data->unk7C = 1;

                    func_80803CF0_chweldarboss(actor, 0x22, 0x30);

                    func_80802214_chweldarboss(actor, ASSET_1359_DIALOG_WELDAR_HIT, 6);

                    func_80801AA0_chweldarboss(actor, 0xF);
                } else {
                    func_80803D64_chweldarboss(actor);

                    func_80801AA0_chweldarboss(actor, 0x12);

                    data->unk63 = 3;
                }
            }
            break;

        case 16:
            func_808032A8_chweldarboss(actor);

            if (func_80101DDC(actor)) {
                func_80801AA0_chweldarboss(actor, 0x11);
            }
            break;

        case 17:
            if (timer_reachedZero(&actor->unk58)) {
                func_800F82D4(data->unk76, 0);

                func_80803D64_chweldarboss(actor);

                func_80801AA0_chweldarboss(actor, 8);

                data->unk63 = func_808033D8_chweldarboss(actor);

                data->unk76 = -1;
            }
            break;

        case 18: {
            f32 dt;
            f32 turn_speed;

            dt = time_getDelta();

            turn_speed = func_80802C9C_chweldarboss(actor, 2) * 100.0f;

            actor->unk54 = func_8010CD50(actor, data->unk78);

            func_80102B2C(actor, turn_speed * dt);

            func_80802F14_chweldarboss(actor, 0);

            if (func_80102CF4(actor, 10.0f) && func_80101E14(actor, 0.999f)) {
                func_80801AA0_chweldarboss(actor, 0x13);
            }
            break;
        }

        case 19:
            if (func_80101E14(actor, 0.3f)) {
                _subaddieaudioquick_entrypoint_2(actor, data->unk44, D_80804854_chweldarboss);

                actor_queueSpawnCall(actor, 2);

                data->unk63--;
            }

            func_80802F14_chweldarboss(actor, 0);

            if (func_80101DDC(actor)) {
                if (data->unk63 == 0) {
                    func_80801AA0_chweldarboss(actor, 0x14);
                } else {
                    func_80801AA0_chweldarboss(actor, 0x12);
                }
            }
            break;

        case 20: {
            s32 minion_count;
            minion_count = _subaddiefind_entrypoint_9(PROP_43E_NUTS_N_BOLTS_1) + _subaddiefind_entrypoint_9(PROP_43F_NUTS_N_BOLTS_2) +
                       _subaddiefind_entrypoint_9(PROP_440_NUTS_N_BOLTS_3);
            func_80802F14_chweldarboss(actor, 0);
            if (minion_count == 0) {
                func_80801AA0_chweldarboss(actor, 0x15);
            }
            break;
        }

        case 21:
            func_80802E80_chweldarboss(actor);

            if (func_80101DDC(actor)) {
                func_80801AA0_chweldarboss(actor, 0x16);
            }
            break;

        case 22:
            func_80802D2C_chweldarboss(actor, 0x1A, 0x17);
            break;

        case 23:
            func_80802FE4_chweldarboss(actor, 0x18);
            break;

        case 24:
            func_80802F14_chweldarboss(actor, 0);

            if (func_80101DDC(actor)) {
                func_80801AA0_chweldarboss(actor, 0x12);

                data->unk63 = 3;
            }
            break;

        case 25:
            if (func_80101DDC(actor)) {
                func_80801AA0_chweldarboss(actor, 0x1C);
            }
            break;

        case 26:
            func_808032A8_chweldarboss(actor);

            if (func_80101DDC(actor)) {
                func_80801AA0_chweldarboss(actor, 0x1B);
            }
            break;

        case 27:
            if (timer_reachedZero(&actor->unk58)) {
                func_800F82D4(data->unk76, 0);

                func_80803D64_chweldarboss(actor);

                func_80801AA0_chweldarboss(actor, 0x12);

                data->unk63 = 3;
                data->unk76 = -1;
            }
            break;

        case 28:
            func_80802F14_chweldarboss(actor, 0);

            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_808047B8_chweldarboss,
                                             0.15f);

            if (func_80101E14(actor, 0.85f)) {
                func_80801AA0_chweldarboss(actor, 0x1D);

                data->unk5C = 3000.0f;
            }
            break;

        case 29: {
            f32 angle;
            data->unk5C -= time_getDelta() * 1000.0f;
            actor->position[1] += time_getDelta() * data->unk5C;
            if (data->unk74 == 0 && actor->position[1] > 2750.0f) {
                if (ml_vec2f_magnitude_sq(player_pos) > 360000.0f) {
                    angle = func_800F1DF4(player_pos, B_80804AE0_chweldarboss);
                    actor->position[0] = player_pos[0];
                    actor->position[2] = player_pos[2];
                    ml_translateAngleDist(actor->position, angle, 600.0f);
                }
                data->unk74 = 1;
                func_80803D64_chweldarboss(actor);
            }
            if (data->unk74 != 0) {
                if (ml_vec3f_horizontal_distance_squared_zero_likely(player_pos, actor->position) > 2500.0f) {
                    ml_translateAngleDist(actor->position, func_80102D78(actor, player_pos),
                                  time_getDelta() * 600.0f);
                }
            }
            if (data->unk5C < 0.0f) {
                func_80801AA0_chweldarboss(actor, 0x1E);
                actor_disableCollision(actor);
            }
            break;
        }

        case 30:
            data->unk5C -= time_getDelta() * 1000.0f;

            actor->position[1] += time_getDelta() * data->unk5C;

            if (actor->position[1] > 1500.0f) {
                if (ml_vec3f_horizontal_distance_squared_zero_likely(player_pos, actor->position) > 2500.0f) {
                    ml_translateAngleDist(actor->position, func_80102D78(actor, player_pos),
                                  time_getDelta() * 600.0f);
                }
            }

            func_80803528_chweldarboss(actor, player_pos);

            if (actor->position[1] < 0.0f) {
                actor->position[1] = 0;

                func_80802B1C_chweldarboss(actor);

                func_808035D0_chweldarboss(actor);

                func_80801AA0_chweldarboss(actor, 0x1F);

                actor_enableCollision(actor);
            }
            break;

        case 31:
            if (func_80101DDC(actor)) {
                func_80801AA0_chweldarboss(actor, 0x20);

                actor->unk58 = 10.0f;
            }
            break;

        case 32: {
            f32 dt;
            f32 forward_speed;
            f32 turn_speed;

            dt = time_getDelta();

            forward_speed = func_80802C9C_chweldarboss(actor, 1) * 1400.0f;

            turn_speed = func_80802C9C_chweldarboss(actor, 2) * 160.0f;

            actor->unk54 = func_8010CD50(actor, data->unk78);

            func_80102B2C(actor, turn_speed * dt);

            ml_translateAngleDist(actor->position, actor->rotation[1], forward_speed * dt);

            actor->position[0] = ml_clamp_f(actor->position[0], -2000.0f, 2000.0f);

            actor->position[2] = ml_clamp_f(actor->position[2], -2000.0f, 2000.0f);

            deflect = 1;

            func_80802F14_chweldarboss(actor, 0);

            if (timer_reachedZero_dupe(&actor->unk58)) {
                func_80801AA0_chweldarboss(actor, 0x21);
            }
            break;
        }

        case 33:
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_808047B8_chweldarboss,
                                             0.15f);

            func_80802F14_chweldarboss(actor, 0);

            if (func_80101E14(actor, 0.85f)) {
                func_80801AA0_chweldarboss(actor, 0x22);

                data->unk5C = 3000.0f;
            }
            break;

        case 34:
            data->unk5C -= time_getDelta() * 1000.0f;

            actor->position[1] += time_getDelta() * data->unk5C;

            if (ml_vec3f_horizontal_distance_squared_zero_likely(B_80804AE0_chweldarboss, actor->position) > 2500.0f) {
                ml_translateAngleDist(actor->position, func_80102D78(actor, B_80804AE0_chweldarboss),
                              time_getDelta() * 600.0f);
            }

            if (data->unk5C < 0.0f) {
                func_80801AA0_chweldarboss(actor, 0x23);

                actor_disableCollision(actor);
            }
            break;

        case 35:
            data->unk5C -= time_getDelta() * 1000.0f;

            actor->position[1] += time_getDelta() * data->unk5C;

            if (data->unk74 == 0 && actor->position[1] < 3000.0f) {
                _subaddieaudioquick_entrypoint_2(actor, data->unk44, D_80804864_chweldarboss);

                data->unk74 = 1;

                func_80803CF0_chweldarboss(actor, 0x3C, 0x30);
            }

            if (actor->position[1] > 1500.0f) {
                if (ml_vec3f_horizontal_distance_squared_zero_likely(B_80804AE0_chweldarboss, actor->position) > 2500.0f) {
                    ml_translateAngleDist(actor->position,
                                  func_80102D78(actor, B_80804AE0_chweldarboss),
                                  time_getDelta() * 600.0f);
                }
            }

            func_80803528_chweldarboss(actor, player_pos);

            if (actor->position[1] < 0.0f) {
                actor->position[1] = 0;

                func_80802B1C_chweldarboss(actor);

                func_808035D0_chweldarboss(actor);

                func_80801AA0_chweldarboss(actor, 0x24);

                actor_enableCollision(actor);
            }
            break;

        case 36:
            if (func_80101DDC(actor)) {
                func_80803D64_chweldarboss(actor);

                func_80801AA0_chweldarboss(actor, 0x25);
            }
            break;

        case 37:
            func_80802E80_chweldarboss(actor);

            if (func_80101DDC(actor)) {
                func_80801AA0_chweldarboss(actor, 0x26);
            }
            break;

        case 38:
            func_80802D2C_chweldarboss(actor, 0x2A, 0x27);
            break;

        case 39:
            func_80802FE4_chweldarboss(actor, 0x28);
            break;

        case 40:
            func_80802F14_chweldarboss(actor, 0);

            if (func_80101DDC(actor)) {
                func_80801AA0_chweldarboss(actor, 0x1C);
            }
            break;

        case 41:
            if (func_80101DDC(actor)) {
                if (data->unk62 == 0) {
                    func_80801AA0_chweldarboss(actor, 0x2C);
                } else {
                    data->unk67 = 1;

                    func_80801AA0_chweldarboss(actor, 0x2D);
                }
            }
            break;

        case 42:
            func_808032A8_chweldarboss(actor);

            if (func_80101DDC(actor)) {
                func_80801AA0_chweldarboss(actor, 0x2B);
            }
            break;

        case 43:
            if (timer_reachedZero(&actor->unk58)) {
                func_800F82D4(data->unk76, 0);

                func_80801AA0_chweldarboss(actor, 0x1C);

                data->unk76 = -1;
            }
            break;

        case 45:
            func_80803624_chweldarboss(actor);
            break;

        case 46: {
            f32 burst_pos[3];

            if (timer_reachedZero(&actor->unk58)) {
                ml_vec3f_copy(burst_pos, actor->position);

                burst_pos[1] += 300.0f;

                data->unk68[6] = 0;

                _chbaddiesetup_entrypoint_5((void (*)()) _chbaddiesetup_entrypoint_10, 5,
                                            *(s32 *) &burst_pos[0], (*(s32 *) &burst_pos[1]),
                                            (*(s32 *) &burst_pos[2]),
                                            *(s32 *) &actor->rotation[1]);

                func_800BBCB8(burst_pos, burst_pos, 3.0f, 1, D_80804880_chweldarboss);

                func_800BBCB8(burst_pos, burst_pos, 1.0f, 6, D_808048B4_chweldarboss);

                _chexploder_entrypoint_5(actor, 0x86F, actor->position, actor->rotation[1],
                                         actor->scale, 3);

                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_80804874_chweldarboss);
            }

            func_80803624_chweldarboss(actor);
            break;
        }

        case 47:
            if (timer_reachedZero(&actor->unk58)) {
                flag_setValueTrue(FLAG_18C_GI_WELDAR_DEFEATED);
                event_sendToActorsOfType(PROP_345_GI_FUSE_BOX_1, EVENT_05_EXPLODE, 0);
            }
            break;

        case 48:
            if (timer_reachedZero(&actor->unk58)) {
                func_80801AA0_chweldarboss(actor, 0x31);
            }
    }

    func_808023F8_chweldarboss(actor);
    func_8080247C_chweldarboss(actor);
    func_808026BC_chweldarboss(actor);
    func_80803770_chweldarboss(actor);
    func_80803C18_chweldarboss(actor);
    func_808034A0_chweldarboss(actor);

    if (deflect != 0) {
        f32 radius;

        radius = 600.0f;
        _sudeflect_entrypoint_1(actor->position, radius, 0.0f, radius, 4);
    }
}

// Message handler.
s32 func_808014CC_chweldarboss(Actor *actor, s32 msg, s32 arg)
{
    WeldarMem *data;
    Unk80132ED0 *hit_msg;
    Unk80132ED0 *hit_obj;
    s32 unk_0; // Matching: unused local needed for the match.
    Actor *source;
    Actor *source_b;
    f32 knock_pos[3];
    f32 angle;
    Vec3f dir;
    f32 offset[2];
    f32 push_pos[3];

    data = actor_getAdditionalMem(actor, 0);
    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80801F30_chweldarboss(actor, ((s16 *) &arg)[0], ((s16 *) &arg)[1]);
            return 1;
        case EVENT_0B_CAMERA_PATH_ENDED:
            return func_80802100_chweldarboss(actor, arg);
        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_8080227C_chweldarboss(actor, arg);
            return 1;
        case EVENT_3F_ACTOR_HIT:
            hit_msg = *(Unk80132ED0 **) &arg;
            if (hit_msg->unk24_22 != 0) {
                break;
            }
            switch (actor->unk70_10) {
                case 0xB:
                case 0xC:
                case 0x10:
                case 0x16:
                case 0x17:
                case 0x1A:
                case 0x26:
                case 0x27:
                case 0x2A:
                    break;
                case 0x20:
                    func_80801AA0_chweldarboss(actor, 0x21);
                default:
                    func_800F79DC(hit_msg->unk18_5, 7, actor->unk0);
            }
            break;
        case EVENT_40_ACTOR_KILLED:
            hit_obj = *(Unk80132ED0 **) &arg;
            if (func_80803DD8_chweldarboss(actor) && _sueggmisc_entrypoint_0(hit_obj)) {
                event_sendToActorByMarker(hit_obj, EVENT_2C_REMOVE, 0);
            }
            break;
        case EVENT_90_EXPLODER_CREATED:
            source = actorList_getFromMarker(event_getPointer());
            switch (arg) {
                case 0x86E:
                    _chexploder_entrypoint_15(source, 2, 1.0f);
                    _chexploder_entrypoint_13(source, 1);
                    return 1;
                case 0x86F:
                    actor->unk64_16 = 0;
                    _chexploder_entrypoint_6(source, 1000.0f, 1200.0f);
                    return 1;
                case 0x870:
                    _chexploder_entrypoint_6(source, 3000.0f, 3000.0f);
                    _chexploder_entrypoint_8(source, 450.0f, 450.0f);
                    _chexploder_entrypoint_9(source, 1, 1);
                    _chexploder_entrypoint_9(source, 2, 1);
                    _chexploder_entrypoint_13(source, 0xB);
                    _chexploder_entrypoint_8(source, 320.0f, 320.0f);
            }
            break;

        case EVENT_8D_GET_EXPLOSION_CENTER:
            source_b = actorList_getFromMarker(event_getPointer());
            switch (arg) {
                case 0x86E:
                    angle = func_800F1DF4(actor->position, source_b->position);
                    ml_vec3f_copy(knock_pos, source_b->position);
                    ml_translateAngleDist(knock_pos, angle, -200.0f);
                    event_setVec3(knock_pos);
                    data->unk68[data->unk66] = 0;
                    data->unk66++;
                    break;

                case 0x870:
                    dir = D_808048EC_chweldarboss;
                    func_800F18FC(source_b->position, dir.f, offset);
                    ml_vec3f_copy(push_pos, source_b->position);
                    ml_translateAngleDist_3D(push_pos, -offset[0], offset[1], -500.0f);
                    push_pos[1] -= 200.0f;
                    event_setVec3(push_pos);
                    return 1;
                default:
                    return 0;
            }
            break;
        case EVENT_07_ACTIVATE:
            func_80801AA0_chweldarboss(actor, 0x30);
            return 1;
        case EVENT_95_ACTOR_SPAWNED:
            _subaddielink_entrypoint_3(&data->unk30);
            if (data->unk61) {
                func_800FDC28(1);
                data->unk61 = 0;
            }
            break;
        case EVENT_96_PLAYER_RESPAWN:
            if (!game_isReplayMinigame()) {
                return 0;
            }
            func_80802214_chweldarboss(actor, ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN, 0x4E);
            return 1;
        case EVENT_9F_PLAYER_DIED:
            func_800FDC28(0);
            func_8080373C_chweldarboss(actor);
            func_80801AA0_chweldarboss(actor, 0x32);
            func_80803D64_chweldarboss(actor);
            break;
        default:
            return 0;
    }
    return 1;
}

// Updates the linked torch light from two skeleton points.
void func_80801944_chweldarboss(Actor *actor, GraphicsBuffers *unk_0)
{
    WeldarMem *data;
    s32 i;
    f32 saved_pos[3];
    s32 unk_1;
    Actor *light;
    f32 rot[2];
    f32 *bone_b;

    data = actor_getAdditionalMem(actor, 0);
    unk_1 = func_800D731C(actor->unk0->unk14);
    if (unk_1)
        func_800DBE60(unk_1, 0, data->unk84);
    for (i = 0; i < 6; i++) {
        modelRender_setAppendageVisibility(i + 3, data->unk68[i]);
    }
    if (data->unk68[6]) {
        ml_vec3f_copy(saved_pos, actor->position);
        _subaddieDll_entrypoint_7(actor, 0xF);
    }
    actor_draw(actor, unk_0);
    if (data->unk68[6])
        ml_vec3f_copy(actor->position, saved_pos);
    if (actor->unk7C_12) {
        light = _subaddielink_entrypoint_4(&data->unk30);
        _subaddieskeleton_entrypoint_2(actor->unk0, 5, data->unk44);
        bone_b = data->unk50;
        _subaddieskeleton_entrypoint_2(actor->unk0, 6, bone_b);
        if (light != NULL) {
            ml_vec3f_copy(light->position, data->unk44);
            func_800F18FC(data->unk44, bone_b, rot);
            light->rotation[0] = 90.0f - rot[0];
            light->rotation[1] = rot[1];
        }
    }
}

// Switches Weldar to a new state and runs that state's setup.
void func_80801AA0_chweldarboss(Actor *actor, s32 state)
{
    WeldarMem *data;
    s32 update_camera;
    f32 pos[3];

    data = actor_getAdditionalMem(actor, 0);
    update_camera = 0;
    func_80102424(actor, state);
    func_80803460_chweldarboss(actor);
    switch (state) {
        case 2:
            func_80803CF0_chweldarboss(actor, 0x1D, 0x30);
            data->unk70 = 0;
            break;
        case 3:
            actor->unk64_16 = 1;
            data->unkB4 = 4.0f;
            func_800BF744(1, 1);
            func_800FDC28(1);
            func_80803CF0_chweldarboss(actor, 0, 0x30);
            event_sendToActorsOfType(PROP_341_GI_WELDAR_BOSS_DOOR, EVENT_07_ACTIVATE, 0);
            break;
        case 4:
            actor->unk7A_6 = 1;
            event_sendToActorsOfType(PROP_341_GI_WELDAR_BOSS_DOOR, EVENT_08_DEACTIVATE, 0);
            func_80803CF0_chweldarboss(actor, 0xB, 0x30);
            break;
        case 5:
            _chintrotext_entrypoint_1(ASSET_18B9_DIALOG_BOSS_NAMES, 6, 1, 0);
            break;
        case 8:
            update_camera = 1;
            if (!data->unk7A) {
                data->unk7A = 1;
                func_80802214_chweldarboss(actor, ASSET_1357_DIALOG_WELDAR_POWER_DIAL_UP, 0x44);
            }
            break;
        case 7:
        case 9:
        case 13:
        case 19:
        case 21:
        case 24:
        case 37:
        case 40:
            update_camera = 1;
            break;
        case 12:
        case 23:
        case 39:
            update_camera = 1;
            actor->unk58 = func_80803378_chweldarboss(actor);
            data->unkB2 = _subaddieaudioloop_entrypoint_3(data->unkB2);
            break;
        case 10:
            update_camera = 1;
            if (!data->unk7B) {
                data->unk7B = 1;
                func_80802214_chweldarboss(actor, ASSET_1358_DIALOG_WELDAR_CANT_SEE, 0x44);
            }
            break;
        case 14:
        case 25:
        case 41:
            func_80803CF0_chweldarboss(actor, 0x1B, 0x438);
            break;
        case 11:
        case 22:
        case 38:
            update_camera = 1;
            actor->unk58 = 8.0f;
            break;
        case 16:
        case 26:
        case 42:
            data->unkB2 = _subaddieaudioloop_entrypoint_3(data->unkB2);
            func_800F82D4(data->unk76, 2);
            func_800F8150(data->unk76, 0);
            func_800F4FC4();
            data->unk60 = 1;
            func_80803CF0_chweldarboss(actor, 0x19, 0x428);
            break;
        case 17:
        case 27:
        case 43:
            actor->unk58 = 1.4f;
            break;
        case 28:
            if (!data->unk7E) {
                data->unk7E = 1;
                func_80802214_chweldarboss(actor, ASSET_135B_DIALOG_WELDAR_USE_WEIGHT, 0x44);
            }
            func_80803CF0_chweldarboss(actor, 0x39, 0x10);
            data->unk74 = 0;
            break;
        case 35:
            data->unk74 = 0;
            break;
        case 32:
            if (!data->unk7F) {
                data->unk7F = 1;
                func_80802214_chweldarboss(actor, ASSET_135C_DIALOG_WELDAR_CHASE, 0x44);
            }
            break;
        case 18:
            update_camera = 1;
            if (!data->unk7D) {
                data->unk7D = 1;
                func_80802214_chweldarboss(actor, ASSET_135A_DIALOG_WELDAR_NUTS_AND_BOLTS, 0x44);
            }
            break;
        case 44:
            func_80802214_chweldarboss(actor, ASSET_135E_DIALOG_WELDAR_EMERGENCY_SWITCH, 6);
            func_80803CF0_chweldarboss(actor, 0x22, 0x30);
            break;
        case 45:
            data->unk68[6] = 1;
            func_800FDC28(0);
            func_8080373C_chweldarboss(actor);
            func_80802214_chweldarboss(actor, ASSET_135D_DIALOG_WELDAR_DEFEAT, 0xE);
            func_80803CF0_chweldarboss(actor, 0x22, 0x30);
            break;
        case 46:
            actor->unk58 = 1.0f;
            func_80803CF0_chweldarboss(actor, 0x12, 0x430);
            break;
        case 47:
            ml_vec3f_copy(pos, actor->position);
            pos[1] += 800.0f;
            _subaddieaudioquick_entrypoint_2(actor, pos, D_808048F8_chweldarboss);
            actor->unk58 = 0.9f;
            _chexploder_entrypoint_5(actor, 0x870, pos, actor->rotation[1], actor->scale,
                                     0x100);
            func_80803CF0_chweldarboss(actor, 0x29, 0x30);
            break;
        case 48:
            actor->unk58 = 4.0f;
            break;
        case 49:
            if (game_isReplayMinigame()) {
                func_80803D64_chweldarboss(actor);
                _gcfrontend_entrypoint_10();
            } else {
                func_80803CF0_chweldarboss(actor, 0x1D, 0x30);
                event_sendToActorsOfType(PROP_431_GI_WELDAR_BASEMENT_DOOR, EVENT_07_ACTIVATE, 0);
            }
    }
    if (update_camera) {
        func_8080340C_chweldarboss(actor);
    }
}

void func_80801F30_chweldarboss(Actor *actor, s32 dialog_id, s32 answer)
{
    WeldarMem *data;
    s32 iter;
    Actor *obj;

    data = actor_getAdditionalMem(actor, 0);

    switch (dialog_id) {
        case ASSET_1355_DIALOG_WELDAR_INTRO:;
        case ASSET_1356_DIALOG_WELDAR_INTRO_RETRY:
            flag_setValueTrue(FLAG_174_HAS_ENTERED_WELDAR_FIGHT);
            _gcfrontend_entrypoint_9(0x28);
            func_80803D64_chweldarboss(actor);
            func_80801AA0_chweldarboss(actor, 7);
            func_800FDC28(7);
            func_800BF744(1, 0);
            obj = _subaddiefind_entrypoint_2(PROP_3A7_GI_LIGHT, &iter);
            if (obj != NULL) {
                do {
                    if (obj->position[2] < -2600.0f) {
                        actor_mark_delete(obj);
                    }
                    obj = _subaddiefind_entrypoint_3(PROP_3A7_GI_LIGHT, &iter);
                } while (obj != NULL);
            }
            return;
        case ASSET_135D_DIALOG_WELDAR_DEFEAT:
            func_80801AA0_chweldarboss(actor, 0x2E);
            return;
        case ASSET_135E_DIALOG_WELDAR_EMERGENCY_SWITCH:
            func_808036C8_chweldarboss(actor);
            func_80802214_chweldarboss(actor, ASSET_135F_DIALOG_WELDAR_REPAIRED, 6);
            func_80803CF0_chweldarboss(actor, 0x1F, 0x30);
            return;
        case ASSET_135F_DIALOG_WELDAR_REPAIRED:
            func_80803D64_chweldarboss(actor);
            func_80801AA0_chweldarboss(actor, 8);
            data->unk63 = func_808033D8_chweldarboss(actor);
            return;
        case ASSET_1359_DIALOG_WELDAR_HIT:
            if (actor->unk70_10 == 0xF) {
                func_80803D64_chweldarboss(actor);
                func_80801AA0_chweldarboss(actor, 0x12);
                data->unk63 = 3;
            }
            break;
        case ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN:
            if (answer > 0) {
                _gcfrontend_entrypoint_11();
                return;
            }
            _gcfrontend_entrypoint_10();
    }
}

int func_80802100_chweldarboss(Actor *actor, s32 pod_id)
{
    WeldarMem *data;
    s32 result;

    data = actor_getAdditionalMem(actor, 0);
    result = 3;

    switch (pod_id) {
        case 0x1D:
            if (actor->unk70_10 == 2) {
                func_80801AA0_chweldarboss(actor, 3);
            } else {
                actor_mark_delete(_subaddielink_entrypoint_4(&data->unk30));
                actor_mark_delete(actor);
                func_80803D64_chweldarboss(actor);
                flag_setValueTrue(FLAG3_9C9_GI_WELDAR_JUST_DEFEATED);
                _glcutDll_entrypoint_6(0x10F, 0x45);
            }
            result = 4;
            break;
        case 0x12:
            func_80801AA0_chweldarboss(actor, 0x2F);
            result = 4;
            break;
        case 0x39:
            data->unk72 = 0;
            break;
        case 0x29:
            func_80803CF0_chweldarboss(actor, 0x32, 0x30);
            event_sendToActorsOfType(PROP_46A_GI_FUSE_BOX_SPARK, EVENT_0A_TRIGGER, 0);
            result = 4;
    }

    return result;
}

int func_80802214_chweldarboss(Actor *actor, s32 text_id, s32 unk_0)
{
    if (text_id == ASSET_1359_DIALOG_WELDAR_HIT) {
        if (gcdialog_getCurrentTextId() == ASSET_1358_DIALOG_WELDAR_CANT_SEE) {
            func_800C067C(ASSET_1358_DIALOG_WELDAR_CANT_SEE);
        }
    }

    return _subaddiedialog_entrypoint_11(actor->unk0, text_id, unk_0, actor->position, ZOOMBOX_SPRITE_B5_WELDAR);
}

void func_8080227C_chweldarboss(Actor *actor, s32 kind)
{
    WeldarMem *data;
    Actor *light;
    Actor *fireball;
    f32 player_pos[3];
    Actor *drop;

    data = actor_getAdditionalMem(actor, 0);

    switch (kind) {
        case 0:
            light = func_80108528(PROP_468_WELDAR_TORCH_LIGHT, actor->position, 0, &actor);
            _subaddielink_entrypoint_1(&data->unk30, light->unk0);
            light->unk3C = actor->unk0;
            break;
        case 1:
            fireball = func_80108528(PROP_124_WELDAR_BOSS_FIREBALL, data->unk44, 0, &actor);
            func_8010D09C(data->unk78, WELDARBOSS_DATA(fireball)->unk0, 0.8f);
            fireball->unk3C = actor->unk0;
            break;
        case 2:
            drop = func_80108528(rand_iBounded(0, 3) + 0x43E, data->unk44,
                                 (s32) actor->rotation[1], &actor);
            func_80100120(drop);
            character_getCoords(data->unk78, player_pos);
            player_pos[1] = 0.0f;
            event_setVec3(player_pos);
            event_sendToActor(drop, EVENT_8E_THROW_AT_TARGET, (s32) actor->unk0);
    }
}

void func_808023BC_chweldarboss(Actor *unused, s32 mode)
{
    Actor *light;

    light = _subaddielink_entrypoint_4(&((WeldarMem *) actor_getAdditionalMem(unused, 0))->unk30);

    if (light != NULL) {
        func_808041C4_chweldarboss(light, mode);
    }
}

void func_808023F8_chweldarboss(Actor *actor)
{
    f32 shadow_pos[3];
    f32 shadow_scale;

    if (actor->unk64_16) {
        ml_vec3f_copy(shadow_pos, actor->position);
        shadow_pos[1] = 0.0f;
        shadow_scale = actor->scale *
                       ml_map_f(actor->position[1], 0.0f, 3000.0f, 5.0f, 1.4f);
        _chbadshad_entrypoint_1(actor, shadow_pos, shadow_scale);
    }
}

void func_8080247C_chweldarboss(Actor *actor)
{
    WeldarMem *data;
    Actor *light;
    WeldarLightMem *light_data;
    s32 loop_active;
    data = actor_getAdditionalMem(actor, 0);
    light = _subaddielink_entrypoint_4(&data->unk30);
    light_data = actor_getAdditionalMem(light, 0);
    loop_active = 0;

    if (light) {
        switch (func_801022E4(actor)) {
            case 0x36F:
                if (!data->unk67 &&
                    (func_80102320(actor, 0.02f, 0.13f) || func_80102320(actor, 0.26f, 0.55f)))
                    loop_active = 1;
                func_808023BC_chweldarboss(actor, loop_active ? 2 : 4);
                break;
            case 0x373:
                if (func_80101E14(actor, 0.53f))
                    func_808023BC_chweldarboss(actor, 2);
                if (func_80101E14(actor, 0.75f))
                    func_808023BC_chweldarboss(actor, 4);
                loop_active = func_80102320(actor, 0.53f, 0.75f);
                break;
            case 0x372:
                if (func_80101E14(actor, 0.7f))
                    func_808023BC_chweldarboss(actor, 2);
                loop_active = func_80101F24(actor) > 0.7f;
                break;
            default:
                func_808023BC_chweldarboss(actor, 4);
        }
        if (light_data->unk8 > 0.0f)
            loop_active = 1;
        data->unkB0 = _subaddieaudioloop_entrypoint_7(data->unkB0, light->position, loop_active,
                                                      D_80804908_chweldarboss,
                                                      actor->unk70_0);
        if (data->unkB0)
            sfxsource_setPitch(data->unkB0, func_800F12D4(light_data->unk8, 0.0f, 1.0f, 1.2f, 0.8f));
    }
}

void func_808026BC_chweldarboss(Actor *actor)
{
    WeldarMem *data;
    f32 back_pos[3];
    Vec3f mouth_pos;
    s32 shake;
    f32 bone_pos[3];
    s32 idx;
    f32 spawn_pos[3];
    f32 angle;

    data = actor_getAdditionalMem(actor, 0);

    switch (func_801022E4(actor)) {
        case 0x371:
            _subaddieaudioquick_entrypoint_3(actor, data->unk44, D_80804980_chweldarboss,
                                             0.22f);
            _subaddieaudioquick_entrypoint_3(actor, data->unk44, D_80804970_chweldarboss,
                                             0.24f);
            if (func_80102320(actor, 0.2f, 0.4f) && !globalTimer_getTimeMasked(1)) {
                ml_vec3f_copy(mouth_pos.f, data->unk44);
                mouth_pos.pos.y = 0.0f;
                ml_vec3f_copy(back_pos, mouth_pos.f);
                ml_translateAngleDist(back_pos, actor->rotation[1], -100.0f);
                func_800BBCB8(mouth_pos.f, back_pos, actor->scale * 0.6f, 2, D_80804928_chweldarboss);
            }
            if (func_80102320(actor, 0.24f, 0.64f) && globalTimer_getTimeMasked(1)) {
                func_800BBCB8(actor->position, data->unk44, actor->scale, 3,
                              D_80804928_chweldarboss);
            }
            if (_subaddieaudioquick_entrypoint_3(actor, actor->position, D_80804990_chweldarboss,
                                                 0.34f)) {
                shake = func_800E1540(2);
                func_800E1378(shake);
                func_800E13F0(shake, 10.0f);
                func_800E1410(shake, -8.0f, 1.8f);
                func_800187B4(0, 1.0f, 0.4f, 0.8f);
            }
            break;
        case 0x372:
            func_80802ABC_chweldarboss(actor, 0.5f);
        case 0x374:
            break;
        case 0x375:
            func_80802ABC_chweldarboss(actor, 0.75f);
            break;
        case 0x3E7:
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80804918_chweldarboss,
                                             0.15f);
            break;
        case 0x373:
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80804918_chweldarboss,
                                             0.08f);
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_808049A4_chweldarboss, 0.5f);
            if (func_80101E14(actor, 0.6f)) {
                data->unk68[7]--;
                idx = data->unk66;
                if (_subaddieskeleton_entrypoint_2(actor->unk0, idx + 7, bone_pos)) {
                    angle = func_800F1DF4(actor->position, bone_pos);
                    ml_vec3f_copy(spawn_pos, bone_pos);
                    ml_translateAngleDist(spawn_pos, angle, -200.0f);
                    _chexploder_entrypoint_5(actor, 0x86E, bone_pos, angle, actor->scale, 2);
                }
            }
    }
}

void func_808029D8_chweldarboss(Actor *actor)
{
    WeldarMem *data;
    f32 pos[3];
    f32 dist;
    f32 scale;

    data = actor_getAdditionalMem(actor, 0);
    dist = rand_fBounded(300.0f, 1000.0f);
    scale = ml_map_f(dist, 300.0f, 1000.0f, 1.0f, 1.5f);
    ml_vec3f_getVecFromYaw(pos, actor->rotation[1], dist);
    ml_vec3f_add(pos, data->unk44);
    func_800BBCB8(pos, data->unk44, scale, 1, D_808049B4_chweldarboss);
    data->unkB2 = _subaddieaudioloop_entrypoint_7(data->unkB2, data->unk44, 1,
                                                    D_808049DC_chweldarboss,
                                                    actor->unk70_0);

}

void func_80802ABC_chweldarboss(Actor *actor, f32 phase)
{
    if (_subaddieaudioquick_entrypoint_3(actor, actor->position, D_808049EC_chweldarboss,
                                         phase)) {
        func_800E15CC(0, 10.0f, 0.8f);
        func_80018820(0, 0.8f, 0.3f);
    }

}

void func_80802B1C_chweldarboss(Actor *actor)
{
    s32 i;
    f32 pos[3];
    Emitter *batch;
    batch = func_800B53A4(8);
    for (i = 0; i != 8; i++) {
        ml_vec3f_getVecFromYaw(pos, (f32) i * 45.0f, rand_fBounded(120.0f, 160.0f));
        ml_vec3f_add(pos, actor->position);
        pos[1] += rand_fBounded(10.0f, 50.0f);
        func_800BABB8(batch, pos, actor->position, 1.0f, D_80804A10_chweldarboss);
    }
    _subaddieaudioquick_entrypoint_2(actor, actor->position, D_808049FC_chweldarboss);
    func_800E15CC(0, 30.0f, 0.9f);
    func_80018820(0, 1.8f, 0.75f);
}

f32 func_80802C9C_chweldarboss(Actor *actor, s32 table_id)
{
    f32 progress;
    progress = func_80101F24(actor);
    switch (table_id) {
        case 0:
            return func_800F3780(progress, D_80804A4C_chweldarboss, 3);
        case 1:
            return func_800F3780(progress, D_80804A64_chweldarboss, 3);
        case 2:
            return func_800F3780(progress, D_80804A7C_chweldarboss, 3);
    }
    return 0.0f;
}

void func_80802D2C_chweldarboss(Actor *actor, s32 next_state, s32 timeout_state)
{
    WeldarMem *data = actor_getAdditionalMem(actor, 0);
    s32 timer_done = timer_reachedZero(&actor->unk58);
    f32 dt = time_getDelta();
    f32 dir[3];
    f32 mouth_pos[3];
    s32 player;

    actor->unk54 = func_8010CD50(actor, data->unk78);
    func_80102B2C(actor, 120.0f * dt);
    func_808029D8_chweldarboss(actor);
    func_80802E80_chweldarboss(actor);
    if (actor->unk7C_12) {
        ml_vec3f_getVecFromYaw(dir, actor->rotation[1], 100.0f);
        ml_vec3f_copy(mouth_pos, data->unk44);
        ml_translateAngleDist(mouth_pos, actor->rotation[1], -300.0f);
        player = func_8010D490(mouth_pos, dir, 2300.0f, 600.0f, -1);
        if (player != -1)
            func_80803080_chweldarboss(actor, player);

        switch (func_80803184_chweldarboss(actor, player)) {
            case 1:
                func_80801AA0_chweldarboss(actor, next_state);
                break;
            case 2:
                return;
        }
    }
    if (timer_done)
        func_80801AA0_chweldarboss(actor, timeout_state);
}

void func_80802E80_chweldarboss(Actor *actor)
{
    f32 pos[3];

    func_80802F14_chweldarboss(actor, 1);
    ml_vec3f_copy(pos, actor->position);
    ml_translateAngleDist(pos, actor->rotation[1], 250.0f);
    _sudeflect_entrypoint_1(pos, 500.0f, -100.0f, 300.0f, 2);
    ml_translateAngleDist(pos, actor->rotation[1], 300.0f);
    _sudeflect_entrypoint_1(pos, 500.0f, -100.0f, 200.0f, 2);
}

void func_80802F14_chweldarboss(Actor *actor, s32 all_players)
{
    s32 i;
    s32 player_count;

    i = 0;
    player_count = 8;
    do {
        if (func_800F6438(i) &&
            (all_players || !func_800F682C(i) || func_800F6AA4(i))) {
            func_800F4EC8(i, actor->position, 600.0f, -100.0f, 300.0f);
        }

        i++;
    } while (i != player_count);
}

void func_80802FE4_chweldarboss(Actor *actor, s32 next_state)
{
    WeldarMem *data;
    s32 timer_done;
    f32 dt;

    data = actor_getAdditionalMem(actor, 0);
    timer_done = timer_reachedZero_dupe(&actor->unk58);
    dt = time_getDelta();
    actor->unk54 = func_8010CD50(actor, data->unk78);
    func_80102B2C(actor, 120.0f * dt);
    func_80802E80_chweldarboss(actor);
    if (timer_done) {
        func_80801AA0_chweldarboss(actor, next_state);
    }
}

void func_80803080_chweldarboss(Actor *actor, s32 player)
{
    WeldarMem *data;
    f32 behind_pos[3];
    f32 target[3];
    f32 player_pos[3];
    s32 pad;
    f32 strength;
    f32 angle;

    data = actor_getAdditionalMem(actor, 0);
    if (func_800F6478((player)) && !character_inClimbingState((player))) {
        character_getCoords((player), player_pos);
        ml_vec3f_copy(behind_pos, data->unk44);
        ml_translateAngleDist(behind_pos, actor->rotation[1], -600.0f);
        strength = ml_map_f(ml_vec3f_distance(player_pos, data->unk44), 100.0f, 3000.0f,
                                550.0f, 350.0f);
        func_800F5D9C((player), target);
        angle = func_800F1DF4(data->unk44, player_pos);
        ml_translateAngleDist(target, angle, -(time_getDelta() * strength));
        func_800F8418((*(s32 *) &player), target);
    }
}

s32 func_80803184_chweldarboss(Actor *actor, s32 player)
{
    WeldarMem *data;
    f32 mouth_pos[3];
    f32 player_pos[3];
    f32 radius;

    data = actor_getAdditionalMem(actor, 0);
    if (player == -1) {
        return 0;
    }
    if (!func_800F6478(player)) {
        return 0;
    }
    radius = func_800F5BF0(player, player_pos);
    ml_vec3f_copy(mouth_pos, data->unk44);
    ml_translateAngleDist(mouth_pos, actor->rotation[1], 100.0f);
    if (func_800F0008(player_pos, radius, mouth_pos, 175.0f)) {
        if (character_includedInTransformMask(player, 0x10000)) {
            func_800F7B9C(player, 0x86);
            data->unk78 = character_getActiveIndex();
            func_80803DD8_chweldarboss(actor);
            return 2;
        }

        _subaddieaudioquick_entrypoint_2(actor, data->unk44, D_80804A94_chweldarboss);
        func_80018820(0, 1.2f, 0.4f);
        data->unk76 = player;
        return 1;
    }
    return 0;
}

void func_808032A8_chweldarboss(Actor *actor)
{
    WeldarMem *data;
    f32 catch_pos[3];
    f32 spit_pos[3];

    data = actor_getAdditionalMem(actor, 0);
    if (data->unk60) {
        ml_vec3f_copy(catch_pos, data->unk44);
        catch_pos[1] -= 200.0f;
        func_800F8294(data->unk76, catch_pos);

        if (func_80101E14(actor, 0.7f)) {
            _subaddieaudioquick_entrypoint_2(actor, catch_pos, D_80804AA4_chweldarboss);
            ml_vec3f_copy(spit_pos, actor->position);
            ml_translateAngleDist(spit_pos, actor->rotation[1], 700.0f);
            func_800F7CF4(data->unk76, 0x92, spit_pos);
            func_800F8150(data->unk76, 1);
            data->unk60 = 0;
        }
    }
}

f32 func_80803378_chweldarboss(Actor *actor)
{
    WeldarMem *data = actor_getAdditionalMem(actor, 0);

    return ml_map_f((u32) data->unk68[7], 1.0f, 6.0f, 0.0f, 3.0f);
}

int func_808033D8_chweldarboss(Actor *actor)
{
    WeldarMem *data;
    data = actor_getAdditionalMem(actor, 0);
    return (!data->unk62) ? (5) : (8);
}

void func_8080340C_chweldarboss(Actor *this)
{
    WeldarMem *data;
    data = actor_getAdditionalMem(this, 0);
    if (data->unk64 == 0) {
        func_800F4AF4(data->unk78, 0x14);
        data->unk64 = 1;
    }
    func_808034A0_chweldarboss(this);
}

void func_80803460_chweldarboss(Actor *actor)
{
    WeldarMem *data;

    data = actor_getAdditionalMem(actor, 0);
    if (data->unk64 != 0) {
        func_800F4B20(data->unk78);
        data->unk64 = 0;
    }
}

void func_808034A0_chweldarboss(Actor *actor)
{
    WeldarMem *data;
    f32 pos[3];
    u32 pad;

    data = actor_getAdditionalMem(actor, 0);
    if (data->unk64) {
        ml_vec3f_copy(pos, actor->position);
        pos[1] += 700.0f;
        _plcamera_entrypoint_9(data->unk78, pos, 0.0f);
        func_80116088(func_80110014(character_getCamera(data->unk78)), pos);
    }
}

void func_80803528_chweldarboss(Actor *actor, f32 *player_pos)
{
    WeldarMem *data;
    data = actor_getAdditionalMem(actor, 0);
    if (!data->unk65 && actor->position[1] < 300.0f) {
        if (ml_vec3f_horizontal_distance_squared_zero_likely(player_pos, actor->position) < 40000.0f &&
            func_80803B48_chweldarboss(data->unk78)) {
            data->unk65 = 1;
            func_800F82D4(data->unk78, 2);
        }
    }
}

void func_808035D0_chweldarboss(Actor *actor)
{
    WeldarMem *data = actor_getAdditionalMem(actor, 0);
    s32 player;
    if (data->unk65) {
        player = data->unk78;
        func_800F82D4(player, 0);
        func_800F7B9C(player, 0x5A);
        data->unk65 = 0;
    }
}

void func_80803624_chweldarboss(Actor *actor)
{
    WeldarMem *data;

    data = actor_getAdditionalMem(actor, 0);
    data->unkB1 = _subaddieaudioloop_entrypoint_7(
        data->unkB1, actor->position, data->unk68[6], D_80804AB4_chweldarboss,
        actor->unk70_0);
}

void func_8080367C_chweldarboss(Actor *actor)
{
    u32 state;

    state = actor->unk70_10;
    if ((s32) state >= 7 && (s32) state < 0x2D) {
        func_800D2498(0xFD, ((WeldarMem *) actor_getAdditionalMem(actor, 0))->unk68[7], 0);
    }
}

void func_808036C8_chweldarboss(Actor *actor)
{
    WeldarMem *data;

    data = actor_getAdditionalMem(actor, 0);
    data->unk62 = 1;
    data->unkAC = 2;
    data->unkA8 = 10.0f;
    _mlwave_entrypoint_0(&data->unk88, 300.0f, 300.0f);
    _mlwave_entrypoint_7(&data->unk88, 0.25f);
    func_800BF744(3, 1);
}

void func_8080373C_chweldarboss(Actor *actor)
{
    WeldarMem *data;

    data = actor_getAdditionalMem(actor, 0);
    data->unkAC = 4;
    data->unkA8 = 2.0f;
}

void func_80803770_chweldarboss(Actor *actor)
{
    WeldarMem *data;
    s32 update_mesh;
    s32 fade_in_done;
    s32 fade_out_done;
    void **wave_ref;
    void **wave_ref2;
    void *wave;
    GlIdMake *mesh;
    data = actor_getAdditionalMem(actor, 0);
    update_mesh = 0;
    wave_ref2 = &wave;
    wave_ref = wave_ref2;
    switch (data->unkAC) {
        case 1:
            break;

        case 2:
            fade_in_done = timer_reachedZero_dupe(&data->unkA8);
            wave = &data->unk88;
            _mlwave_entrypoint_1(*wave_ref);
            data->unkAE = (s32) _mlwave_entrypoint_5(wave, 0.0f, 255.0f);

            if (fade_in_done && _mlwave_entrypoint_8(wave, 0.75f)) {
                data->unkAE = 0xFF;
                data->unkAC = 3;
            }

            update_mesh = 1;
            break;

        case 3:
            if (timer_reachedZero_dupe(&data->unkA4)) {
                // Matching: "| 0" is needed for the match.
                func_808038F8_chweldarboss(actor);
            }

            break;

        case 4:
            fade_out_done = timer_reachedZero_dupe(&data->unkA8);
            data->unkAE = (s32) ml_map_f(data->unkA8, .0f, 2.0f, 0.0f,
                                         255.0f);

            if (fade_out_done) {
                data->unkAC = 1;
                func_800BF744(3, 0);
            }

            update_mesh = 1;
    }

    if (update_mesh) {
        mesh = func_800BEA88(0);

        if (mesh) {
            _glid_entrypoint_0(mesh, 1, (GlIdRunFunc) _chweldarboss_entrypoint_2, actor->unk0);
        }
    }
}

s32 func_808038F8_chweldarboss(Actor *this)
{
    WeldarMem *local;
    f32 pos[3];
    s32 i;
    s32 count;
    s32 cell[2];
    f32 dx;
    f32 dz;
    f32 p2[3];

    local = actor_getAdditionalMem(this, 0);
    count = 0;
    for (i = 0; i < 8; i++) {
        if (!func_800F6438(i)) {
            continue;
        }

        if (!func_80803B48_chweldarboss(i)) {
            continue;
        }

        if (func_800F6AA4(i)) {
            continue;
        }

        character_getCoords(i, pos);
        cell[0] = (0.0f < pos[0]) ? (s32) (pos[0] / 800.0f) : (s32) (pos[0] / 800.0f + -1.0f);
        cell[1] = (0.0f < pos[2]) ? (s32) (pos[2] / 800.0f) : (s32) (pos[2] / 800.0f + -1.0f);
        dx = pos[0] - (f32) (cell[0] * 800);
        dz = pos[2] - (f32) (cell[1] * 800);

        if (dx < 50.0f || 750.0f < dx || dz < 50.0f || 750.0f < dz) {
            func_800F796C(i, 0xD);
            ml_vec3f_copy(p2, pos);
            p2[1] += 20.0f;
            _chelectricfence_entrypoint_1(this, p2);
            local->unkA4 = 2.0f;
            count++;
        }
    }
    return count;
}

s32 func_80803B48_chweldarboss(s32 player)
{
    if (!func_800F6478(player) || !character_isStable(player)) {
        return 0;
    }
    return character_getGroundHeight(player) < 50.0f;
}

void chweldarboss_entrypoint_2(s32 unk_0, Vtx *unk_1, Vtx *vtx, s32 count,
                               Unk80132ED0 *actor)
{
    u8 alpha;
    Vtx *end;

    alpha = ((WeldarMem *) actor_getAdditionalMem(actorList_getFromMarker(actor), 0))->unkAE;
    for (end = vtx + count; vtx < end; vtx++) {
        vtx->v.cn[3] = alpha;
    }
}

void func_80803C18_chweldarboss(Actor *actor)
{
    WeldarMem *light;
    Actor *boss;
    WeldarLightMem *boss_data;
    s32 base;
    light = actor_getAdditionalMem(actor, 0);
    boss = _subaddielink_entrypoint_4(&light->unk30);
    light->unk80 += time_getDelta() * 22.0f;
    if (boss) {
        boss_data = actor_getAdditionalMem(boss, 0);
        if (boss->unk70_10 == 1)
            light->unk84 = 5;
        else {
            base = (s32) ml_map_f(boss_data->unk8, 0.0f, 1.0f, 4.0f, 0.0f);
            light->unk84 = (s32) ml_remainder_f(light->unk80, 2.0f) + base;
        }
    }
}

void func_80803CF0_chweldarboss(Actor *actor, u32 pod_id, u32 flags)
{
    WeldarMem *data;

    data = actor_getAdditionalMem(actor, 0);
    if (data->unk72) {
        _capod_entrypoint_14();
        flags |= 0x2000;
    }
    _capod_entrypoint_13(actor->unk0, 0, pod_id, flags);
    data->unk72 = 1;
}

void func_80803D64_chweldarboss(Actor *actor)
{
    WeldarMem *data;

    data = actor_getAdditionalMem(actor, 0);
    if (data->unk72 != 0) {
        data->unk72 = 0;
        _capod_entrypoint_14();
    }
}

s32 func_80803D98_chweldarboss(Actor *unk_0)
{
    s32 found;
    s32 player;
    found = func_8010D290(0x10000);
    player = found;
    if (player == (-1)) {
        player = character_getActiveIndex();
    }
    return player;
}

s32 func_80803DD8_chweldarboss(Actor *boss)
{
    s32 handled;
    handled = 0;
    switch (boss->unk70_10) {
        case 0xB:
        case 0xC:
            func_80801AA0_chweldarboss(boss, 0xE);
            handled = 1;
            break;
        case 0x16:
        case 0x17:
            func_80801AA0_chweldarboss(boss, 0x19);
            handled = 1;
            break;
        case 0x26:
        case 0x27:
            func_80801AA0_chweldarboss(boss, 0x29);
            handled = 1;
    }
    return handled;
}

void func_80803E50_chweldarboss(Actor *light)
{
    WeldarLightMem *state;
    state = actor_getAdditionalMem(light, 0);
    state->unk8 = 0.0f;
    func_808041C4_chweldarboss(light, 1);
    _subaddielink_entrypoint_1(&state->unk0, light->unk3C);
    light->unk3C = NULL;
}

// Welding-torch light: fades in and out and changes radius with its state.
void func_80803EA4_chweldarboss(Actor *light)
{
    WeldarLightMem *state;
    s32 light_id;
    f32 light_pos[3];
    f32 inner_radius;
    f32 outer_radius;
    f32 dt;
    f32 dist;

    state = actor_getAdditionalMem(light, 0);
    light_id = state->unkC;
    dt = time_getDelta();
    switch (light->unk70_10) {
        case 1:
            light->unk64_16 = 0;
            break;
        case 2:
            light->unk64_16 = 1;
            state->unk8 = func_800F15F8(state->unk8, 1.0f, dt * 1.4f);
            if (state->unk8 == 1.0f)
                func_808041C4_chweldarboss(light, 3);
            break;
        case 3:
            light->unk64_16 = 1;
            break;
        case 4:
            light->unk64_16 = 1;
            state->unk8 = func_800F15F8(state->unk8, 0.0f, dt * 1.6f);
            if (state->unk8 == 0.0f)
                func_808041C4_chweldarboss(light, 1);
    }
    dist = func_800F12D4(state->unk8, 0.0f, 1.0f, 400.0f, 700.0f);
    ml_vec3f_copy(light_pos, light->position);
    ml_translateAngleDist_3D(light_pos, 90.0f - light->rotation[0], light->rotation[1], dist);
    inner_radius = func_800F12D4(state->unk8, 0.0f, 1.0f, 200.0f, 600.0f);
    outer_radius = func_800F12D4(state->unk8, 0.0f, 1.0f, 400.0f, 1000.0f);
    func_800C8FE0(light_id, light->unk64_16);
    func_800C8E54(light_id, inner_radius, outer_radius);
    light_setPosition(light_id, light_pos);
    light_setColors(light_id, globalTimer_getTimeMasked(1) ? D_80804AC8_chweldarboss : D_80804ABC_chweldarboss);
}

s32 func_808040F4_chweldarboss(Actor *light, s32 msg, s32 arg)
{
    s32 *arg_ptr;
    char result;
    if (msg == EVENT_95_ACTOR_SPAWNED) {
        arg_ptr = &arg;
        func_80804230_chweldarboss(light);
        return result = 1;
    }
    return 0;
}

void func_8080412C_chweldarboss(Actor *light, GraphicsBuffers *arg)
{
    WeldarLightMem *state;
    f32 scale_y;
    f32 scale_xz;
    state = actor_getAdditionalMem(light, 0);
    scale_y = func_800F12D4(state->unk8, 0.0f, 1.0f, 0.4f, 1.4f);
    scale_xz = func_800F12D4(state->unk8, 0.0f, 1.0f, 0.8f, 1.2f);
    func_800DF500(scale_xz, scale_y, scale_xz);
    actor_draw(light, arg);
}

void func_808041C4_chweldarboss(Actor *light, s32 new_state)
{
    switch (new_state) {
        case 2:
            if (light->unk70_10 == 3)
                return;
            break;
        case 4:
            if (light->unk70_10 == 1)
                return;
    }
    func_80102424(light, new_state);
}

void func_80804230_chweldarboss(Actor *light)
{
    WeldarLightMem *data;
    s32 light_id;
    WeldarLightMem *state;

    state = actor_getAdditionalMem(light, 0);
    data = state;
    _subaddielink_entrypoint_3(&state->unk0);
    light_id = light_createNew();
    data->unkC = light_id;
    func_800C8FE0(light_id, 0);
}
