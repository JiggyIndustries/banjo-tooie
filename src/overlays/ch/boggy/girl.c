#include "ch/boggy/girl.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
} BoggyGirlData_;

#define BOGGYGIRL_DATA(a) ((BoggyGirlData_ *) (a)->actorData)

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
} BoggyGirlData;

typedef struct {
    /* 0x00 */ s16 unk0[3];
    /* 0x06 */ s16 unk6;
    /* 0x08 */ RouteResult unk8;
    /* 0x14 */ s16 unk14;
    /* 0x14 */ u32 pad14_15 : 1;
    /* 0x14 */ u32 unk14_14 : 1;
    /* 0x14 */ u32 pad14_0 : 14;
    /* 0x18 */ BaddieItem unk18;
} BoggyGirlMem;

#define BOGGY_GIRL_DATA(a) ((BoggyGirlData*)((a)->actorData))

void func_80800708_chboggygirl(Actor* arg0, s32 arg1, s32 arg2);
void func_8080093C_chboggygirl(Actor* arg0);
void func_80800A4C_chboggygirl(Actor* arg0);
void func_80800ABC_chboggygirl(Actor* arg0);
s32 func_80800B5C_chboggygirl(PropId arg0);

void chboggygirl_update(Actor *actor);
void func_8080097C_chboggygirl(Actor* arg0);
void func_8080091C_chboggygirl(Actor* arg0);
void func_8080000C_chboggygirl(Actor* arg0);
s32 chboggygirl_eventHandler(Actor* arg0, s32 msg, s32 arg2);

subaddiedialog_UnkStruct1 D_80800C50_chboggygirl[3] = {{0x601, -1, 1, 0}, {0x601, -2, 2, 0}, {0xFFFEDFFF, ASSET_1222_DIALOG_BOGGY_KIDS_WW_REFUSE_TRANSFORMATION, 3, 0}};
ActorAnimation D_80800C68_chboggygirl[17] = {
    {0.0f, 0, 0},
    {2.3f, ASSET_244_ANIM_SOGGY_IDLE, 1},
    {0.6f, ASSET_245_ANIM_SOGGY_WALK, 1},
    {0.6f, ASSET_245_ANIM_SOGGY_WALK, 1},
    {2.3f, ASSET_244_ANIM_SOGGY_IDLE, 1},
    {0.6f, ASSET_245_ANIM_SOGGY_WALK, 1},
    {0.6f, ASSET_245_ANIM_SOGGY_WALK, 1},
    {0.6f, ASSET_245_ANIM_SOGGY_WALK, 1},
    {2.3f, ASSET_244_ANIM_SOGGY_IDLE, 1},
    {2.3f, ASSET_244_ANIM_SOGGY_IDLE, 1},
    {2.3f, ASSET_244_ANIM_SOGGY_IDLE, 1},
    {2.3f, ASSET_244_ANIM_SOGGY_IDLE, 1},
    {2.3f, ASSET_244_ANIM_SOGGY_IDLE, 1},
    {2.3f, ASSET_244_ANIM_SOGGY_IDLE, 1},
    {0.8f, ASSET_B7_ANIM_BSMUM_OW, 2},
    {2.3f, ASSET_244_ANIM_SOGGY_IDLE, 1},
    {0.0f, 0, 0},
};
ActorData D_80800CF0_chboggygirl = {MARKER_193_SOGGY, PROP_141_SOGGY, ASSET_75A_MODEL_SOGGY, 2, D_80800C68_chboggygirl, chboggygirl_update, func_8080097C_chboggygirl,
    actor_draw, 0x9C4, 0, 1.0f, FLAG_08D_WW_SOGGY_RETURNED, 0, {{16388, 296}}, func_8080091C_chboggygirl,
    NULL, 0x30, 0, func_8080000C_chboggygirl, actor_new, {{-32752, 20502}}, chboggygirl_eventHandler,
    NULL};
subaddiedialog_UnkStruct2 D_80800D38_chboggygirl = {0, 0, 0x190, ZOOMBOX_SPRITE_3C_SOGGY, 0, 0xE, 0x40, 0, 4};
f32 D_80800D48_chboggygirl[4] = {1.6e+02f, 1.4e+02f, 1.4e+02f, 7e+01f};
s16 D_80800D58_chboggygirl[12] = {19, SFX_4A4_UNKNOWN, 10, 320, 0, 0, 0, 0, 0, 0, 0, 0};

ActorData* chboggygirl_entrypoint_0(void)
{
    return &D_80800CF0_chboggygirl;
}
void func_8080000C_chboggygirl(Actor* arg0)
{
    BoggyGirlMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (!_chboggykids_entrypoint_0(arg0)) {
        actor_mark_delete(arg0);
        return;
    }
    BOGGY_GIRL_DATA(arg0)->unkC = 240.0f;
    _subaddieDll_entrypoint_1(arg0);
    _subaddierouteDll_entrypoint_3(arg0, &mem->unk8, arg0->position);
    _subaddieitem_entrypoint_0(&mem->unk18, PROP_3CB_PICKUP_FRIES, 400, 1);
    mem->unk14 = 0;
    func_8080093C_chboggygirl(arg0);
}

// func_808000A8_chboggygirl
void chboggygirl_update(Actor *actor)
{

    BoggyGirlMem *girl_data;
    s32 unk_0;
    f32 target_pos[3];
    f32 home_pos[3];
    char *expr_check;
    ExpressionState *expression;

    girl_data = actor_getAdditionalMem(actor, 0);

    if (flag_getValue(FLAG_0B9_DIALOG_WW_SOGGY)) {
        if (func_80800B5C_chboggygirl(PROP_3CB_PICKUP_FRIES)) {
            if (!func_8010CAC0(actor->position, 0x320)) {
                actor->unk74_30 = 0;
            }
        }
    }

    unk_0 = timer_reachedZero_dupe(&actor->unk58);

    expr_check = (char *) actor_getAdditionalMem(actor, 1);
    if (expr_check != 0) {
        expression = actor_getAdditionalMem(actor, 1);
        _suexpression_entrypoint_10(expression, actor->unk0, 0);
    }

    switch (actor->unk70_10) {
        case 1:
            if (!_subaddiedialog_entrypoint_8(actor, actor->position, &D_80800D38_chboggygirl,
                                              D_80800C50_chboggygirl, 3) &&
                unk_0) {
                func_80102924(actor,
                              actor->rotation[1] + rand_fBounded(90.0f, 270.0f));

                func_80102424(actor, 3);
                girl_data->unk14 = 0;
            }
            break;

        case 4:
            func_8010CE70(actor, 10, -1);
            break;

        case 3:
            func_80102BF8(actor, 0.2f, 60.0f, 180.0f);

            if (func_80102CF4(actor, 15.0f)) {
                actor->unk58 = rand_fBounded(8.0f, 12.0f);

                func_80102424(actor, 2);
            }

            _subaddiedialog_entrypoint_8(actor, actor->position, &D_80800D38_chboggygirl,
                                         D_80800C50_chboggygirl, 3);
            break;

        case 2:
            func_80105230(actor, 0);

            if (!_subaddiedialog_entrypoint_8(actor, actor->position, &D_80800D38_chboggygirl,
                                              D_80800C50_chboggygirl, 3)) {
                _subaddierouteDll_entrypoint_6(actor, &girl_data->unk8, girl_data->unk14, 7,
                                               0.7f, 8, 12);

                if (_subaddierouteDll_entrypoint_4(actor)) {
                    _subaddierouteDll_entrypoint_7(
                        actor, &girl_data->unk8, actor->rotation[1],
                        actor->unk54, 200.0f, 0x4000);

                    girl_data->unk14 = girl_data->unk8.flags;
                }

                func_80102BF8(actor, 0.2f, 30.0f, 180.0f);

                if (func_8010B990(actor, 0x1305) & 4) {
                    func_80102924(actor, actor->rotation[1] + 180.0f);

                    func_80102424(actor, 3);
                    girl_data->unk14 = 0;
                } else if (unk_0) {
                    func_80102424(actor, 1);
                    actor->unk58 = rand_fBounded(4.0f, 6.0f);
                }
            }
            break;

        case 5: {
            ml_vec3s_to_vec3f(target_pos, girl_data->unk0);

            if (func_801028C4(actor, target_pos, 0.2f, 30.0f, 180.0f) < 40.0f) {
                func_80102424(actor, 6);
            }
        } break;

        case 6: {
            ml_vec3s_to_vec3f(home_pos, girl_data->unk0);

            actor->unk54 = func_80102D78(actor, home_pos);

            func_80102BF8(actor, 0.2f, 30.0f, 180.0f);

            func_8010B990(actor, 0x1005);

            if (ml_vec3f_within_horizontal_distance(actor->position, 100.0f, home_pos)) {
                func_801058C4(actor, girl_data->unk6, BOGGYGIRL_DATA(actor)->unkC,
                              1);

                func_80105BAC(actor);
                func_80102424(actor, 7);
            }
        } break;

        case 15:
            if (_subaddieitem_entrypoint_3(actor, 0, &girl_data->unk18)) {
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1090_DIALOG_SOGGY_WW_FED, 0xE,
                                              actor->position, ZOOMBOX_SPRITE_3B_MOGGY);

                func_80102424(actor, 4);
            }
    }

    _sudeflect_entrypoint_0(actor->position, 100.0f, 50.0f, 10);
}

// func_80800508_chboggygirl
s32 chboggygirl_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    s16* temp;
    s32 id;

    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            temp = (s16*)&arg2;
            func_80800708_chboggygirl(arg0, temp[0], temp[1]);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            _subaddierouteDll_entrypoint_1(arg0);
            arg0->unk74_30 = flag_getValue(FLAG_0B9_DIALOG_WW_SOGGY);
            break;

        case EVENT_29_MODEL_LOADED:
            func_80800ABC_chboggygirl(arg0);
            break;

        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_80800D48_chboggygirl, arg0->scale);
            break;

        case EVENT_B8_GET_DIALOG_ID:
            id = arg2 & 0xFFFF;
            switch (id) {
                case 1:
                    if (flag_getValue(FLAG_0B9_DIALOG_WW_SOGGY)) {
                        return func_80800B5C_chboggygirl(PROP_3CB_PICKUP_FRIES) ? 0x108E : 0x108C;
                    }
                    return 0x108C;

                case 2:
                    return func_80800B5C_chboggygirl(PROP_3CB_PICKUP_FRIES) ? 0x108E : 0x108C;
            }
            break;

        case EVENT_2D_ITEM_RECEIVED:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800D58_chboggygirl);
            timed_playSfxAtPosition(1.0f, SFX_525_BOGGY_KID_HAPPY, 1.05f, 0x55F0, arg0->position, 200.0f, 3000.0f);
            break;

        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            return 3 - flag_countTrue(FLAG_08C_WW_MOGGY_RETURNED, 3);

        case EVENT_2A_MODEL_UNLOADED:
            func_80800B28_chboggygirl(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800708_chboggygirl(Actor* arg0, s32 arg1, s32 arg2)
{
    BoggyGirlMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case ASSET_1090_DIALOG_SOGGY_WW_FED:
            func_80102424(arg0, 5);
            _subaddieDll_entrypoint_4(arg0, 1);
            flag_setValueTrue(FLAG_08D_WW_SOGGY_RETURNED);
            func_80800A4C_chboggygirl(arg0);
            event_sendToActorsOfType(PROP_13F_MRS_BOGGY, EVENT_23_UNKNOWN, 0);
            break;

        case ASSET_108F_DIALOG_SOGGY_WW_FRIES_REFUSED:
            func_80102924(arg0, arg0->rotation[1] + 180.0f);
            func_80102424(arg0, 3);
            mem->unk14 = 0;
            break;

        case ASSET_108E_DIALOG_SOGGY_WW_SEES_FRIES:
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_108B_DIALOG_BOGGY_KIDS_WW_GIVE_FOOD_QUESTION, 0x4E, arg0->position, ZOOMBOX_SPRITE_3C_SOGGY);
            break;

        case ASSET_108B_DIALOG_BOGGY_KIDS_WW_GIVE_FOOD_QUESTION:
            if (arg2 > 0) {
                func_80102424(arg0, 0xF);
                _subaddieitem_entrypoint_2(&mem->unk18);
            } else {
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_108F_DIALOG_SOGGY_WW_FRIES_REFUSED, 0xE, arg0->position, ZOOMBOX_SPRITE_3C_SOGGY);
            }
            break;

        case ASSET_1098_DIALOG_MRS_BOGGY_WW_KID_RETURNED:
        case ASSET_1099_DIALOG_MRS_BOGGY_WW_LAST_KID_RETURNED:
            mem->unk14_14 = FALSE;
            break;

        default:
            switch (_subaddiedialog_entrypoint_9(arg0, arg1, D_80800C50_chboggygirl, 3)) {
                case 1:
                    flag_setValueTrue(FLAG_0B9_DIALOG_WW_SOGGY);
                    if (func_80800B5C_chboggygirl(PROP_3CB_PICKUP_FRIES)) {
                        _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_108E_DIALOG_SOGGY_WW_SEES_FRIES, 0xE, arg0->position, ZOOMBOX_SPRITE_3C_SOGGY);
                        break;
                    }
                    func_800C01A8(0x64, 0);
                    func_800C0850();
                case 2:
                    func_80102924(arg0, arg0->rotation[1] + 180.0f);
                    func_80102424(arg0, 3);
                    mem->unk14 = 0;
                    break;

                default:
                    func_80102424(arg0, 1);
                    break;
            }
            break;
    }
}

void func_8080091C_chboggygirl(Actor* arg0)
{
    func_80800B28_chboggygirl(arg0);
}

void func_8080093C_chboggygirl(Actor* arg0)
{
    BoggyGirlMem* mem;
    f32 pos[3];

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unk6 = _glsplinefind_entrypoint_0(PROP_3A1_LEAVE_PATH_START, pos);
    ml_vec3f_to_vec3s(mem->unk0, pos);
}

void func_8080097C_chboggygirl(Actor* arg0)
{
    BoggyGirlMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk70_10 == 0x10) {
        if (!mem->unk14_14) {
            actor_mark_delete(arg0);
        }
    } else {
        func_80105834(arg0);
        _sudeflect_entrypoint_0(arg0->position, 100.0f, 50.0f, 0xA);
        func_80105230(arg0, NULL);
        if (func_80105A5C(arg0)) {
            if (mem->unk14_14) {
                func_80102424(arg0, 0x10);
                arg0->unk64_16 = FALSE;
            } else {
                actor_mark_delete(arg0);
            }
        }
    }
}

void func_80800A4C_chboggygirl(Actor* arg0)
{
    _subaddiedialog_entrypoint_11(arg0->unk0, (flag_countTrue(FLAG_08C_WW_MOGGY_RETURNED, 3) == 3) ? ASSET_1099_DIALOG_MRS_BOGGY_WW_LAST_KID_RETURNED : ASSET_1098_DIALOG_MRS_BOGGY_WW_KID_RETURNED, 0xF, arg0->position, ZOOMBOX_SPRITE_3C_SOGGY);
    ((BoggyGirlMem*)actor_getAdditionalMem(arg0, 0))->unk14_14 = TRUE;
}

void func_80800ABC_chboggygirl(Actor* arg0)
{
    if (!actor_getAdditionalMem(arg0, 1)) {
        _suexpression_entrypoint_7(arg0, 1, 0x3C);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 60.0f, 20.0f);
        _suexpression_entrypoint_17(actor_getAdditionalMem(arg0, 1), 1000);
    }
}

void func_80800B28_chboggygirl(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
s32 func_80800B5C_chboggygirl(PropId arg0)
{
    s32 character;

    character = character_getActiveIndex();
    if (!character_includedInTransformMask(character, 0x201)) {
        return FALSE;
    }
    return character_getInventByProp(character, arg0) > 0;
}
