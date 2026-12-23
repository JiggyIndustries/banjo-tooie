#include "common.h"
#include "ch/firefx.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/musicplayer.h"
#include "core2/rand.h"
#include "su/expression.h"
#include "ca/pod.h"
#include "core2/particle/particle.h"
#include "core2/gc/dialog.h"
#include "core2/collectable.h"
#include "core2/model/modelRender.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"
#include "core2/actorcollision.h"
#include "core2/actorplayer.h"
#include "core2/sfxchannel.h"
#include "gc/dialogcamera.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddieitem.h"
#include "su/baddiepallette.h"
#include "su/baddieskeleton.h"

s32 _capod_entrypoint_2(ActorMarker *, u32, s32);
s32 _capod_entrypoint_3(u32);
s32 _capod_entrypoint_6(ActorMarker *, s32, s32);

typedef struct {
    /* 0x000 */ BaddieItem item;
    /* 0x014 */ BaddiePalette palette;
    /* 0x824 */ s32 unk824;
} NicecavemenMem;
extern void modelRender_setAppendageVisibility(s32, s32);
typedef union {
    ActorMarker *local_0;
    s32 local_1;
} CaveEvent60;
typedef struct {
    f32 v[7];
} CavemenSnd;
void func_80800624_chnicecavemen(Actor *actor, ModelBin *arg);
void func_8080077C_chnicecavemen(Actor *actor, s32 dialog_id, s32 choice);
int func_80801178_chnicecavemen(Actor *actor);
void func_80800AB8_chnicecavemen(Actor *actor, s32 state);
int func_80800BF8_chnicecavemen(Actor *actor);
int func_80800C6C_chnicecavemen(Actor *actor);
void func_80801200_chnicecavemen(Actor *actor);
s32 func_8080126C_chnicecavemen(Actor *actor);
int func_808013D0_chnicecavemen(Actor *actor, s32 dialog_a, s32 dialog_b);
void func_80801428_chnicecavemen(Actor *actor);
void func_80801464_chnicecavemen(Actor *actor, s32 arg_a, s32 arg_b);
void func_80801508_chnicecavemen(Actor *actor, s32 arg_a, s32 arg_b);
int func_80801580_chnicecavemen(Actor *actor);
void func_80800CC8_chnicecavemen(Actor *actor);
s32 func_8080134C_chnicecavemen(Actor *actor, subaddiedialog_UnkStruct2 *dialog, subaddiedialog_UnkStruct1 *lines, s32 line_count, s32 camera_id);
extern void _chfirefx_entrypoint_4(Actor *, GraphicsBuffers *);

void func_80800128_chnicecavemen(Actor *actor);
void func_808003B8_chnicecavemen(Actor* arg0);
void func_80800030_chnicecavemen(Actor *actor);
s32 func_808003D8_chnicecavemen(Actor *actor, s32 msg, s32 arg);
void func_80801604_chnicecavemen(Actor *actor);
s32 func_808016E8_chnicecavemen(Actor *actor, s32 event, CaveEvent60 arg);

subaddiedialog_UnkStruct1 D_80801810_chnicecavemen[7] = {
    {1, ASSET_17CF_DIALOG_OOGLE_BOOGLE_FIRST_MEET, 1, 0},
    {1, ASSET_17D0_DIALOG_OOGLE_BOOGLE_REMINDER, 2, 0},
    {512, ASSET_1810_DIALOG_OOGLE_BOOGLE_MEET_AS_BANJO, 1, 0},
    {512, ASSET_17D0_DIALOG_OOGLE_BOOGLE_REMINDER, 2, 0},
    {0x400, ASSET_180F_DIALOG_OOGLE_BOOGLE_MEET_AS_KAZOOIE, 1, 0},
    {0x400, ASSET_17D0_DIALOG_OOGLE_BOOGLE_REMINDER, 2, 0},
    {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0},
};
subaddiedialog_UnkStruct1 D_80801848_chnicecavemen[7] = {
    {1, ASSET_17D1_DIALOG_OOGLE_BOOGLE_FED_NEED_HEAT, 1, 0},
    {1, ASSET_17D2_DIALOG_OOGLE_BOOGLE_FED_NEED_HEAT_REMINDER, 2, 0},
    {512, ASSET_17D1_DIALOG_OOGLE_BOOGLE_FED_NEED_HEAT, 1, 0},
    {512, ASSET_17D2_DIALOG_OOGLE_BOOGLE_FED_NEED_HEAT_REMINDER, 2, 0},
    {0x400, ASSET_17D1_DIALOG_OOGLE_BOOGLE_FED_NEED_HEAT, 1, 0},
    {0x400, ASSET_17D2_DIALOG_OOGLE_BOOGLE_FED_NEED_HEAT_REMINDER, 2, 0},
    {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0},
};
subaddiedialog_UnkStruct1 D_80801880_chnicecavemen[7] = {
    {1, ASSET_17D3_DIALOG_OOGLE_BOOGLE_WARM_NEED_FOOD, 1, 0},
    {1, ASSET_17D4_DIALOG_OOGLE_BOOGLE_WARM_NEED_FOOD_REMINDER, 2, 0},
    {512, ASSET_17D3_DIALOG_OOGLE_BOOGLE_WARM_NEED_FOOD, 1, 0},
    {512, ASSET_17D4_DIALOG_OOGLE_BOOGLE_WARM_NEED_FOOD_REMINDER, 2, 0},
    {0x400, ASSET_17D3_DIALOG_OOGLE_BOOGLE_WARM_NEED_FOOD, 1, 0},
    {0x400, ASSET_17D4_DIALOG_OOGLE_BOOGLE_WARM_NEED_FOOD_REMINDER, 2, 0},
    {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0},
};
subaddiedialog_UnkStruct1 D_808018B8_chnicecavemen[4] = {{1, ASSET_17D9_DIALOG_OOGLE_BOOGLE_ALL_HAPPY, 2, 0}, {512, ASSET_17D9_DIALOG_OOGLE_BOOGLE_ALL_HAPPY, 2, 0}, {0x400, ASSET_17D9_DIALOG_OOGLE_BOOGLE_ALL_HAPPY, 2, 0}, {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0}};
f32 D_808018D8_chnicecavemen[4] = {130.0f, 120.0f, 120.0f, 60.0f};
s16 D_808018E8_chnicecavemen[18] = {29, ASSET_7E8_MODEL_TDL_PARTICLE_UNKNOWN, 43, 1382, 1382, 34, 512, 512, 1920, 1920, 21, 0, 192, 30, 4, 4, 0, 0};
ActorAnimation D_8080190C_chnicecavemen[14] = {
    {0.0f, 0, 0},
    {6.5f, ASSET_2CD_ANIM_OOGLE_BOOGLE_1_IDLE, 1},
    {6.5f, ASSET_2CD_ANIM_OOGLE_BOOGLE_1_IDLE, 1},
    {6.02f, ASSET_2E2_ANIM_OOGLE_BOOGLE_WARM_IDLE, 1},
    {3.73f, ASSET_2D6_ANIM_OOGLE_BOOGLE_1_DANCE, 1},
    {6.5f, ASSET_2CD_ANIM_OOGLE_BOOGLE_1_IDLE, 1},
    {6.02f, ASSET_2E2_ANIM_OOGLE_BOOGLE_WARM_IDLE, 1},
    {3.7f, ASSET_2D0_ANIM_OOGLE_BOOGLE_1_EAT, 2},
    {6.5f, ASSET_2CD_ANIM_OOGLE_BOOGLE_1_IDLE, 1},
    {6.5f, ASSET_2CD_ANIM_OOGLE_BOOGLE_1_IDLE, 1},
    {6.02f, ASSET_2E2_ANIM_OOGLE_BOOGLE_WARM_IDLE, 1},
    {0.43f, ASSET_2D5_ANIM_OOGLE_BOOGLE_DANCE_ENTER, 2},
    {3.73f, ASSET_2D6_ANIM_OOGLE_BOOGLE_1_DANCE, 1},
    {3.73f, ASSET_2D6_ANIM_OOGLE_BOOGLE_1_DANCE, 1},
};
ActorAnimation D_8080197C_chnicecavemen[14] = {
    {0.0f, 0, 0},
    {8.45f, ASSET_2CF_ANIM_OOGLE_BOOGLE_3_IDLE, 1},
    {8.45f, ASSET_2CF_ANIM_OOGLE_BOOGLE_3_IDLE, 1},
    {6.15f, ASSET_2E1_ANIM_OOGLE_BOOGLE_WARM_IDLE, 1},
    {3.95f, ASSET_2D4_ANIM_OOGLE_BOOGLE_3_DANCE, 1},
    {8.45f, ASSET_2CF_ANIM_OOGLE_BOOGLE_3_IDLE, 1},
    {6.15f, ASSET_2E1_ANIM_OOGLE_BOOGLE_WARM_IDLE, 1},
    {3.7f, ASSET_2D2_ANIM_OOGLE_BOOGLE_3_EAT, 2},
    {8.45f, ASSET_2CF_ANIM_OOGLE_BOOGLE_3_IDLE, 1},
    {8.45f, ASSET_2CF_ANIM_OOGLE_BOOGLE_3_IDLE, 1},
    {6.15f, ASSET_2E1_ANIM_OOGLE_BOOGLE_WARM_IDLE, 1},
    {0.0f, 0, 1},
    {3.95f, ASSET_2D4_ANIM_OOGLE_BOOGLE_3_DANCE, 1},
    {3.95f, ASSET_2D4_ANIM_OOGLE_BOOGLE_3_DANCE, 1},
};
ActorAnimation D_808019EC_chnicecavemen[14] = {
    {0.0f, 0, 0},
    {7.33f, ASSET_2CE_ANIM_OOGLE_BOOGLE_2_IDLE, 1},
    {7.33f, ASSET_2CE_ANIM_OOGLE_BOOGLE_2_IDLE, 1},
    {6.02f, ASSET_2E2_ANIM_OOGLE_BOOGLE_WARM_IDLE, 1},
    {2.6f, ASSET_2D3_ANIM_OOGLE_BOOGLE_2_DANCE, 1},
    {7.33f, ASSET_2CE_ANIM_OOGLE_BOOGLE_2_IDLE, 1},
    {6.02f, ASSET_2E2_ANIM_OOGLE_BOOGLE_WARM_IDLE, 1},
    {3.7f, ASSET_2D1_ANIM_OOGLE_BOOGLE_2_EAT, 2},
    {7.33f, ASSET_2CE_ANIM_OOGLE_BOOGLE_2_IDLE, 1},
    {7.33f, ASSET_2CE_ANIM_OOGLE_BOOGLE_2_IDLE, 1},
    {6.02f, ASSET_2E2_ANIM_OOGLE_BOOGLE_WARM_IDLE, 1},
    {0.0f, 0, 1},
    {2.6f, ASSET_2D3_ANIM_OOGLE_BOOGLE_2_DANCE, 1},
    {2.6f, ASSET_2D3_ANIM_OOGLE_BOOGLE_2_DANCE, 1},
};
ActorData D_80801A5C_chnicecavemen = {MARKER_30F_OOGLE_BOOGLE, PROP_3A6_OOGLE_BOOGLE_1, ASSET_7E5_MODEL_OOGLE_BOOGLE, 1, D_8080190C_chnicecavemen, func_80800128_chnicecavemen, func_80105834,
    actor_drawWithPreDrawEvent, 0, 0, 1.0f, 0, 0, {{16512, 356}}, func_808003B8_chnicecavemen,
    NULL, 0x828, 0, func_80800030_chnicecavemen, actor_new, {{-32768, 29714}},
    func_808003D8_chnicecavemen, NULL};
ActorData D_80801AA4_chnicecavemen = {MARKER_30F_OOGLE_BOOGLE, PROP_42B_OOGLE_BOOGLE_2, ASSET_7E5_MODEL_OOGLE_BOOGLE, 1, D_808019EC_chnicecavemen, func_80800128_chnicecavemen, func_80105834,
    actor_drawWithPreDrawEvent, 0, 0, 1.0f, 0, 0, {{16512, 356}}, func_808003B8_chnicecavemen,
    NULL, 0x828, 0, func_80800030_chnicecavemen, actor_new, {{-32768, 29714}},
    func_808003D8_chnicecavemen, NULL};
ActorData D_80801AEC_chnicecavemen = {MARKER_30F_OOGLE_BOOGLE, PROP_42C_OOGLE_BOOGLE_3, ASSET_7E5_MODEL_OOGLE_BOOGLE, 1, D_8080197C_chnicecavemen, func_80800128_chnicecavemen, func_80105834,
    actor_drawWithPreDrawEvent, 0, 0, 1.0f, 0, 0, {{16512, 356}}, func_808003B8_chnicecavemen,
    NULL, 0x828, 0, func_80800030_chnicecavemen, actor_new, {{-32768, 29714}},
    func_808003D8_chnicecavemen, NULL};
ActorData D_80801B34_chnicecavemen = {
    MARKER_310_OOGLE_BOOGLE_FIRE_PIT, PROP_3A8_OOGLE_BOOGLE_FIRE_PIT, ASSET_6FB_MODEL_DUMMY, 1, NULL, _chfirefx_entrypoint_3, func_80105834, _chfirefx_entrypoint_4, 0xFA0,
    0, 0.0f, 0, 0, {{0, 0}}, NULL, func_80108ED0, 0, 0, func_80801604_chnicecavemen, actor_new,
    {{-0x8000, 25600}}, (s32 (*)(Actor *, s32, s32)) func_808016E8_chnicecavemen, NULL
};
subaddiedialog_UnkStruct2 D_80801B7C_chnicecavemen = {FLAG_16F_DIALOG_TDL_OOGLE_BOOGLES, 0, 300, ZOOMBOX_SPRITE_A2_OOGLE_BOOGLE, 0, 12, 6, 60, 0};
CavemenSnd D_80801B8C_chnicecavemen = {0.64f, 0.72f, 0.78f, 0.85f, 0.92f, 0.99f, -1.0f};
s16 D_80801BA8_chnicecavemen[12] = {19, SFX_49A_FREEZING_SHIVER, 14, 307, 332, 38, 22, 20000, 1, 300, 1800, 0};
s16 D_80801BC0_chnicecavemen[22] = {1040, 29, ASSET_9DD_SPRITE_SMOKE_1, 34, 51, 64, 76, 89, 21, 51, 179, 45, 30, 40, 42, 12, 51, 256, 384, 15, 0, 0};
s16 D_80801BEC_chnicecavemen[24] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 31, -8537, 28928, 34, 51, 64, 76, 89, 21, 51, 179, 45, 20, 30, 43, 204, 256, 14, 8,
    10, 0, 0
};
s16 D_80801C1C_chnicecavemen[34] = {
    29, ASSET_6A4_MODEL_DIRT_PIECE, 22, 4482, 27, -200, -300, 39, -600, -600, 600, 600, 45, 120, 140, 34, 7, 10, 3, 5, 43,
    358, 460, 21, 0, 179, 4, 102, 7, 2, 14, 5, 10, 0
};
s16 D_80801C60_chnicecavemen[12] = {19, SFX_402_BANJO_LANDING_02, 22, 24000, 13, 243, 268, 1, 300, 1800, 0, 0};
s16 D_80801C78_chnicecavemen[10] = {19, SFX_4D9_T_REX_JUMP_2, 13, 153, 179, 1, 300, 1800, 0, 0};
s16 D_80801C8C_chnicecavemen[10] = {19, SFX_49C_CROC_BITE, 13, 384, 409, 1, 300, 1800, 0, 0};
s16 D_80801CA0_chnicecavemen[12] = {19, SFX_56B_COLD_IDLE, 13, 217, 243, 22, 18000, 1, 300, 1800, 0, 0};
s16 D_80801CB8_chnicecavemen[12] = {19, SFX_449_BANJO_HEADSCRATCH, 13, 192, 217, 1, 300, 1800, 22, 15000, 0, 0};
f32 D_80801CD0_chnicecavemen[7] = {0.01f, 0.07f, 0.12f, 0.19f, 0.25f, 0.31f, -1.0f};
s16 D_80801CEC_chnicecavemen[4] = {19, SFX_5BB_UNKNOWN, 2, 0};
s16 D_80801CF4_chnicecavemen[10] = {19, SFX_434_GULPING, 10, 153, 22, 28000, 1, 300, 1800, 0};
s16 D_80801D08_chnicecavemen[10] = {19, SFX_49C_CROC_BITE, 13, 192, 217, 1, 300, 1800, 0, 0};
f32 D_80801D1C_chnicecavemen[3] = {0.2f, 0.5f, -1.0f};
s16 D_80801D28_chnicecavemen[8] = {19, SFX_5B3_OOGLE_BOOGLE_DANCE_1, 22, 18000, 1, 300, 1800, 0};
s16 D_80801D38_chnicecavemen[8] = {19, SFX_5B4_OOGLE_BOOGLE_DANCE_2, 22, 18000, 1, 300, 1800, 0};
s16 D_80801D48_chnicecavemen[10] = {19, SFX_564_UNKNOWN, 13, 166, 192, 1, 300, 1800, 0, 0};
f32 D_80801D5C_chnicecavemen[5] = {0.09f, 0.2f, 0.31f, 0.43f, -1.0f};
f32 D_80801D70_chnicecavemen[9] = {0.09f, 0.23f, 0.35f, 0.48f, 0.6f, 0.73f, 0.85f, 0.97f, -1.0f};
s16 D_80801D94_chnicecavemen[10] = {19, SFX_449_BANJO_HEADSCRATCH, 13, 153, 179, 1, 300, 1800, 0, 0};
f32 D_80801DA8_chnicecavemen[4] = {0.06f, 0.15f, 0.24f, -1.0f};
f32 D_80801DB8_chnicecavemen[6] = {0.06f, 0.15f, 0.24f, -1.0f, 0.0f, 0.0f};

ActorData* chnicecavemen_entrypoint_0(void)
{
    return &D_80801A5C_chnicecavemen;
}
ActorData* chnicecavemen_entrypoint_1(void)
{
    return &D_80801AA4_chnicecavemen;
}
ActorData* chnicecavemen_entrypoint_2(void)
{
    return &D_80801AEC_chnicecavemen;
}
ActorData* chnicecavemen_entrypoint_3(void)
{
    return &D_80801B34_chnicecavemen;
}
void func_80800030_chnicecavemen(Actor *actor)
{
    s32 state;
    u32 variant;

    variant = actor->unk74_7;
    actor->actorData[6] = 0;
    switch (variant) {
        case 0x32:
            actor->actorData[4] = FLAG_324_TDL_OOGLE_BOOGLE_FIRE_1_LIT;
            actor->actorData[5] = FLAG_16C_TDL_OOGLE_BOOGLE_1_FED;
            break;
        case 0x33:
            actor->actorData[4] = FLAG_325_TDL_OOGLE_BOOGLE_FIRE_2_LIT;
            actor->actorData[5] = FLAG_16D_TDL_OOGLE_BOOGLE_2_FED;
            break;
        case 0x34:
            actor->actorData[4] = FLAG_326_TDL_OOGLE_BOOGLE_FIRE_3_LIT;
            actor->actorData[5] = FLAG_16E_TDL_OOGLE_BOOGLE_3_FED;
    }
    if (_glcutDll_entrypoint_20() != 0) {
        state = 0xD;
    } else if (flag_getValue(actor->actorData[4]) != 0) {
        if (flag_getValue(actor->actorData[5]) != 0) {
            state = 0xC;
        } else {
            state = 0xA;
        }
    } else {
        if (flag_getValue(actor->actorData[5]) != 0) {
            state = 9;
        } else {
            state = 1;
        }
    }
    func_80102424(actor, state);
    func_80801200_chnicecavemen(actor);
}

void func_80800128_chnicecavemen(Actor *actor)
{
    NicecavemenMem *data;
    data = actor_getAdditionalMem(actor, 0);
    func_800F4F34(character_getActiveIndex(), actor->position, 60.0f, 50.0f);
    _suexpression_entrypoint_10(actor_getAdditionalMem(actor, 1), actor->unk0, 0);
    switch (actor->unk70_10) {
        case 1:
            if (flag_getValue(actor->actorData[4])) {
                func_800F7B9C(character_getActiveIndex(), 0x93);
                func_80800AB8_chnicecavemen(actor, 8);
            } else {
                func_8080134C_chnicecavemen(actor, &D_80801B7C_chnicecavemen,
                                            D_80801810_chnicecavemen, 7, 2);
            }
            break;
        case 5:
        case 6:
            func_80801178_chnicecavemen(actor);
            if (data->item.timer > 0.75f) {
                func_80800AB8_chnicecavemen(actor, 7);
            }
            break;
        case 7:
            func_80801178_chnicecavemen(actor);
            if (func_80101DDC(actor)) {
                if (data->unk824) {
                    if (data->unk824) {
                        func_800F82D4(character_getActiveIndex(), 0);
                        data->unk824 = 0;
                    }
                    _subaddiedialog_entrypoint_11(actor->unk0, ASSET_17D7_DIALOG_OOGLE_BOOGLE_FED, 14, actor->position,
                                                  ZOOMBOX_SPRITE_A2_OOGLE_BOOGLE);
                    func_80800AB8_chnicecavemen(actor,
                                                flag_getValue(actor->actorData[4]) ? 4 : 2);
                }
            }
            break;
        case 9:
            if (flag_getValue(actor->actorData[4])) {
                func_80800AB8_chnicecavemen(actor, 8);
            } else {
                func_8080134C_chnicecavemen(actor, &D_80801B7C_chnicecavemen,
                                            D_80801848_chnicecavemen, 7, 2);
            }
            break;
        case 10:
            func_8080134C_chnicecavemen(actor, &D_80801B7C_chnicecavemen,
                                        D_80801880_chnicecavemen, 7, 3);
            break;
        case 11:
            if (func_80101DDC(actor)) {
                func_80800AB8_chnicecavemen(actor, 12);
            }
            break;
        case 12:
            func_8080134C_chnicecavemen(actor, &D_80801B7C_chnicecavemen,
                                        D_808018B8_chnicecavemen, 4, 4);
    }
    func_80800CC8_chnicecavemen(actor);
    _subaddiepalette_entrypoint_1(actor, &data->palette);
}

void func_808003B8_chnicecavemen(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
s32 func_808003D8_chnicecavemen(Actor *actor, s32 msg, s32 arg)
{
    ExpressionState *expr;
    s32 dialog_id;
    s32 item_dialog_id;
    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_8080077C_chnicecavemen(actor, ((s16 *) &arg)[0], ((s16 *) &arg)[1]);
            break;
        case EVENT_29_MODEL_LOADED:
            _subaddiepalette_entrypoint_4(actor, &((NicecavemenMem *) actor_getAdditionalMem(actor, 0))->palette);
            break;
        case EVENT_0B_CAMERA_PATH_ENDED:
            switch (arg) {
                case 9:
                case 12:
                case 16:
                    func_800F7F98(character_getActiveIndex(), 0);
                    if (!func_80800C6C_chnicecavemen(actor)) {
                        if (flag_getValue(actor->actorData[5]))
                            dialog_id = ASSET_17D9_DIALOG_OOGLE_BOOGLE_ALL_HAPPY;
                        else
                            dialog_id = ASSET_17D4_DIALOG_OOGLE_BOOGLE_WARM_NEED_FOOD_REMINDER;
                        func_80801464_chnicecavemen(actor, 3, 1);
                        _subaddiedialog_entrypoint_11(actor->unk0, dialog_id, 0xE,
                                                      actor->position, ZOOMBOX_SPRITE_A2_OOGLE_BOOGLE);
                    }
                    return 4;
                case 1:
                    if (character_includedInTransformMask(character_getActiveIndex(), 0x400))
                        item_dialog_id = ASSET_1811_DIALOG_OOGLE_BOOGLE_CHOCOLATE_AS_KAZOOIE;
                    else
                        item_dialog_id = ASSET_17FD_DIALOG_OOGLE_BOOGLE_JIGGY_TEETH_MARKS;
                    func_80801464_chnicecavemen(actor, 3, 1);
                    _subaddiedialog_entrypoint_11(actor->unk0, item_dialog_id, 0xE, actor->position,
                                                  ZOOMBOX_SPRITE_A2_OOGLE_BOOGLE);
                    return 4;
                default:
                    return 3;
            }
        case EVENT_1F_ACTOR_PRE_DRAW:
            func_80800624_chnicecavemen(actor, *(ModelBin **) &arg);
            break;
        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_808018D8_chnicecavemen, actor->scale);
            break;
        case EVENT_57_DIALOG_CAMERA_REQUEST:
            return func_808013D0_chnicecavemen(actor, arg & 0xFFFF,
                                               (arg & 0xFFFF0000) >> 16);
        case EVENT_95_ACTOR_SPAWNED:
            expr = _suexpression_entrypoint_7(actor, 1, 0xA2);
            _suexpression_entrypoint_12(expr, 6e+01f, 15.0f);
            _suexpression_entrypoint_17(expr, 800);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80800624_chnicecavemen(Actor *actor, ModelBin *arg)
{
    s32 is_variant_b;
    s32 is_dance;
    NicecavemenMem *palette;
    s32 anim_id;
    s32 blend;

    palette = actor_getAdditionalMem(actor, 0);
    anim_id = func_801022E4(actor);
    actor_predrawMethod(actor);
    is_variant_b = actor->unk6C_9 == PROP_42C_OOGLE_BOOGLE_3 ? 1 : 0;
    switch (anim_id) {
        case 0x2D5:
        case 0x2D6:
            is_dance = 1;
            break;
        default:
            is_dance = 0;
            break;
    }
    modelRender_setAppendageVisibility(3, is_variant_b);
    modelRender_setAppendageVisibility(4, is_variant_b);
    modelRender_setAppendageVisibility(5, is_dance);
    modelRender_setAppendageVisibility(7, actor->unk74_7 - 0x31);
    modelRender_setAppendageVisibility(8, actor->unk74_7 - 0x31);
    if (palette->palette.state == 1) {
        blend = (s32) func_800F12D4(palette->palette.timer, 0.0f, palette->palette.duration, 0.0f, 255.0f);
    } else {
        blend = palette->palette.asset == 0x7E7 ? 0 : 255;
    }
    func_800DF6BC(blend, 255);
    _subaddiepalette_entrypoint_3(actor, &palette->palette, arg);
}

void func_8080077C_chnicecavemen(Actor *actor, s32 dialog_id, s32 choice)
{
    NicecavemenMem *data;
    s32 local_1;
    s32 local_2;
    s32 local_3;
    s32 local_4;
    s32 next_state;

    switch (dialog_id) {
        case ASSET_17D5_DIALOG_OOGLE_BOOGLE_ASK_FOR_BURGER:
        case ASSET_1803_DIALOG_OOGLE_BOOGLE_ASK_FRIES:
            if (choice > 0) {
                data = actor_getAdditionalMem(actor, 0);
                func_800FC660(0xE);
                func_80800AB8_chnicecavemen(actor, flag_getValue(actor->actorData[4]) ? 6 : 5);
                _subaddieitem_entrypoint_0(&data->item, actor->actorData[6], -1, 1);
                _subaddieitem_entrypoint_2(&data->item);
            } else {
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_17D6_DIALOG_OOGLE_BOOGLE_FOOD_REFUSED, 15, actor->position, ZOOMBOX_SPRITE_A2_OOGLE_BOOGLE);
            }
            break;
        case ASSET_17D7_DIALOG_OOGLE_BOOGLE_FED:
            if (!func_80800BF8_chnicecavemen(actor)) {
                func_80801428_chnicecavemen(actor);
            }
            func_80800AB8_chnicecavemen(actor, flag_getValue(actor->actorData[4]) ? 12 : 9);
            break;
        case ASSET_17D8_DIALOG_OOGLE_BOOGLE_TRIBE_COMPLETE:
            func_80801508_chnicecavemen(actor, 1, 0x30);
            collectable_spawnItem(JIGGY_2D_TDL_OOGLE_BOOGLE_TRIBE, TYPE_1_JIGGY, NULL, 1, NULL);
            break;
        case ASSET_17FD_DIALOG_OOGLE_BOOGLE_JIGGY_TEETH_MARKS:
        case ASSET_1811_DIALOG_OOGLE_BOOGLE_CHOCOLATE_AS_KAZOOIE:
            func_80801428_chnicecavemen(actor);
            func_80800AB8_chnicecavemen(actor, 12);
            break;
        default:
            local_1 =
                _subaddiedialog_entrypoint_9(actor, dialog_id, D_80801810_chnicecavemen, 7);
            local_2 =
                _subaddiedialog_entrypoint_9(actor, dialog_id, D_80801848_chnicecavemen, 7);
            local_3 =
                _subaddiedialog_entrypoint_9(actor, dialog_id, D_80801880_chnicecavemen, 7);
            local_4 =
                _subaddiedialog_entrypoint_9(actor, dialog_id, D_808018B8_chnicecavemen, 4);
            if (_subaddiedialog_entrypoint_10(local_1) || _subaddiedialog_entrypoint_10(local_3)) {
                if (func_80801580_chnicecavemen(actor)) {
                    _subaddiedialog_entrypoint_11(actor->unk0,
                                                  func_8080126C_chnicecavemen(actor), 0x4E,
                                                  actor->position, ZOOMBOX_SPRITE_A2_OOGLE_BOOGLE);
                } else {
                    func_800C01A8(100, 0);
                    func_800C0850();
                    func_80801428_chnicecavemen(actor);
                    func_80800AB8_chnicecavemen(actor,
                                                flag_getValue(actor->actorData[4]) ? 10 : 1);
                }
            } else if (_subaddiedialog_entrypoint_10(local_2)) {
                func_80801428_chnicecavemen(actor);
                func_80800AB8_chnicecavemen(actor, 9);
            } else if (_subaddiedialog_entrypoint_10(local_4)) {
                if (!func_80800BF8_chnicecavemen(actor)) {
                    func_80801428_chnicecavemen(actor);
                }
                func_80800AB8_chnicecavemen(actor, 12);
            } else {
                if (flag_getValue(actor->actorData[4])) {
                    if (flag_getValue(actor->actorData[5])) {
                        next_state = 12;
                    } else {
                        next_state = 10;
                    }
                } else if (flag_getValue(actor->actorData[5])) {
                    next_state = 9;
                } else {
                    next_state = 1;
                }
                func_80801428_chnicecavemen(actor);
                func_80800AB8_chnicecavemen(actor, next_state);
            }
    }
}

void func_80800AB8_chnicecavemen(Actor *actor, s32 state)
{
    NicecavemenMem *data;
    s32 food_flag;
    u32 variant;
    data = actor_getAdditionalMem(actor, 0);
    switch (state) {
        case 7:
            break;
        case 11:
            if (func_801021BC(actor, 0xB) != 0) {
                break;
            }
            state = 0xC;
        // fallthrough
        case 12:
            func_80800C6C_chnicecavemen(actor);
            break;
        case 8:
            food_flag = 0;
            variant = actor->unk74_7;
            switch (variant) {
                case 0x32:
                    food_flag = 0x10;
                    break;
                case 0x33:
                    food_flag = 0xC;
                    break;
                case 0x34:
                    food_flag = 9;
            }
            func_80801508_chnicecavemen(actor, food_flag, 0x28);
            func_800F7F98(character_getActiveIndex(), 1);
            if (_subaddiepalette_entrypoint_2(actor, &data->palette, ASSET_7E7_PALETTE_OOGLE_BOOGLE_WARM, 3.0f) != 0) {
                func_800BBCB8(actor->position, 0, 1.0f, 1,
                              D_808018E8_chnicecavemen);
            }
            break;
    }
    func_80102424(actor, state);
}

// True when both 3-bit counters (0x16C, 0x324) are full and the jiggy is not yet given.
int func_80800BF8_chnicecavemen(Actor *actor)
{
    int count_a;
    s32 count_b;

    if (!collectable_isSpawned(JIGGY_2D_TDL_OOGLE_BOOGLE_TRIBE, TYPE_1_JIGGY)) {
        count_a = flag_countTrue(FLAG_16C_TDL_OOGLE_BOOGLE_1_FED, 3) == 3;
        count_b = flag_countTrue(FLAG_324_TDL_OOGLE_BOOGLE_FIRE_1_LIT, 3) == 3;
        return count_a && count_b;
    }
    return 0;
}

int func_80800C6C_chnicecavemen(Actor *actor)
{
    if (func_80800BF8_chnicecavemen(actor)) {
        func_80102424(actor, 4);
        _subaddiedialog_entrypoint_11(actor->unk0, ASSET_17D8_DIALOG_OOGLE_BOOGLE_TRIBE_COMPLETE, 0xE, actor->position, ZOOMBOX_SPRITE_A2_OOGLE_BOOGLE);
        return 1;
    }
    return 0;
}

void func_80800CC8_chnicecavemen(Actor *actor)
{
    s32 anim_id;
    f32 anim_progress;
    s32 loop_snd;
    f32 local_3[3];
    f32 local_4[3];
    f32 local_5[3];
    CavemenSnd local_6;
    s32 local_7;
    s32 local_8;
    f32 local_9[3];
    f32 local_10[3];

    anim_id = func_801022E4(actor);
    anim_progress = func_80101F24(actor);
    loop_snd = 0;
    switch (anim_id) {
        case 0x2CD:
            if (func_80101E14(actor, 0.7f)) {
                if (_subaddieskeleton_entrypoint_2(actor->unk0, 4, local_3)) {
                    ml_vec3f_copy(local_4, local_3);
                    ml_translateAngleDist(local_4, actor->rotation[1], -50.0f);
                    local_4[1] += 30.0f;
                    func_800BABB8(0, local_3, local_4, 1.0f, D_80801BC0_chnicecavemen);
                }
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_80801CA0_chnicecavemen);
            }
            loop_snd = 1;
            break;
        case 0x2CF:
            if (_subaddieaudioquick_entrypoint_4(actor, actor->position,
                                                 D_80801CB8_chnicecavemen,
                                                 D_80801CD0_chnicecavemen) &&
                rand_percentChance(0.4f) && _subaddieskeleton_entrypoint_2(actor->unk0, 5, local_5)) {
                func_800BBCB8(local_5, actor->position, 1.0f, 3, D_80801BEC_chnicecavemen);
            }
            loop_snd = 0.4f < anim_progress;
            break;
        case 0x2CE:
            local_6 = D_80801B8C_chnicecavemen;
            _subaddieaudioquick_entrypoint_4(actor, actor->position, D_80801C60_chnicecavemen,
                                             local_6.v);
            loop_snd = anim_progress < 0.6f;
            break;
        case 0x2D0:
        case 0x2D1:
        case 0x2D2:
            if (func_80101E4C(actor, D_80801D1C_chnicecavemen)) {
                func_8010D930(4, actor->unk70_0, actor->position,
                              D_80801CEC_chnicecavemen);
            }
            if (func_80101E14(actor, 0.83f)) {
                func_8010D930(4, actor->unk70_0, actor->position,
                              D_80801CF4_chnicecavemen);
            }
            if (func_80101E14(actor, 0.08f)) {
                func_8010D930(4, actor->unk70_0, actor->position,
                              D_80801D08_chnicecavemen);
            }
            break;
        case 0x2D6:
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80801D28_chnicecavemen,
                                             0.05f);
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80801D38_chnicecavemen,
                                             0.16f);
            break;
        case 0x2D4:
            _subaddieaudioquick_entrypoint_4(actor, actor->position, D_80801D48_chnicecavemen,
                                             D_80801D5C_chnicecavemen);
            break;
        case 0x2D3:
            _subaddieaudioquick_entrypoint_4(actor, actor->position, D_80801C60_chnicecavemen,
                                             D_80801D70_chnicecavemen);
            break;
        case 0x2E2:
            local_7 = 0;
            _subaddieaudioquick_entrypoint_4(actor, actor->position, D_80801C8C_chnicecavemen,
                                             D_80801DA8_chnicecavemen);
            if (_subaddieaudioquick_entrypoint_3(actor, actor->position,
                                                 D_80801C78_chnicecavemen, 0.3f)) {
                local_7 = 1;
                local_8 = 4;
            }
            if (_subaddieaudioquick_entrypoint_3(actor, actor->position,
                                                 D_80801D94_chnicecavemen, 0.84f)) {
                local_7 = 1;
                local_8 = 6;
            }
            if (local_7 && _subaddieskeleton_entrypoint_2(actor->unk0, local_8, local_9)) {
                ml_vec3f_copy(local_10, local_9);
                ml_translateAngleDist(local_10, actor->rotation[1] - 30.0f, -20.0f);
                local_10[1] -= 30.0f;
                func_800BBCB8(local_9, local_10, 1.0f, rand_iBounded(4, 8),
                              D_80801C1C_chnicecavemen);
            }
            break;
        case 0x2E1:
            _subaddieaudioquick_entrypoint_4(actor, actor->position, D_80801C8C_chnicecavemen,
                                             D_80801DB8_chnicecavemen);
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80801C78_chnicecavemen,
                                             0.3f);
    }
    _subaddieaudioloop_entrypoint_4(actor, actor->position, loop_snd, D_80801BA8_chnicecavemen);
}

int func_80801178_chnicecavemen(Actor *actor)
{
    NicecavemenMem *data;
    f32 hand_pos[3];
    data = actor_getAdditionalMem(actor, 0);
    _subaddieskeleton_entrypoint_3(actor->unk0, 4, hand_pos);
    if (_subaddieitem_entrypoint_3(actor, hand_pos, &data->item)) {
        data->unk824 = 1;
        func_800F8300(character_getActiveIndex(), 2, actor->position);
        flag_setValueTrue(actor->actorData[5]);
        return 1;
    }
    return 0;
}

void func_80801200_chnicecavemen(Actor *actor)
{
    NicecavemenMem *data;
    s32 palette_id;

    data = actor_getAdditionalMem(actor, 0);

    if ((flag_getValue(actor->actorData[4]) != 0) || (_glcutDll_entrypoint_20() != 0)) {
        palette_id = ASSET_7E7_PALETTE_OOGLE_BOOGLE_WARM;
    } else {
        palette_id = ASSET_7E6_PALETTE_OOGLE_BOOGLE_COLD;
    }
    _subaddiepalette_entrypoint_0(actor, &data->palette, palette_id & 0xFFFF);
}

// Picks which food item (0x3CA or 0x3CB) the caveman asks for; returns the dialog id.
s32 func_8080126C_chnicecavemen(Actor *actor)
{
    s32 player;

    player = character_getActiveIndex();
    if (actor->actorData[6] == 0) {
        if (rand_percentChance(0.5f)) {
            if (character_getInventByProp(player, PROP_3CA_PICKUP_BURGER) > 0)
                actor->actorData[6] = PROP_3CA_PICKUP_BURGER;
            else
                actor->actorData[6] = PROP_3CB_PICKUP_FRIES;
        } else {
            if (character_getInventByProp(player, PROP_3CB_PICKUP_FRIES) > 0)
                actor->actorData[6] = PROP_3CB_PICKUP_FRIES;
            else
                actor->actorData[6] = PROP_3CA_PICKUP_BURGER;
        }
    } else if (!character_getInventByProp(player, actor->actorData[6])) {
        actor->actorData[6] = actor->actorData[6] == 0x3CA ? PROP_3CB_PICKUP_FRIES : PROP_3CA_PICKUP_BURGER;
    }
    return actor->actorData[6] == 0x3CA ? ASSET_17D5_DIALOG_OOGLE_BOOGLE_ASK_FOR_BURGER : ASSET_1803_DIALOG_OOGLE_BOOGLE_ASK_FRIES;
}

s32 func_8080134C_chnicecavemen(Actor *actor, subaddiedialog_UnkStruct2 *dialog, subaddiedialog_UnkStruct1 *lines, s32 line_count, s32 camera_id)
{
    s32 result;

    dialog->unkE = camera_id;
    result = _subaddiedialog_entrypoint_8(actor, actor->position, dialog, lines, line_count);
    if (!result) {
        return 0;
    }
    if (_subaddiedialog_entrypoint_9(actor, result, lines, line_count) != 3) {
        func_80801464_chnicecavemen(actor, 2, 0);
    }
    return 1;
}

int func_808013D0_chnicecavemen(Actor *actor, s32 dialog_a, s32 dialog_b)
{
    if (_gcdialogcamera_entrypoint_0(dialog_a, dialog_b)) {
        if (actor->actorData[0] != 2) {
            func_80801464_chnicecavemen(actor, 2, 1);
        }
        return 2;
    }
    return 1;
}

void func_80801428_chnicecavemen(Actor *actor)
{
    if (actor->actorData[0] != 0) {
        _capod_entrypoint_3(0);
        actor->actorData[0] = 0;
    }
}

void func_80801464_chnicecavemen(Actor *actor, s32 arg_a, s32 arg_b)
{
    s32 cam_state = actor->actorData[0];
    switch (cam_state) {
        case 0:
            _capod_entrypoint_2(actor->unk0, 0x13, 0);
        // fallthrough
        case 1:
            _capod_entrypoint_8(1);
            actor->actorData[0] = 2;
            _gcdialogcamera_entrypoint_3(D_808018D8_chnicecavemen,
                                         actor->scale);
            _gcdialogcamera_entrypoint_4(actor->position);
            _gcdialogcamera_entrypoint_5(actor->rotation);
            _gcdialogcamera_entrypoint_8();
        // fallthrough
        case 2:
            _capod_entrypoint_7(arg_a, arg_b);
    }
}

void func_80801508_chnicecavemen(Actor *actor, s32 arg_a, s32 arg_b)
{
    switch (actor->actorData[0]) {
        case 0:
            _capod_entrypoint_2(actor->unk0, 0x13, arg_b);

        case 2:
            actor->actorData[0] = 1;

        case 1:
            _capod_entrypoint_6(actor->unk0, arg_a, arg_b);
    }
}

int func_80801580_chnicecavemen(Actor *actor)
{
    s32 player;

    player = character_getActiveIndex();
    if (!character_includedInTransformMask(player, 0x201)) {
        return 0;
    }
    if (!func_8010CB84(actor->position, 300)) {
        return 0;
    }
    return character_getInventByProp(player, PROP_3CA_PICKUP_BURGER) > 0 || character_getInventByProp(player, PROP_3CB_PICKUP_FRIES) > 0;
}

// Fire pit: a fire hit lights it; other messages go to the fire effect.
void func_80801604_chnicecavemen(Actor *actor)
{
    u32 variant;

    variant = actor->unk74_7;
    switch (variant) {
        case 0x32:;
        case 0x33:
            _chfirefx_entrypoint_2(actor, 1.2f, 50.0f, 0xF, 0xD);
            actor->actorData[4] =
                (actor->unk74_7 - 0x32 + FLAG_324_TDL_OOGLE_BOOGLE_FIRE_1_LIT);
            break;
        case 0x34:
            _chfirefx_entrypoint_2(actor, 1.5f, 100.0f, 0x14, 5);
            actor->actorData[4] = FLAG_326_TDL_OOGLE_BOOGLE_FIRE_3_LIT;
            func_80102FDC(actor, 1.0f);
    }
    if ((flag_getValue(actor->actorData[4]) != 0) ||
        (_glcutDll_entrypoint_20() != 0)) {
        actor_disableCollision(actor);
        func_80101FDC(actor, 2);
    }
}

s32 func_808016E8_chnicecavemen(Actor *actor, s32 event, CaveEvent60 arg)
{
    if (event == EVENT_40_ACTOR_KILLED) {
        if (arg.local_0->unk18_16) {
            event_sendToActorByMarker(arg.local_0, EVENT_92_EGG_LIT_FIRE, 0);
        }
        // Matching: empty block needed for the match.
        if (arg.local_0) {
        }
        actor_disableCollision(actor);
        func_80101FDC(actor, 2);
        flag_setValueTrue(actor->actorData[4]);
        comusic_playTrack(0xE);
        return 1;
    }
    return _chfirefx_entrypoint_5(actor, event, arg.local_1);
}
