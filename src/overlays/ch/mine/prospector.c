#include "common.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/baddiemem.h"
#include "core2/actorlist.h"
#include "core2/rand.h"
#include "su/expression.h"
#include "ca/pod.h"
#include "ch/bad/shad.h"
#include "ba/activeplayer.h"
#include "core2/spline.h"
#include "core2/collectable.h"
#include "core2/asset.h"
#include "core2/vec3farray.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actorspline.h"
#include "core2/actorspawn.h"
#include "gc/dialogcamera.h"
#include "gl/cutDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiemarker.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk10[3];
} MineProspectorData;

#define MINEPROSPECTOR_DATA(a) ((MineProspectorData *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ s32 unk10;
} MineProspectorMem;

#ifdef NON_MATCHING
#define D_8080111A_chmineprospector (D_8080110C_chmineprospector.unkE)
#else
extern s8 D_8080111A_chmineprospector;
#endif
void func_80800970_chmineprospector(Actor *param_0);
void func_808009B0_chmineprospector(Actor *param_0, s32 param_1, s32 param_2);
void func_80800A64_chmineprospector(Actor *param_0, s32 param_1, s32 param_2);
void func_80800D8C_chmineprospector(Actor *param_0);
void func_808005F0_chmineprospector(Actor *param_0);
void func_8080068C_chmineprospector(Actor *param_0);
void func_80800D34_chmineprospector(Actor *param_0);
void func_80800638_chmineprospector(Actor *param_0);
s32 func_80800540_chmineprospector(Actor *param_0, subaddiedialog_UnkStruct1 *param_1, s32 param_2, s32 param_3);
s32 func_80800910_chmineprospector(Actor *param_0, s32 param_1, s32 param_2);
void func_808008A4_chmineprospector(Actor *param_0);
void func_8080084C_chmineprospector(Actor *param_0, s32 param_1, s32 param_2);
void func_808006EC_chmineprospector(Actor *param_0, s32 param_1, s32 param_2);
// D_8080111A_chmineprospector is a label inside D_8080110C_chmineprospector (see undefined_syms.us.txt).

void func_80800024_chmineprospector(Actor *param_0);
void func_80800340_chmineprospector(Actor *param_0, GraphicsBuffers *param_1);
void func_80800E00_chmineprospector(Actor *this);
void func_8080029C_chmineprospector(Actor *param_0);
s32 func_80800398_chmineprospector(Actor *param_0, s32 param_1, s32 param_2);
void func_80800DF8_chmineprospector(Actor *arg0);
void func_80800AF0_chmineprospector(Actor *param_0);
void func_80800BF4_chmineprospector(Actor *param_0);
s32 func_80800CD4_chmineprospector(Actor *param_0, s32 param_1, s32 param_2);

subaddiedialog_UnkStruct1 D_80800F20_chmineprospector[7] = {
    {1, ASSET_F8B_DIALOG_BULLION_BILL_FIRST_MEET, 1, 0},
    {1, ASSET_F8D_DIALOG_BULLION_BILL_REMINDER, 2, 0},
    {512, ASSET_FB8_DIALOG_BULLION_BILL_FIRST_MEET_AS_BANJO, 1, 0},
    {512, ASSET_FBA_DIALOG_BULLION_BILL_REMINDER_AS_BANJO, 2, 0},
    {0x400, ASSET_FB9_DIALOG_BULLION_BILL_FIRST_MEET_AS_KAZOOIE, 1, 0},
    {0x400, ASSET_F8D_DIALOG_BULLION_BILL_REMINDER, 2, 0},
    {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0},
};
subaddiedialog_UnkStruct1 D_80800F58_chmineprospector[7] = {
    {1, ASSET_F8C_DIALOG_BULLION_BILL_FIRST_MEET_DILBERTA_ARRIVED, 1, 0},
    {1, ASSET_F8E_DIALOG_BULLION_BILL_REMINDER_DILBERTA_ARRIVED, 2, 0},
    {512, ASSET_FBB_DIALOG_BULLION_BILL_FIRST_MEET_DILBERTA_ARRIVED_AS_BANJO, 1, 0},
    {512, ASSET_FBD_DIALOG_BULLION_BILL_REMINDER_DILBERTA_ARRIVED_AS_BANJO, 2, 0},
    {0x400, ASSET_FBC_DIALOG_BULLION_BILL_FIRST_MEET_DILBERTA_ARRIVED_AS_KAZOOIE, 1, 0},
    {0x400, ASSET_FBE_DIALOG_BULLION_BILL_REMINDER_DILBERTA_ARRIVED_AS_KAZOOIE, 2, 0},
    {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0},
};
subaddiedialog_UnkStruct1 D_80800F90_chmineprospector[4] = {{1, ASSET_F8F_DIALOG_BULLION_BILL_THANKS_AGAIN, 2, 0}, {512, ASSET_F8F_DIALOG_BULLION_BILL_THANKS_AGAIN, 2, 0}, {0x400, ASSET_F8F_DIALOG_BULLION_BILL_THANKS_AGAIN, 2, 0}, {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0}};
s16 D_80800FB0_chmineprospector[6] = {19, SFX_4E4_UNKNOWN, 13, 192, 204, 0};
f32 D_80800FBC_chmineprospector[4] = {220.0f, 180.0f, 180.0f, 160.0f};
ActorAnimation D_80800FCC_chmineprospector[9] = {
    {0.0f, 0, 0},
    {2.0f, ASSET_2A5_ANIM_BULLION_BILL_IDLE, 9},
    {2.0f, ASSET_2A6_ANIM_BULLION_BILL_TALK_ENTER, 10},
    {10.5f, ASSET_2A2_ANIM_BULLION_BILL_TALK, 9},
    {2.0f, ASSET_2A6_ANIM_BULLION_BILL_TALK_ENTER, 146},
    {2.6f, ASSET_2A3_ANIM_BULLION_BILL_DILBERTA_RETURNED, 10},
    {2.8f, ASSET_2A4_ANIM_BULLION_BILL_IDLE_2, 9},
    {2.8f, ASSET_2A4_ANIM_BULLION_BILL_IDLE_2, 9},
    {2.8f, ASSET_2A4_ANIM_BULLION_BILL_IDLE_2, 9},
};
ActorAnimation D_80801014_chmineprospector[3] = {{0.0f, 0, 0}, {0.3f, ASSET_1DA_ANIM_DILBERTA_WALK, 1}, {2.1f, ASSET_1DB_ANIM_DILBERTA_HAPPY, 1}};
ActorData D_8080102C_chmineprospector = {MARKER_195_BULLION_BILL, PROP_143_BULLION_BILL, ASSET_790_MODEL_BULLION_BILL, 1, D_80800FCC_chmineprospector, func_80800024_chmineprospector,
    func_80105834, func_80800340_chmineprospector, 0, 0, 0.0f, 0, 0, {{16384, 290}},
    func_80800E00_chmineprospector, NULL, 0x14, 0, func_8080029C_chmineprospector,
    actor_new, {{-32256, 1426}}, func_80800398_chmineprospector, NULL};
ActorData D_80801074_chmineprospector = {MARKER_1A6_BULLION_BILL_CRATE, PROP_151_BULLION_BILL_CRATE, ASSET_791_MODEL_GGM_BULLION_BILL_CRATE, 1, NULL, func_80102EC0, func_80105834, actor_draw, 0, 0, 0.0f,
    0, 0, {{16384, 2048}}, NULL, NULL, 0, 0, func_80800DF8_chmineprospector, actor_new,
    {{-32760, 3090}}, NULL, NULL};
ActorData D_808010BC_chmineprospector = {MARKER_1A7_GGM_DILBERTA, PROP_152_GGM_DILBERTA, ASSET_66D_MODEL_DILBERTA, 1, D_80801014_chmineprospector, func_80102EC0, func_80800AF0_chmineprospector,
    actor_draw, 0, 0, 1.0f, 0, 0, {{16388, 288}}, func_80800E00_chmineprospector,
    NULL, 0, 0, func_80800BF4_chmineprospector, actor_new, {{-32256, 1426}},
    func_80800CD4_chmineprospector, NULL};
s16 D_80801104_chmineprospector[4] = {19, SFX_451_WALKING_NOISE_8, 24, 0};
subaddiedialog_UnkStruct2 D_8080110C_chmineprospector = {FLAG_082_DIALOG_GGM_BULLION_BILL, 0, 300, ZOOMBOX_SPRITE_3F_BULLION_BILL, 0, 12, 6, 50, 2};
s16 D_8080111C_chmineprospector[6] = {19, SFX_4E3_UNKNOWN, 13, 192, 204, 0};
s16 D_80801128_chmineprospector[6] = {19, SFX_419_BANJO_LANDING_09, 22, 9000, 0, 0};
s16 D_80801134_chmineprospector[8] = {19, SFX_4E5_UNKNOWN, 22, 28000, 13, 192, 217, 0};
f32 D_80801144_chmineprospector[9] = {0.14f, 0.32f, 0.5f, 0.596f, 0.678f, 0.762f, 0.855f, 0.965f, -1.0f};
s16 D_80801168_chmineprospector[8] = {19, SFX_419_BANJO_LANDING_09, 22, 6000, 13, 371, 396, 0};
s16 D_80801178_chmineprospector[6] = {19, SFX_419_BANJO_LANDING_09, 13, 281, 307, 0};
s16 D_80801184_chmineprospector[8] = {19, SFX_419_BANJO_LANDING_09, 22, 14000, 10, 281, 0, 0};
s16 D_80801194_chmineprospector[6] = {19, SFX_451_WALKING_NOISE_8, 22, 15000, 0, 0};
s16 D_808011A0_chmineprospector[6] = {19, SFX_43A_BANJO_HUIII, 13, 460, 509, 0};
f32 D_808011AC_chmineprospector[5] = {0.27f, 0.5f, -1.0f, 0.0f, 0.0f};

ActorData* chmineprospector_entrypoint_0(void)
{
    return &D_8080102C_chmineprospector;
}
ActorData* chmineprospector_entrypoint_1(void)
{
    return &D_80801074_chmineprospector;
}
ActorData* chmineprospector_entrypoint_2(void)
{
    return &D_808010BC_chmineprospector;
}
void func_80800024_chmineprospector(Actor *param_0)
{
    f32 local_0[3];

    _suexpression_entrypoint_10(actor_getAdditionalMem(param_0, 1), param_0->unk0, 0);
    ml_vec3f_copy(local_0, MINEPROSPECTOR_DATA(param_0)->unk10);
    local_0[1] = param_0->position[1];
    func_8008FB10(local_0, 200.0f, -20.0f, (s32) param_0->unk70_10 < 5 ? 120.0f : 80.0f);
    if (param_0->unk7C_12) {
        _chbadshad_entrypoint_1(param_0, local_0, param_0->scale);
    }
    switch (param_0->unk70_10) {
        case 1:
            _suexpression_entrypoint_18(actor_getAdditionalMem(param_0, 1), 1);
            func_808005F0_chmineprospector(param_0);
            if (flag_getValue(FLAG_05C_GGM_DILBERTA_ARRIVED)) {
                func_80800540_chmineprospector(param_0, D_80800F58_chmineprospector, 7, 2);
            } else {
                func_80800540_chmineprospector(param_0, D_80800F20_chmineprospector,
                                               7, 2);
            }
            break;
        case 2:
            if (func_80101DDC(param_0)) {
                func_80102424(param_0, 3);
            }
            break;
        case 3:
            if (!func_80102320(param_0, 0.38f, 0.8f)) {
                _suexpression_entrypoint_18(actor_getAdditionalMem(param_0, 1), 1);
            }
            func_80800638_chmineprospector(param_0);
            break;
        case 4:
            if (func_80101DDC(param_0)) {
                func_80102424(param_0, 1);
            }
            break;
        case 5:
            if (func_80101DDC(param_0)) {
                func_808009B0_chmineprospector(param_0, 3, 1);
                _subaddiedialog_entrypoint_11(param_0->unk0, ASSET_F90_DIALOG_BULLION_BILL_COMPLETE, 0xE,
                                              MINEPROSPECTOR_DATA(param_0)->unk10, ZOOMBOX_SPRITE_3F_BULLION_BILL);
                func_80102424(param_0, 7);
            }
            _subaddieaudioquick_entrypoint_3(param_0, param_0->position,
                                             D_80801104_chmineprospector, 0.8f);
            break;
        case 6:
            func_8080068C_chmineprospector(param_0);
            func_80800540_chmineprospector(param_0, D_80800F90_chmineprospector, 4,
                                           7);
            break;
        case 7:
            func_8080068C_chmineprospector(param_0);
            break;
        case 8:
            func_8080068C_chmineprospector(param_0);
    }
}

void func_8080029C_chmineprospector(Actor *param_0)
{
    MarkerRecord marker_pos;
    MineProspectorMem *state;

    state = actor_getAdditionalMem(param_0, 0);
    ml_vec3f_copy(MINEPROSPECTOR_DATA(param_0)->unk10, param_0->position);

    if (_subaddiemarker_entrypoint_0(param_0, PROP_152_GGM_DILBERTA, &marker_pos, 1) != 0) {
        ml_vec3f_copy(state->unk0, marker_pos.position);
        state->unkC = marker_pos.rotation;
    }

    if (_glcutDll_entrypoint_20() != 0) {
        func_80102424(param_0, 8);
        return;
    }

    if (flag_getValue(FLAG_083_GGM_DILBERTA_RETURNED) != 0) {
        func_80102424(param_0, 6);
    }
}

void func_80800340_chmineprospector(Actor *param_0, GraphicsBuffers *param_1)
{
    actor_draw(param_0, param_1);

    if (param_0->unk7C_12) {
        func_800DBEFC(func_80104130(), 4, MINEPROSPECTOR_DATA(param_0)->unk10);
        MINEPROSPECTOR_DATA(param_0)->unk10[1] = param_0->position[1];
    }
}

s32 func_80800398_chmineprospector(Actor *param_0, s32 param_1, s32 param_2)
{
    MineProspectorMem *local_0;

    switch (param_1) {
        case EVENT_0B_CAMERA_PATH_ENDED:
            if (param_2 == 8) {
                func_80800970_chmineprospector(param_0);
                return 4;
            }
            return 3;
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_808006EC_chmineprospector(param_0, ((s16 *) &param_2)[0], ((s16 *) &param_2)[1]);
            break;
        case EVENT_2F_ACTOR_DIALOG_EVENT:
            func_8080084C_chmineprospector(param_0, ((s16 *) &param_2)[0], ((s16 *) &param_2)[1]);
            break;
        case EVENT_31_RETURNED:
            flag_setValueTrue(FLAG_083_GGM_DILBERTA_RETURNED);
            func_80102424(param_0, 5);
            break;
        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_808008A4_chmineprospector(param_0);
            break;
        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_80800FBC_chmineprospector, param_0->scale);
            _gcdialogcamera_entrypoint_4(MINEPROSPECTOR_DATA(param_0)->unk10);
            break;
        case EVENT_57_DIALOG_CAMERA_REQUEST:
            return func_80800910_chmineprospector(param_0, param_2 & 0xFFFF,
                                                  (param_2 & 0xFFFF0000) >> 16);
        case EVENT_95_ACTOR_SPAWNED:
            local_0 = actor_getAdditionalMem(param_0, 0);
            _suexpression_entrypoint_7(param_0, 1, 0x3F);
            _suexpression_entrypoint_12(actor_getAdditionalMem(param_0, 1), 60.0f, 20.0f);
            local_0->unk10 = 0;
            break;
        default:
            return 0;
    }

    return 1;
}

s32 func_80800540_chmineprospector(Actor *param_0, subaddiedialog_UnkStruct1 *param_1, s32 param_2,
                                   s32 param_3)
{
    s32 local_0;

    D_8080111A_chmineprospector = param_3;
    local_0 = _subaddiedialog_entrypoint_8(param_0, MINEPROSPECTOR_DATA(param_0)->unk10,
                                           &D_8080110C_chmineprospector, param_1, param_2);
    if (!local_0)
        return 0;

    switch (_subaddiedialog_entrypoint_9(param_0, local_0, param_1, param_2)) {
        case 1:
            func_808009B0_chmineprospector(param_0, 3, 0);
            break;
        case 2:
            func_808009B0_chmineprospector(param_0, 3, 1);
    }

    return 1;
}

void func_808005F0_chmineprospector(Actor *param_0)
{
    if (rand_percentChance(0.2f)) {
        _subaddieaudioquick_entrypoint_3(param_0, MINEPROSPECTOR_DATA(param_0)->unk10, D_80800FB0_chmineprospector,
                                         0.8f);
    }

}

void func_80800638_chmineprospector(Actor *param_0)
{
    _subaddieaudioquick_entrypoint_3(param_0, MINEPROSPECTOR_DATA(param_0)->unk10, D_8080111C_chmineprospector, 0.03f);
    _subaddieaudioquick_entrypoint_3(param_0, MINEPROSPECTOR_DATA(param_0)->unk10, D_80800FB0_chmineprospector, 0.65f);
}

void func_8080068C_chmineprospector(Actor *param_0)
{
    _subaddieaudioquick_entrypoint_4(param_0, MINEPROSPECTOR_DATA(param_0)->unk10, D_80801128_chmineprospector,
                                     D_80801144_chmineprospector);

    if (rand_percentChance(0.3f)) {
        _subaddieaudioquick_entrypoint_3(param_0, MINEPROSPECTOR_DATA(param_0)->unk10, D_80801134_chmineprospector, 0.5f);
    }
}

void func_808006EC_chmineprospector(Actor *param_0, s32 param_1, s32 param_2)
{
    s32 local_0;
    s32 local_1;
    s32 local_3;
    s32 local_2;

    if (param_1 == ASSET_F90_DIALOG_BULLION_BILL_COMPLETE) {
        collectable_spawnItem(JIGGY_10_GGM_DILBERTA, TYPE_1_JIGGY, 0, 1, 0);
        func_80800A64_chmineprospector(param_0, 8, 0x30);
        func_80102424(param_0, 6);
        return;
    }

    local_0 = _subaddiedialog_entrypoint_9(param_0, param_1, D_80800F20_chmineprospector, 7);
    local_1 = _subaddiedialog_entrypoint_9(param_0, param_1, D_80800F58_chmineprospector, 7);
    local_3 = _subaddiedialog_entrypoint_9(param_0, param_1, D_80800F90_chmineprospector, 4);

    if (_subaddiedialog_entrypoint_10(local_3)) {
        func_80800970_chmineprospector(param_0);
        func_80102424(param_0, 6);
        return;
    }

    if (local_0 == 1) {
        func_80800970_chmineprospector(param_0);
        func_80102424(param_0, 4);
        _glcutDll_entrypoint_6(0xB9, 12);
        return;
    }

    if (!_subaddiedialog_entrypoint_10(local_1)) {
        local_2 = param_0->unk70_10 == 7 ? 6 : 4;
        func_80800970_chmineprospector(param_0);
        func_80102424(param_0, local_2);
    }
}

void func_8080084C_chmineprospector(Actor *param_0, s32 param_1, s32 param_2)
{
    s32 local_0;
    local_0 = _subaddiedialog_entrypoint_9(param_0, param_1, D_80800F58_chmineprospector, 7);

    if (_subaddiedialog_entrypoint_10(local_0)) {
        func_80800A64_chmineprospector(param_0, 1, 0x30);
        actor_queueSpawnCall(param_0, 0);
    }
}

void func_808008A4_chmineprospector(Actor *param_0)
{
    Actor *local_0;
    ActorMarker *local_1;
    MineProspectorMem *local_3;
    f32 local_2[2];

    local_1 = param_0->unk0;
    local_3 = actor_getAdditionalMem(param_0, 0);
    local_2[0] = 0.0f;
    local_2[1] = local_3->unkC;
    local_0 = func_8010856C(PROP_152_GGM_DILBERTA, local_3->unk0, local_2);
    func_80108944(local_0, actorList_getFromMarker(local_1));
    func_80105A9C(local_0, 450.0f);

}

s32 func_80800910_chmineprospector(Actor *param_0, s32 param_1, s32 param_2)
{
    if (_gcdialogcamera_entrypoint_0(param_1, param_2) != 0) {
        MineProspectorMem *temp = actor_getAdditionalMem(param_0, 0);
        if (temp->unk10 != 2) {
            func_808009B0_chmineprospector(param_0, 2, 1);
        }
        return 2;
    }

    return 1;
}

void func_80800970_chmineprospector(Actor *param_0)
{
    MineProspectorMem *state;

    state = actor_getAdditionalMem(param_0, 0);

    if (state->unk10 != 0) {
        _capod_entrypoint_3(0);
        state->unk10 = 0;
    }
}

void func_808009B0_chmineprospector(Actor *param_0, s32 param_1, s32 param_2)
{
    MineProspectorMem *local_0;

    local_0 = actor_getAdditionalMem(param_0, 0);

    switch (local_0->unk10) {
        case 0:
            _capod_entrypoint_2(param_0->unk0, 15, 0);
        case 1:
            _capod_entrypoint_8(1);
            local_0->unk10 = 2;
            _gcdialogcamera_entrypoint_3(D_80800FBC_chmineprospector, param_0->scale);
            _gcdialogcamera_entrypoint_4(MINEPROSPECTOR_DATA(param_0)->unk10);
            _gcdialogcamera_entrypoint_5(param_0->rotation);
            _gcdialogcamera_entrypoint_8();
        case 2:
            _capod_entrypoint_7(param_1, param_2);
    }
}

void func_80800A64_chmineprospector(Actor *param_0, s32 param_1, s32 param_2)
{
    MineProspectorMem *local_0;

    local_0 = actor_getAdditionalMem(param_0, 0);

    switch (local_0->unk10) {
        case 0:
            _capod_entrypoint_2(param_0->unk0, 15, param_2);
        case 2:
            local_0->unk10 = 1;
        case 1:
            _capod_entrypoint_6(param_0->unk0, param_1, param_2);
    }
}

void func_80800AF0_chmineprospector(Actor *param_0)
{
    _suexpression_entrypoint_10(actor_getAdditionalMem(param_0, 1), param_0->unk0, 0);
    func_8008FB10(param_0->position, 60.0f, 0.0f, 40.0f);

    switch (param_0->unk70_10) {
        case 1:
            func_80105834(param_0);
            if (func_80105998(param_0, 0.2f)) {
                _subaddiedialog_entrypoint_11(param_0->unk0, ASSET_F91_DIALOG_DILBERTA_GGM_RETURNED, 6, param_0->position, ZOOMBOX_SPRITE_32_DILBERTA);
            }
            if (func_80105998(param_0, 0.6f)) {
                event_sendToActorsOfType(PROP_143_BULLION_BILL, EVENT_31_RETURNED, 0);
            }
            if (func_80105A5C(param_0)) {
                func_80102424(param_0, 2);
            }
            func_80800D34_chmineprospector(param_0);
            break;
        case 2:
            func_80800D8C_chmineprospector(param_0);
    }
}

void func_80800BF4_chmineprospector(Actor *param_0)
{
    if (!flag_getValue(FLAG_05C_GGM_DILBERTA_ARRIVED) && !_glcutDll_entrypoint_20()) {
        actor_mark_delete(param_0);
        return;
    }

    if (flag_getValue(FLAG_083_GGM_DILBERTA_RETURNED) || _glcutDll_entrypoint_20()) {
        func_800C7A68(func_800D7520(func_80105494(param_0)->path_index),
                      0.999f, param_0->position);
        func_80102424(param_0, 2);
    } else if (param_0->unk7A_5) {
        actor_mark_delete(param_0);
        return;
    }
    func_80105A9C(param_0, 450.0f);
}

s32 func_80800CD4_chmineprospector(Actor *param_0, s32 param_1, s32 param_2)
{
    switch (param_1) {
        case EVENT_95_ACTOR_SPAWNED:
            _suexpression_entrypoint_7(param_0, 1, 0x32);
            _suexpression_entrypoint_12(actor_getAdditionalMem(param_0, 1), 60.0f, 20.0f);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80800D34_chmineprospector(Actor *param_0)
{
    _subaddieaudioquick_entrypoint_3(param_0, param_0->position, D_80801168_chmineprospector, 0.5f);
    if (rand_percentChance(0.1f)) {
        _subaddieaudioquick_entrypoint_2(param_0, param_0->position, D_80801178_chmineprospector);
    }
}

void func_80800D8C_chmineprospector(Actor *param_0)
{
    _subaddieaudioquick_entrypoint_4(param_0, param_0->position, D_80801184_chmineprospector,
                                     D_808011AC_chmineprospector);
    _subaddieaudioquick_entrypoint_3(param_0, param_0->position, D_80801194_chmineprospector,
                                     0.75f);
    _subaddieaudioquick_entrypoint_3(param_0, param_0->position, D_808011A0_chmineprospector,
                                     0.6f);
}

void func_80800DF8_chmineprospector(Actor *arg0) 
{
}
void func_80800E00_chmineprospector(Actor *this)
{
    if (actor_getAdditionalMem(this, 1)) {
        _suexpression_entrypoint_8(this, 1);
    }
}
