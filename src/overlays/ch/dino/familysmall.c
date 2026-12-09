#include "common.h"
#include "ca/pod.h"
#include "ch/dino/familyfx.h"
#include "ch/glowbo.h"
#include "ch/mumbo/pad.h"
#include "core1/trig.h"
#include "core2/sfx/source.h"
#include "core2/asset.h"
#include "core2/flags_bitfield.h"
#include "core2/model/modelRender.h"
#include "core2/nc/camera_motor2.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actormodel.h"
#include "core2/actorlayer.h"
#include "gc/dialogcamera.h"
#include "gl/cutDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/deflect.h"
#include "su/mumbofx.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
} DinoFamilysmallData;

#define DINOFAMILYSMALL_DATA(a) ((DinoFamilysmallData *) (a)->actorData)

void func_808008B4_chdinofamilysmall(Actor *actor, s32 state);

void func_80800090_chdinofamilysmall(Actor *actor);
void func_80800C10_chdinofamilysmall(Actor *actor, GraphicsBuffers *gfx);
void func_80800000_chdinofamilysmall(Actor *actor);
s32 func_80800AF4_chdinofamilysmall(Actor *actor, s32 msg, s32 arg);

f32 B_80800F70_chdinofamilysmall[5][3];
ActorAnimation D_80800E90_chdinofamilysmall[11] = {
    {0.0f, 0, 0},
    {5.0f, ASSET_14D_ANIM_STYRACOSAURUS_FAMILY_IDLE, 1},
    {5.0f, ASSET_14D_ANIM_STYRACOSAURUS_FAMILY_IDLE, 1},
    {5.0f, ASSET_14D_ANIM_STYRACOSAURUS_FAMILY_IDLE, 1},
    {5.0f, ASSET_14D_ANIM_STYRACOSAURUS_FAMILY_IDLE, 1},
    {5.0f, ASSET_14D_ANIM_STYRACOSAURUS_FAMILY_IDLE, 1},
    {5.0f, ASSET_14D_ANIM_STYRACOSAURUS_FAMILY_IDLE, 1},
    {2.2f, ASSET_3F8_ANIM_STYRACOSAURUS_KID_IDLE, 0x41},
    {2.2f, ASSET_3F8_ANIM_STYRACOSAURUS_KID_IDLE, 1},
    {2.2f, ASSET_3F8_ANIM_STYRACOSAURUS_KID_IDLE, 1},
    {2.2f, ASSET_3F8_ANIM_STYRACOSAURUS_KID_IDLE, 1},
};
s16 D_80800EE8_chdinofamilysmall[10] = {19, SFX_41D_PULLING_NOISE, 10, 128, 22, 28000, 1, 3000, 6000, 0};
s16 D_80800EFC_chdinofamilysmall[10] = {19, SFX_41E_KABOING, 10, 256, 22, 28000, 1, 3000, 6000, 0};
f32 D_80800F10_chdinofamilysmall[4] = {200.0f, 100.0f, 200.0f, 100.0f};
ActorData D_80800F20_chdinofamilysmall = {
    MARKER_12A_SCRIT, PROP_292_SCRIT, ASSET_89A_MODEL_SCRIT, 2, D_80800E90_chdinofamilysmall, func_80800090_chdinofamilysmall,
    func_80105834, func_80800C10_chdinofamilysmall, 0x1388, 0, 2.0f, 0, 0, {{128, 256}}, NULL, NULL,
    0, 0, func_80800000_chdinofamilysmall, actor_new, {{-0x8000, 21510}},
    func_80800AF4_chdinofamilysmall, NULL
};

void func_80800000_chdinofamilysmall(Actor *actor)
{
    if (_glcutDll_entrypoint_20())
        func_808008B4_chdinofamilysmall(actor, 10);
    else if (!flag_getValue(FLAG_15F_MUMBO_MAGIC_ENLARGE_SCRIT))
        func_808008B4_chdinofamilysmall(actor, 1);
    else
        func_808008B4_chdinofamilysmall(actor, 9);
    DINOFAMILYSMALL_DATA(actor)->unk1C = actor->position[1];
    ml_vec3f_assign_value(DINOFAMILYSMALL_DATA(actor)->unk10, 1.0f, 1.0f, 1.0f);
}

// Update: runs the Mumbo enlarge spell sequence (states 3-8).
void func_80800090_chdinofamilysmall(Actor *actor)
{
    extern s16 D_80800EE8_chdinofamilysmall[10];
    extern s16 D_80800EFC_chdinofamilysmall[10];
    f32 pos_3[3];
    f32 pos_4[3];
    f32 pos_5[3];
    f32 pos_6[3];
    f32 ease;
    f32 pos_7[3];
    f32 spell_time;

    switch (actor->unk70_10) {
        case 1:
            if (_subaddiedialog_entrypoint_4(actor->position, 0x258, 0)) {
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_17CB_DIALOG_SCRIT_SMALL, 0xF, actor->position, ZOOMBOX_SPRITE_39_SCRUT);
            }
            _sudeflect_entrypoint_1(actor->position, actor->scale * 235.0f, 0.0f,
                                    actor->scale * 179.0f, 0x1E);
            _chdinofamilyfx_entrypoint_0(actor);
            break;
        case 2:
            if (flag_getValue(FLAG3_9DE_MUMBO_SPELL_CAST)) {
                func_808008B4_chdinofamilysmall(actor, 3);
            }
            _chdinofamilyfx_entrypoint_0(actor);
            break;
        case 3:
            func_80103DFC(actor, pos_3);
            _sumumbofx_entrypoint_7(actor_getAdditionalMem(actor, 1), func_80103EAC(actor), 0, 0x28,
                                    pos_3, 0, 0);
            _sumumbofx_entrypoint_14(actor_getAdditionalMem(actor, 1));
            if (_sumumbofx_entrypoint_27(actor_getAdditionalMem(actor, 1))) {
                func_808008B4_chdinofamilysmall(actor, 4);
            }
            _chdinofamilyfx_entrypoint_0(actor);
            break;
        case 4:
            func_80103DFC(actor, pos_4);
            _sumumbofx_entrypoint_7(actor_getAdditionalMem(actor, 1), func_80103EAC(actor), 0, 0x28,
                                    pos_4, 0, 0);
            _sumumbofx_entrypoint_14(actor_getAdditionalMem(actor, 1));
            _sumumbofx_entrypoint_5(actor_getAdditionalMem(actor, 1), 2.0f);
            if (_sumumbofx_entrypoint_27(actor_getAdditionalMem(actor, 1))) {
                func_808008B4_chdinofamilysmall(actor, 5);
            }
            break;
        case 5:
            func_80103DFC(actor, pos_5);
            _sumumbofx_entrypoint_7(actor_getAdditionalMem(actor, 1), func_80103EAC(actor), 0, 0x28,
                                    pos_5, 0, 0);
            _sumumbofx_entrypoint_14(actor_getAdditionalMem(actor, 1));
            actor->position[1] = func_800F12D4(
                _sumumbofx_entrypoint_26(actor_getAdditionalMem(actor, 1)), 0.0f, 1.0f, 0.0f, 800.0f);
            actor->position[1] += DINOFAMILYSMALL_DATA(actor)->unk1C;
            if (_sumumbofx_entrypoint_27(actor_getAdditionalMem(actor, 1))) {
                func_808008B4_chdinofamilysmall(actor, 6);
            }
            break;
        case 6:
            func_80103DFC(actor, pos_6);
            if (_sumumbofx_entrypoint_21(actor_getAdditionalMem(actor, 1)) > 2.0f) {
                if (!actor->unk64_20) {
                    _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                     D_80800EE8_chdinofamilysmall);
                    actor->unk64_20 = 1;
                }
                actor->scale = func_800F12D4(_sumumbofx_entrypoint_21(actor_getAdditionalMem(actor, 1)),
                                               4.0f, 2.0f, 0.5f, 0.50f);
                DINOFAMILYSMALL_DATA(actor)->unk10[2] = DINOFAMILYSMALL_DATA(actor)->unk10[1] =
                    DINOFAMILYSMALL_DATA(actor)->unk10[0] =
                        func_800F12D4(_sumumbofx_entrypoint_21(actor_getAdditionalMem(actor, 1)), 4.0f,
                                      2.0f, 1.0f, 2.0f);
            } else {
                ease = ml_map_f(_sumumbofx_entrypoint_21(actor_getAdditionalMem(actor, 1)), 2.0f,
                                        0.0f, 1.0f, 0.0f);
                if (!actor->unk64_19) {
                    _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                     D_80800EFC_chdinofamilysmall);
                    actor->unk64_19 = 1;
                }
                actor->scale = func_800F12D4(_sumumbofx_entrypoint_21(actor_getAdditionalMem(actor, 1)),
                                               2.0f, 0.0f, 0.50f, 1.0f);
                DINOFAMILYSMALL_DATA(actor)->unk10[0] =
                    ml_cos_deg(ease * 3.0f * 360.0f) * ease + 1.0f;
                DINOFAMILYSMALL_DATA(actor)->unk10[1] =
                    ml_cos_deg(ease * 5.0f * 360.0f) * ease + 1.0f;
                DINOFAMILYSMALL_DATA(actor)->unk10[2] =
                    ml_cos_deg(ease * 4.0f * 360.0f) * ease + 1.0f;
            }
            _sumumbofx_entrypoint_7(
                actor_getAdditionalMem(actor, 1),
                func_80103EAC(actor) *
                    (ml_sin_deg(_sumumbofx_entrypoint_26(actor_getAdditionalMem(actor, 1)) * 180.0f) *
                         2.0f +
                     1.0f),
                0, 0x28, pos_6, 0, 0);
            _sumumbofx_entrypoint_14(actor_getAdditionalMem(actor, 1));
            if (_sumumbofx_entrypoint_27(actor_getAdditionalMem(actor, 1))) {
                func_808008B4_chdinofamilysmall(actor, 7);
            }
            break;
        case 7:
            func_80103DFC(actor, pos_7);
            _sumumbofx_entrypoint_7(actor_getAdditionalMem(actor, 1), func_80103EAC(actor), 0, 0x28,
                                    pos_7, 0, 0);
            _sumumbofx_entrypoint_14(actor_getAdditionalMem(actor, 1));
            spell_time = _sumumbofx_entrypoint_21(actor_getAdditionalMem(actor, 1));
            if (spell_time <= (0.55f * 3.0f) && spell_time >= 1.05f) {
                actor->position[1] =
                    ml_cos_deg(ml_map_f(spell_time, (0.55f * 3.0f), 1.05f, 0.0f, 90.0f)) *
                    800.0f;
                actor->position[1] += DINOFAMILYSMALL_DATA(actor)->unk1C;
            } else if (spell_time < 1.05f) {
                if (!actor->unk74_30) {
                    func_800C4244(SFX_416_HITTING_AN_ENEMY_2, 0.9f, 0x55F0, actor->position, 100.0f, 2500.0f);
                    actor->unk74_30 = 1;
                    func_800E1610(3, 100.0f, 0.6f, actor->position);
                    actor->position[1] = DINOFAMILYSMALL_DATA(actor)->unk1C;
                }
            }
            if (spell_time <= 0.0f) {
                func_808008B4_chdinofamilysmall(actor, 8);
            }
            break;
        case 8:
            func_808008B4_chdinofamilysmall(actor, 9);
            break;
        case 9:
            if (_subaddiedialog_entrypoint_4(actor->position, 0x258, 0)) {
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_17CC_DIALOG_SCRIT_ENLARGED, 0xF, actor->position, ZOOMBOX_SPRITE_39_SCRUT);
            }
            _sudeflect_entrypoint_1(actor->position, actor->scale * 235.0f, 0.0f,
                                    actor->scale * 179.0f, 0x1E);
            _chdinofamilyfx_entrypoint_0(actor);
            break;
        case 10:
            _chdinofamilyfx_entrypoint_0(actor);
    }
}

// Enter spell state; sets the grown flags 0x9DF and 0x15F at the end and clears 0x9DE.
void func_808008B4_chdinofamilysmall(Actor *actor, s32 state)
{
    s32 vec[3];
    switch (state) {
        case 1:
            actor->scale = 0.5f;
            break;
        case 3:
            vec[0] = 0;
            vec[1] = 0;
            vec[2] = 0;
            _sumumbofx_entrypoint_0(actor, 1, 0x28, _chmumbopad_entrypoint_0(7));
            _sumumbofx_entrypoint_2(actor_getAdditionalMem(actor, 1));
            _sumumbofx_entrypoint_25(actor_getAdditionalMem(actor, 1), 0x7D, vec);
            _sumumbofx_entrypoint_24(actor_getAdditionalMem(actor, 1), 0.2f);
            _sumumbofx_entrypoint_15(actor_getAdditionalMem(actor, 1), 3.0f);
            _capod_entrypoint_13(actor->unk0, 0, 0x15, 0x210);
            func_8010A800(actor, 2);
            break;
        case 4:
            _sumumbofx_entrypoint_18(actor_getAdditionalMem(actor, 1), 2.0f);
            _chglowbo_entrypoint_6();
            break;
        case 5:
            _sumumbofx_entrypoint_17(actor_getAdditionalMem(actor, 1), 3.0f);
            break;
        case 6:
            actor->unk64_19 = 0;
            actor->unk64_20 = 0;
            _sumumbofx_entrypoint_20(actor_getAdditionalMem(actor, 1), 4.0f);
            actor->position[1] = DINOFAMILYSMALL_DATA(actor)->unk1C + 800.0f;
            break;
        case 7:
            actor->unk74_30 = 0;
            _sumumbofx_entrypoint_16(actor_getAdditionalMem(actor, 1), 3.0f);
            actor->unk74_0 = 0;
            actor->scale = 1.0f;
            break;
        case 8:
            _sumumbofx_entrypoint_1(actor, 1);
            func_8010A800(actor, 0);
            actor->position[1] = DINOFAMILYSMALL_DATA(actor)->unk1C;
            flag_setValueFalse(FLAG3_9DE_MUMBO_SPELL_CAST);
            flag_setValueTrue(FLAG3_9DF_MUMBO_SPELL_DONE);
            flag_setValueTrue(FLAG_15F_MUMBO_MAGIC_ENLARGE_SCRIT);
            break;
        case 9:
        case 10:
            actor->scale = 1.0f;
    }
    func_80102424(actor, state);
}

s32 func_80800AF4_chdinofamilysmall(Actor *actor, s32 msg, s32 arg)
{
    switch (msg) {
        case EVENT_0B_CAMERA_PATH_ENDED:
            _capod_entrypoint_14();
            event_sendToActorsOfType(PROP_290_SCROTTY, EVENT_33_STYRACOSAURUS_KID_HELPED, 1);
            return 4;
        case EVENT_4B_MUMBO_MAGIC:
            func_80101FDC(actor, 2);
            return 1;
        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_4(actor->position);
            _gcdialogcamera_entrypoint_3(D_80800F10_chdinofamilysmall, actor->scale);
            return 3;
        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(actor);
            if (D_80800E90_chdinofamilysmall[actor->unk70_10].anim_index == ASSET_14D_ANIM_STYRACOSAURUS_FAMILY_IDLE)
                modelRender_setAppendageVisibility(3, 1);
            else {
                modelRender_setAppendageVisibility(1, 0);
                modelRender_setAppendageVisibility(2, 1);
                modelRender_setAppendageVisibility(3, 2);
            }
            return 1;
        default:
            return 0;
    }
}

void func_80800C10_chdinofamilysmall(Actor *actor, GraphicsBuffers *gfx)
{
    s32 i;

    if (actor_getAdditionalMem(actor, 1)) {
        _sumumbofx_entrypoint_9(actor_getAdditionalMem(actor, 1), gfx);
    }
    if (actor->unk70_10 == 6) {
        actor_predrawMethod(actor);
        for (i = 4; i > 0; i--) {
            ml_vec3f_copy(B_80800F70_chdinofamilysmall[i], B_80800F70_chdinofamilysmall[i - 1]);
            if (B_80800F70_chdinofamilysmall[i][0] != 0.0f && B_80800F70_chdinofamilysmall[i][1] != 0.0f &&
                B_80800F70_chdinofamilysmall[i][2] != 0.0f) {
                modelRender_setAppendageVisibility(3, 1);
                func_800DF500(B_80800F70_chdinofamilysmall[i][0], B_80800F70_chdinofamilysmall[i][1],
                              B_80800F70_chdinofamilysmall[i][2]);
                modelRender_setAlpha(160 - i * 30);
                modelRender_setDepthMode(2);
                modelRender_draw(gfx, actor->position, actor->rotation, actor->scale, 0,
                              asset_load(actor->unk0->unk14));
            }
        }
        ml_vec3f_copy(B_80800F70_chdinofamilysmall[0], DINOFAMILYSMALL_DATA(actor)->unk10);
        if (DINOFAMILYSMALL_DATA(actor)->unk10[0] != 0.0f && DINOFAMILYSMALL_DATA(actor)->unk10[1] != 0.0f &&
            DINOFAMILYSMALL_DATA(actor)->unk10[2] != 0.0f) {
            func_800DF500(DINOFAMILYSMALL_DATA(actor)->unk10[0], DINOFAMILYSMALL_DATA(actor)->unk10[1],
                          DINOFAMILYSMALL_DATA(actor)->unk10[2]);
        }
    }
    actor_drawWithPreDrawEvent(actor, gfx);
    if (actor_getAdditionalMem(actor, 1)) {
        _sumumbofx_entrypoint_8(actor_getAdditionalMem(actor, 1), gfx);
    }
}

ActorData* chdinofamilysmall_entrypoint_0(void)
{
    return &D_80800F20_chdinofamilysmall;
}
