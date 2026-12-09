#include "ch/boggy/kidshome.h"

void func_80800214_chboggykidshome(Actor* arg0);
s32 func_808002C0_chboggykidshome(Actor* arg0);
void func_80800300_chboggykidshome(Actor* arg0);

void func_80800068_chboggykidshome(Actor* arg0);
void func_808000DC_chboggykidshome(Actor* arg0);
void func_80800024_chboggykidshome(Actor* arg0);
s32 func_808000FC_chboggykidshome(Actor* arg0, s32 msg, s32 arg2);

subaddiedialog_UnkStruct1 D_808003C0_chboggykidshome[5] = {
    {0x601, ASSET_12B5_DIALOG_MOGGY_HFP_MEET, 1, 0},
    {1, ASSET_12B6_DIALOG_MOGGY_HFP_RETURN, 2, 0},
    {512, ASSET_12B6_DIALOG_MOGGY_HFP_RETURN, 2, 0},
    {0x400, ASSET_12B6_DIALOG_MOGGY_HFP_RETURN, 2, 0},
    {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0},
};
subaddiedialog_UnkStruct1 D_808003E8_chboggykidshome[4] = {{513, ASSET_12B7_DIALOG_SOGGY_HFP_MEET, 1, 0}, {0x601, ASSET_12B8_DIALOG_SOGGY_HFP_RETURN, 2, 0}, {0x400, ASSET_12B7_DIALOG_SOGGY_HFP_MEET, 1, 0}, {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0}};
subaddiedialog_UnkStruct1 D_80800408_chboggykidshome[3] = {{0x601, ASSET_12B9_DIALOG_GROGGY_HFP_MEET, 1, 0}, {0x601, ASSET_12BA_DIALOG_GROGGY_HFP_RETURN, 2, 0}, {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0}};
ActorAnimation D_80800420_chboggykidshome[3] = {{0.0f, 0, 0}, {4.3f, ASSET_242_ANIM_MOGGY_IDLE, 0}, {4.3f, ASSET_242_ANIM_MOGGY_IDLE, 0}};
ActorAnimation D_80800438_chboggykidshome[3] = {{0.0f, 0, 0}, {2.3f, ASSET_244_ANIM_SOGGY_IDLE, 0}, {2.3f, ASSET_244_ANIM_SOGGY_IDLE, 0}};
ActorAnimation D_80800450_chboggykidshome[3] = {{0.0f, 0, 0}, {4.9f, ASSET_246_ANIM_GROGGY_IDLE, 0}, {4.9f, ASSET_246_ANIM_GROGGY_IDLE, 0}};
ActorData D_80800468_chboggykidshome = {MARKER_158_GENERIC, PROP_41D_MOGGY_HOME, ASSET_759_MODEL_MOGGY, 1, D_80800420_chboggykidshome, func_80800068_chboggykidshome,
    func_80105834, actor_draw, 0, 0, 1.0f, 0, 0, {{0, 288}}, func_808000DC_chboggykidshome,
    NULL, 0, 0, func_80800024_chboggykidshome, actor_new, {{-32768, 1026}}, func_808000FC_chboggykidshome,
    NULL};
ActorData D_808004B0_chboggykidshome = {MARKER_158_GENERIC, PROP_3E4_SOGGY_HOME, ASSET_75A_MODEL_SOGGY, 1, D_80800438_chboggykidshome, func_80800068_chboggykidshome, func_80105834,
    actor_draw, 0, 0, 1.0f, 0, 0, {{0, 296}}, func_808000DC_chboggykidshome, NULL,
    0, 0, func_80800024_chboggykidshome, actor_new, {{-32768, 1026}}, func_808000FC_chboggykidshome,
    NULL};
ActorData D_808004F8_chboggykidshome = {MARKER_158_GENERIC, PROP_34E_GROGGY_HOME, ASSET_75B_MODEL_GROGGY, 1, D_80800450_chboggykidshome, func_80800068_chboggykidshome, func_80105834,
    actor_draw, 0, 0, 2.0f, 0, 0, {{0, 288}}, func_808000DC_chboggykidshome, NULL,
    0, 0, func_80800024_chboggykidshome, actor_new, {{-32768, 1026}}, func_808000FC_chboggykidshome,
    NULL};
f32 D_80800540_chboggykidshome[4] = {1.6e+02f, 1.4e+02f, 1.4e+02f, 7e+01f};
f32 D_80800550_chboggykidshome[4] = {1.6e+02f, 1.4e+02f, 1.4e+02f, 7e+01f};
f32 D_80800560_chboggykidshome[4] = {1.8e+02f, 1.4e+02f, 1.4e+02f, 8e+01f};
subaddiedialog_UnkStruct2 D_80800570_chboggykidshome = {FLAG_0B8_DIALOG_WW_MOGGY, 0, 300, ZOOMBOX_SPRITE_3B_MOGGY, 0, 12, 6, 60, 2};
subaddiedialog_UnkStruct2 D_80800580_chboggykidshome = {FLAG_0B9_DIALOG_WW_SOGGY, 0, 300, ZOOMBOX_SPRITE_3C_SOGGY, 0, 12, 6, 60, 2};
subaddiedialog_UnkStruct2 D_80800590_chboggykidshome = {FLAG_0BA_DIALOG_WW_GROGGY, 0, 300, ZOOMBOX_SPRITE_3D_GROGGY, 0, 12, 6, 60, 2};
s16 D_808005A0_chboggykidshome[6] = {SFX_540_BLUBBER_TALK_2, SFX_42B_POOP_NOISE, SFX_558_BLUBBER_TALKING_3, SFX_559_BLUBBER_TALKING_4, SFX_557_BLUBBER_TALKING_1, 0};
f32 D_808005AC_chboggykidshome[4] = {0.6f, 0.72f, 0.86f, -1.0f};
s16 D_808005BC_chboggykidshome[8] = {33, 13, 217, 243, 25, 20000, 24000, 0};
s16 D_808005CC_chboggykidshome[14] = {19, SFX_486_BOILING_AND_BUBBLING, 13, 192, 217, 25, 28000, 32000, 21, 12, 204, 51, 0, 0};
s16 D_808005E8_chboggykidshome[12] = {19, SFX_5CA_UNKNOWN, 13, 217, 243, 24, 0, 0, 0, 0, 0, 0};

ActorData* chboggykidshome_entrypoint_0(void)
{
    return &D_80800468_chboggykidshome;
}
ActorData* chboggykidshome_entrypoint_1(void)
{
    return &D_808004B0_chboggykidshome;
}
ActorData* chboggykidshome_entrypoint_2(void)
{
    return &D_808004F8_chboggykidshome;
}
void func_80800024_chboggykidshome(Actor* arg0)
{
    if (!flag_getValue(FLAG_1CD_WW_MRS_BOGGY_GONE_HOME) && !_glcutDll_entrypoint_20()) {
        actor_mark_delete(arg0);
    }
}

void func_80800068_chboggykidshome(Actor* arg0)
{
    if (arg0->unk70_10 == 1) {
        func_80800214_chboggykidshome(arg0);
    }
    _sudeflect_entrypoint_0(arg0->position, 100.0f, 50.0f, 0xA);
    _suexpression_entrypoint_10(_suexpression_entrypoint_20(arg0), arg0->unk0, 0);
    func_80800300_chboggykidshome(arg0);
}

void func_808000DC_chboggykidshome(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
s32 func_808000FC_chboggykidshome(Actor* arg0, s32 msg, s32 arg2)
{
    ExpressionState *expression;

    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80102424(arg0, 1);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            expression = _suexpression_entrypoint_7(arg0, 1, func_808002C0_chboggykidshome(arg0));
            _suexpression_entrypoint_12(expression, 60.0f, 20.0f);
            _suexpression_entrypoint_17(expression, 0x3E8);
            break;

        case EVENT_52_DIALOG_CAMERA_FRAMING:
            switch (arg0->unk6C_9) {
                case PROP_41D_MOGGY_HOME:
                    _gcdialogcamera_entrypoint_3(D_80800540_chboggykidshome, arg0->scale);
                    break;
                case PROP_3E4_SOGGY_HOME:
                    _gcdialogcamera_entrypoint_3(D_80800550_chboggykidshome, arg0->scale);
                    break;
                case PROP_34E_GROGGY_HOME:
                    _gcdialogcamera_entrypoint_3(D_80800560_chboggykidshome, arg0->scale);
                    break;
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800214_chboggykidshome(Actor* arg0)
{
    switch (arg0->unk6C_9) {
        case PROP_41D_MOGGY_HOME:
            _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_80800570_chboggykidshome, D_808003C0_chboggykidshome, 5);
            break;
        case PROP_3E4_SOGGY_HOME:
            _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_80800580_chboggykidshome, D_808003E8_chboggykidshome, 4);
            break;
        case PROP_34E_GROGGY_HOME:
            _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_80800590_chboggykidshome, D_80800408_chboggykidshome, 3);
            break;
    }
}

s32 func_808002C0_chboggykidshome(Actor* arg0)
{
    s32 id;

    id = arg0->unk6C_9;
    if (id == PROP_41D_MOGGY_HOME) {
        return 0x3B;
    }
    if (id == PROP_3E4_SOGGY_HOME) {
        return 0x3C;
    }
    return 0x3D;
}

void func_80800300_chboggykidshome(Actor* arg0)
{
    if (func_801022E4(arg0) == 0x246) {
        if (func_80101E14(arg0, 0.0f)) {
            func_800C4B7C(D_808005A0_chboggykidshome[rand_iBounded(0, 5)]);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808005BC_chboggykidshome);
        }
        if (func_80101E14(arg0, 0.5f)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808005CC_chboggykidshome);
        }
        if (func_80101E4C(arg0, D_808005AC_chboggykidshome)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808005E8_chboggykidshome);
        }
    }
}
