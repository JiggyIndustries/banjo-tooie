#include "ch/mrsboggyhome.h"

void func_80800174_chmrsboggyhome(Actor* arg0);

void func_8080005C_chmrsboggyhome(Actor* arg0);
void func_808000D0_chmrsboggyhome(Actor* arg0);
void func_8080000C_chmrsboggyhome(Actor* arg0);
s32 func_808000F0_chmrsboggyhome(Actor* arg0, s32 msg, s32 arg2);

subaddiedialog_UnkStruct1 D_808001B0_chmrsboggyhome[4] = {{513, ASSET_12BB_DIALOG_MRS_BOGGY_HFP_MEET, 1, 0}, {0x601, ASSET_12BC_DIALOG_MRS_BOGGY_HFP_RETURN, 2, 0}, {0x400, ASSET_12BB_DIALOG_MRS_BOGGY_HFP_MEET, 1, 0}, {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0}};
ActorAnimation D_808001D0_chmrsboggyhome[4] = {{0.0f, 0, 0}, {2.1f, ASSET_3EE_ANIM_MRS_BOGGY_IDLE_KIDS_RETURNED, 0}, {2.1f, ASSET_3EE_ANIM_MRS_BOGGY_IDLE_KIDS_RETURNED, 0}, {2.1f, ASSET_3EE_ANIM_MRS_BOGGY_IDLE_KIDS_RETURNED, 1}};
ActorData D_808001F0_chmrsboggyhome = {MARKER_158_GENERIC, PROP_430_MRS_BOGGY_HOME, ASSET_6B7_MODEL_MRS_BOGGY, 1, D_808001D0_chmrsboggyhome, func_8080005C_chmrsboggyhome, func_80105834,
    actor_draw, 0, 0, 1.75f, 0, 0, {{0, 288}}, func_808000D0_chmrsboggyhome, NULL,
    0, 0, func_8080000C_chmrsboggyhome, actor_new, {{-32768, 1026}}, func_808000F0_chmrsboggyhome,
    NULL};
subaddiedialog_UnkStruct2 D_80800238_chmrsboggyhome = {FLAG_08B_DIALOG_WW_MRS_BOGGY, 0, 400, ZOOMBOX_SPRITE_3E_MRS_BOGGY, 0, 12, 6, 60, 2};

ActorData* chmrsboggyhome_entrypoint_0(void)
{
    return &D_808001F0_chmrsboggyhome;
}

void func_8080000C_chmrsboggyhome(Actor* arg0)
{
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 3);
    } else if (!flag_getValue(FLAG_1CD_WW_MRS_BOGGY_GONE_HOME)) {
        actor_mark_delete(arg0);
    }
}

void func_8080005C_chmrsboggyhome(Actor* arg0)
{
    _sudeflect_entrypoint_1(arg0->position, 200.0f, 0.0f, 100.0f, 10);
    _suexpression_entrypoint_10(_suexpression_entrypoint_20(arg0), arg0->unk0, 0);
    if (arg0->unk70_10 == 1) {
        func_80800174_chmrsboggyhome(arg0);
    }
}

void func_808000D0_chmrsboggyhome(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}

s32 func_808000F0_chmrsboggyhome(Actor* arg0, s32 msg, s32 arg2)
{
    ExpressionState *expression;

    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80102424(arg0, 1);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            expression = _suexpression_entrypoint_7(arg0, 1, 0x3E);
            _suexpression_entrypoint_12(expression, 60.0f, 20.0f);
            _suexpression_entrypoint_17(expression, 1000);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800174_chmrsboggyhome(Actor* arg0)
{
    _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_80800238_chmrsboggyhome, D_808001B0_chmrsboggyhome, 4);
}
