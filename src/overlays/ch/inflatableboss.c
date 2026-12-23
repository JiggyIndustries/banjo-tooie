#include "common.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "core2/theme.h"
#include "core2/baddiemem.h"
#include "core2/actoranctrl.h"
#include "core2/actorlist.h"
#include "core2/anctrl.h"
#include "core2/rand.h"
#include "su/expression.h"
#include "ca/pod.h"
#include "ch/appearfx.h"
#include "ch/introtext.h"
#include "core2/anim/animcache.h"
#include "ba/model.h"
#include "core2/anim/anim_defrag.h"
#include "core2/model/modelbin.h"
#include "core2/particle/particle.h"
#include "core2/particle/particledraw.h"
#include "core2/sfx/source.h"
#include "core2/collectable.h"
#include "core2/huditem.h"
#include "core2/asset.h"
#include "core2/vec3farray.h"
#include "core2/model/modelRender.h"
#include "ba/playerapi.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/vtxcache.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actorrotation.h"
#include "core2/1EDC7B0.h"
#include "core2/actormodel.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actorlayer.h"
#include "core2/actormove.h"
#include "core2/actorplayer.h"
#include "gc/frontend.h"
#include "pl/camera.h"
#include "su/baddieDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/baddiemarker.h"
#include "su/baddieskeleton.h"
#include "ch/credits.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
} InflatablebossData;

#define INFLATABLEBOSS_DATA(a) ((InflatablebossData *) (a)->actorData)

struct anctrl_s;
extern s32 func_800B0D80(VolumeSet *, s32, f32 *, f32 *, f32, f32 *, AnimMtxList *, f32 *, f32 *);
typedef struct {
    /* 0x000 */ s16 unk0[4];
    /* 0x008 */ s16 unk8[4];
    /* 0x010 */ f32 unk10[3];
    /* 0x01C */ f32 unk1C[3];
    /* 0x028 */ f32 unk28[3];
    /* 0x034 */ f32 unk34[3];
    /* 0x040 */ f32 unk40;
    /* 0x044 */ f32 unk44;
    /* 0x048 */ f32 unk48[3][3];
    /* 0x06C */ s32 unk6C;
    /* 0x070 */ MarkerRecord unk70[20];
    /* 0x250 */ s32 unk250;
    /* 0x254 */ MarkerRecord unk254[20];
    /* 0x434 */ Emitter *unk434;
    /* 0x438 */ u8 unk438;
    /* 0x439 */ u8 pad439[3];
    /* 0x43C */ Emitter *unk43C[12];
    /* 0x46C */ u8 unk46C[12];
    /* 0x478 */ u8 unk478[15];
    /* 0x487 */ u8 unk487[12];
    /* 0x493 */ u8 unk493;
    /* 0x494 */ u8 unk494;
    /* 0x495 */ u8 unk495;
    /* 0x496 */ u8 unk496;
    /* 0x497 */ u8 unk497;
    /* 0x498 */ u8 unk498;
    /* 0x499 */ u8 unk499;
    /* 0x49A */ u8 unk49A;
    /* 0x49B */ u8 unk49B;
    /* 0x49C */ u8 unk49C;
    /* 0x49D */ u8 unk49D;
    /* 0x49E */ u8 pad49E[2];
} InflatablebossMem;
extern void func_800BBD18(Emitter *, f32 *, f32 *, f32, s16 *);
void func_80801904_chinflatableboss(Actor *actor, s32 patch, f32 *out_pos);
s32 func_80801C7C_chinflatableboss(Actor *actor);
s32 func_80801CB4_chinflatableboss(Actor *actor);
void func_80801EA0_chinflatableboss(Actor *actor);
Emitter *func_80801FC0_chinflatableboss(Actor *actor, f32 *start, f32 *end);
s32 func_80802590_chinflatableboss(Actor *actor, f32 *out_pos, s32 patch_id);
void func_8080267C_chinflatableboss(Actor *actor);
void func_80802A00_chinflatableboss(Actor *actor, s32 unk_0, s32 unk_1);
void func_80802A2C_chinflatableboss(Actor *actor, Unk80132ED0 *unk_0, s32 unk_1, s32 unk_2);
void func_80802A9C_chinflatableboss(Actor *boss);
void func_80802AD8_chinflatableboss(Actor *boss, s32 index, s32 value);
void func_808012EC_chinflatableboss(Actor *actor, f32 *pos, s32 radius);
void func_80801958_chinflatableboss(Actor *actor, s32 dialog_id, s32 choice);
void func_80801F4C_chinflatableboss(Actor *actor);
void func_80802058_chinflatableboss(Actor *actor);
void func_80802264_chinflatableboss(Actor *param_0, f32 param_1, f32 param_2, f32 *param_3,
                                    s16 param_4);
void func_8080183C_chinflatableboss(Actor *actor);
void func_80800F84_chinflatableboss(Actor *actor, s32 state);
void func_80802910_chinflatableboss(Actor *boss);
s32 func_8080272C_chinflatableboss(Actor *boss);
void func_808024BC_chinflatableboss(Actor *actor);
void func_80802450_chinflatableboss(Actor *actor);
Emitter *func_8080200C_chinflatableboss(Actor *actor, f32 *start, f32 *end);
void func_80801B04_chinflatableboss(Actor *actor);
void func_80801DE0_chinflatableboss(Actor *actor);
void func_80801D38_chinflatableboss(Actor *actor);
void func_80801AD8_chinflatableboss(Actor *actor, s32 dialog_id, s32 choice);
void func_80801418_chinflatableboss(Actor *actor, ModelBin *arg);
void func_80801164_chinflatableboss(Actor *actor, s32 section);
void func_808010BC_chinflatableboss(Actor *actor, s32 arg);

void func_808004A0_chinflatableboss(Actor *actor);
void func_80801554_chinflatableboss(Actor *actor, GraphicsBuffers *arg);
void func_80800408_chinflatableboss(Actor *actor);
void func_8080000C_chinflatableboss(Actor *actor);
s32 func_80800A98_chinflatableboss(Actor *actor, s32 msg, s32 arg);

f32 B_80803020_chinflatableboss[12][3];
s16 D_80802D80_chinflatableboss[6] = {0x190, 0x1F4, 0x258, 0x2BC, 0x320, 0x384};
s16 D_80802D8C_chinflatableboss[6] = {0x1, 0x1, 0x2, 0x2, 0x3, 0x3};
f32 D_80802D98_chinflatableboss[6] = {3.0f, 2.8f, 2.6f, 2.4f, 2.2f, 2.0f};
ActorAnimation D_80802DB0_chinflatableboss[20] = {
    {0.0f, 0, 0},
    {9.0f, ASSET_204_ANIM_MR_PATCH_INFLATE, 68},
    {9.0f, ASSET_204_ANIM_MR_PATCH_INFLATE, 2},
    {4.5f, ASSET_208_ANIM_MR_PATCH_TALK, 1},
    {7.5f, ASSET_205_ANIM_MR_PATCH_INFLATE_2, 2},
    {4.5f, ASSET_202_ANIM_MR_PATCH_IDLE, 1},
    {5.0f, ASSET_203_ANIM_MR_PATCH_MOVE, 1},
    {4.5f, ASSET_202_ANIM_MR_PATCH_IDLE, 1},
    {5.0f, ASSET_203_ANIM_MR_PATCH_MOVE, 1},
    {4.5f, ASSET_202_ANIM_MR_PATCH_IDLE, 1},
    {4.5f, ASSET_202_ANIM_MR_PATCH_IDLE, 1},
    {1.8f, ASSET_209_ANIM_MR_PATCH_ATTACK, 1},
    {2.0f, ASSET_206_ANIM_MR_PATCH_HIT, 2},
    {3.0f, ASSET_202_ANIM_MR_PATCH_IDLE, 2},
    {4.5f, ASSET_202_ANIM_MR_PATCH_IDLE, 1},
    {6.4f, ASSET_20A_ANIM_MR_PATCH_DIE, 2},
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {7.5f, ASSET_205_ANIM_MR_PATCH_INFLATE_2, 2},
    {4.5f, ASSET_202_ANIM_MR_PATCH_IDLE, 1},
};
ActorData D_80802E50_chinflatableboss = {MARKER_18E_MR_PATCH, PROP_13C_MR_PATCH, ASSET_794_MODEL_MR_PATCH, 1, D_80802DB0_chinflatableboss, func_808004A0_chinflatableboss,
    func_80105834, func_80801554_chinflatableboss, 0, 0, 0.0f, 0, 0, {{12288, 1066}},
    func_80800408_chinflatableboss, func_80108ED0, 0x4A0, 0, func_8080000C_chinflatableboss,
    actor_new, {{-32736, 1026}}, func_80800A98_chinflatableboss, NULL};
f32 D_80802E98_chinflatableboss[2] = {0.05f, 0.22f};
f32 D_80802EA0_chinflatableboss[5] = {0.35f, 0.43f, 0.55f, 0.64f, 0.74f};
f32 D_80802EB4_chinflatableboss[4] = {0.01f, 0.15f, 0.4f, 0.7f};
s16 D_80802EC4_chinflatableboss[6] = {19, SFX_4FF_UNKNOWN, 24, 29, 2, 0};
s16 D_80802ED0_chinflatableboss[6] = {19, SFX_4FE_UNKNOWN, 24, 29, 2, 0};
s16 D_80802EDC_chinflatableboss[6] = {19, SFX_4B1_TWINKLY_POP, 24, 2, 0, 0};
s16 D_80802EE8_chinflatableboss[16] = {19, SFX_4FD_DEFLATE_LOOP, 23, 28000, 32000, 500, 21, 0, 819, 163, 14, 256, 332, 384, 2, 0};
s16 D_80802F08_chinflatableboss[6] = {19, SFX_4FB_BURST, 24, 2, 0, 0};
s16 D_80802F14_chinflatableboss[12] = {ASSET_79A_MODEL_MR_PATCH_PART_4, ASSET_798_MODEL_MR_PATCH_PART_2, ASSET_799_MODEL_MR_PATCH_PART_3, ASSET_798_MODEL_MR_PATCH_PART_2, ASSET_797_MODEL_MR_PATCH_PART_1, ASSET_797_MODEL_MR_PATCH_PART_1, ASSET_799_MODEL_MR_PATCH_PART_3, ASSET_797_MODEL_MR_PATCH_PART_1, ASSET_797_MODEL_MR_PATCH_PART_1, ASSET_798_MODEL_MR_PATCH_PART_2, ASSET_799_MODEL_MR_PATCH_PART_3, ASSET_79A_MODEL_MR_PATCH_PART_4};
s16 D_80802F2C_chinflatableboss[30] = {
    275, 2064, 34, 192, 217, 115, 140, 21, 0, 153, 39, -500, -500, 500, 500, 45, 1700, 2200, 27,
    -1000, -1200, 5, 0, 22, 516, 43, 1024, 1280, 0, 0
};
Vec2f D_80802F68_chinflatableboss[5] = {{0.0f, 0.6f}, {0.25f, 1.0f}, {0.5f, 0.6f}, {0.75f, 1.0f}, {1.0f, 0.6f}};
s16 D_80802F90_chinflatableboss[26] = {
    275, 2588, 29, ASSET_9DD_SPRITE_SMOKE_1, 22, 512, 45, 1500, 1800, 34, 640, 768, 1792, 2176, 21, 0, 153, 42, 0, 0,
    204, 230, 40, 1280, 0, 0
};
s16 D_80802FC4_chinflatableboss[26] = {
    275, 5148, 29, ASSET_9DD_SPRITE_SMOKE_1, 22, 512, 45, 1200, 1500, 34, 384, 512, 1024, 1280, 21, 0, 153, 42, 0, 0,
    102, 128, 40, 1310, 0, 0
};
s16 D_80802FF8_chinflatableboss[8] = {19, SFX_4DC_SIZZLING_NOISE, 24, 13, 281, 307, 2, 0};
s16 D_80803008_chinflatableboss[12] = {15, 19, SFX_4FA_INFLATE, 24, 2, 17, 0, 0, 0, 0, 0, 0};

void func_808029AC_chinflatableboss(Actor *boss);

ActorData* chinflatableboss_entrypoint_0(void)
{
    return &D_80802E50_chinflatableboss;
}
void func_8080000C_chinflatableboss(Actor *actor)
{
    InflatablebossMem *boss;
    s32 i;
    MarkerRecord markers[3];
    s32 j;
    s32 k;
    s32 marker_count;
    f32 *pos;
    s32 player;

    boss = actor_getAdditionalMem(actor, 0);
    flag_setValueFalse(WW_INSIDE_BIG_TOP_SPECIFIC_FLAG_1_FIGHT_STARTED);
    flag_setValueFalse(WW_INSIDE_BIG_TOP_SPECIFIC_FLAG_2_FIRST_SPOTLIGHT_ON);
    flag_setValueFalse(WW_INSIDE_BIG_TOP_SPECIFIC_FLAG_4_ALL_SPOTLIGHTS_ON);
    flag_setValueFalse(WW_INSIDE_BIG_TOP_SPECIFIC_FLAG_3_MR_PATCH_DEFEATED);
    flag_setValueFalse(WW_INSIDE_BIG_TOP_SPECIFIC_FLAG_5_WEAK_EGGS_TEXT_DONE);
    if (flag_getValue(FLAG_09C_WW_MR_PATCH_DEFEATED) && !_glcutDll_entrypoint_20()) {
        flag_setValueTrue(WW_INSIDE_BIG_TOP_SPECIFIC_FLAG_3_MR_PATCH_DEFEATED);
        _chintrotext_entrypoint_2(1);
        actor_mark_delete(actor);
        return;
    }
    func_80102FDC(actor, 1.4f);
    boss->unk494 = 1;
    boss->unk495 = D_80802D8C_chinflatableboss[0];
    INFLATABLEBOSS_DATA(actor)->unk10 = 0.35f;
    func_80109FE8(actor, 0);
    pos = actor->position;
    ml_vec3f_copy(boss->unk1C, pos);
    ml_vec3f_copy(boss->unk28, pos);
    ml_vec3f_copy(boss->unk34, pos);
    for (i = 0; i != 12; i++) {
        func_80802AD8_chinflatableboss(actor, i, 1);
    }
    _subaddieDll_entrypoint_10(PROP_154_POINT_A_UNKNOWN, boss->unk0);
    _subaddieDll_entrypoint_10(PROP_320_POINT_B_UNKNOWN, boss->unk8);
    func_8080183C_chinflatableboss(actor);
    func_8010A85C(actor, 2);
    _suexpression_entrypoint_7(actor, 1, 0x3A);
    boss->unk6C =
        _subaddiemarker_entrypoint_1(actor, PROP_437_MR_PATCH_SPAWN_POINT, 0x32, boss->unk70, 0x14);
    boss->unk250 =
        _subaddiemarker_entrypoint_1(actor, PROP_437_MR_PATCH_SPAWN_POINT, 0x35, boss->unk254, 0x14);
    marker_count = _subaddiemarker_entrypoint_0(actor, PROP_3DA_BOSS_PLAYER_START, markers, 0x14);
    for (j = 0; j < marker_count; j++) {
        for (k = 0; k < marker_count; k++) {
            if (markers[k].type - 0x32 == j) {
                break;
            }
        }
        ml_vec3f_copy(boss->unk48[j], markers[k].position);
    }
    if (flag_getValue(FLAG_17F_HAS_ENTERED_MR_PATCH_FIGHT)) {
        boss->unk498 = 5;
    } else {
        boss->unk498 = 1;
    }
    if (!character_includedInTransformMask(character_getActiveIndex(), 1)) {
        boss->unk498 = 0;
    }
    if (_glcutDll_entrypoint_20()) {
        func_8010A85C(actor, 1);
        func_80800F84_chinflatableboss(actor, _chcredits_entrypoint_1() == 0x36 ? 0x12 : 0x13);
        return;
    }
    if (boss->unk498 == 5) {
        player = character_getActiveIndex();
        boss->unk49C = 1;
        boss->unk496 = 1;
        func_800F608C(player, 1);
        func_800F8294(player, boss->unk48[1]);
        func_800F8300(player, 2, pos);
        func_800F497C(player);
        _plcamera_entrypoint_8(player);
        flag_setValueTrue(WW_INSIDE_BIG_TOP_SPECIFIC_FLAG_2_FIRST_SPOTLIGHT_ON);
        func_80802A00_chinflatableboss(actor, 0x22, 0x20);
        _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1087_DIALOG_MR_PATCH_RETRY, 0x107, pos, ZOOMBOX_SPRITE_3A_MR_PATCH);
        func_80800F84_chinflatableboss(actor, 3);
        func_8010A85C(actor, 1);
        return;
    }
    if (game_isReplayMinigame()) {
        actor->unk64_16 = 1;
        boss->unk498 = 2;
        func_800F497C(character_getActiveIndex());
        func_800F49D4(character_getActiveIndex(), actor_sendGotoDone, actor->unk0);
        func_800F4A58(character_getActiveIndex(), boss->unk48[0], 300.0f);
        func_80802A00_chinflatableboss(actor, 0x2F, 0x20);
        return;
    }
    actor->unk64_16 = 0;
    _chintrotext_entrypoint_2(1);
}

void func_80800408_chinflatableboss(Actor *actor)
{
    InflatablebossMem *boss;
    s32 i;

    boss = actor_getAdditionalMem(actor, 0);
    _suexpression_entrypoint_8(actor, 1);
    for (i = 0; i < 12; i++) {
        if (boss->unk43C[i] != NULL) {
            boss->unk43C[i] = func_800BA2C4(boss->unk43C[i]);
        }
    }
    if (boss->unk434 != NULL) {
        boss->unk434 = func_800BA2C4(boss->unk434);
    }
}

void func_808004A0_chinflatableboss(Actor *actor)
{
    InflatablebossMem *boss;
    f32 *dialog_pos;
    s32 pad2;
    f32 bone_pos[3];

    boss = actor_getAdditionalMem(actor, 0);
    func_80802058_chinflatableboss(actor);
    _suexpression_entrypoint_10(actor_getAdditionalMem(actor, 1), actor->unk0, 0);
    func_8080272C_chinflatableboss(actor);
    func_808029AC_chinflatableboss(actor);

    switch (actor->unk70_10) {
        case 2:
            func_80802264_chinflatableboss(actor, 0.3f, 0.3f, D_80802E98_chinflatableboss, 2);
            func_80802264_chinflatableboss(actor, 0.3f, 0.5f, D_80802EA0_chinflatableboss, 5);
            if (func_80101DDC(actor) != 0) {
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1082_DIALOG_MR_PATCH_MEET, 0x106, actor->position, ZOOMBOX_SPRITE_3A_MR_PATCH);
                func_80800F84_chinflatableboss(actor, 3);
                func_8008B1C8(func_80104248(actor), 0.8f);
            }
            break;
        case 4:
            func_80802264_chinflatableboss(actor, 0.5f, 0.8f, D_80802EB4_chinflatableboss, 4);
            if (func_80101E14(actor, 0.5f) != 0) {
                flag_setValueTrue(WW_INSIDE_BIG_TOP_SPECIFIC_FLAG_4_ALL_SPOTLIGHTS_ON);
            }
            if (func_80101DDC(actor) != 0) {
                dialog_pos = actor->position;
                if (boss->unk49C != 0) {
                    func_80802910_chinflatableboss(actor);
                } else {
                    _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1083_DIALOG_MR_PATCH_FIGHT_START, 0x106, dialog_pos, ZOOMBOX_SPRITE_3A_MR_PATCH);
                    func_80800F84_chinflatableboss(actor, 5);
                    func_8008B1C8(func_80104248(actor), 0.8f);
                }
            }
            break;
        case 9:
            actor->unk54 = func_8010CD28(actor);
            func_80102BF8(actor, 0.1f, 3.0f, 90.0f);
            if (timer_reachedZero(&actor->unk58) != 0) {
                func_8080183C_chinflatableboss(actor);
                func_808024BC_chinflatableboss(actor);
                actor->unk54 = func_80102D78(actor, INFLATABLEBOSS_DATA(actor)->unk0);
            }
            break;
        case 10:
            actor->unk54 = func_8010CD28(actor);
            func_80102BF8(actor, 0.1f, 3.0f, 90.0f);
            if (func_80102CF4(actor, 8.0f) != 0) {
                func_80800F84_chinflatableboss(actor, 0xB);
            }
            break;
        case 6:
            if (!actor->unk74_30) {
                func_80801B04_chinflatableboss(actor);
            }
            break;
        case 7:
            if (timer_reachedZero(&actor->unk58) != 0) {
                func_808024BC_chinflatableboss(actor);
            }
            break;
        case 8:
            if (!actor->unk74_30) {
                func_80801B04_chinflatableboss(actor);
            }
            break;
        case 11:
            actor->unk54 = func_8010CD28(actor);
            func_80102BF8(actor, 0.1f, 3.0f, 90.0f);
            if (func_80101E14(actor, 0.3f) != 0) {
                func_800C4B64(
                    ml_map_f(actor->scale, 1.4f, 0.19913846f, 0.9f, 1.2f));
                _subaddieaudioquick_entrypoint_2(actor, boss->unk1C,
                                                 D_80802EC4_chinflatableboss);
            } else if (func_80101E14(actor, 0.45f) != 0) {
                actor_queueSpawnCall(actor, 1);
                actor->unk58 = 1.0f;
                boss->unk495 = boss->unk495 - 1;
            } else if (func_80101E14(actor, 0.999f) != 0 && boss->unk495 == 0) {
                func_8080183C_chinflatableboss(actor);
                func_808024BC_chinflatableboss(actor);
                actor->unk54 = func_80102D78(actor, INFLATABLEBOSS_DATA(actor)->unk0);
            }
            break;
        case 12:
            if (func_80101E14(actor, 0.25f) != 0) {
                func_800C4B64(
                    ml_map_f(actor->scale, 1.4f, 0.19913846f, 1.0f, 1.4f) * 0.8f);
                _subaddieaudioquick_entrypoint_2(actor, boss->unk1C,
                                                 D_80802ED0_chinflatableboss);
            }
            if (func_80101DDC(actor) != 0) {
                func_80800F84_chinflatableboss(actor, 0xD);
            }
            break;
        case 13:
            func_80802450_chinflatableboss(actor);
            if (func_80101DDC(actor) != 0) {
                if (func_80801CB4_chinflatableboss(actor) == 0) {
                    func_80800F84_chinflatableboss(actor, 0xE);
                } else {
                    func_808024BC_chinflatableboss(actor);
                }
            }
            break;
        case 15:
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80802EDC_chinflatableboss,
                                             0.03f);
            if (func_80101E14(actor, 0.06f) != 0) {
                _subaddieskeleton_entrypoint_3(actor->unk0, 7, bone_pos);
                boss->unk434 =
                    func_8080200C_chinflatableboss(actor, bone_pos, boss->unk28);
            }
            if (func_80101E14(actor, 0.43f) != 0) {
                sfx_playCommandList(boss->unk34, D_80802EE8_chinflatableboss);
            }
            if (func_80101DDC(actor) != 0) {
                func_800FDC28(0);
                flag_setValueTrue(WW_INSIDE_BIG_TOP_SPECIFIC_FLAG_3_MR_PATCH_DEFEATED);
                if (game_isReplayMinigame() != 0) {
                    func_80800F84_chinflatableboss(actor, 0x10);
                    func_80802A9C_chinflatableboss(actor);
                    _gcfrontend_entrypoint_10();
                } else {
                    flag_setValueTrue(FLAG_09C_WW_MR_PATCH_DEFEATED);
                    actor_queueSpawnCall(actor, 3);
                    func_80800F84_chinflatableboss(actor, 0x10);
                }
            }
            break;
        case 18:
            func_80802264_chinflatableboss(actor, 0.5f, 0.8f, D_80802EB4_chinflatableboss, 4);
            if (func_80101DDC(actor) != 0) {
                func_80800F84_chinflatableboss(actor, 0x13);
            }
    }

    func_8080267C_chinflatableboss(actor);
}

s32 func_80800A98_chinflatableboss(Actor *actor, s32 msg, s32 arg)
{
    InflatablebossMem *boss;
    s32 player;
    s32 i;
    s32 count;

    boss = actor_getAdditionalMem(actor, 0);

    switch (msg) {
        case EVENT_0B_CAMERA_PATH_ENDED:
            switch (arg) {
                case 0x14:
                    func_80800F84_chinflatableboss(actor, 0x11);
                    func_80802A00_chinflatableboss(actor, 0x31, 0x10);
                    event_sendToActorsOfType(PROP_46E_MR_PATCH_DOOR, EVENT_07_ACTIVATE, 0);
                    return 4;
                case 0x31:
                    boss->unk49D = 0;
                    actor_mark_delete(actor);
                default:
                ret3:
                    return 3;
                case 3:
                    if (boss->unk49C) {
                        goto ret3;
                    }
                    func_80802A00_chinflatableboss(actor, 0xC, 0x20);
                    return 4;
                case 0xA:
                    boss->unk49D = 0;
                    // Matching: empty block steers IDO.
                    if (actor) {
                    }
                    return 3;
                case 0xC:
                case 0x19:
                case 0x22:
                    boss->unk49A = 1;
                    // Matching: empty block steers IDO.
                    if (1) {
                    }
                    return 3;
                case 8:
                    actor_queueSpawnCall(actor, 2);
                    func_80802A00_chinflatableboss(actor, 0xA, 0x10);
                    return 4;
            }
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80801958_chinflatableboss(actor, ((s16 *) &arg)[0], ((s16 *) &arg)[1]);
            break;
        case EVENT_2F_ACTOR_DIALOG_EVENT:
            func_80801AD8_chinflatableboss(actor, ((s16 *) &arg)[0], ((s16 *) &arg)[1]);
            break;
        case EVENT_3D_SPAWN_QUEUE_CALL:
            switch (arg) {
                case 0:
                    func_80801DE0_chinflatableboss(actor);
                    return 1;
                case 1:
                    func_80801D38_chinflatableboss(actor);
                    return 1;
                case 2:
                    func_80801EA0_chinflatableboss(actor);
                    return 1;
                case 3:
                    func_80801F4C_chinflatableboss(actor);
            }
            break;
        case EVENT_32_PLAYER_GOTO_DONE:
            if (boss->unk498 == 2) {
                boss->unk498 = 3;
                boss->unk49A = 0;
                func_800F497C(character_getActiveIndex());
                func_800F49D4(character_getActiveIndex(), actor_sendGotoDone, actor->unk0);
                func_800F4A58(character_getActiveIndex(), boss->unk48[1], 300.0f);
                func_80802A00_chinflatableboss(actor, 0x19, 0x20);
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_10CC_DIALOG_BANJO_WW_BIG_TOP_SEAT, 0x44, actor->position, ZOOMBOX_SPRITE_3A_MR_PATCH);
                event_sendToActorsOfType(PROP_46E_MR_PATCH_DOOR, EVENT_08_DEACTIVATE, 0);
                return 1;
            }
            boss->unk499 = 1;
            func_800F8300(character_getActiveIndex(), 2, actor->position);
            break;
        case EVENT_3F_ACTOR_HIT:
            func_808010BC_chinflatableboss(actor, *(s32 *) &arg);
            break;
        case EVENT_40_ACTOR_KILLED:
            func_80801164_chinflatableboss(actor, *(s32 *) &arg);
            break;
        case EVENT_06_GET_POSITION:
            event_setVec3(boss->unk1C);
            break;
        case EVENT_0A_TRIGGER:
            player = character_getActiveIndex();
            actor->unk64_16 = 1;
            boss->unk498 = 2;
            func_800F497C(player);
            func_800F49A8(player, 1);
            func_800F49D4(player, actor_sendGotoDone, actor->unk0);
            func_800F4A58(player, boss->unk48[0], 300.0f);
            func_80802A00_chinflatableboss(actor, 0x2F, 0x20);
            break;
        case EVENT_95_ACTOR_SPAWNED:
            if (boss->unk496) {
                boss->unk496 = 0;
                func_800FDC28(1);
            }
            break;
        case EVENT_96_PLAYER_RESPAWN:
            if (!game_isReplayMinigame()) {
                return 0;
            }
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN, 0x146, actor->position, ZOOMBOX_SPRITE_3A_MR_PATCH);
            break;
        case EVENT_9F_PLAYER_DIED:
            func_800FDC28(0);
            func_80800F84_chinflatableboss(actor, 5);
            break;
        case EVENT_1F_ACTOR_PRE_DRAW:
            func_80801418_chinflatableboss(actor, *(ModelBin **) &arg);
            break;
        case EVENT_A2_GET_TARGET_POINTS:
            count = 0;
            if (!actor->unk7C_12) {
                return 0;
            }
            for (i = 0; i != 12; i++) {
                if (boss->unk487[i] == 1) {
                    func_80802590_chinflatableboss(actor, B_80803020_chinflatableboss[count],
                                                   i + 3);
                    count++;
                }
            }
            event_setPointer(B_80803020_chinflatableboss);
            return count;
        default:
            return 0;
    }

    return 1;
}

void func_80800F84_chinflatableboss(Actor *actor, s32 state)
{
    InflatablebossMem *boss;

    boss = actor_getAdditionalMem(actor, 0);
    func_80102424(actor, state);

    switch (state) {
        case 11:
            func_8008B1C8(func_80104248(actor), 0.8f);
            boss->unk495 = D_80802D8C_chinflatableboss[func_80801C7C_chinflatableboss(actor)];
            break;
        case 13:
            func_8008B1C8(func_80104248(actor), 0.8f);
            boss->unk44 = actor->scale;
            break;
        case 14:
            func_80802A00_chinflatableboss(actor, 0x2B, 0x30);
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1084_DIALOG_MR_PATCH_DEFEAT, 0x10C, actor->position, ZOOMBOX_SPRITE_3A_MR_PATCH);
            actor_disableCollision(actor);
            func_8008B1C8(func_80104248(actor), 0.8f);
            break;
        case 16:
            actor->unk64_16 = 0;
    }
}

void func_808010BC_chinflatableboss(Actor *actor, s32 arg)
{
    InflatablebossMem *boss;
    s32 patch;
    u32 sec;
    boss = actor_getAdditionalMem(actor, 0);

    if (!flag_getValue(WW_INSIDE_BIG_TOP_SPECIFIC_FLAG_5_WEAK_EGGS_TEXT_DONE)) {
        sec = actor->unk0->unk18_17;
        patch = sec;
        if (patch >= 3 && patch < 15) {
            patch -= 3;
            if (boss->unk487[patch] != 2) {
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1086_DIALOG_MR_PATCH_HIT_BY_WEAK_EGG, 0x10E, actor->position,
                                              ZOOMBOX_SPRITE_3A_MR_PATCH);
                flag_setValueTrue(WW_INSIDE_BIG_TOP_SPECIFIC_FLAG_5_WEAK_EGGS_TEXT_DONE);
                actor->unk74_30 = 1;
            }
        }
    }
}

void func_80801164_chinflatableboss(Actor *actor, s32 section)
{
    InflatablebossMem *boss;
    s32 patch;
    f32 hit_pos[3];
    f32 anchor_pos[3];
    s32 radius;
    s32 unk_1;

    boss = actor_getAdditionalMem(actor, 0);
    section = actor->unk0->unk18_17;

    if (section >= 3) {
        patch = section - 3;
        if (section < 15 && boss->unk487[patch] != 2) {
            radius = func_80802590_chinflatableboss(actor, hit_pos, section);
            _subaddieaudioquick_entrypoint_2(actor, hit_pos, D_80802F08_chinflatableboss);
            func_808012EC_chinflatableboss(actor, hit_pos, radius);
            func_80801904_chinflatableboss(actor, patch, anchor_pos);
            boss->unk43C[patch] =
                func_80801FC0_chinflatableboss(actor, hit_pos, anchor_pos);
            func_80802AD8_chinflatableboss(actor, patch, 2);
            func_80800F84_chinflatableboss(actor, 12);
            func_8008B1C8(func_80104248(actor), 0.8f);
            boss->unk493 = 1;
            unk_1 = func_80801CB4_chinflatableboss(actor);
            if (unk_1 != 0) {
                if (unk_1 == 11) {
                    flag_setValueTrue(WW_INSIDE_BIG_TOP_SPECIFIC_FLAG_5_WEAK_EGGS_TEXT_DONE);
                    _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1085_DIALOG_MR_PATCH_FIRST_PATCH_HIT, 0x10E, actor->position,
                                                  ZOOMBOX_SPRITE_3A_MR_PATCH);
                    func_80802A00_chinflatableboss(actor, 0x2D, 0x20);
                    actor->unk74_30 = 1;
                }
            } else {
                flag_setValueTrue(WW_INSIDE_BIG_TOP_SPECIFIC_FLAG_0_ALL_PATCHES_BURST);
                func_80802A00_chinflatableboss(actor, 0x29, 0x30);
            }
        }
    }
}

void func_808012EC_chinflatableboss(Actor *actor, f32 *pos, s32 radius)
{
    f32 vec[2][3];
    Emitter *particle;

    func_80801904_chinflatableboss(actor,
                                   actor->unk0->unk18_17 - 3,
                                   vec[0]);
    ml_getdiff_vec3f(vec[1], pos, vec[0]);
    ml_vec3f_set_length(vec[1], radius * 0.5f);
    ml_vec3f_add(vec[1], pos);
    particle = func_800BABB8(0, pos, vec[1], actor->scale, D_80802F2C_chinflatableboss);
    func_800BA714(particle, (s16) (s32) (radius * 0.4f), (s16) (s32) (radius * 0.6f));
    func_800BA670(
        particle, D_80802F14_chinflatableboss[actor->unk0->unk18_17 - 3]);
    func_800BA22C(particle, 8);
}

void func_80801418_chinflatableboss(Actor *actor, ModelBin *arg)
{
    InflatablebossMem *boss;
    s32 i;

    boss = actor_getAdditionalMem(actor, 0);
    func_80103D48(actor);
    _suexpression_entrypoint_19(actor_getAdditionalMem(actor, 1), actor);
    if (!actor->unk64_20)
        func_8080267C_chinflatableboss(actor);
    func_800DF72C(func_801040A8(actor));
    modelRender_setDepthMode(1);
    modelRender_setRefPoints(func_80104130());
    modelRender_setVertexList(actor_getCurrentVertexList(actor, arg));
    func_800DF660(2, actor->unk7A_6, NULL, _subaddiefade_entrypoint_0(actor));
    func_800DF720(func_80100AC4(actor->unk60));
    func_80101934(actor);
    func_80103D70(actor);
    for (i = 0; i < 0xF; i++) {
        modelRender_setAppendageVisibility(i + 3, boss->unk478[i]);
    }
    actor->unk7C_12 = 1;
    actor->unk64_20 = 0;
}

void func_80801554_chinflatableboss(Actor *actor, GraphicsBuffers *arg)
{
    InflatablebossMem *boss;
    s32 i = 0;
    ModelBin *unk_0;
    UNKfunc_800DBEB0_ARG0 *unk_1;
    f32 particle_vel[3];
    f32 bone_pos[3];
    DbSkeleton *unk_2;
    ModelBin *unk_3;

    boss = actor_getAdditionalMem(actor, 0);
    unk_0 = actor_drawWithPreDraw(actor, actor_sendPreDrawEvent);
    if (actor->unk7C_12) {
        unk_1 = func_80104130();
        func_800DBEFC(unk_1, 4, boss->unk1C);
        func_800DBEFC(unk_1, 5, boss->unk28);
        func_800DBEFC(unk_1, 6, boss->unk34);
    }
    if (unk_0 && (s32) actor->unk70_10 < 16) {
        unk_2 = modelbin_getSkeleton(unk_0);
        unk_3 = asset_load(ASSET_637_MODEL_SHADOW_1);
        ml_vec3f_clear(particle_vel);

        if (func_800AE630(func_801040A8(actor), unk_2, 12, bone_pos)) {
            ml_vec3f_apply_scale(bone_pos, INFLATABLEBOSS_DATA(actor)->unk10);
            func_800EF5A0(bone_pos, actor->rotation, bone_pos[0], bone_pos[1], bone_pos[2]);
            ml_vec3f_add(bone_pos, actor->position);
            bone_pos[1] = actor->position[1];
            modelRender_setAlpha(_subaddiefade_entrypoint_0(actor));
            modelRender_setDepthMode(3);
            func_800DE448(bone_pos, particle_vel, INFLATABLEBOSS_DATA(actor)->unk10 * 9.0f, 0,
                          unk_3);
        }

        if (func_800AE630(func_801040A8(actor), unk_2, 26, bone_pos)) {
            ml_vec3f_apply_scale(bone_pos, INFLATABLEBOSS_DATA(actor)->unk10);
            func_800EF5A0(bone_pos, actor->rotation, bone_pos[0], bone_pos[1], bone_pos[2]);
            ml_vec3f_add(bone_pos, actor->position);
            bone_pos[1] = actor->position[1];
            modelRender_setAlpha(_subaddiefade_entrypoint_0(actor));
            modelRender_setDepthMode(3);
            func_800DE448(bone_pos, particle_vel, INFLATABLEBOSS_DATA(actor)->unk10 * 9.0f, 0,
                          unk_3);
        }

        modelRender_setAlpha(_subaddiefade_entrypoint_0(actor));
        modelRender_setDepthMode(3);
        func_800DE448(actor->position, particle_vel, INFLATABLEBOSS_DATA(actor)->unk10 * 1.4f * 9.0f, 0,
                      unk_3);
    }
    for (i = 0; i < 12; i++) {
        if (boss->unk43C[i]) {
            func_800BC358(boss->unk43C[i], arg, 0);
        }
    }
    if (boss->unk434) {
        func_800BC358(boss->unk434, arg, 0);
    }
}

void func_8080183C_chinflatableboss(Actor *actor)
{
    InflatablebossMem *boss;
    s16 xz[2];

    boss = actor_getAdditionalMem(actor, 0);
    boss->unk494 ^= 1;
    _subaddieDll_entrypoint_12(boss->unk494 ? boss->unk0 : boss->unk8, xz);
    boss->unk10[0] = xz[0];
    boss->unk10[1] = actor->position[1];
    boss->unk10[2] = xz[1];
    INFLATABLEBOSS_DATA(actor)->unk0[0] = rand_fBounded(0.0f, 1000.0f);
    INFLATABLEBOSS_DATA(actor)->unk0[1] = actor->position[1];
    INFLATABLEBOSS_DATA(actor)->unk0[2] = rand_fBounded(0.0f, 1000.0f);
    boss->unk497 = 1;
}

void func_80801904_chinflatableboss(Actor *actor, s32 patch, f32 *out_pos)
{
    InflatablebossMem *boss;
    boss = actor_getAdditionalMem(actor, 0);
    ml_vec3f_copy(out_pos, patch >= 3 && patch < 6 ? boss->unk34 : boss->unk28);
}

void func_80801958_chinflatableboss(Actor *actor, s32 dialog_id, s32 choice)
{
    switch (dialog_id) {
        case ASSET_10CC_DIALOG_BANJO_WW_BIG_TOP_SEAT:
            return;
        case ASSET_1082_DIALOG_MR_PATCH_MEET:
            _chintrotext_entrypoint_1(ASSET_18B9_DIALOG_BOSS_NAMES, 3, 1, 0);
        case ASSET_1087_DIALOG_MR_PATCH_RETRY:
            func_80800F84_chinflatableboss(actor, 4);
            func_8008B1C8(func_80104248(actor), 0.8f);
            func_80802A00_chinflatableboss(actor, 3, 0x20);
            break;
        case ASSET_1083_DIALOG_MR_PATCH_FIGHT_START:
            func_80802910_chinflatableboss(actor);
            break;
        case ASSET_1085_DIALOG_MR_PATCH_FIRST_PATCH_HIT:
        case ASSET_1086_DIALOG_MR_PATCH_HIT_BY_WEAK_EGG:
            actor->unk74_30 = 0;
            break;
        case ASSET_1084_DIALOG_MR_PATCH_DEFEAT:
            func_801020DC(actor, 0);
            func_80102FDC(actor, actor->scale * 4.0f);
            func_80800F84_chinflatableboss(actor, 15);
            func_8080267C_chinflatableboss(actor);
            func_80802A00_chinflatableboss(actor, 11, 0x38);
            break;
        case ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN:
            if (choice > 0)
                _gcfrontend_entrypoint_11();
            else
                _gcfrontend_entrypoint_10();
    }
    func_8008B1C8(func_80104248(actor), 0.8f);
}

void func_80801AD8_chinflatableboss(Actor *actor, s32 dialog_id, s32 choice)
{
    if (dialog_id == ASSET_1085_DIALOG_MR_PATCH_FIRST_PATCH_HIT) {
        actor_queueSpawnCall(actor, 0);
    }
}

void func_80801B04_chinflatableboss(Actor *actor)
{
    InflatablebossMem *boss;
    boss = actor_getAdditionalMem(actor, 0);
    actor->unk54 = func_80102D78(actor, INFLATABLEBOSS_DATA(actor)->unk0);
    INFLATABLEBOSS_DATA(actor)->unkC = func_800F15F8(
        INFLATABLEBOSS_DATA(actor)->unkC, boss->unk40, time_getDelta() * 200.0f);
    func_80102BF8(actor, 0.1f, 3.0f, 60.0f);
    func_8010C3A8(actor, 5,
                  func_800F3780(func_80101F24(actor), D_80802F68_chinflatableboss, 5));
    if (ml_vec3f_within_horizontal_distance(INFLATABLEBOSS_DATA(actor)->unk0, 400.0f, actor->position)) {
        if (boss->unk497) {
            func_80800F84_chinflatableboss(actor, 7);
            ml_vec3f_copy(INFLATABLEBOSS_DATA(actor)->unk0, boss->unk10);
            boss->unk497 = 0;
            actor->unk58 = rand_fBounded(4.0f, 6.0f);
        } else if (boss->unk493 == 0) {
            func_80800F84_chinflatableboss(actor, 9);
            actor->unk58 = rand_fBounded(6.0f, 8.0f);
        } else
            func_80800F84_chinflatableboss(actor, 10);
        func_8008B1C8(func_80104248(actor), 0.8f);
    }
}

// Phase index (0-5) from the patches burst so far.
s32 func_80801C7C_chinflatableboss(Actor *actor)
{
    return (0xC - func_80801CB4_chinflatableboss(actor)) / 2;
}

// Number of patches not yet burst.
s32 func_80801CB4_chinflatableboss(Actor *actor)
{
    InflatablebossMem *boss;
    s32 remaining;
    s32 i;

    boss = actor_getAdditionalMem(actor, 0);
    remaining = 12;
    for (i = 0; i < 12; i++) {
        if (boss->unk487[i] == 2) {
            remaining--;
        }
    }
    return remaining;
}

void func_80801D38_chinflatableboss(Actor *actor)
{
    InflatablebossMem *boss;
    Actor *ball;
    s32 stage;
    boss = actor_getAdditionalMem(actor, 0);
    stage = func_80801C7C_chinflatableboss(actor);
    ball = func_80108528(PROP_13D_BALLOON_BOMB, &boss->unk1C[0], 0, &actor);
    func_80102FDC(ball, actor->scale);
    ball->unk3C = actor->unk0;
    ball->unk6C_0 = func_80801CB4_chinflatableboss(actor);
    ball->unk58 = D_80802D98_chinflatableboss[stage];
}

void func_80801DE0_chinflatableboss(Actor *actor)
{
    InflatablebossMem *anchor;

    anchor = actor_getAdditionalMem(actor, 0);
    _chappearfx_entrypoint_1(
        func_80108528(PROP_13E_BOXING_GLOVE, anchor->unk254[0].position, (s32) anchor->unk254[0].rotation, &actor), 0x22, 0, 1.0f);
    func_80108528(PROP_36E_BOXING_GLOVE_MOLEHILL, anchor->unk254[0].position, (s32) anchor->unk254[0].rotation, &actor);
    if (!flag_getValue(FLAG2_6AC_WW_MR_PATCH_BOXING_GLOVE_CUTSCENE)) {
        flag_setValueTrue(FLAG2_6AC_WW_MR_PATCH_BOXING_GLOVE_CUTSCENE);
        func_80802A00_chinflatableboss(actor, 8, 0x30);
    } else {
        func_80802A9C_chinflatableboss(actor);
        func_80801EA0_chinflatableboss(actor);
    }
}

void func_80801EA0_chinflatableboss(Actor *actor)
{
    InflatablebossMem *list;
    s32 i;

    list = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < list->unk6C; i++) {
        _chappearfx_entrypoint_2(actor_spawnWithYaw_f32(PROP_234_FLIGHT_PAD, list->unk70[i].position,
                                               (s32) list->unk70[i].rotation),
                                 0x20, 2, 1.0f);
    }
}

void func_80801F4C_chinflatableboss(Actor *actor)
{
    f32 spawn_pos[3];
    Unk80132ED0 *jiggy;
    Unk80132ED0 *marker;

    marker = actor->unk0;
    ml_vec3f_copy(spawn_pos, actor->position);
    spawn_pos[1] = 5000.0f;
    jiggy = func_800D10D4(JIGGY_17_WW_BOSS_MR_PATCH, TYPE_1_JIGGY, spawn_pos, 0, 0);
    func_80802A2C_chinflatableboss(actorList_getFromMarker(marker), jiggy, 0x14, 0x438);
}

Emitter *func_80801FC0_chinflatableboss(Actor *actor, f32 *start, f32 *end)
{
    return func_800BABB8(0, start, end, actor->scale * 0.75f,
                  D_80802F90_chinflatableboss);
}

Emitter *func_8080200C_chinflatableboss(Actor *actor, f32 *start, f32 *end)
{
    return func_800BABB8(0, start, end, actor->scale * 0.75f,
                  D_80802FC4_chinflatableboss);
}

void func_80802058_chinflatableboss(Actor *actor)
{
    InflatablebossMem *boss;
    u8 *loop_ids;
    s32 i;
    s32 part;
    f32 emit_pos[3];
    f32 anchor_pos[3];
    f32 bone_pos[3];
    Emitter **fx;
    s32 active;

    boss = actor_getAdditionalMem(actor, 0);
    fx = boss->unk43C;
    loop_ids = boss->unk46C;
    for (i = 0; i < 12; i++) {
        part = i + 3;
        if (*fx || *loop_ids) {
            func_80801904_chinflatableboss(actor, part, anchor_pos);
            func_80802590_chinflatableboss(actor, emit_pos, part);
            active = *fx != 0;

            if (active) {
                active = func_800BA198(*fx) >= 8;
            }

            *loop_ids = _subaddieaudioloop_entrypoint_7(*loop_ids, emit_pos, active,
                                                       D_80802FF8_chinflatableboss,
                                                       actor->unk70_0);

            if (*fx) {
                func_800BBD18(*fx, emit_pos, anchor_pos, actor->scale, 0);
                if (func_800BA28C(*fx)) {
                    boss->unk43C[i] = func_800BA2C4(*fx);
                }
            }
        }
        fx++;
        loop_ids++;
    }
    if (boss->unk434 || boss->unk438) {
        _subaddieskeleton_entrypoint_3(actor->unk0, 7, bone_pos);
        active = boss->unk434 != 0;
        if (active) {
            active = func_80101F24(actor) < 0.43f;
        }
        boss->unk438 = _subaddieaudioloop_entrypoint_7(boss->unk438, bone_pos, active,
                                                         D_80802FF8_chinflatableboss,
                                                         actor->unk70_0);
        if (boss->unk434) {
            func_800BBD18(boss->unk434, bone_pos, boss->unk28,
                          actor->scale, 0);

            if (func_800BA28C(boss->unk434)) {
                boss->unk434 = func_800BA2C4(boss->unk434);
            }
        }
    }
}

void func_80802264_chinflatableboss(Actor *actor, f32 low, f32 high, f32 *times,
                                    s16 count)
{
    s32 i;
    f32 pitch;
    u8 sound;
    for (i = 0; i < count; i++) {
        if (func_80101E14(actor, times[i])) {
            pitch = ml_map_f((f32) i, 0.0f, (f32) count, low, high);
            sound = _subaddieaudioquick_entrypoint_1(actor, actor->position);
            func_800C3868(sound, 0.15f, 0.25f, pitch, pitch + 0.12f);
            sfxsource_runCommandList(sound, actor->position, D_80803008_chinflatableboss);
        }
    }
}

f32 func_808023B0_chinflatableboss(Actor *actor)
{
    InflatablebossMem *parts;
    f32 scale;
    s32 i;
    parts = actor_getAdditionalMem(actor, 0);
    scale = 1.4f;
    for (i = 0; i < 12; i++) {
        if (parts->unk487[i] == 2)
            scale *= 0.85f;
    }
    return scale;
}

void func_80802450_chinflatableboss(Actor *actor)
{
    InflatablebossMem *boss;
    f32 shrink;
    boss = actor_getAdditionalMem(actor, 0);
    shrink = boss->unk44 - func_808023B0_chinflatableboss(actor);
    func_80102FDC(actor, boss->unk44 - shrink * func_80101F24(actor));
}

void func_808024BC_chinflatableboss(Actor *actor)
{
    InflatablebossMem *boss;
    f32 speed;

    boss = actor_getAdditionalMem(actor, 0);
    boss->unk40 = D_80802D80_chinflatableboss[func_80801C7C_chinflatableboss(actor)];
    INFLATABLEBOSS_DATA(actor)->unkC = 0.0f;
    func_80800F84_chinflatableboss(actor, boss->unk497 ? 6 : 8);
    speed = ((f32) D_80802D80_chinflatableboss[0] / boss->unk40) * 5.0f;
    func_80101CDC(actor, speed);
    func_8008B1C8(func_80104248(actor), 0.8f);
}

s32 func_80802590_chinflatableboss(Actor *actor, f32 *out_pos, s32 patch_id)
{
    f32 rot[3];
    f32 dist;
    ModelBin *model;

    if (!animMtxList_getLength(func_801040A8(actor))) {
        ml_vec3f_copy(out_pos, actor->position);
        return 0;
    }
    model = actor_getModel(actor->unk0);
    ml_vec3f_assign_value(rot, 0.0f, actor->rotation[1], 0.0f);
    if (!func_800B0D80(func_800B2824(model), patch_id, actor->position, rot, actor->scale,
                       0, func_801040A8(actor), out_pos, &dist)) {
        ml_vec3f_copy(out_pos, actor->position);
        return 0;
    }
    return (s32) dist;
}

void func_8080267C_chinflatableboss(Actor *actor)
{
    BoneTransformList *pose;
    ModelBin *model_id;
    AnimCtrl *anctrl;
    f32 bone_pos[3];
    DbSkeleton *data;

    anctrl = func_80104248(actor);
    if (actor->unk64_16) {
        model_id = actor_getModel(actor->unk0);
        data = modelbin_getSkeleton(model_id);
        func_8008B304(anctrl);
        func_8008C200(actor->unk0->unk10, data, func_8008AEDC(anctrl));
        pose = func_8008C27C(func_8008AEDC(anctrl));
        boneTransformList_getBoneScale(pose, 3, bone_pos);
        INFLATABLEBOSS_DATA(actor)->unk10 = bone_pos[0] * actor->scale;
        actor->unk64_20 = 1;
    }
}

s32 func_8080272C_chinflatableboss(Actor *boss)
{
    InflatablebossMem *data;

    data = actor_getAdditionalMem(boss, 0);
    switch (data->unk498) {
        case 1:
        case 6:
            break;
        case 3:
            if (data->unk49A && data->unk499) {
                if (!data->unk49B) {
                    flag_setValueTrue(WW_INSIDE_BIG_TOP_SPECIFIC_FLAG_2_FIRST_SPOTLIGHT_ON);
                    func_80800F84_chinflatableboss(boss, 2);
                    func_8008B1C8(func_80104248(boss), 0.8f);
                    func_8010A85C(boss, 1);
                    func_80802A00_chinflatableboss(boss, 1, 0x20);
                    data->unk49B = 1;
                    func_800FDC28(1);
                }

                if (boss->unk70_10 == 4) {
                    data->unk49A = data->unk499 = 0;
                    func_800F82D4(character_getActiveIndex(), 0);
                    func_800F497C(character_getActiveIndex());
                    func_800F49D4(character_getActiveIndex(), actor_sendGotoDone, boss->unk0);
                    func_800F4A58(character_getActiveIndex(), data->unk48[2], 400.0f);
                    data->unk498 = 4;
                }
            }
            break;
        case 5:
            if (boss->unk70_10 == 4) {
                data->unk49A = 0;
                data->unk499 = 1;
                func_800F82D4(character_getActiveIndex(), 0);
                func_800F497C(character_getActiveIndex());
                func_800F49D4(character_getActiveIndex(), actor_sendGotoDone, boss->unk0);
                func_800F4A58(character_getActiveIndex(), data->unk48[2], 400.0f);
                data->unk498 = 4;
            }
    }
    return 0;
}

// Defeat sequence: sets flags 1 and 0x17F (retry).
void func_80802910_chinflatableboss(Actor *boss)
{
    InflatablebossMem *data;

    data = actor_getAdditionalMem(boss, 0);
    func_800FDC28(4);
    func_80802A9C_chinflatableboss(boss);
    func_800A51C0();
    func_808024BC_chinflatableboss(boss);
    flag_setValueTrue(WW_INSIDE_BIG_TOP_SPECIFIC_FLAG_1_FIGHT_STARTED);
    flag_setValueTrue(FLAG_17F_HAS_ENTERED_MR_PATCH_FIGHT);
    _gcfrontend_entrypoint_9(0x25);
    func_800F82D4(character_getActiveIndex(), 0);
    data->unk498 = 6;
    actor_enableCollision(boss);
    func_80109FE8(boss, 1);
}

// Updates the boss HUD counter with the patches left.
void func_808029AC_chinflatableboss(Actor *boss)
{
    if (flag_getValue(WW_INSIDE_BIG_TOP_SPECIFIC_FLAG_1_FIGHT_STARTED) != 0 && flag_getValue(WW_INSIDE_BIG_TOP_SPECIFIC_FLAG_3_MR_PATCH_DEFEATED) == 0) {
        func_800D2498(0xEC, func_80801CB4_chinflatableboss(boss), 0);
    }
}

void func_80802A00_chinflatableboss(Actor *actor, s32 unk_0, s32 unk_1)
{
    func_80802A2C_chinflatableboss(actor, actor->unk0, unk_0, unk_1);
}

void func_80802A2C_chinflatableboss(Actor *actor, Unk80132ED0 *unk_0, s32 unk_1, s32 unk_2)
{
    InflatablebossMem *data;
    data = actor_getAdditionalMem(actor, 0);
    if (data->unk49D) {
        unk_2 |= 0x2000;
        _capod_entrypoint_14();
    }
    _capod_entrypoint_13(unk_0, actor->unk0, unk_1, unk_2);
    data->unk49D = 1;
}

void func_80802A9C_chinflatableboss(Actor *boss)
{
    InflatablebossMem *data;

    data = actor_getAdditionalMem(boss, 0);
    if (data->unk49D != 0) {
        _capod_entrypoint_14();
        data->unk49D = 0;
    }
}

void func_80802AD8_chinflatableboss(Actor *boss, s32 index, s32 value)
{
    InflatablebossMem *data;

    data = actor_getAdditionalMem(boss, 0);
    data->unk487[index] = value;
    if (index >= 9) {
        index = index + index - 9;
        data->unk478[index] = value;
        data->unk478[index + 1] = value;
    } else {
        data->unk478[index] = value;
    }
}
