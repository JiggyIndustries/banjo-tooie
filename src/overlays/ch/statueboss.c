#include "common.h"
#include "ca/pod.h"
#include "ch/appearfx.h"
#include "ch/baddiesetup.h"
#include "ch/exploder.h"
#include "ch/introtext.h"
#include "core1/trig.h"
#include "core1/bamotor.h"
#include "ba/activeplayer.h"
#include "core2/anim/anim_defrag.h"
#include "core2/model/volumelist.h"
#include "core2/model/modelbin.h"
#include "core2/particle/particle.h"
#include "core2/sfx/source.h"
#include "core2/hudtimer.h"
#include "core2/collectable.h"
#include "core2/huditem.h"
#include "core2/gamestate.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/model/modelRender.h"
#include "core2/anim/boneoverride.h"
#include "core2/nc/camera_motor2.h"
#include "core2/actor_cubepropsystem.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/float_asm.h"
#include "core2/character.h"
#include "core2/musicplayer.h"
#include "core2/theme.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"
#include "core2/actormodel.h"
#include "core2/actorlist.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actorplayer.h"
#include "core2/rand.h"
#include "gc/frontend.h"
#include "gl/cutDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiecustomhits.h"
#include "su/baddiedialog.h"
#include "su/baddiefind.h"
#include "su/baddiemarker.h"
#include "su/baddieskeleton.h"
#include "su/deflect.h"
#include "su/coaster.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
} StatuebossDartData;

#define STATUEBOSSDART_DATA(a) ((StatuebossDartData *) (a)->actorData)

extern Unk800CD6B4 *_chstatueboss_entrypoint_1(void);
typedef struct {
    /* 0x0 */ s32 state;
    /* 0x4 */ f32 timer;
    /* 0x8 */ f32 offset;
} StatueJoint;
typedef struct {
    /* 0x000 */ u8 states[24];
    /* 0x018 */ f32 timers[22];
    /* 0x070 */ f32 unk70[5];
    /* 0x084 */ s16 phase;
    /* 0x086 */ s16 unk86;
    /* 0x088 */ s16 unk88;
    /* 0x08A */ s16 unk8A;
    /* 0x08C */ Unk80132ED0 *unk8C;
    /* 0x090 */ f32 position[3];
    /* 0x09C */ f32 angle;
    /* 0x0A0 */ StatueJoint joints[6];
    /* 0x0E8 */ f32 unkE8[3];
    /* 0x0F4 */ MarkerRecord unkF4;
    /* 0x10C */ MarkerRecord unk10C[4];
    /* 0x16C */ MarkerRecord unk16C[4];
    /* 0x1CC */ u8 unk1CC;
    /* 0x1CD */ u8 unk1CD;
    /* 0x1CE */ u8 unk1CE;
    /* 0x1CF */ u8 unk1CF;
    /* 0x1D0 */ u8 unk1D0;
    /* 0x1D1 */ u8 pad1D1[3];
} StatuebossMem;
typedef struct {
    f32 values[6];
} StatueAudioTimes;
typedef struct {
    f32 values[5];
} StatueAudioValues;
void func_80800BE0_chstatueboss(Actor *actor);
void func_80801640_chstatueboss(Actor *param_0, s32 param_1, s32 param_2);
void func_80800DA8_chstatueboss(Actor *actor, s32 state);
void func_808010A0_chstatueboss(Actor *actor, s32 dialog_id, s32 arg);
void func_80801804_chstatueboss(Actor *actor, s32 check_hit);
void func_80801AF0_chstatueboss(Actor *actor);
void func_80801CA0_chstatueboss(Actor *actor);
void func_80801ECC_chstatueboss(Actor *actor);
void func_80802144_chstatueboss(Actor *actor);
void func_8080232C_chstatueboss(Actor *actor);
void func_80801A6C_chstatueboss(Actor *param_0, f32 param_1);
void func_80801448_chstatueboss(Actor *actor);
void func_8080124C_chstatueboss(Actor *actor);
void func_808011B4_chstatueboss(Actor *actor);
void func_80802268_chstatueboss(Actor *actor);
void func_808020EC_chstatueboss(Actor *actor);
void func_80801F74_chstatueboss(Actor *actor);
void func_80801518_chstatueboss(Actor *actor, Unk80132ED0 *hit_arg);
void func_80801320_chstatueboss(Actor *actor);
void func_80801E90_chstatueboss(Actor *actor);
void func_80801E24_chstatueboss(Actor *actor, s32 param_1, s32 flags);

void func_80800298_chstatueboss(Actor *actor);
void func_80800B74_chstatueboss(Actor *actor, GraphicsBuffers *arg);
void func_8080000C_chstatueboss(Actor *actor);
s32 func_80800934_chstatueboss(Actor *actor, s32 msg, s32 arg);
s32 func_80801724_chstatueboss(Unk80132ED0 *obj, f32 *param_1, f32 param_2, f32 *param_3, s32 param_4);

s16 D_808025C0_chstatueboss[5][6] = {0x8,  0x9, 0xA,  0xB,  0xC,  -0x1, 0xD, 0xE, 0xF,  0x10,
                                     -0x1, 0x0, 0x11, 0x12, 0x13, -0x1, 0x0, 0x0, 0x14, 0x15,
                                     -0x1, 0x0, 0x0,  0x0,  0x0,  0x0,  0x0, 0x0, 0x0,  0x0};
s16 D_808025FC_chstatueboss[5][4] = {-0x1, 0x0, 0x0, 0x0, 0x4, -0x1, 0x0, 0x0, 0x5, 0x6,
                                     -0x1, 0x0, 0x7, 0x8, 0x9, -0x1, 0x0, 0x0, 0x0, 0x0};
s16 D_80802624_chstatueboss[6] = {0x3, 0x4, 0x5, 0x6, 0x7, 0x0};
f32 D_80802630_chstatueboss[5] = {3e+01f, -5e+01f, 7e+01f, -9e+01f, 1.1e+02f};
s16 D_80802644_chstatueboss[4] = {4, 4, 4, 4};
f32 D_8080264C_chstatueboss[4] = {0.0f, 2.4e+03f, 2.8e+03f, 3.2e+03f};
s16 D_8080265C_chstatueboss[6] = {0x35, 0x41, 0x40, 0x50, 0x51, 0x4F};
s16 D_80802668_chstatueboss[4] = {19, SFX_4AC_SHOOT, 2, 0};
ActorAnimation D_80802670_chstatueboss[27] = {
    {0.0f, 0, 0},
    {2.5f, ASSET_309_ANIM_TARGITZAN_INTRO, 68},
    {2.5f, ASSET_309_ANIM_TARGITZAN_INTRO, 68},
    {2.5f, ASSET_309_ANIM_TARGITZAN_INTRO, 2},
    {3.6f, ASSET_30A_ANIM_TARGITZAN_IDLE, 1},
    {5.0f, ASSET_303_ANIM_TARGITZAN_INTRO_2, 514},
    {3.6f, ASSET_304_ANIM_TARGITZAN_IDLE_2, 1},
    {1.2f, ASSET_305_ANIM_TARGITZAN_LOSE_SECTION_1, 68},
    {1.2f, ASSET_305_ANIM_TARGITZAN_LOSE_SECTION_1, 2},
    {3.6f, ASSET_320_ANIM_TARGITZAN_SPIN_1, 1},
    {3.6f, ASSET_304_ANIM_TARGITZAN_IDLE_2, 1},
    {1.1f, ASSET_306_ANIM_TARGITZAN_LOSE_SECTION_2, 68},
    {1.1f, ASSET_306_ANIM_TARGITZAN_LOSE_SECTION_2, 2},
    {3.6f, ASSET_321_ANIM_TARGITZAN_SPIN_2, 1},
    {3.6f, ASSET_320_ANIM_TARGITZAN_SPIN_1, 1},
    {1.0f, ASSET_307_ANIM_TARGITZAN_LOSE_SECTION_3, 68},
    {1.0f, ASSET_307_ANIM_TARGITZAN_LOSE_SECTION_3, 2},
    {3.6f, ASSET_322_ANIM_TARGITZAN_SPIN_3, 1},
    {3.6f, ASSET_321_ANIM_TARGITZAN_SPIN_2, 1},
    {1.0f, ASSET_308_ANIM_TARGITZAN_LOSE_SECTION_4, 68},
    {1.0f, ASSET_308_ANIM_TARGITZAN_LOSE_SECTION_4, 2},
    {3.6f, ASSET_30A_ANIM_TARGITZAN_IDLE, 1},
    {3.6f, ASSET_322_ANIM_TARGITZAN_SPIN_3, 1},
    {3.6f, ASSET_30A_ANIM_TARGITZAN_IDLE, 1},
    {3.3f, ASSET_30B_ANIM_TARGITZAN_DIE, 2},
    {0.0f, 0, 0},
    {3.6f, ASSET_304_ANIM_TARGITZAN_IDLE_2, 1},
};
ActorData D_80802748_chstatueboss = {MARKER_1BC_TARGITZAN, PROP_447_TARGITZAN, ASSET_7F4_MODEL_TARGITZAN, 1, D_80802670_chstatueboss, func_80800298_chstatueboss, func_80105834,
    func_80800B74_chstatueboss, 0, 0x752F, 0.0f, 0, 0, {{0, 1376}}, NULL, func_80108ED0,
    0x1D4, 0, func_8080000C_chstatueboss, actor_new, {{-32640, 1026}}, func_80800934_chstatueboss,
    NULL};
s16 D_80802790_chstatueboss[14] = {19, SFX_4CC_MOVE_STOP, 13, 243, 268, 2, 0, 0, 19, SFX_4F9_UNKNOWN, 10, 192, 2, 0};
f32 D_808027AC_chstatueboss[5] = {0.1f, 0.22f, 0.35f, 0.5f, -1.0f};
s16 D_808027C0_chstatueboss[4] = {0xA, 0xE, 0x12, 0x16};
s16 D_808027C8_chstatueboss[6] = {19, SFX_4F9_UNKNOWN, 10, 217, 2, 0};
s16 D_808027D4_chstatueboss[6] = {0x2A, 0x2E, 0x36, 0x42, 0x52, 0x0};
s16 D_808027E0_chstatueboss[4] = {0x8, 0xC, 0x10, 0x14};
Unk800CD6B4 D_808027E8_chstatueboss = {NULL, NULL, NULL, func_80801724_chstatueboss};
s16 D_808027F8_chstatueboss[6] = {19, SFX_4AD_MOVE_LOOP, 22, 25000, 2, 0};
StatueAudioTimes D_80802804_chstatueboss = {{0.4f, 0.61f, 0.76f, 0.87f, 0.99f, -1.0f}};
StatueAudioValues D_8080281C_chstatueboss = {{0.7f, 0.6f, 0.55f, 0.5f, 0.5f}};
StatueAudioValues D_80802830_chstatueboss = {{32000.0f, 30000.0f, 28000.0f, 26000.0f, 25000.0f}};
s16 D_80802844_chstatueboss[6] = {19, SFX_4BA_UNKNOWN, 2, 29, 30, 0};
s16 D_80802850_chstatueboss[6] = {19, SFX_4F9_UNKNOWN, 10, 192, 2, 0};
s16 D_8080285C_chstatueboss[28] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 43, 768, 1024, 34, 640, 896, 1152, 1408, 21, 0, 153, 25, 0, 7, 45, 100, 150, 31,
    -8537, 28928, 11, 150, 200, 100, 10, 0
};
s16 D_80802894_chstatueboss[6] = {19, SFX_413_EXPLOSION_1, 24, 2, 0, 0};

void func_80801AC4_chstatueboss(Actor *param_0, s32 param_1);

void func_80801C78_chstatueboss(Actor *param_0);

ActorData* chstatueboss_entrypoint_0(void)
{
    return &D_80802748_chstatueboss;
}
void func_8080000C_chstatueboss(Actor *actor)
{
    StatuebossMem *data;
    s32 i;
    s32 unk_0;
    data = actor_getAdditionalMem(actor, 0);
    if (flag_getValue(FLAG_36F_MT_TARGITZAN_DEFEATED) && !_glcutDll_entrypoint_20()) {
        _chintrotext_entrypoint_2(1);
        actor_mark_delete(actor);
        return;
    }
    func_80800BE0_chstatueboss(actor);
    func_80109F08(actor, 0x41);
    data->unk8A = 0;
    data->unk88 = data->unk8A;
    for (i = 0; i < 4; i++) {
        _subaddiemarker_entrypoint_1(actor, PROP_154_POINT_A_UNKNOWN, i + 0x32,
                                     &data->unk10C[i], 1);
    }
    _subaddiemarker_entrypoint_1(actor, PROP_320_POINT_B_UNKNOWN, 0x32, (&data->unkF4), 1);
    _subaddiemarker_entrypoint_1(actor, PROP_320_POINT_B_UNKNOWN, 0x33, data->unk16C, 4);
    unk_0 = character_getActiveIndex();
    if (_glcutDll_entrypoint_20()) {
        for (i = 0; i != 4; i++) {
            func_80801640_chstatueboss(actor, i, 1);
        }
        func_80102424(actor, 0x1A);
        return;
    }
    if (!flag_getValue(FLAG_088_HAS_ENTERED_TARGITZAN_FIGHT)) {
        func_800F608C(unk_0, 1);
        func_800F497C(unk_0);
        func_800F49A8(unk_0, 1);
        func_800F49D4(unk_0, actor_sendGotoDone, actor->unk0);
        func_800F4A58(unk_0, data->unkF4.position, 130.0f);
        data->unk1CD = 1;
        _capod_entrypoint_13(actor->unk0, 0, 0xC, 0x20);
        _chintrotext_entrypoint_2(1);
        return;
    }
    for (i = 0; i != 4; i++) {
        func_80801640_chstatueboss(actor, i, 1);
    }
    func_800F608C(unk_0, 1);
    func_800F8294(unk_0, data->unkF4.position);
    func_800F497C(unk_0);
    func_80800DA8_chstatueboss(actor, 6);
    _subaddiedialog_entrypoint_11(actor->unk0, ASSET_F41_DIALOG_TARGITZAN_RETURN, 6, actor->position, ZOOMBOX_SPRITE_B2_TARGITZAN);
    actor_queueSpawnCall(actor, 3);
    actor_queueSpawnCall(actor, 4);
    data->unk1CC = 1;
    data->unk1CD = 1;
    _capod_entrypoint_13(actor->unk0, 0, 0x12, 0x30);
    func_800FDC28(1);
}

// Per-frame state machine.
void func_80800298_chstatueboss(Actor *actor)
{
    extern f32 D_808027AC_chstatueboss[5];

    StatuebossMem *data;
    s32 unk_0;
    s32 spin_mode;
    s32 unk_1;
    f32 ground_pos[3];
    f32 bone_pos[3];

    data = actor_getAdditionalMem(actor, 0);
    unk_0 = 0;
    spin_mode = 0;
    unk_1 = 0;

    _sudeflect_entrypoint_1(actor->position, 400.0f, -100.0f, 550.0f, 2);

    if ((s32) actor->unk70_10 >= 7) {
        func_800D2498(0xF3, 0x10 - data->unk8A, 0);
    }

    if (!collectable_isCollected(JIGGY_1_MT_BOSS_TARGITZAN, TYPE_1_JIGGY)) {
        if (_subaddieskeleton_entrypoint_2(actor->unk0, 0xA, ground_pos)) {
            if (ground_pos[1] < actor->position[1]) {
                ground_pos[1] = actor->position[1];
            }

            func_800D1254(JIGGY_1_MT_BOSS_TARGITZAN, TYPE_1_JIGGY, ground_pos);
        }
    }

    switch (actor->unk70_10) {
        case 1:
            if (!flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTRO_TEXT)) {
                if (data->unk1D0 == 0) {
                    data->unk1D0 = 1;

                    _subaddiedialog_entrypoint_11(actor->unk0, ASSET_F43_DIALOG_TARGITZAN_ARENA_ENTER, 0x44, actor->position,
                                                  ZOOMBOX_SPRITE_B2_TARGITZAN);
                }
            }

            if (data->unk1CF != 0 && data->unk1CE != 0) {
                func_800F82D4(character_getActiveIndex(), 0);
                func_80800DA8_chstatueboss(actor, 2);
            }

            break;

        case 3:
            if (func_80101E14(actor, 0.1f)) {
                func_80801C78_chstatueboss(actor);
            }

            func_80801A6C_chstatueboss(actor, 0.35f);

            if (func_80101DDC(actor)) {
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_F33_DIALOG_TARGITZAN_INTRO_1, 6, actor->position, ZOOMBOX_SPRITE_B2_TARGITZAN);

                func_80800DA8_chstatueboss(actor, 4);
            }
            break;

        case 5:
            if (_subaddieaudioquick_entrypoint_4(actor, actor->position,
                                                 D_80802790_chstatueboss,
                                                 D_808027AC_chstatueboss)) {
                func_800E15CC(0, 10.0f, 0.8f);
                func_80018820(0, 2.0f, 0.25f);
            }

            unk_1 = func_80102320(actor, 0.6f, 0.99f);

            func_80801AC4_chstatueboss(actor, unk_1);

            if (func_80101DDC(actor)) {
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_F34_DIALOG_TARGITZAN_INTRO_2, 6, actor->position, ZOOMBOX_SPRITE_B2_TARGITZAN);

                func_80800DA8_chstatueboss(actor, 6);
            }
            break;

        case 4:
        case 6:
        case 23:
            func_80801AF0_chstatueboss(actor);
            break;

        case 7:
            if (_subaddieskeleton_entrypoint_0(actor, 0x2D, bone_pos)) {
                ml_translateAngleDist(bone_pos, func_800F1DF4(bone_pos, actor->position), 120.0f);
                _sudeflect_entrypoint_0(bone_pos, 0.0f, 250.0f, 2);
            }

            if (_subaddieskeleton_entrypoint_0(actor, 0x2C, bone_pos)) {
                ml_translateAngleDist(bone_pos, func_800F1DF4(bone_pos, actor->position), 120.0f);
                _sudeflect_entrypoint_0(bone_pos, 0.0f, 250.0f, 2);
            }

            spin_mode = 1;
            unk_0 = 1;
            break;

        case 8:
            func_80801A6C_chstatueboss(actor, 0.65f);

            if (func_80101DDC(actor)) {
                func_80800DA8_chstatueboss(actor, 9);
            }
            break;

        case 9:
            func_80801AF0_chstatueboss(actor);
            spin_mode = 2;

            if (_subaddiefind_entrypoint_2(PROP_112_WARRIOR_BADDY, 0) == 0) {
                func_80801C78_chstatueboss(actor);
                func_80800DA8_chstatueboss(actor, 0xB);
            }
            break;

        case 11:
            spin_mode = 1;
            unk_0 = 1;
            break;

        case 12:
            func_80801A6C_chstatueboss(actor, 0.7f);

            if (func_80101DDC(actor)) {
                func_80800DA8_chstatueboss(actor, 0xD);
            }
            break;

        case 13:
            func_80801AF0_chstatueboss(actor);
            spin_mode = 2;

            if (_subaddiefind_entrypoint_2(PROP_112_WARRIOR_BADDY, 0) == 0) {
                func_80801C78_chstatueboss(actor);
                func_80800DA8_chstatueboss(actor, 0xF);
            }
            break;

        case 15:
            spin_mode = 1;
            unk_0 = 1;
            break;

        case 16:
            func_80801A6C_chstatueboss(actor, 0.7f);

            if (func_80101DDC(actor)) {
                func_80800DA8_chstatueboss(actor, 0x11);
            }
            break;

        case 17:
            func_80801AF0_chstatueboss(actor);
            spin_mode = 2;

            if (_subaddiefind_entrypoint_2(PROP_112_WARRIOR_BADDY, 0) == 0) {
                func_80801C78_chstatueboss(actor);
                func_80800DA8_chstatueboss(actor, 0x13);
            }
            break;

        case 19:
            spin_mode = 1;
            unk_0 = 1;
            break;

        case 20:
            func_80801A6C_chstatueboss(actor, 0.85f);

            if (func_80101DDC(actor)) {
                func_80800DA8_chstatueboss(actor, 0x15);
            }
            break;

        case 21:
            func_8080232C_chstatueboss(actor);
            func_80801AF0_chstatueboss(actor);
            spin_mode = 2;

            if (_subaddiefind_entrypoint_2(PROP_112_WARRIOR_BADDY, 0) == 0) {
                func_80800DA8_chstatueboss(actor, 0x17);
            }
            break;

        case 24:
            func_8080232C_chstatueboss(actor);

            if (func_800CEAD0(0)) {
                func_800E15CC(0, 30.0f, 0.8f);
                func_80018820(0, 3.0f, 0.25f);

                _chbaddiesetup_entrypoint_5(
                    (void (*)()) _chbaddiesetup_entrypoint_10, 5, *(s32 *) &actor->position[0],
                    *(s32 *) &actor->position[1], *(s32 *) &actor->position[2],
                    *(s32 *) &actor->rotation[1]);

                _chexploder_entrypoint_5(actor, 0x7CC, actor->position,
                                         data->unk70[4], actor->scale, 0);

                actor_queueSpawnCall(actor, 2);
                flag_setValueTrue(FLAG_36F_MT_TARGITZAN_DEFEATED);
                func_800FDC28(0);
            }
            break;

        case 25:
            if (timer_reachedZero(&actor->unk58)) {
                _gcfrontend_entrypoint_10();
            }
            break;

        case 10:
        case 14:
        case 18:
        case 22:
            spin_mode = 2;
            break;

        case 26:
            func_80801AF0_chstatueboss(actor);
    }

    switch (spin_mode) {
        case 1:
            func_808011B4_chstatueboss(actor);
            break;
        case 2:
            func_8080124C_chstatueboss(actor);
    }

    if (unk_1 == 0) {
        unk_1 = (spin_mode == 1);
    }

    func_80801AC4_chstatueboss(actor, unk_1);
    func_80801804_chstatueboss(actor, unk_0);
    func_80801448_chstatueboss(actor);
}

// Message handler.
s32 func_80800934_chstatueboss(Actor *actor, s32 msg, s32 arg)
{
    StatuebossMem *data;
    data = actor_getAdditionalMem(actor, 0);
    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_808010A0_chstatueboss(actor, ((s16 *) &arg)[0], ((s16 *) &arg)[1]);
            break;
        case EVENT_40_ACTOR_KILLED:
            func_80801518_chstatueboss(actor, *(Unk80132ED0 **) &arg);
            break;
        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg == 0x10) {
                func_80800DA8_chstatueboss(actor, 3);
                return 4;
            }
            return 3;
        case EVENT_3D_SPAWN_QUEUE_CALL:
            switch (arg) {
                case 0:
                    func_80801ECC_chstatueboss(actor);
                    break;
                case 1:
                    func_80802144_chstatueboss(actor);
                    break;
                case 2:
                    func_80801F74_chstatueboss(actor);
                    break;
                case 3:
                    func_808020EC_chstatueboss(actor);
                    break;
                case 4:
                    func_80802268_chstatueboss(actor);
            }
            break;
        case EVENT_90_EXPLODER_CREATED:
            func_80801CA0_chstatueboss(actor);
            break;
        case EVENT_32_PLAYER_GOTO_DONE:
            data->unk1CE = 1;
            func_800F82D4(character_getActiveIndex(), 2);
            break;
        case EVENT_96_PLAYER_RESPAWN:
            if (!game_isReplayMinigame()) {
                return 0;
            }
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN, 0x146, actor->position, ZOOMBOX_SPRITE_B2_TARGITZAN);
            break;
        case EVENT_9F_PLAYER_DIED:
            func_800FDC28(0);
            func_80800DA8_chstatueboss(actor, D_808027C0_chstatueboss[data->phase]);
            break;
        case EVENT_9C_ACTOR_PRE_SKELETON:
            func_80801320_chstatueboss(actor);
            break;
        case EVENT_95_ACTOR_SPAWNED:
            _subaddiecustomhits_entrypoint_0(actor, &_chstatueboss_entrypoint_1);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80800B74_chstatueboss(Actor *actor, GraphicsBuffers *arg)
{
    StatuebossMem *data;
    s32 i;
    data = actor_getAdditionalMem(actor, 0);
    for (i = 1; i < 0x16; i++) {
        modelRender_setAppendageVisibility(i, data->states[i]);
    }

    actor_draw(actor, arg);
}

// Resets the section states and timers.
void func_80800BE0_chstatueboss(Actor *actor)
{
    StatuebossMem *data;
    s32 i;
    s32 section;
    s32 part;

    data = actor_getAdditionalMem(actor, 0);
    for (i = 0; i != 4; i++)
        func_80801640_chstatueboss(actor, i, 0);
    func_80801640_chstatueboss(actor, 4, 1);
    for (section = 0; section < 4; section++) {
        for (i = 0; D_808025C0_chstatueboss[section][i] != -1; i++) {
            part = D_808025C0_chstatueboss[section][i];
            data->states[part] = 2;
        }
    }
    for (i = 0; i < 5; i++)
        data->unk70[i] = 0.0f;
    for (i = 0; i < 6; i++) {
        data->joints[i].state = 0;
        data->joints[i].timer = 0.0f;
        data->joints[i].offset = 0.0f;
    }
    for (i = 1; i < 22; i++)
        data->timers[i] = 0.0f;
    data->phase = 0;
}

void func_80800D30_chstatueboss(Actor *actor)
{
    StatuebossMem *data;
    s32 phase;
    s32 i;
    s32 part;
    data = actor_getAdditionalMem(actor, 0);
    phase = data->phase;
    i = 0;
    while (D_808025C0_chstatueboss[phase][i] != -1) {
        part = D_808025C0_chstatueboss[phase][i];
        data->states[part] = 1;
        i++;
    }
}

void func_80800DA8_chstatueboss(Actor *actor, s32 state)
{
    s32 i;
    StatuebossMem *data;

    data = actor_getAdditionalMem(actor, 0);
    func_80102424(actor, state);
    switch (state) {
        case 2:
            func_80801E24_chstatueboss(actor, 16, 48);
            event_sendToActorsOfType(PROP_450_MT_TARGITZAN_TEMPLE_BOSS_DOOR, EVENT_08_DEACTIVATE, 0);
            return;
        case 3:
            func_80801E24_chstatueboss(actor, 0, 48);
            actor_queueSpawnCall(actor, 3);
            func_800FDC28(1);
            return;
        case 5:
            for (i = 0; i != 4; i++) {
                func_80801640_chstatueboss(actor, i, 1);
            }
            _chintrotext_entrypoint_1(ASSET_18B9_DIALOG_BOSS_NAMES, 4, 1, 0);
            func_80801E24_chstatueboss(actor, 6, 48);
            event_sendToActorsOfType(PROP_449_TARGITZAN_DART_BARRIER, EVENT_07_ACTIVATE, 0);
            actor_queueSpawnCall(actor, 4);
            return;
        case 8:
            data->unk88 = 0;
            data->phase = 1;
            _chexploder_entrypoint_5(actor, 0x7C8, actor->position, data->unk70[0],
                                     actor->scale, 0);
            return;
        case 12:
            data->unk88 = 0;
            data->phase = 2;
            _chexploder_entrypoint_5(actor, 0x7C9, actor->position, data->unk70[1],
                                     actor->scale, 0);
            return;
        case 16:
            data->unk88 = 0;
            data->phase = 3;
            _chexploder_entrypoint_5(actor, 0x7CA, actor->position, data->unk70[2],
                                     actor->scale, 0);
            return;
        case 9:
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_F35_DIALOG_TARGITZAN_FIRST_SECTION_DESTROYED, 6, actor->position, ZOOMBOX_SPRITE_B2_TARGITZAN);
            func_80801E24_chstatueboss(actor, 10, 48);
        case 13:
        case 17:
        case 21:
            actor_queueSpawnCall(actor, 1);
            return;
        case 7:
            func_800FDC28(2);
            flag_setValueTrue(FLAG_088_HAS_ENTERED_TARGITZAN_FIGHT);
            _gcfrontend_entrypoint_9(0x23);
            func_80801E90_chstatueboss(actor);
        case 11:
        case 15:
        case 19:
            actor_enableCollision(actor);
            func_80800D30_chstatueboss(actor);
            return;
        case 20:
            data->unk88 = 0;
            actor_disableCollision(actor);
            _chexploder_entrypoint_5(actor, 0x7CB, actor->position, data->unk70[3],
                                     actor->scale, 0);
            return;
        case 23:
            func_80801E24_chstatueboss(actor, 20, 48);
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_F36_DIALOG_TARGITZAN_DEFEAT, 6, actor->position, ZOOMBOX_SPRITE_B2_TARGITZAN);
            return;
        case 24:
            _subaddieaudioquick_entrypoint_2(actor, actor->position, D_808027C8_chstatueboss);
            func_800CE88C(0, 1);
            func_800CE8D8(0, 3.0f, 3);
            return;
        case 25:
            actor->unk64_16 = 0;
            actor->unk58 = 6.0f;
    }
}

void func_808010A0_chstatueboss(Actor *actor, s32 dialog_id, s32 arg)
{
    StatuebossMem *data;

    data = actor_getAdditionalMem(actor, 0);
    switch (dialog_id) {
        case ASSET_F33_DIALOG_TARGITZAN_INTRO_1:
            func_80800DA8_chstatueboss(actor, 5);
            break;
        case ASSET_F41_DIALOG_TARGITZAN_RETURN:
            func_80800DA8_chstatueboss(actor, 7);
            break;
        case ASSET_F34_DIALOG_TARGITZAN_INTRO_2:
            func_80800DA8_chstatueboss(actor, 7);
            break;
        case ASSET_F36_DIALOG_TARGITZAN_DEFEAT:
            func_80801E90_chstatueboss(actor);
            func_80800DA8_chstatueboss(actor, 24);
            break;
        case ASSET_F43_DIALOG_TARGITZAN_ARENA_ENTER:
            data->unk1CF = 1;
            break;
        case ASSET_F35_DIALOG_TARGITZAN_FIRST_SECTION_DESTROYED:
            func_80801E90_chstatueboss(actor);
            break;
        case ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN:
            if (arg > 0)
                _gcfrontend_entrypoint_11();
            else
                _gcfrontend_entrypoint_10();
    }
}

int func_808011A0_chstatueboss(s32 index)
{
    return D_808027D4_chstatueboss[index];
}

void func_808011B4_chstatueboss(Actor *actor)
{
    StatuebossMem *data;
    s32 i;
    data = actor_getAdditionalMem(actor, 0);
    for (i = data->phase; i < 5; i++) {
        data->unk70[i] += time_getDelta() * D_80802630_chstatueboss[i];
        data->unk70[i] = ml_normalizeAngle_f(data->unk70[i]);
    }
}

void func_8080124C_chstatueboss(Actor *actor)
{
    StatuebossMem *data;
    s32 i;
    f32 delta;

    data = actor_getAdditionalMem(actor, 0);
    for (i = data->phase; i < 5; i++) {
        if (!func_800F20BC(data->unk70[i], 0.0f, 5.0f)) {
            delta = time_getDelta();
            data->unk70[i] =
                func_800F1F38(data->unk70[i], 0.0f,
                              mlAbsF(D_80802630_chstatueboss[i]) * delta);
            data->unk70[i] = ml_normalizeAngle_f(data->unk70[i]);
        }
    }
}

void func_80801320_chstatueboss(Actor *actor)
{
    Unkfunc_800E0960_1 *unk_0;
    StatuebossMem *data;
    s32 i;

    unk_0 = func_8010262C(actor->unk0, 12);
    if (unk_0) {
        data = actor_getAdditionalMem(actor, 0);
        for (i = 0; i < 5; i++) {
            func_800E0AFC(unk_0, (u8) func_808011A0_chstatueboss(i), 1.0f, 0.0f,
                          data->unk70[i], 0.0f);
        }
        func_800E0B8C(unk_0, 0x52, 1.0f, 1.0f, 2.0f, 1.0f);
        for (i = 0; i < 6; i++) {
            func_800E0C20(unk_0, D_8080265C_chstatueboss[i], 1.0f, 0.0f,
                          data->joints[i].offset, 0.0f);
        }
    }
}

void func_80801448_chstatueboss(Actor *actor)
{
    StatuebossMem *data;
    s32 i;
    s32 part;
    s32 phase;

    data = actor_getAdditionalMem(actor, 0);
    phase = data->phase;
    for (i = 0; D_808025C0_chstatueboss[phase][i] != -1; i++) {
        part = D_808025C0_chstatueboss[phase][i];
        if (data->states[part] == 2 && timer_reachedZero(&data->timers[part])) {
            data->states[part] = 1;
        }
    }
}

void func_80801518_chstatueboss(Actor *actor, Unk80132ED0 *hit_arg)
{
    StatuebossMem *data;
    s32 i;
    s32 hit_part;
    s32 phase;
    s32 hits_needed;

    data = actor_getAdditionalMem(actor, 0);
    phase = data->phase;
    hit_part = data->unk86;
    for (i = 0; D_808025C0_chstatueboss[phase][i] != -1; i++) {
        if (hit_part == D_808025C0_chstatueboss[phase][i]) {
            data->states[hit_part] = 2;
            data->timers[hit_part] = 2.5f;
            func_800FC660(14);
            data->unk8A++;
            func_800EC398(hit_arg, data->unkE8);
            data->unk88++;
            if (!flag_getValue(FLAG2_681_ANTI_TAMPER_TARGITZAN_1)) {
                hits_needed = D_80802644_chstatueboss[phase];
            } else {
                hits_needed = 100;
            }
            if (hits_needed == data->unk88) {
                func_80800DA8_chstatueboss(actor,
                                           D_808027E0_chstatueboss[phase]);
            }
            break;
        }
    }
}

void func_80801640_chstatueboss(Actor *actor, s32 index, s32 value)
{
    StatuebossMem *data;
    s16 offset;
    data = actor_getAdditionalMem(actor, 0);
    offset = D_80802624_chstatueboss[index];
    data->states[offset] = value;
}

Unk800CD6B4 *chstatueboss_entrypoint_1(void)
{
    return &D_808027E8_chstatueboss;
}

s32 func_80801694_chstatueboss(Actor *actor)
{
    StatuebossMem *data;
    s32 i;
    u32 mask;
    s32 phase;
    s32 part;
    data = actor_getAdditionalMem(actor, 0);
    phase = data->phase;
    mask = 0;
    for (i = 0; D_808025C0_chstatueboss[phase][i] != 0xFFFFFFFF; i++) {
        part = D_808025C0_chstatueboss[phase][i];
        if (data->states[part] == 1)
            mask |= 1U << (part - 1);
    }
    return 0xFFFFFFFF ^ mask;
}

s32 func_80801724_chstatueboss(Unk80132ED0 *obj, f32 *param_1, f32 param_2, f32 *param_3, s32 param_4)
{
    s32 unk_0;
    StatuebossMem *data;
    ModelBin *unk_1;
    Actor *boss;
    void *model;

    boss = actorList_getFromMarker(obj);
    data = actor_getAdditionalMem(boss, 0);
    unk_1 = func_80103AA0(obj);
    if (!unk_1 || !(unk_0 = func_800AE0E8(obj->unk10)))
        return 0;
    param_4 = func_80801694_chstatueboss(boss);
    model = func_800B2824(unk_1);
    data->unk86 =
        func_800B1F8C(model, boss->position, boss->rotation, boss->scale, NULL,
                      func_800AE080(obj->unk10), param_1, param_2, param_3, param_4);
    return data->unk86;
}

void func_80801804_chstatueboss(Actor *actor, s32 check_hit)
{
    StatuebossMem *data;
    s32 i;
    s32 phase;
    f32 bone_pos[3];
    f32 unk_0;
    f32 unk_1[3];
    s32 done;
    s32 joint;

    data = actor_getAdditionalMem(actor, 0);
    phase = data->phase;
    if (func_800F6438(character_getActiveIndex())) {
        unk_0 = func_8010CD28(actor);
        for (i = 0; i < 6; i++) {
            switch (data->joints[i].state) {
                case 1:
                    done = timer_reachedZero_dupe(&data->joints[i].timer);
                    data->joints[i].offset =
                        ml_map_f(data->joints[i].timer, 0.0f, 0.6f, -2.0f, 0.0f);
                    if (done) {
                        data->joints[i].state = 2;
                        data->joints[i].timer = 1.2f;
                    }
                    break;
                case 2:
                    done = timer_reachedZero_dupe(&data->joints[i].timer);
                    data->joints[i].offset =
                        ml_map_f(data->joints[i].timer, 0.0f, 1.2f, 0.0f, -2.0f);
                    if (done)
                        data->joints[i].state = 0;
            }
        }
        if (check_hit && func_8010D248()) {
            activePlayer_getCoords(unk_1);
            for (i = 0; D_808025FC_chstatueboss[phase][i] != -1; i++) {
                if (1) { // Matching: empty block is needed for the match.
                }
                joint = D_808025FC_chstatueboss[phase][i] - 4;
                timer_reachedZero(&data->joints[joint].timer);
                if (!data->joints[joint].state &&
                    _subaddieskeleton_entrypoint_2(
                        actor->unk0, D_808025FC_chstatueboss[phase][i], bone_pos) &&
                    func_800F20BC(func_800F1DF4(actor->position, bone_pos), unk_0, 25.0f)) {
                    actor_queueSpawnCall(actor, 0);
                    ml_vec3f_copy(data->position, bone_pos);
                    data->angle = func_800F1DF4(bone_pos, unk_1);
                    data->joints[joint].timer = 0.6f;
                    data->joints[joint].state = 1;
                }
            }
        }
    }
}

void func_80801A6C_chstatueboss(Actor *param_0, f32 param_1)
{
    if (_subaddieaudioquick_entrypoint_3(param_0, param_0->position, D_80802790_chstatueboss, param_1)) {
        func_800E15CC(0, 20.0f, 0.8f);
        func_80018820(0, 3.0f, 0.25f);
    }
}

void func_80801AC4_chstatueboss(Actor *param_0, s32 param_1)
{
    _subaddieaudioloop_entrypoint_4(param_0, param_0->position, param_1, D_808027F8_chstatueboss);
}

void func_80801AF0_chstatueboss(Actor *actor)
{
    StatueAudioTimes times;
    StatueAudioValues unk_0;
    StatueAudioValues unk_1;
    s32 i;
    times = *&D_80802804_chstatueboss;
    unk_0 = *&D_8080281C_chstatueboss;
    unk_1 = *&D_80802830_chstatueboss;
    for (i = 0; times.values[i] != -1.0f; i++) {
        if (func_80101E14(actor, times.values[i])) {
            func_800C4B64(unk_0.values[i] + rand_fBounded(-0.05f, 0.05f));
            func_800C4B70((s32) unk_1.values[i]);
            _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80802844_chstatueboss);
            return;
        }
    }
}

void func_80801C78_chstatueboss(Actor *param_0)
{
    f32 *pos;
    pos = param_0->position;
    _subaddieaudioquick_entrypoint_2(param_0, pos, D_80802850_chstatueboss);
}

void func_80801CA0_chstatueboss(Actor *actor)
{
    s32 y_offset;
    StatuebossMem *data;
    Actor *explosion;
    y_offset = 0;
    data = actor_getAdditionalMem(actor, 0);
    explosion = actorList_getFromMarker((Unk80132ED0 *) event_getPointer());
    _chexploder_entrypoint_12(explosion, 40);
    _chexploder_entrypoint_6(explosion, 1200.0f, 1600.0f);
    _chexploder_entrypoint_15(explosion, 1, 1.25f);
    switch (actor->unk70_10) {
        case 8:
            y_offset = 80;
            func_80801640_chstatueboss(actor, 0, 0);
            break;
        case 12:
            y_offset = 80;
            func_80801640_chstatueboss(actor, 1, 0);
            break;
        case 16:
            y_offset = 80;
            func_80801640_chstatueboss(actor, 2, 0);
            break;
        case 20:
            y_offset = 80;
            func_80801640_chstatueboss(actor, 3, 0);
            break;
        case 24:
            y_offset = 80;
            func_80801640_chstatueboss(actor, 4, 0);
            break;
    }
    _subaddieaudioquick_entrypoint_2(explosion, explosion->position, D_80802894_chstatueboss);
    func_800BBCB8(explosion->position, explosion->position, 1.0f, 6, D_8080285C_chstatueboss);
    explosion = actorList_getFromMarker(data->unk8C);
    explosion->position[1] -= actor->scale * y_offset;
}

void func_80801E24_chstatueboss(Actor *actor, s32 param_1, s32 flags)
{
    StatuebossMem *data;

    data = actor_getAdditionalMem(actor, 0);
    if (data->unk1CD != 0) {
        flags |= 0x2000;
        _capod_entrypoint_14();
    }
    _capod_entrypoint_13(actor->unk0, 0, param_1, flags);
    data->unk1CD = 1;
}

void func_80801E90_chstatueboss(Actor *actor)
{
    StatuebossMem *data;

    data = actor_getAdditionalMem(actor, 0);
    if (data->unk1CD != 0) {
        _capod_entrypoint_14();
        data->unk1CD = 0;
    }
}

// Fires one dart.
void func_80801ECC_chstatueboss(Actor *actor)
{
    StatuebossMem *data;
    Actor *dart;
    data = actor_getAdditionalMem(actor, 0);
    dart = func_80108528(PROP_448_TARGITZAN_DART, data->position, (s32) data->angle, &actor);
    dart->rotation[1] = data->angle;
    if (!flag_getValue(FLAG2_682_ANTI_TAMPER_TARGITZAN_2))
        STATUEBOSSDART_DATA(dart)->unkC = D_8080264C_chstatueboss[data->phase];
    else
        STATUEBOSSDART_DATA(dart)->unkC = 10000.0f;
    _subaddieaudioquick_entrypoint_2(actor, data->position, D_80802668_chstatueboss);
}

// Fires a ring of 10 darts, then ends the fight.
void func_80801F74_chstatueboss(Actor *actor)
{
    StatuebossMem *data;
    f32 angle;
    Actor *dart;
    s32 i;
    f32 pos[3];
    data = actor_getAdditionalMem(actor, 0);
    angle = func_8010CD28(actor);
    for (i = 0; i < 10; i++) {
        ml_vec3f_getVecFromYaw(pos, angle, 50.0f);
        ml_vec3f_add(pos, actor->position);
        pos[1] += 100.0f;
        dart = func_80108528(PROP_448_TARGITZAN_DART, pos, (s32) angle, &actor);
        dart->rotation[1] = angle;
        STATUEBOSSDART_DATA(dart)->unkC = D_8080264C_chstatueboss[3];
        angle += 36.0f;
    }
    _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80802668_chstatueboss);
    func_800D1254(JIGGY_1_MT_BOSS_TARGITZAN, TYPE_1_JIGGY, actor->position);
    if (game_isReplayMinigame())
        func_80800DA8_chstatueboss(actor, 0x19);
    else {
        event_sendToActorsOfType(PROP_450_MT_TARGITZAN_TEMPLE_BOSS_DOOR, EVENT_07_ACTIVATE, 0);
        actor_mark_delete(actor);
    }
    actorMarker_mark_delete(data->unk8C);
    data->unk8C = NULL;
}

void func_808020EC_chstatueboss(Actor *actor)
{
    StatuebossMem *data;
    Actor *piece;

    data = actor_getAdditionalMem(actor, 0);
    piece = spawn_child_actor(PROP_44F_TARGITZAN_COLLISION, &actor);
    func_80102FDC(piece, actor->scale);
    data->unk8C = piece->unk0;
}

// Spawns minions (0x112); count depends on the state.
void func_80802144_chstatueboss(Actor *actor)
{
    Actor *minion;
    StatuebossMem *data;
    s32 i;
    s32 count;

    data = actor_getAdditionalMem(actor, 0);
    count = 1;
    switch (actor->unk70_10) {
        case 13:
            count = 2;
            break;
        case 17:
            count = 3;
            break;
        case 21:
            count = 4;
    }
    for (i = 0; i < count; i++) {
        minion = func_80108528(PROP_112_WARRIOR_BADDY, data->unk10C[i].position,
                                (s32) data->unk10C[i].rotation, &actor);
        _chappearfx_entrypoint_1(minion, 0x2A, 0, 0.6f);
        func_80100120(minion);
        _sucoaster_entrypoint_4(minion);
        minion->unk74_17 = 0;
    }
}

// Spawns four minions (0x1C8).
void func_80802268_chstatueboss(Actor *actor)
{
    StatuebossMem *data;
    Actor *minion;
    s32 i;

    data = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < 4; i++) {
        minion = actor_spawnWithYaw_f32(PROP_1C8_NEST_NORMAL_EGGS, data->unk16C[i].position,
                                (s32) data->unk16C[i].rotation);
        minion->unk74_7 = 0x33;
        if (data->unk1CC == 0)
            _chappearfx_entrypoint_2(minion, 0x20, 0, 1.0f);
    }
}

void func_8080232C_chstatueboss(Actor *actor)
{
    f32 pos[3];

    if (_subaddieskeleton_entrypoint_0(actor, 0x1E, pos)) {
        ml_translateAngleDist(pos, func_800F1DF4(actor->position, pos), 8e+01f);
        pos[1] = actor->position[1];
        _sudeflect_entrypoint_1(pos, 300.0f, -50.0f, 250.0f, 2);
    }
    if (_subaddieskeleton_entrypoint_0(actor, 0x10, pos)) {
        ml_translateAngleDist(pos, func_800F1DF4(actor->position, pos), 80.0f);
        pos[1] = actor->position[1];
        _sudeflect_entrypoint_1(pos, 300.0f, -50.0f, 250.0f, 2);
    }
}
