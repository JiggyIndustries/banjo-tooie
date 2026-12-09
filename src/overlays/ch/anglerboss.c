#include "common.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/mlmtxf.h"
#include "core2/theme.h"
#include "core2/actorlist.h"
#include "core2/rand.h"
#include "ca/pod.h"
#include "ch/introtext.h"
#include "ch/light/fader.h"
#include "core1/init.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particle.h"
#include "core2/vtx/gclights.h"
#include "core2/collectable.h"
#include "core2/huditem.h"
#include "core2/model/modelRender.h"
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
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/baddiefind.h"
#include "su/baddiemarker.h"
#include "su/baddieskeleton.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
} AnglerbossData;

#define ANGLERBOSS_DATA(a) ((AnglerbossData *) (a)->actorData)


typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk10[3];
} AnglerbossShotData;

#define ANGLERBOSSSHOT_DATA(a) ((AnglerbossShotData *) (a)->actorData)

typedef struct {
    /* 0x000 */ u8 unk0[27];
    /* 0x01B */ u8 unk1B[9];
    /* 0x024 */ f32 unk24[6];
    /* 0x03C */ f32 unk3C[6][3];
    /* 0x084 */ f32 unk84[3];
    /* 0x090 */ s16 local_0;
    /* 0x092 */ s16 unk92;
    /* 0x094 */ s16 local_1;
    /* 0x096 */ s16 unk96;
    /* 0x098 */ f32 local_2;
    /* 0x09C */ Unk80132ED0 *local_3;
    /* 0x0A0 */ Unk80132ED0 *unkA0;
    /* 0x0A4 */ MarkerRecord local_4[2];
    /* 0x0D4 */ MarkerRecord unkD4;
    /* 0x0EC */ MarkerRecord unkEC;
    /* 0x104 */ MarkerRecord unk104;
    /* 0x11C */ f32 unk11C[3];
    /* 0x128 */ s16 unk128;
    /* 0x12A */ u8 unk12A;
    /* 0x12B */ u8 unk12B;
    /* 0x12C */ u8 unk12C;
    /* 0x12D */ u8 unk12D;
    /* 0x12E */ u8 unk12E;
    /* 0x12F */ u8 unk12F;
} AnglerbossMem;
void func_808015F4_changlerboss(Actor *actor, s32 boil, s32 state);
s32 func_80801C50_changlerboss(Actor *actor);
void func_808021E4_changlerboss(Actor *actor, s32 unk_1, s32 flags);
void func_80802210_changlerboss(Actor *actor, Unk80132ED0 *target, u32 unk_2, u32 flags);
void func_808027F8_changlerboss(Actor *actor);
void func_808012E0_changlerboss(Actor *actor, s32 state);
void func_8080170C_changlerboss(Actor *actor, s32 dialog_id, s32 choice);
s32 func_80801948_changlerboss(Actor *actor);
void func_80801E3C_changlerboss(Actor *actor);
void func_80801F54_changlerboss(Actor *actor);
void func_80802340_changlerboss(Actor *actor);
void func_80802430_changlerboss(Actor *actor);
void func_80802680_changlerboss(Actor *actor);
void func_808025EC_changlerboss(Actor *actor);
s32 func_808025AC_changlerboss(Actor *unk_0);
void func_808022C4_changlerboss(Actor *actor);
void func_80801CD8_changlerboss(Actor *actor);
// Raises the boss toward its target height.
void func_80801BC8_changlerboss(Actor *actor);
s32 func_80801AF0_changlerboss(Actor *actor);
void func_80801A10_changlerboss(Actor *actor);
// Picks a random boil that is still in state 1 and resets it to 0.
void func_808016A8_changlerboss(Actor *actor);
void func_80802108_changlerboss(Actor *actor);
void func_80801D0C_changlerboss(Actor *actor);
void func_80801070_changlerboss(Actor *actor, s32 param_1);
void func_80800F14_changlerboss(Actor *actor, s32 param_1);
void func_808018E8_changlerboss(Actor *actor);
void func_80802288_changlerboss(Actor *actor);

void func_808002E0_changlerboss(Actor *actor);
void func_80800FEC_changlerboss(Actor *actor, GraphicsBuffers *param_1);
Actor *func_80801DA0_changlerboss(Actor *actor);
void func_80800018_changlerboss(Actor *actor);
s32 func_80800B7C_changlerboss(Actor *actor, s32 message, s32 arg);
void func_80802888_changlerboss(Actor *actor);
void func_80802844_changlerboss(Actor *actor);
s32 func_80802A90_changlerboss(Actor *actor, s32 msg, s32 param_2);

f32 B_808030B0_changlerboss[3];
s16 D_80802DA0_changlerboss[6] = {19, SFX_5E2_LORD_WOO_FAK_FAK_TALK, 24, 2, 0, 0};
s16 D_80802DAC_changlerboss[8] = {19, SFX_5E2_LORD_WOO_FAK_FAK_TALK, 24, 13, 204, 230, 2, 0};
ActorAnimation D_80802DBC_changlerboss[31] = {
    {0.0f, 0, 0},
    {2.7f, ASSET_3EB_ANIM_LORD_WOO_FAK_FAK_IDLE, 1},
    {2.0f, ASSET_3EC_ANIM_LORD_WOO_FAK_FAK_ENTER, 2},
    {2.0f, ASSET_330_ANIM_LORD_WOO_FAK_FAK_SWIM, 1},
    {2.0f, ASSET_330_ANIM_LORD_WOO_FAK_FAK_SWIM, 1},
    {2.0f, ASSET_330_ANIM_LORD_WOO_FAK_FAK_SWIM, 1},
    {2.0f, ASSET_330_ANIM_LORD_WOO_FAK_FAK_SWIM, 1},
    {2.0f, ASSET_330_ANIM_LORD_WOO_FAK_FAK_SWIM, 1},
    {2.0f, ASSET_33E_ANIM_LORD_WOO_FAK_FAK_ATTACK, 1},
    {1.5f, ASSET_33F_ANIM_LORD_WOO_FAK_FAK_HIT, 2},
    {2.0f, ASSET_330_ANIM_LORD_WOO_FAK_FAK_SWIM, 1},
    {2.0f, ASSET_330_ANIM_LORD_WOO_FAK_FAK_SWIM, 1},
    {2.0f, ASSET_330_ANIM_LORD_WOO_FAK_FAK_SWIM, 1},
    {2.0f, ASSET_330_ANIM_LORD_WOO_FAK_FAK_SWIM, 1},
    {2.0f, ASSET_330_ANIM_LORD_WOO_FAK_FAK_SWIM, 1},
    {2.0f, ASSET_330_ANIM_LORD_WOO_FAK_FAK_SWIM, 1},
    {2.0f, ASSET_33E_ANIM_LORD_WOO_FAK_FAK_ATTACK, 2},
    {2.0f, ASSET_330_ANIM_LORD_WOO_FAK_FAK_SWIM, 1},
    {2.0f, ASSET_33E_ANIM_LORD_WOO_FAK_FAK_ATTACK, 66},
    {2.0f, ASSET_33E_ANIM_LORD_WOO_FAK_FAK_ATTACK, 1},
    {2.0f, ASSET_330_ANIM_LORD_WOO_FAK_FAK_SWIM, 1},
    {2.0f, ASSET_33E_ANIM_LORD_WOO_FAK_FAK_ATTACK, 1},
    {1.5f, ASSET_33F_ANIM_LORD_WOO_FAK_FAK_HIT, 2},
    {2.0f, ASSET_330_ANIM_LORD_WOO_FAK_FAK_SWIM, 1},
    {9.2f, ASSET_340_ANIM_LORD_WOO_FAK_FAK_DEFEATED, 2},
    {2.0f, ASSET_341_ANIM_LORD_WOO_FAK_FAK_DEFEATED_IDLE, 1},
    {2.0f, ASSET_341_ANIM_LORD_WOO_FAK_FAK_DEFEATED_IDLE, 1},
    {2.0f, ASSET_341_ANIM_LORD_WOO_FAK_FAK_DEFEATED_IDLE, 1},
    {2.0f, ASSET_330_ANIM_LORD_WOO_FAK_FAK_SWIM, 1},
    {2.0f, ASSET_3EC_ANIM_LORD_WOO_FAK_FAK_ENTER, 2},
    {2.0f, ASSET_330_ANIM_LORD_WOO_FAK_FAK_SWIM, 1},
};
ActorData D_80802EB4_changlerboss = {MARKER_002_LORD_WOO_FAK_FAK, PROP_45D_LORD_WOO_FAK_FAK, ASSET_7F9_MODEL_LORD_WOO_FAK_FAK, 1, D_80802DBC_changlerboss, func_808002E0_changlerboss, func_80105834,
    func_80800FEC_changlerboss, 0, 0x752F, 0.0f, 0, 0, {{0, 1128}}, NULL, func_80108ED0,
    0x130, 0, func_80800018_changlerboss, actor_new, {{-32543, 1026}}, func_80800B7C_changlerboss,
    NULL};
ActorData D_80802EFC_changlerboss = {MARKER_158_GENERIC, PROP_45E_LORD_WOO_FAK_FAK_LIGHT, ASSET_7FB_MODEL_FLARE, 1, NULL, func_80802888_changlerboss, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{2, 5124}}, NULL, NULL, 0, 0, func_80802844_changlerboss,
    actor_new, {{-32768, 2}}, func_80802A90_changlerboss, NULL};
s16 D_80802F44_changlerboss[6] = {19, SFX_692_LORD_WOO_FAK_FAK_BOILS_DESTROYED, 24, 2, 0, 0};
s16 D_80802F50_changlerboss[8] = {19, SFX_5E3_LORD_WOO_FAK_FAK_ATTACK_1, 24, 2, 13, 320, 345, 0};
s16 D_80802F60_changlerboss[8] = {19, SFX_5E4_LORD_WOO_FAK_FAK_ATTACK_2, 24, 2, 13, 320, 345, 0};
s16 D_80802F70_changlerboss[8] = {19, SFX_60F_BANJO_LANDING_05, 13, 192, 217, 24, 2, 0};
s16 D_80802F80_changlerboss[6] = {19, SFX_5E1_BADDY_DIE, 24, 2, 0, 0};
s16 D_80802F8C_changlerboss[6][3][3] = {
    0x3,  0x6,  -0x1, 0x4,  0x7,  -0x1, 0x5,  0x8,  -0x1, 0x9,  -0x1, 0x0,  0xA,  -0x1,
    0x0,  0xB,  -0x1, 0x0,  0xC,  0xF,  -0x1, 0xD,  0x10, -0x1, 0xE,  0x11, -0x1, 0x12,
    -0x1, 0x0,  0x13, -0x1, 0x0,  0x14, -0x1, 0x0,  0x15, -0x1, 0x0,  0x16, -0x1, 0x0,
    0x17, -0x1, 0x0,  0x18, -0x1, 0x0,  0x19, -0x1, 0x0,  0x1A, -0x1, 0x0};
s16 D_80802FF8_changlerboss[8] = {19, SFX_3FD_BLOOP, 13, 166, 192, 2, 0, 0};
s16 D_80803008_changlerboss[38] = {
    29, ASSET_9D9_SPRITE_BUBBLE, 22, 4608, 1, 0, 35, 0, 0, 50, 0, 27, 150, 200, 7, 1, 21, 0, 204, 14, 50, 60, 43, 384,
    1152, 32, -1, -257, 47, 64, 64, 0, 0, 25, 0, 51, 0, 0
};
s16 D_80803054_changlerboss[6] = {0x4, 0x5, 0x6, 0x7, 0x8, 0x9};
s16 D_80803060_changlerboss[28] = {
    29, ASSET_9D3_SPRITE_PARTICLE_UNKNOWN, 34, 204, 256, 25, 38, 22, 8704, 45, 800, 1000, 21, 0, 192, 14, 20, 80, 43, 320, 448,
    48, 240, 27, 150, 200, 0, 0
};
s32 D_80803098_changlerboss[6] = {0xFF, 0xFF, 0x60, 0x0, 0x0, 0x0};

ActorData* changlerboss_entrypoint_0(void)
{
    return &D_80802EB4_changlerboss;
}
ActorData* changlerboss_entrypoint_1(void)
{
    return &D_80802EFC_changlerboss;
}
// Boss init: picks the starting state from the retry and defeated flags.
void func_80800018_changlerboss(Actor *actor)
{
    s32 player;
    s32 i;
    AnglerbossMem *data;

    data = actor_getAdditionalMem(actor, 0);
    actor->unk70_0 = 1;
    actor->unk7A_6 = 3;
    ml_vec3f_copy(data->unk11C, actor->position);
    _subaddiemarker_entrypoint_1(actor, PROP_154_POINT_A_UNKNOWN, 0x32, &data->local_4[0], 1);
    _subaddiemarker_entrypoint_1(actor, PROP_154_POINT_A_UNKNOWN, 0x33, &data->local_4[1], 1);
    _subaddiemarker_entrypoint_1(actor, PROP_154_POINT_A_UNKNOWN, 0x34, (&data->unkD4), 1);
    _subaddiemarker_entrypoint_1(actor, PROP_154_POINT_A_UNKNOWN, 0x35, &data->unkEC, 1);
    _subaddiemarker_entrypoint_1(actor, PROP_154_POINT_A_UNKNOWN, 0x36, &data->unk104, 1);
    data->local_0 = 1;
    data->local_3 = NULL;
    data->unkA0 = NULL;
    data->unk92 = 0;
    data->unk96 = 6;
    for (i = 0; i < 6; i++) {
        func_808015F4_changlerboss(actor, i, 1);
    }
    func_80109F08(actor, 0x40);
    player = character_getActiveIndex();
    if (_glcutDll_entrypoint_20() != 0) {
        ml_vec3f_copy(actor->position, data->unk104.position);
        func_80102424(actor, 0x1D);
        func_8010A85C(actor, 1);
        _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80802DA0_changlerboss);
        return;
    }
    if (flag_getValue(FLAG_377_JRL_LORD_WOO_FAK_FAK_DEFEATED) != 0) {
        func_8010A85C(actor, 1);
        actor_enableCollision(actor);
        func_808012E0_changlerboss(actor, 0x1A);
        ml_vec3f_copy(actor->position, data->unkEC.position);
        actor->rotation[1] = data->unkEC.rotation;
        _chintrotext_entrypoint_2(1);
        return;
    }
    func_8010A85C(actor, 2);
    actor->unk58 = 2.0f;
    if (flag_getValue(FLAG_1AF_HAS_ENTERED_LORD_WOO_FAK_FAK_FIGHT) != 0) {
        ml_vec3f_copy(actor->position, data->unk104.position);
        func_808012E0_changlerboss(actor, 4);
        func_800F608C(player, 1);
        func_800F8294(player, data->unkD4.position);
        _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1028_DIALOG_LORD_WOO_FAK_FAK_RETRY, 0x106,
                                      actor->position, ZOOMBOX_SPRITE_B4_LORD_WOO_FAK_FAK);
        func_808021E4_changlerboss(actor, 0x12, 0x30);
        data->unk12A = 1;
        return;
    }
    func_800F608C(player, 1);
    func_800F497C(player);
    func_800F49D4(player, &actor_sendGotoDone, actor->unk0);
    func_800F4AC0(player, data->unkD4.position, 300.0f);
    func_808021E4_changlerboss(actor, 0x22, 0x20);
    _chintrotext_entrypoint_2(1);
}

// Boss update: per-state state machine.
void func_808002E0_changlerboss(Actor *actor)
{
    extern s16 D_80802F44_changlerboss[6];
    extern s16 D_80802F50_changlerboss[8];
    extern s16 D_80802F60_changlerboss[8];

    AnglerbossMem *data;
    f32 player_pos[3];
    f32 blend;
    s32 anim_done;
    s32 boils_left;
    f32 anim_frac;
    s32 dialog_var;

    data = actor_getAdditionalMem(actor, 0);

    data->unk128 = func_808025AC_changlerboss(actor);

    if (func_800F6438(data->unk128)) {
        character_getCoords(data->unk128, player_pos);
    } else {
        func_8010D640(player_pos);
    }

    func_808025EC_changlerboss(actor);
    func_80802680_changlerboss(actor);
    func_808022C4_changlerboss(actor);
    func_80802340_changlerboss(actor);

    if (actor->unk7C_12) {
        if (data->unkA0 != 0) {
            _subaddieskeleton_entrypoint_2(actor->unk0, 0xB,
                                           actorList_getFromMarker(data->unkA0)->position);
        }
    }

    switch (actor->unk70_10) {
        case 1:
            actor_setCollision(actor, actor->unk7C_12);

            if (timer_reachedZero(&actor->unk58)) {
                event_sendToActorsOfType(PROP_46C_LORD_WOO_FAK_FAK_DOOR, EVENT_08_DEACTIVATE, 0);
            }

            if (!flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTRO_TEXT)) {
                if (data->unk12E == 0) {
                    data->unk12E = 1;

                    _subaddiedialog_entrypoint_11(actor->unk0, ASSET_103E_DIALOG_KAZOOIE_JRL_WOO_FAK_FAK_JIGGY_SPOTTED, 0x144,
                                                  actor->position, ZOOMBOX_SPRITE_B4_LORD_WOO_FAK_FAK);
                }
            }

            if (data->unk12C != 0 && data->unk12D != 0) {
                func_800F82D4(character_getActiveIndex(), 0);
                func_808012E0_changlerboss(actor, 2);
            }

            break;

        case 2:
            if (func_80101DDC(actor)) {
                func_808012E0_changlerboss(actor, 3);
            }

            break;

        case 3:
            anim_done = timer_reachedZero(&actor->unk58);

            blend = func_800F12D4(actor->unk58, 0.0f, 4.0f, 1.0f, 0.0f);

            ml_vec3f_interpolate(actor->position, data->unk11C, data->unk104.position, blend);

            if (anim_done) {
                func_808012E0_changlerboss(actor, 4);

                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1027_DIALOG_LORD_WOO_FAK_FAK_MEET, 0x106,
                                              actor->position, ZOOMBOX_SPRITE_B4_LORD_WOO_FAK_FAK);

                func_808021E4_changlerboss(actor, 0xA, 0x30);
            }

            break;

        case 4:
            actor_setCollision(actor, actor->unk7C_12);
            break;

        case 5:
            func_80801A10_changlerboss(actor);

            if (timer_reachedZero(&actor->unk58)) {
                func_808012E0_changlerboss(actor, 6);
            }

            break;

        case 6:
            func_80801A10_changlerboss(actor);

            if (func_80801948_changlerboss(actor)) {
                func_808012E0_changlerboss(actor, 7);
            }

            break;

        case 7:
            func_80801948_changlerboss(actor);

            if (func_80801AF0_changlerboss(actor)) {
                func_808012E0_changlerboss(actor, 8);
            }

            break;

        case 8:
            func_80801AF0_changlerboss(actor);

            if (func_80101E14(actor, 0.7f)) {
                actor_queueSpawnCall(actor, 1);
            }

            if (func_80101E14(actor, 0.999f)) {
                if (--data->local_1 == 0) {
                    func_808012E0_changlerboss(actor, 5);
                }
            }

            break;

        case 9:
            if (func_80101DDC(actor)) {
                boils_left = func_80801C50_changlerboss(actor);

                switch (boils_left) {
                    case 0:
                        func_808012E0_changlerboss(actor, 0xB);
                        break;
                    case 5:
                        _subaddiedialog_entrypoint_11(actor->unk0, ASSET_102A_DIALOG_LORD_WOO_FAK_FAK_FIRST_BOIL_HIT, 0x106,
                                                      actor->position, ZOOMBOX_SPRITE_B4_LORD_WOO_FAK_FAK);

                        func_808012E0_changlerboss(actor, 0xA);
                        break;
                    default:
                        func_808016A8_changlerboss(actor);
                        func_808012E0_changlerboss(actor, 6);
                }
            }

            break;

        case 11:
            if (timer_reachedZero(&actor->unk58)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80802F44_changlerboss);

                func_8010A85C(actor, 1);

                actor->unk7A_12 = 1;
                actor->unk7A_9 = 3;

                func_808012E0_changlerboss(actor, 0xC);
            }

            break;

        case 13:
            if (timer_reachedZero(&actor->unk58)) {
                func_808012E0_changlerboss(actor, 0xE);
            }

            break;

        case 14:
            func_80801A10_changlerboss(actor);

            if (func_80801948_changlerboss(actor)) {
                func_808012E0_changlerboss(actor, 0xF);
            }

            break;

        case 15:
            func_80801948_changlerboss(actor);

            if (func_80801AF0_changlerboss(actor)) {
                func_808012E0_changlerboss(actor, 0x10);
            }

            break;

        case 16:
            anim_frac = func_80101F24(actor);

            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80802F60_changlerboss, 0.4f);

            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80802F50_changlerboss, 0.75f);

            if (anim_frac > 0.0f && anim_frac >= 0.4f && anim_frac <= 0.75f) {
                func_80801CD8_changlerboss(actor);
            }

            func_80801AF0_changlerboss(actor);

            if (func_80101DDC(actor)) {
                func_808012E0_changlerboss(actor, 0x12);
                data->local_1 = 2;
            }

            break;

        case 17:
            func_80801AF0_changlerboss(actor);

            if (data->local_1 == 0) {
                if (_subaddiefind_entrypoint_2(PROP_460_LORD_WOO_FAK_FAK_BUBBLE, 0) == 0) {
                    func_808012E0_changlerboss(actor, 0xD);
                }
            }

            if (timer_reachedZero(&actor->unk58)) {
                if (data->local_1 > 0) {
                    func_808012E0_changlerboss(actor, 0x12);
                }
            }

            break;

        case 18:
            func_80801AF0_changlerboss(actor);

            if (func_80101E14(actor, 0.7f)) {
                actor_queueSpawnCall(actor, 1);
            }

            if (func_80101DDC(actor)) {
                if (--data->local_1 == 0 && _subaddiefind_entrypoint_2(PROP_460_LORD_WOO_FAK_FAK_BUBBLE, 0) == 0) {
                    func_808012E0_changlerboss(actor, 0xD);
                } else {
                    func_808012E0_changlerboss(actor, 0x11);
                }
            }

            break;

        case 19:
            func_80801AF0_changlerboss(actor);

            if (func_80101E14(actor, 0.7f)) {
                actor_queueSpawnCall(actor, 1);
            }

            if (func_80101E14(actor, 0.999f)) {
                --data->local_1;
                if (data->local_1 == 0) {
                    func_808012E0_changlerboss(actor, 0xD);
                }
            }

            break;

        case 20:
            func_80801AF0_changlerboss(actor);

            if (timer_reachedZero(&actor->unk58)) {
                func_808012E0_changlerboss(actor, 0x15);
            }

            break;

        case 21:
            func_80801AF0_changlerboss(actor);

            if (func_80101E14(actor, 0.7f)) {
                actor_queueSpawnCall(actor, 1);
            }

            if (func_80101E14(actor, 0.999f)) {
                --data->local_1;
                if (data->local_1 == 0) {
                    func_808012E0_changlerboss(actor, 0xD);
                }
            }

            break;

        case 22:
            if (func_80101DDC(actor)) {
                data->unk12F = 1;

                if (data->unk96 == 5) {
                    _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1036_DIALOG_LORD_WOO_FAK_FAK_FIRST_EYE_HIT, 0x106,
                                                  actor->position, ZOOMBOX_SPRITE_B4_LORD_WOO_FAK_FAK);

                    func_808012E0_changlerboss(actor, 0x17);
                } else {
                    func_80109FE8(actor, 0);
                    func_808012E0_changlerboss(actor, 0x13);
                }
            }

            break;

        case 24:
            if (func_80101DDC(actor)) {
                func_808012E0_changlerboss(actor, 0x19);
            }

            break;

        case 25:
            func_80801BC8_changlerboss(actor);
            break;

        case 26:
            func_80801BC8_changlerboss(actor);

            if (data->unk12B == 0) {
                if (timer_reachedZero_dupe(&actor->unk58)) {
                    if (ml_vec3f_distance_sq(actor->position, player_pos) < 1960000.0f) {
                        dialog_var = rand_iBounded(0, 4);

                        _subaddiedialog_entrypoint_11(actor->unk0, dialog_var + 0x1037, 0x144,
                                                      actor->position, ZOOMBOX_SPRITE_B4_LORD_WOO_FAK_FAK);

                        func_808012E0_changlerboss(actor, 0x1B);
                    }
                }
            }

            break;

        case 29:
            if (func_80101DDC(actor)) {
                func_80102424(actor, 0x1E);
            }

            break;
    }
}

// Boss message handler.
s32 func_80800B7C_changlerboss(Actor *actor, s32 message, s32 arg)
{
    AnglerbossMem *data;
    s32 i;

    data = actor_getAdditionalMem(actor, 0);
    switch (message) {
        case EVENT_3D_SPAWN_QUEUE_CALL:
            switch (arg) {
                case 0:
                    func_80801D0C_changlerboss(actor);
                    break;
                case 1:
                    func_80801E3C_changlerboss(actor);
                    break;
                case 2:
                    func_80801F54_changlerboss(actor);
                    break;
                case 3:
                    func_80802108_changlerboss(actor);
            }

            break;
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_8080170C_changlerboss(actor, ((s16 *) &arg)[0], ((s16 *) &arg)[1]);
            break;

        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg != 0xE) {
                if (arg == 0x19) {
                    event_sendToActorsOfType(PROP_46C_LORD_WOO_FAK_FAK_DOOR, EVENT_07_ACTIVATE, 0);
                    func_808021E4_changlerboss(actor, 0xE, 0x10);
                    return 4;
                }
            } else {
                data->unk12B = 0;

                if (message) {
                }
            }
            return 3;
        case EVENT_40_ACTOR_KILLED:
            func_80801070_changlerboss(actor, *(s32 *) &arg);
            break;
        case EVENT_0A_TRIGGER:
            if (actor->unk70_10 == 0x11) {
                func_808012E0_changlerboss(actor, 0x13);
            }
            break;
        case EVENT_49_MAP_LOADED:
            if (flag_getValue(FLAG_377_JRL_LORD_WOO_FAK_FAK_DEFEATED) == 0 || _glcutDll_entrypoint_20() != 0) {
                func_80801DA0_changlerboss(actor);
            }
            break;
        case EVENT_32_PLAYER_GOTO_DONE:
            data->unk12C = 1;
            func_800F82D4(character_getActiveIndex(), 2);
            break;
        case EVENT_95_ACTOR_SPAWNED:
            if (!flag_getValue(FLAG_377_JRL_LORD_WOO_FAK_FAK_DEFEATED)) {
                actor_queueSpawnCall(actor, 0);
            }
            if (data->unk12A != 0) {
                func_800FDC28(1);
                data->unk12A = 0;
            }
            break;
        case EVENT_96_PLAYER_RESPAWN:
            if (!game_isReplayMinigame()) {
                return 0;
            }
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN, 0x146, actor->position, ZOOMBOX_SPRITE_B4_LORD_WOO_FAK_FAK);
            break;
        case EVENT_9F_PLAYER_DIED:
            func_800FDC28(0);
            func_808012E0_changlerboss(actor, 0x1C);
            break;
        case EVENT_A2_GET_TARGET_POINTS:
            if (!(actor)->unk7C_12 || flag_getValue(FLAG_377_JRL_LORD_WOO_FAK_FAK_DEFEATED)) {
                return 0;
            }
            if (data->unk92 == 0) {
                for (i = 0; i != 6; i++) {
                    if (data->unk1B[i] == 0) {
                        ml_vec3f_copy(B_808030B0_changlerboss, data->unk3C[i]);
                        event_setPointer(B_808030B0_changlerboss);
                        return 1;
                    }
                }
                return 0;
            }
            ml_vec3f_copy(B_808030B0_changlerboss, data->unk84);
            event_setPointer(B_808030B0_changlerboss);
            break;
        case EVENT_1F_ACTOR_PRE_DRAW:
            func_80800F14_changlerboss(actor, *(s32 *) &arg);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80800F14_changlerboss(Actor *actor, s32 param_1)
    {
        Unk80132ED0 *handle;
        AnglerbossMem *data;
        s32 value;
        s32 i;
        Actor *marker;

        data = actor_getAdditionalMem(actor, 0);
        value = 0;
        for (i = 1; i < 27; i++) {
            modelRender_setAppendageVisibility(i, data->unk0[i]);
        }
        actor_predrawMethod(actor);
        handle = data->local_3;
        if (handle != 0) {
            marker = actorList_getFromMarker(handle);
            if (marker->unk64_16)
                value = marker->unk54s;
        }
        func_800DF660(4, (value & 0xFFFF) | 0x30000, NULL, actor->alpha);
        func_800DF720(func_80100AC4(actor->unk60));
    }

void func_80800FEC_changlerboss(Actor *actor, GraphicsBuffers *param_1)
{
        AnglerbossMem *local_0;
        Unk80132ED0 *local_1;
        AnglerbossMem *local_2;
        local_2 = actor_getAdditionalMem(actor, 0);
        local_0 = local_2;
        if (local_2->unkA0 != 0) {
            actor_draw(actorList_getFromMarker(local_0->unkA0), param_1);
        }
        actor_drawWithPreDrawEvent(actor, param_1);
        local_1 = local_0->local_3;
        if (local_1 != 0) {
            _subaddieskeleton_entrypoint_2(actor->unk0, 0xB, actorList_getFromMarker(local_1)->position);
        }
    }

void func_80801070_changlerboss(Actor *actor, s32 param_1)
{
    AnglerbossMem *data;
    u32 hit_id;
    s32 boil_index;

    data = actor_getAdditionalMem(actor, 0);
    hit_id = actor->unk0->unk18_17;
    if (flag_getValue(FLAG_377_JRL_LORD_WOO_FAK_FAK_DEFEATED)) {
        if (actor->unk70_10 == 0x1A) {
            _subaddiedialog_entrypoint_11(actor->unk0, rand_iBounded(0, 3) + 0x103B, 0x144,
                                          actor->position, ZOOMBOX_SPRITE_B4_LORD_WOO_FAK_FAK);
            func_808012E0_changlerboss(actor, 0x1B);
        }
    } else {
        boil_index = hit_id - 1;
        if (data->unk92 == 0) {
            if (boil_index >= 0 && boil_index < 6 && !data->unk1B[boil_index]) {
                func_808015F4_changlerboss(actor, boil_index, 2);
                func_808012E0_changlerboss(actor, 9);
                data->unk24[boil_index] = 2.0f;
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_80802DAC_changlerboss);
                _subaddieaudioquick_entrypoint_2(actor, data->unk3C[boil_index],
                                                 D_80802F70_changlerboss);

                if (func_80801C50_changlerboss(actor) == 5) {
                    func_80109FE8(actor, 0);
                    func_808027F8_changlerboss(actor);
                    func_808021E4_changlerboss(actor, 0x1E, 0x30);
                }
            }
        } else if (hit_id == 8) {
            data->unk96--;
            if (!data->unk96) {
                func_80109FE8(actor, 0);
                func_808012E0_changlerboss(actor, 0x18);
                return;
            }
            if (data->unk96 == 5) {
                func_80109FE8(actor, 0);
                func_808027F8_changlerboss(actor);
                func_808021E4_changlerboss(actor, 0x1E, 0x30);
                func_808012E0_changlerboss(actor, 0x16);
                _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80802DAC_changlerboss);
                return;
            }
            if (data->unk96 == 3) {
                func_808012E0_changlerboss(actor, 0x14);
                data->local_1 = 3;
                return;
            }
            func_808012E0_changlerboss(actor, 0x16);
            _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80802DAC_changlerboss);
        }
    }
}

// Enters a new state and runs its entry actions.
void func_808012E0_changlerboss(Actor *actor, s32 state)
{
    AnglerbossMem *data;

    data = actor_getAdditionalMem(actor, 0);
    func_80102424(actor, state);
    switch (state) {
        case 2:
            _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80802DA0_changlerboss);
            func_800FDC28(1);
            func_808021E4_changlerboss(actor, 0, 48);
            func_80102424(actorList_getFromMarker(data->local_3), 2);
            return;
        case 3:
            _chintrotext_entrypoint_1(ASSET_18B9_DIALOG_BOSS_NAMES, 5, 1, 0);
            actor->unk58 = 4.0f;
            return;
        case 5:
            actor->unk58 = rand_fBounded(4.0f, 6.0f);
            return;
        case 6:
        case 14:
            if (ml_vec3f_distance_sq(actor->position, data->local_4[data->local_0].position) < 640000.0f) {
                data->local_0 ^= 1;
            }
            func_80109FE8(actor, 1);
            func_808018E8_changlerboss(actor);
            return;
        case 7:
        case 15:
            data->local_0 ^= 1;
            data->local_2 = 0.0f;
            return;
        case 13:
            actor->unk58 = rand_fBounded(2.0f, 3.0f);
            return;
        case 8:
            if (func_80801C50_changlerboss(actor) < 4) {
                data->local_1 = 2;
                return;
            }
            data->local_1 = 1;
            return;
        case 11:
            actor->unk58 = 2.0f;
            func_808027F8_changlerboss(actor);
            func_808021E4_changlerboss(actor, 28, 48);
            func_800D2770(0xFE, 0);
            return;
        case 12:
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_102B_DIALOG_LORD_WOO_FAK_FAK_BOILS_DESTROYED, 0x106, actor->position, ZOOMBOX_SPRITE_B4_LORD_WOO_FAK_FAK);
            return;
        case 17:
            actor->unk58 = 2.0f;
            return;
        case 19:
            data->local_1 = 1;
            return;
        case 22:
            func_80109FE8(actor, 0);
            return;
        case 20:
            actor->unk58 = rand_fBounded(1.5f, 2.5f);
            return;
        case 24:
            func_800FDC28(0);
            _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80802F80_changlerboss);
            func_808027F8_changlerboss(actor);
            func_808021E4_changlerboss(actor, 22, 56);
            return;
        case 25:
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1029_DIALOG_LORD_WOO_FAK_FAK_DEFEAT, 0x106, actor->position, ZOOMBOX_SPRITE_B4_LORD_WOO_FAK_FAK);
            return;
        case 26:
            func_80109FE8(actor, 1);
            actor->unk58 = rand_fBounded(5.0f, 8.0f);
            return;
        case 27:
        case 28:
            func_80109FE8(actor, 0);
    }
}

// Sets the state of one boil and updates its dependent flags.
void func_808015F4_changlerboss(Actor *actor, s32 boil, s32 state)
{
    AnglerbossMem *data;
    s32 j;
    s32 k;
    s32 flag;
    s32 val;

    data = actor_getAdditionalMem(actor, 0);
    data->unk1B[boil] = state;
    for (j = 0; j != 3; j++) {
        k = 0;
        if (j == state) {
            flag = 1;
        } else {
            flag = 0;
        }
        for (; D_80802F8C_changlerboss[boil][j][k] != -1; k++) {
            val = D_80802F8C_changlerboss[boil][j][k];
            data->unk0[val] = flag;
        }
    }
}

void func_808016A8_changlerboss(Actor *actor)
{
    s32 index;
    AnglerbossMem *data;
    data = actor_getAdditionalMem(actor, 0);
    while (1) {
        index = rand_iBounded(0, 6);
        if (data->unk1B[index] == 1) {
            break;
        }
    }

    func_808015F4_changlerboss(actor, index, 0);
}

void func_8080170C_changlerboss(Actor *actor, s32 dialog_id, s32 choice)
{
    AnglerbossMem *data;

    data = actor_getAdditionalMem(actor, 0);
    switch (dialog_id) {
        case ASSET_1027_DIALOG_LORD_WOO_FAK_FAK_MEET:
        case ASSET_1028_DIALOG_LORD_WOO_FAK_FAK_RETRY:
            func_800FDC28(5);
            func_80802288_changlerboss(actor);
            _plcamera_entrypoint_8(character_getActiveIndex());
            flag_setValueTrue(FLAG_1AF_HAS_ENTERED_LORD_WOO_FAK_FAK_FIGHT);
            _gcfrontend_entrypoint_9(0x26);
            func_808016A8_changlerboss(actor);
            func_808012E0_changlerboss(actor, 6);
            return;
        case ASSET_1029_DIALOG_LORD_WOO_FAK_FAK_DEFEAT:
            func_808012E0_changlerboss(actor, 0x1A);
            if (game_isReplayMinigame()) {
                func_80802288_changlerboss(actor);
                _gcfrontend_entrypoint_10();
                return;
            }
            actor_queueSpawnCall(actor, 3);
            flag_setValueTrue(FLAG_377_JRL_LORD_WOO_FAK_FAK_DEFEATED);
            return;
        case ASSET_102B_DIALOG_LORD_WOO_FAK_FAK_BOILS_DESTROYED:
            func_80802288_changlerboss(actor);
            data->unk92 = 1;
            func_808012E0_changlerboss(actor, 14);
            return;
        case ASSET_102A_DIALOG_LORD_WOO_FAK_FAK_FIRST_BOIL_HIT:
            func_80802288_changlerboss(actor);
            func_808016A8_changlerboss(actor);
            func_808012E0_changlerboss(actor, 6);
            func_80109FE8(actor, 1);
            return;
        case ASSET_1036_DIALOG_LORD_WOO_FAK_FAK_FIRST_EYE_HIT:
            func_80802288_changlerboss(actor);
            func_808012E0_changlerboss(actor, 19);
            func_80109FE8(actor, 1);
            return;
        case ASSET_1037_DIALOG_LORD_WOO_FAK_FAK_AFTER_DEFEAT_1:
        case ASSET_1038_DIALOG_LORD_WOO_FAK_FAK_AFTER_DEFEAT_2:
        case ASSET_1039_DIALOG_LORD_WOO_FAK_FAK_AFTER_DEFEAT_3:
        case ASSET_103A_DIALOG_LORD_WOO_FAK_FAK_AFTER_DEFEAT_4:
        case ASSET_103B_DIALOG_LORD_WOO_FAK_FAK_HIT_AFTER_DEFEAT_1:
        case ASSET_103C_DIALOG_LORD_WOO_FAK_FAK_HIT_AFTER_DEFEAT_2:
        case ASSET_103D_DIALOG_LORD_WOO_FAK_FAK_HIT_AFTER_DEFEAT_3:
            func_808012E0_changlerboss(actor, 26);
            return;
        case ASSET_103E_DIALOG_KAZOOIE_JRL_WOO_FAK_FAK_JIGGY_SPOTTED:
            data->unk12D = 1;
            return;
        case ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN:
            if (choice > 0) {
                _gcfrontend_entrypoint_11();
            } else {
                _gcfrontend_entrypoint_10();
            }
    }
}

void func_808018E8_changlerboss(Actor *actor)
{
    AnglerbossMem *data;

    data = actor_getAdditionalMem(actor, 0);
    ANGLERBOSS_DATA(actor)->unkC = 10.0f;
    if (data->unk12F != 0) {
        data->local_2 = 900.0f;
        return;
    }
    data->local_2 = 400.0f;
}

s32 func_80801948_changlerboss(Actor *actor)
{
    AnglerbossMem *approach;

    approach = actor_getAdditionalMem(actor, 0);
    ANGLERBOSS_DATA(actor)->unkC =
        func_800F15F8(ANGLERBOSS_DATA(actor)->unkC, approach->local_2, time_getDelta() * 600.0f);
    func_8010B990(actor, 6);
    if (ml_vec3f_distance_sq(actor->position,
                      approach->local_4[approach->local_0].position) <
        160000.0f) {
        if (approach->unk12F) {
            approach->unk12F = 0;
            approach->local_2 = 400.0f;
        }
        return 1;
    }
    return 0;
}

void func_80801A10_changlerboss(Actor *actor)
{
    AnglerbossMem *path;
    f32 angles[2];
    f32 dt;

    path = actor_getAdditionalMem(actor, 0);
    dt = time_getDelta();
    func_800F18FC(actor->position, path->local_4[path->local_0].position, angles);
    actor->unk50 = angles[0];
    actor->unk54 = angles[1];
    actor->rotation[1] = func_800F1FF0(actor->rotation[1], actor->unk54, 0.1f,
                                         dt + dt, dt * 60.0f);
    actor->rotation[0] = func_800F1FF0(actor->rotation[0], actor->unk50, 0.1f,
                                         dt + dt, dt * 60.0f);
    func_80102CF4(actor, 8.0f);
}

s32 func_80801AF0_changlerboss(Actor *actor)
{
    AnglerbossMem *aim;
    f32 angles[2];
    f32 dt;
    f32 target_pos[3];
    aim = actor_getAdditionalMem(actor, 0);
    dt = time_getDelta();
    character_getCoords(aim->unk128, target_pos);
    func_800F18FC(actor->position, target_pos, angles);
    actor->unk50 = angles[0];
    actor->unk54 = angles[1];
    actor->rotation[1] = func_800F1FF0(actor->rotation[1], actor->unk54, 0.1f,
                                         dt + dt, dt * 60.0f);
    actor->rotation[0] = func_800F1FF0(actor->rotation[0], actor->unk50, 0.1f,
                                         dt + dt, dt * 60.0f);
    return func_80102CF4(actor, 8.0f);
}

void func_80801BC8_changlerboss(Actor *actor)
{
    AnglerbossMem *data;
    data = actor_getAdditionalMem(actor, 0);
    if (actor->position[1] < data->unkEC.position[1]) {
        actor->position[1] += time_getDelta() * 120.0f;
        if (actor->position[1] > data->unkEC.position[1])
            actor->position[1] = data->unkEC.position[1];
    }
}

// Counts boils that are not yet popped (state != 2).
s32 func_80801C50_changlerboss(Actor *actor)
{
    AnglerbossMem *pieces;
    s32 count;
    s32 i;
    pieces = actor_getAdditionalMem(actor, 0);
    count = 0;
    for (i = 0; i < 6; i++) {
        if (pieces->unk1B[i] != 2)
            count++;
    }
    return count;
}

void func_80801CD8_changlerboss(Actor *actor)
{
    if (globalTimer_getTimeMasked(3) == 0) {
        actor_queueSpawnCall(actor, 2);
    }
}

void func_80801D0C_changlerboss(Actor *actor)
{
    AnglerbossMem *data;
    Actor *light;

    data = actor_getAdditionalMem(actor, 0);
    light = spawn_child_actor(PROP_298_DUMMY_JIGSAW, &actor);
    light->unk3C = actor->unk0;
    data->unkA0 = light->unk0;
    _subaddieDll_entrypoint_0(light);
    func_8010A800(light, 2);
    actor_disableCollision(light);
    light->unk64_16 = 0;
    _subaddieskeleton_entrypoint_2(actor->unk0, 0xB, light->position);
}

Actor *func_80801DA0_changlerboss(Actor *actor)
{
    AnglerbossMem *data;
    Actor *light;
    data = actor_getAdditionalMem(actor, 0);
    light = spawn_child_actor(PROP_45E_LORD_WOO_FAK_FAK_LIGHT, &actor);
    func_80102FDC(light, actor->scale);
    light->unk3C = actor->unk0;
    data->local_3 = light->unk0;
    if (_glcutDll_entrypoint_20() != 0) {
        func_80102424(light, 2);
    } else if (flag_getValue(FLAG_1AF_HAS_ENTERED_LORD_WOO_FAK_FAK_FIGHT) != 0) {
        func_80102424(light, 3);
    }
    return actor;
}

void func_80801E3C_changlerboss(Actor *actor)
{
    f32 target_pos[3];
    f32 mouth_pos[3];
    s32 pad;
    AnglerbossMem *data;
    Actor *flare;
    f32 speed;

    character_getCoords(((AnglerbossMem *) actor_getAdditionalMem(actor, 0))->unk128, target_pos);
    if (_subaddieskeleton_entrypoint_2(actor->unk0, 0xB, mouth_pos)) {
        data = actor_getAdditionalMem(actor, 0);
        flare = func_80108528(PROP_45F_LORD_WOO_FAK_FAK_FLARE, mouth_pos, 0, &actor);
        ml_getdiff_vec3f(ANGLERBOSSSHOT_DATA(flare)->unk10, target_pos, flare->position);
        flare->unk6C_0 = data->unk128;
        if (data->unk92 == 0) {
            speed = 1000.0f;
        } else {
            speed = ml_map_f(data->unk96, 1.0f, 3.0f, 2000.0f, 1500.0f);
            flare->unk64_20 = 1;
        }
        ml_vec3f_set_length(ANGLERBOSSSHOT_DATA(flare)->unk10, speed);
        flare->unk3C = actor->unk0;
    }
}

// Spawns three bubbles (0x460) around bone 10.
void func_80801F54_changlerboss(Actor *actor)
{
    f32 spawn_pos[3];
    f32 bone_pos[3];
    s32 i;
    Actor *bubble;
    _subaddieskeleton_entrypoint_2(actor->unk0, 10, bone_pos);
    for (i = 0; i < 3; i++) {
        ml_vec3f_copy(spawn_pos, bone_pos);
        ml_translateAngleDist_3D(spawn_pos, actor->rotation[0] + (rand_fBounded(-10.0f, 10.0f)),
                      actor->rotation[1] + (rand_fBounded(-10.0f, 10.0f)),
                      rand_fBounded(200.0f, 300.0f));
        bubble = func_80108528(PROP_460_LORD_WOO_FAK_FAK_BUBBLE, spawn_pos, 0, &actor);
        if (bubble) {
            ml_getdiff_vec3f(ANGLERBOSSSHOT_DATA(bubble)->unk10, bubble->position, bone_pos);
            ml_vec3f_set_length(ANGLERBOSSSHOT_DATA(bubble)->unk10, rand_fBounded(1000.0f, 1400.0f));
            bubble->unk3C = actor->unk0;
            func_80102FDC(bubble, rand_fBounded(0.8f, 1.2f));
        }
    }
}

void func_80802108_changlerboss(Actor *actor)
{
    AnglerbossMem *state;
    Unk80132ED0 *spawned_ref;
    Unk80132ED0 *boss_ref;
    f32 bone_pos[3];
    f32 *pos_ptr;
    Actor *spawned;

    state = actor_getAdditionalMem(actor, 0);
    boss_ref = actor->unk0;
    pos_ptr = NULL;
    actorMarker_mark_delete(state->unkA0);
    state->unkA0 = NULL;
    event_sendToActorByMarker(state->local_3, EVENT_2C_REMOVE, 0);
    state->local_3 = NULL;
    if (_subaddieskeleton_entrypoint_2(actor->unk0, 11, bone_pos)) {
        pos_ptr = bone_pos;
    }
    spawned_ref = func_800D10D4(JIGGY_25_JRL_BOSS_LORD_WOO_FAK_FAK, TYPE_1_JIGGY, pos_ptr, 0, 0);
    actor = actorList_getFromMarker(boss_ref);
    if (spawned_ref) {
        spawned = actorList_getFromMarker(spawned_ref);
        spawned->unk70_0 = 1;
        func_80802210_changlerboss(actor, spawned_ref, 25, 0x438);
    }
}

void func_808021E4_changlerboss(Actor *actor, s32 unk_1, s32 flags)
{
    func_80802210_changlerboss(actor, actor->unk0, unk_1, flags);
}

void func_80802210_changlerboss(Actor *actor, Unk80132ED0 *target, u32 unk_2, u32 flags)
{
    AnglerbossMem *state;

    state = actor_getAdditionalMem(actor, 0);
    if (state->unk12B) {
        _capod_entrypoint_14();
        flags |= 0x2000;
    }
    _capod_entrypoint_13(target, actor->unk0, unk_2, flags);
    state->unk12B = 1;
}

void func_80802288_changlerboss(Actor *actor)
{
    AnglerbossMem *state;

    state = actor_getAdditionalMem(actor, 0);
    if (state->unk12B != 0) {
        _capod_entrypoint_14();
        state->unk12B = 0;
    }
}

void func_808022C4_changlerboss(Actor *actor)
{
    s32 state_id;
    s32 count;
    AnglerbossMem *data;
    state_id = actor->unk70_10;
    if (state_id != 0xB && state_id != 0xC && state_id >= 5 && state_id < 0x19) {
        data = actor_getAdditionalMem(actor, 0);
        if (data->unk92 == 0) {
            count = func_80801C50_changlerboss(actor);
        } else {
            count = data->unk96;
        }
        func_800D2498(0xFE, count, 0);
    }
}

void func_80802340_changlerboss(Actor *actor)
{
    switch (func_801022E4(actor)) {
        case 0x3EC:
            if (func_80102320(actor, 0.25f, 0.8f) && rand_percentChance(0.15f)) {
                func_80802430_changlerboss(actor);
            }
            break;
        case 0x330:
            if (func_80102320(actor, 0.25f, 0.75f) && rand_percentChance(0.1f)) {
                func_80802430_changlerboss(actor);
            }
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80802FF8_changlerboss,
                                             0.4f);
            break;
        case 0x33F:
            if (func_80101E14(actor, 0.85f)) {
                func_80802430_changlerboss(actor);
            }
    }
}

void func_80802430_changlerboss(Actor *actor)
{
    f32 bone_pos[3];
    s32 particle_id;
    Emitter *emitter;
    f32 scale;
    if (actor->unk7C_12) {
        _subaddieskeleton_entrypoint_2(actor->unk0, 10, bone_pos);
        particle_id = rand_iBounded(1, 3);
        emitter = func_800B53A4(particle_id);
        scale = actor->scale * 1.3f;
        func_800BABB8(emitter, bone_pos, NULL, 1.0f, D_80803008_changlerboss);
        func_800BA568(emitter, (s16) (s32) (bone_pos[1] + 1000.0f));
        func_800BA7C4(emitter, 0.16f * scale, 0.3f * scale);
        func_800BA7FC(emitter, 0.45f * scale, 0.6f * scale);
        func_800BA994(emitter, -75, (s16) (s32) (actor->rotation[1] - 75.0f), 800, -35,
                      (s32) (actor->rotation[1] + 75.0f), 1000);
        func_800BA22C(emitter, particle_id);
    }
}

s32 func_808025AC_changlerboss(Actor *unk_0)
{
    s32 found;
    s32 result;
    found = func_8010D290(0x400);
    result = found;
    if (result == (-1)) {
        result = character_getActiveIndex();
    }
    return result;
}

void func_808025EC_changlerboss(Actor *actor)
{
    s32 i;
    AnglerbossMem *state;
    state = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < 6; i++) {
        _subaddieskeleton_entrypoint_2(actor->unk0, D_80803054_changlerboss[i],
                                       state->unk3C[i]);
    }
    _subaddieskeleton_entrypoint_2(actor->unk0, 0xC, state->unk84);
}

void func_80802680_changlerboss(Actor *actor)
{
    f32 spawn_pos[3];
    f32 dt;
    f32 scale;
    AnglerbossMem *state;
    Emitter *emitter;
    s32 i;
    dt = time_getDelta();
    state = actor_getAdditionalMem(actor, 0);
    func_80103DFC(actor, spawn_pos);
    spawn_pos[1] -= 600.0f;
    for (i = 0; i < 6; i++) {
        if (state->unk24[i] > 0.0f) {
            scale = ml_map_f(state->unk24[i], 0.0f, 2.0f, 0.75f, 1.0f);
            state->unk24[i] -= dt;
            emitter = func_800B53A4(1);
            func_800BABB8(emitter, state->unk3C[i], spawn_pos, scale, D_80803060_changlerboss);
            func_800BA22C(emitter, 1);
        }
    }
}

void func_808027F8_changlerboss(Actor *actor)
{
    f32 vec[3];
    f32 value;
    ml_vec3f_clear(vec);
    value = func_80102D78(actor, vec);
    actor->unk54 = value;
    actor->rotation[1] = value;
    actor->unk50 = 0.0f;
    actor->rotation[0] = 0.0f;
}

void func_80802844_changlerboss(Actor *actor)
{
    actor->unk58 = 0.4f;
    actor->unk7A_14 = 2;
    actor->unk54s = light_createNew();
}

void func_80802888_changlerboss(Actor *actor)
{
    s32 color[3];
    f32 scale;
    s32 faded_color[3];
    s32 done;
    f32 fade;
    f32 faded_scale;
    f32 unk_0;

    switch (actor->unk70_10) {
        case 1:
            scale = actor->scale * 0.3f;
            actor->unk64_16 = 0;
            func_800F2F60(color, D_80803098_changlerboss, 0.3f);
            func_800C8E54(actor->unk54s, scale * 400.0f, scale * 1000.0f);
            light_setColors(actor->unk54s, color);
            break;
        case 2:
            done = timer_reachedZero(&actor->unk58);
            fade = func_800F12D4(actor->unk58, 0.0f, 0.4f, 1.0f, 0.3f);
            faded_scale = actor->scale * fade;
            actor->unk64_16 = 1;
            func_800F2F60(faded_color, D_80803098_changlerboss, fade);
            func_800C8E54(actor->unk54s, faded_scale * 400.0f, faded_scale * 1000.0f);
            light_setColors(actor->unk54s, faded_color);
            _subaddiefade_entrypoint_1(actor, (s32) (fade * 255.0f));
            if (done) {
                func_80101FDC(actor, 3);
            }
            break;
        case 3:
            scale = actor->scale;
            actor->unk64_16 = 1;
            func_800C8E54(actor->unk54s, scale * 400.0f, scale * 1000.0f);
            light_setColors(actor->unk54s, D_80803098_changlerboss);
    }
    if (actor->unk54s) {
        light_setPosition(actor->unk54s, actor->position);
    }
}

// Message 0x2C: fade the lure light out.
s32 func_80802A90_changlerboss(Actor *actor, s32 msg, s32 param_2)
{
    s32 light;

    if (msg == EVENT_2C_REMOVE) {
        light = actor->unk54s;
        if (light != 0) {
            actor->unk54s =
                _chlightfader_entrypoint_1(light, 1.0f, 3);
        }
        _subaddiefade_entrypoint_3(actor);
        func_80101FDC(actor, 4);
    } else {
        return 0;
    }
    return 1;
}
