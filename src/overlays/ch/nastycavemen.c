#include "ch/nastycavemen.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
} NastyCavemenData;

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC[3];
    /* 0x18 */ f32 unk18[3];
    /* 0x24 */ f32 unk24[3];
} NastyCavemenMem;

extern s16 D_801275CA;

#define NASTY_DATA(a) ((NastyCavemenData*)(a)->actorData)

void func_8080067C_chnastycavemen(Actor *actor);
void func_80800B10_chnastycavemen(Actor* arg0, GraphicsBuffers *arg1);
s32 func_808009BC_chnastycavemen(Actor* arg0, s32 msg, s32 arg2);
void func_80800BE0_chnastycavemen(Actor* arg0);
void func_80800E68_chnastycavemen(Actor* arg0, GraphicsBuffers *arg1);
void func_8080103C_chnastycavemen(Actor* arg0);
s32 func_80800E90_chnastycavemen(Actor *actor, s32 msg, s32 msg_arg);

ActorAnimation D_808010B0_chnastycavemen[7] = {
    {0.0f, 0, 0},
    {3.1f, ASSET_2F1_ANIM_UNGA_BUNGA_RELIC_GUARD_IDLE, 1},
    {2.4f, ASSET_2F2_ANIM_UNGA_BUNGA_ALERT, 2},
    {3.3f, ASSET_2F3_ANIM_UNGA_BUNGA_THROW_OUT, 1},
    {3.5f, ASSET_2F4_ANIM_UNGA_BUNGA_RELIC_GONE, 2},
    {0.66f, ASSET_2F0_ANIM_UNGA_BUNGA_RUN, 1},
    {3.5f, ASSET_2F4_ANIM_UNGA_BUNGA_RELIC_GONE, 1},
};
ActorData D_808010E8_chnastycavemen = {MARKER_1DE_UNGA_BUNGA_RELIC_GUARD, PROP_1DA_UNGA_BUNGA_RELIC_GUARD, ASSET_7EE_MODEL_UNGA_BUNGA, 1, D_808010B0_chnastycavemen, func_80102EC0, func_8080067C_chnastycavemen,
    func_80800B10_chnastycavemen, 0, 0, 0.0f, 0, 0, {{4, 1056}}, NULL, NULL, 0x58,
    0, NULL, actor_new, {{-31744, 21522}}, func_808009BC_chnastycavemen, NULL};
s16 D_80801130_chnastycavemen[4] = {19, SFX_5B6_CAVEMAN_SCARED, 0, 0};
s16 D_80801138_chnastycavemen[6] = {19, SFX_5C6_SLEEP_1, 13, 204, 217, 0};
s16 D_80801144_chnastycavemen[6] = {19, SFX_5C7_SLEEP_2, 13, 204, 217, 0};
s16 D_80801150_chnastycavemen[4] = {19, SFX_4AA_UNKNOWN, 0, 0};
s16 D_80801158_chnastycavemen[6] = {19, SFX_5CE_UNKNOWN, 10, 230, 0, 0};
f32 D_80801164_chnastycavemen[4] = {0.6f, 0.74f, 0.88f, -1.0f};
s16 D_80801174_chnastycavemen[4] = {19, SFX_417_HITTING_AN_ENEMY_3, 0, 0};
f32 D_8080117C_chnastycavemen[4] = {0.2385f, 0.358f, 0.3946f, -1.0f};
s16 D_8080118C_chnastycavemen[4] = {19, SFX_417_HITTING_AN_ENEMY_3, 0, 0};
ActorAnimation D_80801194_chnastycavemen[5] = {{0.0f, 0, 0}, {3.7f, ASSET_2F5_ANIM_UNGA_BUNGA_ENTRANCE_GUARD_IDLE, 0}, {3.7f, ASSET_2F5_ANIM_UNGA_BUNGA_ENTRANCE_GUARD_IDLE, 0}, {0.6333333f, ASSET_2F6_ANIM_UNGA_BUNGA_WALK, 0}, {3.7f, ASSET_2F5_ANIM_UNGA_BUNGA_ENTRANCE_GUARD_IDLE, 0}};
ActorData D_808011BC_chnastycavemen = {MARKER_158_GENERIC, PROP_1DB_UNGA_BUNGA_ENTRANCE_GUARD, ASSET_7EE_MODEL_UNGA_BUNGA, 1, D_80801194_chnastycavemen, func_80102EC0, func_80800BE0_chnastycavemen,
    func_80800E68_chnastycavemen, 0xBB8, 0, 1.0f, 0, 0, {{4, 32}}, func_8080103C_chnastycavemen,
    NULL, 0, 0, NULL, actor_new, {{-32768, 17426}}, func_80800E90_chnastycavemen,
    NULL};
Vec2f D_80801204_chnastycavemen[5] = {{0.0f, 0.0f}, {0.25f, 1.0f}, {0.5f, 0.0f}, {0.75f, 1.0f}, {1.0f, 0.0f}};

ActorData* chnastycavemen_entrypoint_0(void)
{
    return &D_808010E8_chnastycavemen;
}

int func_8080000C_chnastycavemen(void)
{
    return activePlayer_includedInTransformMask(ALLOW_CLOCKWORK) && _character_findCharOfTransform(TRANSFORM_1_BK) == -1 && _character_findCharOfTransform(TRANSFORM_B_KAZOOIE) == -1;
}

int func_80800060_chnastycavemen(void)
{
    return activePlayer_getHeldProp() == 0x1D9 || character_getInventByProp(character_getActiveIndex(), PROP_1D9_PICKUP_GOLD_RELIC);
}

s32 func_808000AC_chnastycavemen(s32 arg0, s32* map, s32* exit)
{
    switch (arg0)
    {
        default:
        case 1:
            *map = MAP_C5_MT_TREASURE_CHAMBER;
            *exit = 3;
            break;

        case 2:
            *map = MAP_112_TDL_TERRYDACTYLAND;
            *exit = 5;
            break;

        case 5:
            *map = MAP_112_TDL_TERRYDACTYLAND;
            *exit = 0xD;
            break;
    }
    return TRUE;
}

s32 func_8080010C_chnastycavemen(Actor* arg0)
{
    s32 map;
    s32 exit;

    if (func_80800060_chnastycavemen())
    {
        func_800900D0(PROP_1D9_PICKUP_GOLD_RELIC);
    }
    switch (activePlayer_getTransformation())
    {
        case TRANSFORM_A_BANJO:
        case TRANSFORM_B_KAZOOIE:
            func_800904C8(0x97);
            break;

        case TRANSFORM_11_CLOCKWORK:
            break;

        default:
            func_808000AC_chnastycavemen(D_801275CA, &map, &exit);
            _gcgoto_entrypoint_1(map, exit);
            break;
    }
    return TRUE;
}

int func_80800194_chnastycavemen(Actor* arg0, s32 arg1)
{
    s32 notClockwork;
    s32 sp30;
    s32 stable;
    s32 sp28;
    s32 sp24;

    notClockwork = !character_includedInTransformMask(arg1, ALLOW_CLOCKWORK);
    sp30 = func_800F651C(arg1);
    stable = character_isStable(arg1);
    sp28 = func_800F72DC(arg1);
    sp24 = func_800F56AC(arg1) == 0x10;
    return func_800F6478(arg1) && notClockwork && sp24 && (sp28 || (stable && !sp30));
}

void func_80800268_chnastycavemen(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 textId;
    NastyCavemenMem* mem;

    if (arg1 == arg0->unk70_10)
    {
        return;
    }
    switch (arg1)
    {
        case 2:
            if (arg2)
            {
                _capod_entrypoint_13(arg0->unk0, NULL, 5, 0x2830);
            }
            else
            {
                _capod_entrypoint_13(arg0->unk0, NULL, 1, 0x30);
            }
            break;

        case 4:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801130_chnastycavemen);
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_17EE_DIALOG_UNGA_BUNGA_RELIC_GONE, 8, arg0->position, ZOOMBOX_SPRITE_96_UNGA_BUNGA);
            break;

        case 3:
            if (activePlayer_getTransformation() == TRANSFORM_B_KAZOOIE)
            {
                textId = ASSET_1805_DIALOG_UNGA_BUNGA_GET_OUT_AS_KAZOOIE;
            }
            else if (func_80800060_chnastycavemen())
            {
                textId = ASSET_17DB_DIALOG_UNGA_BUNGA_THROW_OUT_RELIC;
            }
            else
            {
                textId = ASSET_17DA_DIALOG_UNGA_BUNGA_THROW_OUT;
            }
            _subaddiedialog_entrypoint_11(arg0->unk0, textId, 0x6C, arg0->position, ZOOMBOX_SPRITE_96_UNGA_BUNGA);
            break;

        case 5:
            mem = actor_getAdditionalMem(arg0, 0);
            ml_vec3f_copy(mem->unk0, arg0->position);
            ml_vec3f_copy(mem->unkC, arg0->rotation);
            ml_vec3f_copy(mem->unk18, mem->unk0);
            ml_vec3f_copy(mem->unk24, mem->unkC);
            break;

        case 6:
            arg0->unk64_20 = TRUE;
            break;
    }
    func_80102424(arg0, arg1);
}

void func_808003FC_chnastycavemen(Actor* arg0)
{
    NastyCavemenMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    ml_vec3f_copy(arg0->position, mem->unk18);
    ml_vec3f_copy(arg0->rotation, mem->unk24);
    func_80105BAC(arg0);
    func_80105230(arg0, NULL);
    func_80105834(arg0);
    ml_vec3f_copy(mem->unk18, arg0->position);
    ml_vec3f_copy(mem->unk24, arg0->rotation);
    ml_vec3f_copy(arg0->position, mem->unk0);
    ml_vec3f_copy(arg0->rotation, mem->unkC);
    if (func_80105A5C(arg0))
    {
        func_80800268_chnastycavemen(arg0, 6, 1);
        _glcutDll_entrypoint_17();
    }
}

void func_808004C4_chnastycavemen(Actor* arg0)
{
    NastyCavemenMem* mem;
    f32 vec[3];
    Unkfunc_800E0960_1 *model;

    if ((s32)arg0->unk70_10 >= 5 && arg0->unk0->unk10 != 0)
    {
        mem = actor_getAdditionalMem(arg0, 0);
        model = func_8010262C(arg0->unk0, 6);
        ml_getdiff_vec3f(vec, mem->unk18, arg0->position);
        ml_vec3f_apply_scale(vec, 0.1f);
        func_800E0C20(model, 3, 1.0f, vec[0], vec[1], vec[2]);
        vec[0] = mlDiffDegF(mem->unk24[0], arg0->rotation[0]);
        vec[1] = mlDiffDegF(mem->unk24[1], arg0->rotation[1]);
        vec[2] = mlDiffDegF(mem->unk24[2], arg0->rotation[2]);
        func_800E0AFC(model, 3, 1.0f, vec[0], vec[1], vec[2]);
        func_800E0C20(model, 0x56, -1.0f, -1.65625f, 20.34375f, -7.125f);
        func_800E0AFC(model, 0x56, -1.0f, 10.59375f, 91.59375f, 0.0f);
        func_800E0C20(model, 0x5A, -1.0f, -3.90625f, -13.9375f, 27.56325f);
        func_800E0AFC(model, 0x5A, -1.0f, -91.203125f, -15.09375f, 13.09375f);
    }
}

void func_8080067C_chnastycavemen(Actor *actor)
{
    NastyCavemenMem *data;
    s32 cutscene;

    data = actor_getAdditionalMem(actor, 0);
    cutscene = _glcutDll_entrypoint_19(0x34);
    if (actor->unk70_10 != 6) {
        func_8008FB10(actor->position, 150.0f, 0.0f, 100.0f);
        if (character_getFloorProperties(character_getActiveIndex()) & 0x08000000) {
            func_800902E4(actor->position, -1.0f, PROP_1D9_PICKUP_GOLD_RELIC, &actor);
        }
    }
    switch (actor->unk70_10) {
        case 1:
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80801138_chnastycavemen,
                                             0.6f);
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80801144_chnastycavemen,
                                             0.05f);
            if (func_80800194_chnastycavemen(actor, character_getActiveIndex())) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_80801150_chnastycavemen);
                func_80800268_chnastycavemen(actor, 2, 0);
            }
            break;
        case 2:
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80801158_chnastycavemen,
                                             0.01f);
            if (func_80101DDC(actor)) {
                func_80800268_chnastycavemen(actor, cutscene ? 4 : 3, cutscene);
            }
            break;
        case 3:
            _subaddieaudioquick_entrypoint_4(actor, actor->position, D_80801174_chnastycavemen,
                                             D_80801164_chnastycavemen);
            if (actor->unk74_30 && actor->unk74_29) {
                if (!func_8080010C_chnastycavemen(actor)) {
                    _capod_entrypoint_14();
                }
                actor->unk74_29 = 0;
                actor->unk74_30 = actor->unk74_29;
            }
            break;
        case 4:
            _subaddieaudioquick_entrypoint_4(actor, actor->position, D_8080118C_chnastycavemen,
                                             D_8080117C_chnastycavemen);
            if (func_80101E14(actor, 0.03669999912f)) {
                actor->unk64_20 = 1;
            }
            if (func_80101DDC(actor)) {
                func_80800268_chnastycavemen(actor, 5, cutscene);
            }
            break;
        case 5:
            func_808003FC_chnastycavemen(actor);
            break;
        case 6:
            actor->position[1] = -5000.0f;
    }
    func_808004C4_chnastycavemen(actor);
    if (actor->unk70_10 == 5) {
        _chbadshad_entrypoint_1(actor, data->unk18, 1.0f);
    } else if (actor->unk70_10 != 6) {
        _chbadshad_entrypoint_1(actor, actor->position, 1.0f);
    }
}

void func_80800968_chnastycavemen(void)
{
    s32 val;

    val = map_getCurrentExit();
    if (D_801275CA == 0 || (val != 0 && !activePlayer_includedInTransformMask(ALLOW_CLOCKWORK)))
    {
        D_801275CA = val;
    }
}

s32 func_808009BC_chnastycavemen(Actor* arg0, s32 msg, s32 arg2)
{
    s32 cutscene;
    Prop* prop;

    switch (msg)
    {
        case EVENT_95_ACTOR_SPAWNED:
            cutscene = _glcutDll_entrypoint_19(0x34);
            func_80800968_chnastycavemen();
            func_80105A9C(arg0, 440.0f);
            arg0->unk94_16 = TRUE;
            if (!cutscene)
            {
                if (flag_getValue(FLAG_05A_MT_GOLD_RELIC_RETURNED))
                {
                    actorMarker_mark_delete(arg0->unk0);
                    return TRUE;
                }
                if (!character_getInventByProp(character_getActiveIndex(), PROP_1D9_PICKUP_GOLD_RELIC))
                {
                    prop = _gccubesearch_entrypoint_1(PROP_1C0_SPAWN_POINT, arg0->position);
                    _gspropctrl_entrypoint_11(prop, NASTY_DATA(arg0)->unk0);
                    func_80108A30(0x1D9, NASTY_DATA(arg0)->unk0, prop->FlagOrRotation, 0);
                    return TRUE;
                }
            }
            else
            {
                func_80800268_chnastycavemen(arg0, 2, cutscene);
                return TRUE;
            }
            break;

        case EVENT_0B_CAMERA_PATH_ENDED:
            arg0->unk74_29 = TRUE;
            return 3;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            arg0->unk74_30 = TRUE;
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800B10_chnastycavemen(Actor* arg0, GraphicsBuffers *arg1)
{
    func_800DF3E0();
    modelRender_setAppendageVisibility(5, 2);
    modelRender_setAppendageVisibility(6, 2);
    modelRender_setAppendageVisibility(8, 1);
    modelRender_setAppendageVisibility(4, arg0->unk64_20 ? 0 : 2);
    modelRender_setAppendageVisibility(7, arg0->unk64_20 ? 2 : 0);
    if (arg0->unk70_10 == 5)
    {
        func_800DF440(0);
    }
    actor_draw(arg0, arg1);
}

ActorData* chnastycavemen_entrypoint_1(void)
{
    return &D_808011BC_chnastycavemen;
}

void func_80800BE0_chnastycavemen(Actor* arg0)
{
    ExpressionState *expression;
    s32 textId;
    s32 msgId;

    expression = actor_getAdditionalMem(arg0, 1);
    _sudeflect_entrypoint_1(arg0->position, arg0->scale * 300.0f, 0.0f, arg0->scale * 150.0f, 0xE);
    _suexpression_entrypoint_10(expression, arg0->unk0, 0);
    switch (arg0->unk70_10)
    {
        case 1:
            if (func_8010C9FC(arg0->position, 400, 400, -200) && !activePlayer_includedInTransformMask(ALLOW_CLOCKWORK))
            {
                if (func_80800060_chnastycavemen())
                {
                    textId = ASSET_17EF_DIALOG_UNGA_BUNGA_STOP_RELIC_THEFT;
                }
                else if (func_8008FF6C() == 0xF)
                {
                    textId = ASSET_17F0_DIALOG_UNGA_BUNGA_REFUSE_SILLY_SHOES;
                }
                else
                {
                    textId = ASSET_17F1_DIALOG_UNGA_BUNGA_LET_IN;
                }
                _subaddiedialog_entrypoint_11(arg0->unk0, textId, 0xA, arg0->position, ZOOMBOX_SPRITE_96_UNGA_BUNGA);
                func_80102424(arg0, 2);
            }
            break;

        case 2:
            break;

        case 3:
            func_80105A9C(arg0, func_800F3780(func_80101F24(arg0), D_80801204_chnastycavemen, 5) * (150.0f * arg0->scale));
            func_80105BAC(arg0);
            func_80105834(arg0);
            func_80105230(arg0, NULL);
            arg0->rotation[1] = mlDiffDegF(arg0->rotation[1], 180.0f);
            if (func_80105A5C(arg0))
            {
                func_80090708(0);
                func_80102424(arg0, 4);
            }
            break;

        case 4:
            if (func_8010C9FC(arg0->position, 600, 400, -200) && !activePlayer_includedInTransformMask(ALLOW_CLOCKWORK))
            {
                msgId = 0;
                if (func_80800060_chnastycavemen())
                {
                    msgId = ASSET_17EF_DIALOG_UNGA_BUNGA_STOP_RELIC_THEFT;
                }
                else if (func_8008FF6C() == 0xF)
                {
                    msgId = ASSET_17F0_DIALOG_UNGA_BUNGA_REFUSE_SILLY_SHOES;
                }
                else if (_subaddiedialog_entrypoint_5(arg0->position, 400, 0x2D, 0))
                {
                    msgId = ASSET_1804_DIALOG_UNGA_BUNGA_TALK;
                }
                if (msgId)
                {
                    _subaddiedialog_entrypoint_11(arg0->unk0, msgId, 0xA, arg0->position, ZOOMBOX_SPRITE_96_UNGA_BUNGA);
                    func_80102424(arg0, 2);
                }
            }
            break;
    }
}

void func_80800E68_chnastycavemen(Actor* arg0, GraphicsBuffers *arg1)
{
    actor_drawWithPreDraw(arg0, actor_sendPreDrawEvent);
}

s32 func_80800E90_chnastycavemen(Actor *actor, s32 msg, s32 msg_arg)
{
    ExpressionState *expression;
    s32 dialog_id;
    // Matching: empty block steers IDO's register allocation.
    if (1) {
    }
    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            actor_getAdditionalMem(actor, 1);
            func_80800968_chnastycavemen();
            if (func_8080000C_chnastycavemen()) {
                func_80102424(actor, 1);
            } else if (flag_getValue(FLAG_184_TDL_UNGA_BUNGAS_CAVE_SWITCH_1_PRESSED)) {
                func_8010573C(actor, 1.0f);
                actor->rotation[1] = mlDiffDegF(actor->rotation[1], 180.0f);
                func_80102424(actor, 4);
            } else if (map_getCurrentExit() == 5) {
                func_80102424(actor, 1);
            }
            _suexpression_entrypoint_7(actor, 1, 150);
            expression = actor_getAdditionalMem(actor, 1);
            _suexpression_entrypoint_12(expression, 60.0f, 15.0f);
            _suexpression_entrypoint_17(expression, 800);
            break;
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            dialog_id = ((s16 *) &msg_arg)[0];
            if (dialog_id == ASSET_17EF_DIALOG_UNGA_BUNGA_STOP_RELIC_THEFT || dialog_id == ASSET_17F0_DIALOG_UNGA_BUNGA_REFUSE_SILLY_SHOES) {
                func_8080010C_chnastycavemen(actor);
            } else {
                func_80090708(2);
                func_80102424(actor, 3);
            }
            break;
        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(actor);
            func_800DF3E0();
            modelRender_setAppendageVisibility(5, 2);
            modelRender_setAppendageVisibility(6, 2);
            modelRender_setAppendageVisibility(8, 2);
            modelRender_setAppendageVisibility(4, 3);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_8080103C_chnastycavemen(Actor* arg0)
{
    _suexpression_entrypoint_8(arg0, 1);
}
