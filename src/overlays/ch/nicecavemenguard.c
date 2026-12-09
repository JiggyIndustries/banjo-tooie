#include "ch/nicecavemenguard.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
} NicecavemenguardData;

#define NICECAVEMENGUARD_DATA(a) ((NicecavemenguardData *) (a)->actorData)

#define GUARD_DATA(a) ((NiceCavemenGuardData*)(a)->actorData)

void func_808004FC_chnicecavemenguard(Actor* arg0);
void func_808005D4_chnicecavemenguard(Actor* arg0, s32 arg1, s32 arg2);
void func_80800600_chnicecavemenguard(Actor* arg0);
void func_80800608_chnicecavemenguard(Actor* arg0);
void func_80800730_chnicecavemenguard(Actor* arg0);
void func_8080075C_chnicecavemenguard(Actor* arg0);
void func_808007A8_chnicecavemenguard(Actor* arg0);

void func_808000D4_chnicecavemenguard(Actor *actor);
void func_80800388_chnicecavemenguard(Actor* arg0);
void func_8080000C_chnicecavemenguard(Actor* arg0);
s32 func_808003A8_chnicecavemenguard(Actor* arg0, s32 msg, s32 arg2);

subaddiedialog_UnkStruct1 D_808008C0_chnicecavemenguard[5] = {
    {513, ASSET_17E5_DIALOG_OOGLE_BOOGLE_CAVE_GUARD_FIRST_MEET, 1, 0},
    {0x401, ASSET_17E6_DIALOG_OOGLE_BOOGLE_CAVE_GUARD_REMINDER, 2, 0},
    {0x400, ASSET_181B_DIALOG_OOGLE_BOOGLE_CAVE_GUARD_MEET_AS_KAZOOIE, 1, 0},
    {512, ASSET_181C_DIALOG_OOGLE_BOOGLE_CAVE_GUARD_REPEAT_AS_BANJO, 2, 0},
    {0xFFFEDFFF, ASSET_120E_DIALOG_NPC_REFUSE_ENTRY, 3, 0},
};
ActorAnimation D_808008E8_chnicecavemenguard[7] = {
    {0.0f, 0, 0},
    {5.0f, ASSET_2ED_ANIM_UNGA_BUNGA_CAVE_GUARD_IDLE, 1},
    {5.0f, ASSET_2ED_ANIM_UNGA_BUNGA_CAVE_GUARD_IDLE, 1},
    {4.0f, ASSET_2EE_ANIM_UNGA_BUNGA_UNKNOWN, 2},
    {1.4f, ASSET_2EF_ANIM_UNGA_BUNGA_SCARED, 2},
    {0.66f, ASSET_2F0_ANIM_UNGA_BUNGA_RUN, 1},
    {4.0f, ASSET_2EE_ANIM_UNGA_BUNGA_UNKNOWN, 1},
};
ActorData D_80800920_chnicecavemenguard = {MARKER_30E_NICE_CAVEMEN_GUARD, PROP_3A5_NICE_CAVEMEN_GUARD, ASSET_7EE_MODEL_UNGA_BUNGA, 1, D_808008E8_chnicecavemenguard, func_80102EC0, func_808000D4_chnicecavemenguard,
    actor_drawWithPreDrawEvent, 0x5DC, 0, 1.5f, FLAG_186_TDL_OOGLE_BOOGLE_CAVE_GUARD_SCARED_OFF, ASSET_7E7_PALETTE_OOGLE_BOOGLE_WARM, {{16516, 292}}, func_80800388_chnicecavemenguard,
    NULL, 0, 0, func_8080000C_chnicecavemenguard, actor_new, {{-31728, 5138}},
    func_808003A8_chnicecavemenguard, NULL};
subaddiedialog_UnkStruct2 D_80800968_chnicecavemenguard = {FLAG_323_DIALOG_TDL_OOGLE_BOOGLE_CAVE_GUARD, 0, 350, ZOOMBOX_SPRITE_96_UNGA_BUNGA, 0, 12, 2, 60, 2};
f32 D_80800978_chnicecavemenguard[3] = {-3e+02f, -1e+02f, -3.5e+02f};
f32 D_80800984_chnicecavemenguard[3] = {3e+02f, 4.5e+02f, 1.5e+02f};
s16 D_80800990_chnicecavemenguard[6] = {19, SFX_417_HITTING_AN_ENEMY_3, 13, 192, 217, 0};
f32 D_8080099C_chnicecavemenguard[4] = {0.64f, 0.73f, 0.82f, -1.0f};
f32 D_808009AC_chnicecavemenguard[4] = {0.0f, 0.23f, 0.32f, 0.42f};
f32 D_808009BC_chnicecavemenguard[4] = {0.9f, 1.1f, 1.05f, 1.0f};
s16 D_808009CC_chnicecavemenguard[4] = {SFX_5BE_CAVEMAN_TALK_3, SFX_5BC_CAVEMAN_TALK_1, SFX_5BD_CAVEMAN_TALK_2, SFX_5BD_CAVEMAN_TALK_2};
s16 D_808009D4_chnicecavemenguard[4] = {32000, 22000, 22000, 22000};
s16 D_808009DC_chnicecavemenguard[6] = {774, 1, 200, 3000, 7, 0};
s16 D_808009E8_chnicecavemenguard[4] = {19, SFX_5B6_CAVEMAN_SCARED, 24, 0};
extern s16 D_808009FC_chnicecavemenguard[10];

ActorData* chnicecavemenguard_entrypoint_0(void)
{
    return &D_80800920_chnicecavemenguard;
}

void func_8080000C_chnicecavemenguard(Actor* arg0)
{
    if (_glcutDll_entrypoint_20())
    {
        func_80102424(arg0, 6);
    }
    else if (flag_getValue(FLAG_186_TDL_OOGLE_BOOGLE_CAVE_GUARD_SCARED_OFF))
    {
        actor_mark_delete(arg0);
        return;
    }
    func_80102FDC(arg0, arg0->scale * 1.25f);
    ml_vec3f_copy(GUARD_DATA(arg0)->unk0, arg0->position);
    ml_translateAngleDist(GUARD_DATA(arg0)->unk0, arg0->rotation[1] + 180.0f, 150.0f);
    func_80105A9C(arg0, 400.0f);
    func_80105BAC(arg0);
}

void func_808000D4_chnicecavemenguard(Actor *actor)
{
    s32 unk_0;
    f32 *pos;
    u32 state;
    unk_0 = 0;
    func_800F7B9C(character_getActiveIndex(), 0x7E);
    if (actor_getAdditionalMem(actor, 1) != 0) {
        _suexpression_entrypoint_10(actor_getAdditionalMem(actor, 1), actor->unk0, 0);
    }
    state = actor->unk70_10;
    switch (state) {
        case 1:
            unk_0 = 1;
            func_80800600_chnicecavemenguard(actor);
            if (character_includedInTransformMask(character_getActiveIndex(), 0x60000) == 0) {
                _subaddiedialog_entrypoint_8(actor, actor->position,
                                             &D_80800968_chnicecavemenguard,
                                             D_808008C0_chnicecavemenguard, 5);
            }
            state = actor->unk70_10;
            break;

        case 2:
            unk_0 = 1;
            func_80800600_chnicecavemenguard(actor);
            state = actor->unk70_10;
            break;

        case 3:
            unk_0 = 1;
            func_80800608_chnicecavemenguard(actor);
            if (func_80101DDC(actor) != 0) {
                _subaddieaudioloop_entrypoint_2(actor);
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_17E7_DIALOG_OOGLE_BOOGLE_CAVE_GUARD_NOT_SCARED, 7, actor->position, ZOOMBOX_SPRITE_96_UNGA_BUNGA);
                func_80102424(actor, 2);
            }
            state = actor->unk70_10;
            break;

        case 4:
            func_80800730_chnicecavemenguard(actor);
            if (func_80101DDC(actor) != 0) {
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_17E8_DIALOG_OOGLE_BOOGLE_CAVE_GUARD_SCARED_OFF, 4, actor->position, ZOOMBOX_SPRITE_96_UNGA_BUNGA);
                func_80102424(actor, 5);
            }
            state = actor->unk70_10;
            break;

        case 5:
            func_8080075C_chnicecavemenguard(actor);
            func_80105854(actor);
            func_800F4F34(character_getActiveIndex(), actor->position, 80.0f, 100.0f);
            if (func_80105A5C(actor) != 0) {
                flag_setValueTrue(FLAG_186_TDL_OOGLE_BOOGLE_CAVE_GUARD_SCARED_OFF);
                _capod_entrypoint_14();
                func_800F7F98(character_getActiveIndex(), 0);
            }
            state = actor->unk70_10;
            break;

        case 6:
            func_80800608_chnicecavemenguard(actor);
            state = actor->unk70_10;
    }

    pos = actor->position;
    if (state != 5) {
        if (_sudeflect_entrypoint_0(pos, 100.0f, 180.0f, 0xA) & 2) {
            _sudeflect_entrypoint_4(9, pos);
        }
    }
    if ((unk_0 != 0) && (_sudeflect_entrypoint_3(NICECAVEMENGUARD_DATA(actor)->unk0, actor->rotation,
                                                   D_80800978_chnicecavemenguard,
                                                   D_80800984_chnicecavemenguard, 2) &
                           2)) {
        _sudeflect_entrypoint_4(9, actor->position);
    }
}

void func_80800388_chnicecavemenguard(Actor* arg0)
{
    func_8080080C_chnicecavemenguard(arg0);
}

s32 func_808003A8_chnicecavemenguard(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg)
    {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_808005D4_chnicecavemenguard(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            return TRUE;

        case EVENT_1D_T_REX_SHORT_ROAR:
        case EVENT_1E_T_REX_LONG_ROAR:
            if (func_800F52B8(character_getActiveIndex(), arg0->unk0) == 0x18 && arg0->unk70_10 == 1)
            {
                func_80102424(arg0, 3);
                return TRUE;
            }
            break;

        case EVENT_1B_T_REX_LARGE_ROAR:
            if (func_800F52B8(character_getActiveIndex(), arg0->unk0) == 0x17 && arg0->unk70_10 == 1)
            {
                _capod_entrypoint_13(arg0->unk0, NULL, 6, 0x20);
                func_800F7F98(character_getActiveIndex(), 1);
                func_80102424(arg0, 4);
                return TRUE;
            }
            break;

        case EVENT_29_MODEL_LOADED:
            func_808007A8_chnicecavemenguard(arg0);
            return TRUE;

        case EVENT_2A_MODEL_UNLOADED:
            func_8080080C_chnicecavemenguard(arg0);
            return TRUE;

        case EVENT_1F_ACTOR_PRE_DRAW:
            func_808004FC_chnicecavemenguard(arg0);
            return TRUE;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808004FC_chnicecavemenguard(Actor* arg0)
{
    actor_predrawMethod(arg0);
    modelRender_setAppendageVisibility(5, 1);
    modelRender_setAppendageVisibility(6, 1);
    modelRender_setAppendageVisibility(8, 3);
    switch (arg0->unk70_10)
    {
        case 5:
            modelRender_setAppendageVisibility(4, 0);
            modelRender_setAppendageVisibility(7, 0);
            return;

        case 4:
            if (func_80101F24(arg0) > 0.26f)
            {
                modelRender_setAppendageVisibility(4, 0);
                modelRender_setAppendageVisibility(7, 1);
                return;
            }
            break;
    }
    modelRender_setAppendageVisibility(4, 1);
    modelRender_setAppendageVisibility(7, 0);
}

void func_808005D4_chnicecavemenguard(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 != ASSET_17E8_DIALOG_OOGLE_BOOGLE_CAVE_GUARD_SCARED_OFF)
    {
        func_80102424(arg0, 1);
    }
}

void func_80800600_chnicecavemenguard(Actor* arg0)
{
}

void func_80800608_chnicecavemenguard(Actor* arg0)
{
    s32 i;

    if (arg0->unk5F == 0)
    {
        arg0->unk5F = sfxsource_runCommandList(0, arg0->position, D_808009DC_chnicecavemenguard);
    }
    for (i = 0; i < 4; i++)
    {
        if (func_80101E14(arg0, D_808009AC_chnicecavemenguard[i]))
        {
            sfxsource_setSfxId(arg0->unk5F, D_808009CC_chnicecavemenguard[i]);
            sfxsource_setPitch(arg0->unk5F, D_808009BC_chnicecavemenguard[i] + rand_fBounded(-0.02f, 0.02f));
            sfxsource_setVolume(arg0->unk5F, D_808009D4_chnicecavemenguard[i]);
            func_800C3BDC(arg0->unk5F);
            break;
        }
    }
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80800990_chnicecavemenguard, D_8080099C_chnicecavemenguard);
}

void func_80800730_chnicecavemenguard(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_808009E8_chnicecavemenguard, 0.0f);
}

void func_8080075C_chnicecavemenguard(Actor* arg0)
{
    NiceCavemenGuardF32x3 frames = {{0.06f, 0.56f, -1.0f}};

    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_808009FC_chnicecavemenguard, (f32 *) &frames);
}

s16 D_808009FC_chnicecavemenguard[10] = {19, SFX_404_BANJO_LANDING_04, 13, 243, 268, 22, 14000, 0, 0, 0};

void func_808007A8_chnicecavemenguard(Actor* arg0)
{
    ExpressionState *expression;

    if (!actor_getAdditionalMem(arg0, 1))
    {
        _suexpression_entrypoint_7(arg0, 1, 0x96);
        expression = actor_getAdditionalMem(arg0, 1);
        _suexpression_entrypoint_12(expression, 60.0f, 15.0f);
        _suexpression_entrypoint_17(expression, 800);
    }
}

void func_8080080C_chnicecavemenguard(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
