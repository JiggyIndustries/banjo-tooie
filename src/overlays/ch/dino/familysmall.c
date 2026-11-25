#include "common.h"
#include "ca/pod.h"
#include "ch/dino/familyfx.h"
#include "ch/glowbo.h"
#include "ch/mumbo/pad.h"
#include "core1/1E2B200.h"
#include "core2/1E9A960.h"
#include "core2/1EAF950.h"
#include "core2/1EB3750.h"
#include "core2/1EB5E70.h"
#include "core2/1EBAA10.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDCA30.h"
#include "core2/1EE4020.h"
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

typedef union {
    s32 word;
    void *pointer;
} DinoMessage30;
extern f32 B_80800F94_chdinofamilysmall[];
void func_808008B4_chdinofamilysmall();
extern u8 boot_thread_stack[];

void func_80800090_chdinofamilysmall(Actor *actor);
void func_80800C10_chdinofamilysmall(Actor *actor, GraphicsBuffers *gfx);
void func_80800000_chdinofamilysmall(Actor *actor);
s32 func_80800AF4_chdinofamilysmall(Actor *actor, s32 msg, DinoMessage30 arg);

f32 B_80800F70_chdinofamilysmall[12];
f32 B_80800FA0_chdinofamilysmall[4];
u32 D_80800E90_chdinofamilysmall[1] = {0x0};
u16 D_80800E94_chdinofamilysmall[10][4] = {0x0,   0x0, 0x40A0, 0x0,    0x14D, 0x1,  0x40A0, 0x0,
                                           0x14D, 0x1, 0x40A0, 0x0,    0x14D, 0x1,  0x40A0, 0x0,
                                           0x14D, 0x1, 0x40A0, 0x0,    0x14D, 0x1,  0x40A0, 0x0,
                                           0x14D, 0x1, 0x400C, 0xCCCD, 0x3F8, 0x41, 0x400C, 0xCCCD,
                                           0x3F8, 0x1, 0x400C, 0xCCCD, 0x3F8, 0x1,  0x400C, 0xCCCD};
static u32 D_80800E94_chdinofamilysmall_rest[1] = {0x3F80001};
s16 D_80800EE8_chdinofamilysmall[10] = {19, 1053, 10, 128, 22, 28000, 1, 3000, 6000, 0};
s16 D_80800EFC_chdinofamilysmall[10] = {19, 1054, 10, 256, 22, 28000, 1, 3000, 6000, 0};
f32 D_80800F10_chdinofamilysmall[4] = {200.0f, 100.0f, 200.0f, 100.0f};
ActorData D_80800F20_chdinofamilysmall = {
    298, 658, 0x89A, 2, D_80800E90_chdinofamilysmall, func_80800090_chdinofamilysmall,
    func_80105834, func_80800C10_chdinofamilysmall, 0x1388, 0, 2.0f, 0, 0, {{128, 256}}, NULL, NULL,
    0, 0, func_80800000_chdinofamilysmall, func_80107C2C, {{-0x8000, 21510}},
    func_80800AF4_chdinofamilysmall, NULL
};

void func_80800000_chdinofamilysmall(Actor *actor)
{
    if (_glcutDll_entrypoint_20())
        func_808008B4_chdinofamilysmall(actor, 10);
    else if (!flag_getValue(0x15F))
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
                _subaddiedialog_entrypoint_11(actor->unk0, 0x17CB, 0xF, actor->position, 0x39);
            }
            _sudeflect_entrypoint_1(actor->position, actor->scale * 235.0f, 0.0f,
                                    actor->scale * 179.0f, 0x1E);
            _chdinofamilyfx_entrypoint_0(actor);
            break;
        case 2:
            if (flag_getValue(0x9DE)) {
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
                    func_800138D0(ease * 3.0f * 360.0f) * ease + 1.0f;
                DINOFAMILYSMALL_DATA(actor)->unk10[1] =
                    func_800138D0(ease * 5.0f * 360.0f) * ease + 1.0f;
                DINOFAMILYSMALL_DATA(actor)->unk10[2] =
                    func_800138D0(ease * 4.0f * 360.0f) * ease + 1.0f;
            }
            _sumumbofx_entrypoint_7(
                actor_getAdditionalMem(actor, 1),
                func_80103EAC(actor) *
                    (func_80013970(_sumumbofx_entrypoint_26(actor_getAdditionalMem(actor, 1)) * 180.0f) *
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
                    func_800138D0(ml_map_f(spell_time, (0.55f * 3.0f), 1.05f, 0.0f, 90.0f)) *
                    800.0f;
                actor->position[1] += DINOFAMILYSMALL_DATA(actor)->unk1C;
            } else if (spell_time < 1.05f) {
                if (!actor->unk74_30) {
                    func_800C4244(0x416, 0.9f, 0x55F0, actor->position, 100.0f, 2500.0f);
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
                _subaddiedialog_entrypoint_11(actor->unk0, 0x17CC, 0xF, actor->position, 0x39);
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
void func_808008B4_chdinofamilysmall(actor, state) Actor *actor;
s32 state;
{
    f32 vec[4];
    switch (state) {
        case 1:
            actor->scale = 0.5f;
            break;
        case 3:
            *(s32 *) &vec[1] = 0;
            *(s32 *) &vec[2] = 0;
            *(s32 *) &vec[3] = 0;
            _sumumbofx_entrypoint_0(actor, 1, 0x28, _chmumbopad_entrypoint_0(7));
            _sumumbofx_entrypoint_2(actor_getAdditionalMem(actor, 1));
            _sumumbofx_entrypoint_25(actor_getAdditionalMem(actor, 1), 0x7D, &vec[1]);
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
            flag_setValueFalse(0x9DE);
            flag_setValueTrue(0x9DF);
            flag_setValueTrue(0x15F);
            break;
        case 9:
        case 10:
            actor->scale = 1.0f;
    }
    func_80102424(actor, state);
}

s32 func_80800AF4_chdinofamilysmall(Actor *actor, s32 msg, DinoMessage30 arg)
{
    switch (msg) {
        case 0xB:
            _capod_entrypoint_14();
            event_sendToActorsOfType(0x290, 0x33, 1);
            return 4;
        case 0x4B:
            func_80101FDC(actor, 2);
            return 1;
        case 0x52:
            _gcdialogcamera_entrypoint_4(actor->position);
            _gcdialogcamera_entrypoint_3(D_80800F10_chdinofamilysmall, actor->scale);
            return 3;
        case 0x1F:
            func_801015D0(actor);
            if (D_80800E94_chdinofamilysmall[actor->unk70_10][0] == 0x14D)
                func_800DF744(3, 1);
            else {
                func_800DF744(1, 0);
                func_800DF744(2, 1);
                func_800DF744(3, 2);
            }
            return 1;
        default:
            return 0;
    }
}

void func_80800C10_chdinofamilysmall(Actor *actor, GraphicsBuffers *gfx)
{
    f32 *unk_0;
    f32 *unk_1;
    s32 i;

    if (actor_getAdditionalMem(actor, 1)) {
        _sumumbofx_entrypoint_9(actor_getAdditionalMem(actor, 1), gfx);
    }
    if (actor->unk70_10 == 6) {
        func_801015D0(actor);
        for (i = 4, unk_0 = B_80800FA0_chdinofamilysmall,
            unk_1 = B_80800F94_chdinofamilysmall;
             i != 0; i--, unk_0 -= 3, unk_1 -= 3) {
            ml_vec3f_copy(unk_0, unk_1);
            if (unk_0[0] != 0.0f && unk_0[1] != 0.0f && unk_0[2] != 0.0f) {
                func_800DF744(3, 1);
                func_800DF500(unk_0[0], unk_0[1], unk_0[2]);
                func_800DF410(160 - i * 30);
                func_800DF830(2);
                func_800DE498(gfx, actor->position, actor->rotation, actor->scale, 0,
                              asset_load(actor->unk0->unk14));
            }
        }
        ml_vec3f_copy(B_80800F70_chdinofamilysmall, DINOFAMILYSMALL_DATA(actor)->unk10);
        if (DINOFAMILYSMALL_DATA(actor)->unk10[0] != 0.0f && DINOFAMILYSMALL_DATA(actor)->unk10[1] != 0.0f &&
            DINOFAMILYSMALL_DATA(actor)->unk10[2] != 0.0f) {
            func_800DF500(DINOFAMILYSMALL_DATA(actor)->unk10[0], DINOFAMILYSMALL_DATA(actor)->unk10[1],
                          DINOFAMILYSMALL_DATA(actor)->unk10[2]);
        }
    }
    func_801018A4(actor, gfx);
    if (actor_getAdditionalMem(actor, 1)) {
        _sumumbofx_entrypoint_8(actor_getAdditionalMem(actor, 1), gfx);
    }
}

ActorData* chdinofamilysmall_entrypoint_0()
{
    return &D_80800F20_chdinofamilysmall;
}
