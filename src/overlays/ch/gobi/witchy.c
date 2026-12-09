#include "ch/gobi/witchy.h"

void func_808002DC_chgobiwitchy(Actor* arg0);
void func_8080024C_chgobiwitchy(Actor* arg0, s32 arg1, s32 arg2);

void func_8080000C_chgobiwitchy(Actor* arg0);
void func_808001C8_chgobiwitchy(Actor* arg0);
void func_808001E8_chgobiwitchy(Actor* arg0);
s32 chgobiwitchy_eventHandler(Actor* arg0, s32 msg, s32 arg2);

subaddiedialog_UnkStruct1 D_808003C0_chgobiwitchy[5] = {
    {1, ASSET_1079_DIALOG_GOBI_WW_MEET, 1, 0},
    {0x601, ASSET_107A_DIALOG_GOBI_WW_REPEAT, 2, 0},
    {512, ASSET_1116_DIALOG_GOBI_WW_MEET_AS_BANJO, 1, 0},
    {0x400, ASSET_1117_DIALOG_GOBI_WW_MEET_AS_KAZOOIE, 1, 0},
    {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0},
};
ActorAnimation D_808003E8_chgobiwitchy[5] = {{0.0f, 0, 0}, {11.8f, ASSET_221_ANIM_WW_GOBI_IDLE, 0}, {11.8f, ASSET_221_ANIM_WW_GOBI_IDLE, 0}, {4.5f, ASSET_222_ANIM_GOBI_UNKNOWN, 0}, {0.53f, ASSET_223_ANIM_GOBI_WALK, 0}};
ActorData D_80800410_chgobiwitchy = {MARKER_188_GOBI, PROP_137_WW_GOBI, ASSET_788_MODEL_GOBI, 1, D_808003E8_chgobiwitchy, func_80102EC0, func_8080000C_chgobiwitchy,
    actor_draw, 0, 0, 9.6f, 0, 0, {{16388, 296}}, func_808001C8_chgobiwitchy,
    NULL, 0, 0, func_808001E8_chgobiwitchy, actor_new, {{-32768, 1042}}, chgobiwitchy_eventHandler,
    NULL};
f32 D_80800458_chgobiwitchy[4] = {1.5e+02f, 5e+02f, 2.8e+02f, 1.2e+02f};
subaddiedialog_UnkStruct2 D_80800468_chgobiwitchy = {FLAG_087_DIALOG_WW_GOBI, 0, 600, ZOOMBOX_SPRITE_38_GOBI, 0, 14, 0, 0, 2};

ActorData* chgobiwitchy_entrypoint_0(void)
{
    return &D_80800410_chgobiwitchy;
}
void func_8080000C_chgobiwitchy(Actor* arg0)
{
    _suexpression_entrypoint_10(_suexpression_entrypoint_20(arg0), arg0->unk0, 0);
    _chgobicommon_entrypoint_0(arg0);
    func_8008FB10(arg0->position, 240.0f, 0.0f, 150.0f);
    switch (arg0->unk70_10) {
        case 1:
            func_808002DC_chgobiwitchy(arg0);
            break;

        case 2:
            break;

        case 4:
            func_80105834(arg0);
            if (func_80105A5C(arg0)) {
                actor_mark_delete(arg0);
                _capod_entrypoint_14();
                if (_gclevel_entrypoint_3(0x17)) {
                    _glcutDll_entrypoint_6(MAP_127_HFP_LAVA_SIDE, 0x47);
                }
            }
            break;
    }
    _chbadshad_entrypoint_2(arg0, 1, arg0->scale * 2.4f, NULL);
}

// func_80800104_chgobiwitchy
s32 chgobiwitchy_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    ExpressionState *expression;

    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_8080024C_chgobiwitchy(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            break;

        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_80800458_chgobiwitchy, arg0->scale);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            expression = _suexpression_entrypoint_7(arg0, 1, 0x38);
            _suexpression_entrypoint_12(expression, 40.0f, 60.0f);
            _suexpression_entrypoint_14(expression, 1.0f, 1.0f);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808001C8_chgobiwitchy(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
void func_808001E8_chgobiwitchy(Actor* arg0)
{
    if (flag_getValue(FLAG_097_WW_GOBI_FREED)) {
        actor_mark_delete(arg0);
        return;
    }
    func_80105A9C(arg0, 500.0f);
    func_80102FDC(arg0, 0.25f);
    arg0->unk94_16 = TRUE;
}

void func_8080024C_chgobiwitchy(Actor* arg0, s32 arg1, s32 arg2)
{
    _capod_entrypoint_22();
    if (arg1 == ASSET_107B_DIALOG_GOBI_WW_FREED) {
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 0.0f, 0.0f);
        func_80101FDC(arg0, 4);
        _capod_entrypoint_13(arg0->unk0, NULL, 1, 0x2031);
    } else {
        func_80101FDC(arg0, 1);
    }
}

void func_808002DC_chgobiwitchy(Actor* arg0)
{
    s32 talked;

    talked = FALSE;
    if (flag_getValue(FLAG_097_WW_GOBI_FREED)) {
        if (!func_800DB9B0()) {
            func_800F82D4(character_getActiveIndex(), 0);
            flag_setValueFalse(FLAG_087_DIALOG_WW_GOBI);
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_107B_DIALOG_GOBI_WW_FREED, 0xE, NULL, ZOOMBOX_SPRITE_38_GOBI);
            func_80101FDC(arg0, 3);
            talked = TRUE;
        }
    } else {
        talked = _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_80800468_chgobiwitchy, D_808003C0_chgobiwitchy, 5);
    }
    if (talked) {
        _capod_entrypoint_21(arg0->unk0, NULL, 0xA, 0);
    }
}
