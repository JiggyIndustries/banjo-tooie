#include "ch/boggy/fatboy.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u8 padC[0x8];
    /* 0x14 */ u32 unk14;
} BoggyFatboyActorData;

#define BOGGYFATBOY_ACTORDATA(a) ((BoggyFatboyActorData *) (a)->actorData)

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
} BoggyFatboyData;

typedef struct {
    /* 0x00 */ s16 unk0[3];
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u32 unk8_31 : 1;
    /* 0x08 */ u32 pad8_0 : 31;
    /* 0x0C */ BaddieItem unkC;
    /* 0x20 */ f32 unk20;
} BoggyFatboyMem;

#define BOGGY_FATBOY_DATA(a) ((BoggyFatboyData*)((a)->actorData))

s32 func_80800018_chboggyfatboy(Actor* arg0);
void func_80800078_chboggyfatboy(Actor* arg0);
void func_80800808_chboggyfatboy(Actor* arg0, s32 arg1, s32 arg2);
void func_80800998_chboggyfatboy(Actor* arg0);
void func_808009E0_chboggyfatboy(Actor* arg0);
void func_80800AF0_chboggyfatboy(Actor* arg0, s32 arg1);
void func_80800C5C_chboggyfatboy(Actor* arg0, s32 arg1);
void func_80800D84_chboggyfatboy(Actor* arg0);
void func_80800E80_chboggyfatboy(Actor* arg0);
void func_80800F40_chboggyfatboy(Actor* arg0);
s32 func_80800FE0_chboggyfatboy(PropId arg0);

void chboggyfatboy_update(Actor *actor);
s32 func_80800BA0_chboggyfatboy(s32 arg0, f32* arg1, f32* arg2);
void func_80800B38_chboggyfatboy(s32 arg0, f32* arg1, f32 arg2, s32 arg3);
void func_8080052C_chboggyfatboy(Actor* arg0);
void func_80800978_chboggyfatboy(Actor* arg0);
s32 chboggyfatboy_eventHandler(Actor* arg0, s32 msg, s32 arg2);

TaxiCallbacks D_80801120_chboggyfatboy = {func_80800BA0_chboggyfatboy, func_80800B38_chboggyfatboy};
subaddiedialog_UnkStruct1 D_80801128_chboggyfatboy[4] = {{0x201, -1, 1, 0}, {0x601, -2, 2, 0}, {0x400, ASSET_1110_DIALOG_GROGGY_WW_MEET_AS_KAZOOIE, 1, 0}, {0xFFFEDFFF, ASSET_1222_DIALOG_BOGGY_KIDS_WW_REFUSE_TRANSFORMATION, 3, 0}};
s16 D_80801148_chboggyfatboy[6] = {19, SFX_524_BOGGY_KID_CRYING, 10, 204, 0, 0};
ActorAnimation D_80801154_chboggyfatboy[17] = {
    {0.0f, 0, 0},
    {4.9f, ASSET_246_ANIM_GROGGY_IDLE, 1},
    {0.75f, ASSET_247_ANIM_GROGGY_WALK, 1},
    {0.75f, ASSET_247_ANIM_GROGGY_WALK, 1},
    {4.9f, ASSET_246_ANIM_GROGGY_IDLE, 1},
    {0.75f, ASSET_247_ANIM_GROGGY_WALK, 1},
    {0.75f, ASSET_247_ANIM_GROGGY_WALK, 1},
    {0.75f, ASSET_247_ANIM_GROGGY_WALK, 1},
    {4.9f, ASSET_246_ANIM_GROGGY_IDLE, 1},
    {4.9f, ASSET_246_ANIM_GROGGY_IDLE, 1},
    {4.9f, ASSET_246_ANIM_GROGGY_IDLE, 1},
    {4.9f, ASSET_246_ANIM_GROGGY_IDLE, 1},
    {4.9f, ASSET_246_ANIM_GROGGY_IDLE, 1},
    {4.9f, ASSET_246_ANIM_GROGGY_IDLE, 1},
    {5.0f, ASSET_248_ANIM_GROGGY_PUNISHED, 2},
    {4.9f, ASSET_246_ANIM_GROGGY_IDLE, 1},
    {0.0f, 0, 0},
};
ActorData D_808011DC_chboggyfatboy = {MARKER_194_GROGGY, PROP_142_GROGGY, ASSET_75B_MODEL_GROGGY, 1, D_80801154_chboggyfatboy, chboggyfatboy_update, func_8080052C_chboggyfatboy,
    actor_draw, 0x9C4, 0, 2.0f, 0, 0, {{16388, 356}}, func_80800978_chboggyfatboy,
    func_80108ED0, 0x24, 0, NULL, actor_new, {{-32752, 20500}}, chboggyfatboy_eventHandler,
    NULL};
subaddiedialog_UnkStruct2 D_80801224_chboggyfatboy = {0, 0, 0x190, ZOOMBOX_SPRITE_3D_GROGGY, 0, 0xE, 0x46, 0x3C, 4};
f32 D_80801234_chboggyfatboy[4] = {1.8e+02f, 1.4e+02f, 1.4e+02f, 8e+01f};
s16 D_80801244_chboggyfatboy[6] = {19, SFX_4A4_UNKNOWN, 10, 320, 0, 0};
s16 D_80801250_chboggyfatboy[6] = {19, SFX_417_HITTING_AN_ENEMY_3, 13, 230, 281, 0};
s16 D_8080125C_chboggyfatboy[4] = {19, SFX_40E_METALLIC_HIT_2, 0, 0};
s16 D_80801264_chboggyfatboy[22] = {29, ASSET_9E3_SPRITE_ORANGE_SPARKLE, 21, 25, 153, 34, 56, 66, 35, 46, 43, 102, 128, 45, 300, 400, 11, 20, 30, 10, 0, 0};
f32 D_80801290_chboggyfatboy[4] = {0.12f, 0.27f, 0.4f, -1.0f};
s16 D_808012A0_chboggyfatboy[6] = {SFX_540_BLUBBER_TALK_2, SFX_42B_POOP_NOISE, SFX_558_BLUBBER_TALKING_3, SFX_559_BLUBBER_TALKING_4, SFX_557_BLUBBER_TALKING_1, 0};
f32 D_808012AC_chboggyfatboy[4] = {0.6f, 0.72f, 0.86f, -1.0f};
s16 D_808012BC_chboggyfatboy[8] = {33, 13, 217, 243, 25, 20000, 24000, 0};
s16 D_808012CC_chboggyfatboy[14] = {19, SFX_486_BOILING_AND_BUBBLING, 13, 192, 217, 21, 12, 204, 51, 25, 28000, 32000, 0, 0};
s16 D_808012E8_chboggyfatboy[12] = {19, SFX_5CA_UNKNOWN, 13, 217, 243, 24, 0, 0, 0, 0, 0, 0};

TaxiCallbacks* chboggyfatboy_entrypoint_0(void)
{
    return &D_80801120_chboggyfatboy;
}
ActorData* chboggyfatboy_entrypoint_1(void)
{
    return &D_808011DC_chboggyfatboy;
}
s32 func_80800018_chboggyfatboy(Actor* arg0)
{
    if (!_chboggykids_entrypoint_0(arg0)) {
        actor_mark_delete(arg0);
        return FALSE;
    }
    BOGGY_FATBOY_DATA(arg0)->unkC = 270.0f;
    if (flag_getValue(FLAG_08E_WW_GROGGY_RETURNED)) {
        return FALSE;
    }
    return TRUE;
}

void func_80800078_chboggyfatboy(Actor* arg0)
{
    _subaddieitem_entrypoint_0(&((BoggyFatboyMem*)actor_getAdditionalMem(arg0, 0))->unkC, PROP_3CA_PICKUP_BURGER, 400, 1);
}

// func_808000AC_chboggyfatboy
void chboggyfatboy_update(Actor *actor)
{
    BoggyFatboyMem *fatboy_data;
    s32 use_deflect;
    f32 target_pos[3];
    f32 home_pos[3];
    f32 unk_0[4];
    s32 dialog_id;

    fatboy_data = actor_getAdditionalMem(actor, 0);
    use_deflect = 1;
    if (actor_getAdditionalMem(actor, 1)) {
        _suexpression_entrypoint_10(actor_getAdditionalMem(actor, 1), actor->unk0, 0);
    }
    switch (actor->unk70_10) {
        case 1:
            if (flag_getValue(FLAG_0BA_DIALOG_WW_GROGGY)) {
                if (flag_getValue(FLAG_0BB_WW_GROGGY_FED)) {
                    actor->unk74_30 = 1;
                } else if (func_80800FE0_chboggyfatboy(PROP_3CA_PICKUP_BURGER) &&
                           !func_8010CAC0(actor->position, 800)) {
                    actor->unk74_30 = 0;
                }
            }
            _subaddiedialog_entrypoint_8(actor, actor->position, &D_80801224_chboggyfatboy,
                                         D_80801128_chboggyfatboy, 4);
            break;
        case 5:
            ml_vec3s_to_vec3f(target_pos, fatboy_data->unk0);
            if (func_801028C4(actor, target_pos, 0.2f, 30.0f, 180.0f) < 40.0f) {
                func_80102424(actor, 6);
            }
            break;
        case 6:
            ml_vec3s_to_vec3f(home_pos, fatboy_data->unk0);
            actor->unk54 = func_80102D78(actor, home_pos);
            func_80102BF8(actor, 0.2f, 30.0f, 180.0f);
            func_8010B990(actor, 0x1005);
            if (ml_vec3f_within_horizontal_distance(actor->position, 100.0f, home_pos)) {
                func_801058C4(actor, fatboy_data->unk6, BOGGY_FATBOY_DATA(actor)->unkC, 1);
                func_80105BAC(actor);
                func_80102424(actor, 7);
            }
            break;
        case 9:
            use_deflect = 0;
            break;
        case 10:
            actor->unk54 = func_80102D78(actor, actorList_getFromMarker(actor->unk3C)->position);
            func_80102BF8(actor, 0.2f, 30.0f, 180.0f);
            use_deflect = 0;
            if (_subaddietaxi_entrypoint_1(actor, 1)) {
                flag_setValueTrue(FLAG_08E_WW_GROGGY_RETURNED);
                func_80102424(actor, 12);
            }
            break;
        case 11:
            if (_subaddietaxi_entrypoint_11(actor, 1) && _subaddietaxi_entrypoint_5(actor, 1)) {
                _subaddietaxi_entrypoint_14(actor, 1);
                func_80102424(actor, 13);
            }
            use_deflect = _subaddietaxi_entrypoint_12(actor, 1);
            break;
        case 12:
            actor->unk54 = func_80102D78(actor, actorList_getFromMarker(actor->unk3C)->position);
            func_80102BF8(actor, 0.2f, 30.0f, 180.0f);
            if (!actor->unk64_20 &&
                event_sendToActor(actorList_getFromMarker(actor->unk3C), EVENT_31_RETURNED, actor->unk6C_9) > 0) {
                actor->unk64_20 = 1;
            }
            break;
        case 13:
            if (_subaddietaxi_entrypoint_15(actor, 1)) {
                func_80102424(actor, 1);
                actor_enableCollision(actor);
            }
            break;
        case 14:
            func_80800D84_chboggyfatboy(actor);
            if (func_80101DDC(actor)) {
                func_80800998_chboggyfatboy(actor);
                func_80102424(actor, 5);
                _subaddieDll_entrypoint_4(actor, 1);
            }
            break;
        case 15:
            if (_subaddieitem_entrypoint_3(actor, 0, &fatboy_data->unkC)) {
                dialog_id = character_includedInTransformMask(character_getActiveIndex(), 0x200) ? ASSET_1111_DIALOG_GROGGY_WW_FED_AS_BANJO : ASSET_1095_DIALOG_GROGGY_WW_FED;
                flag_setValueTrue(FLAG_0BB_WW_GROGGY_FED);
                _subaddiedialog_entrypoint_11(actor->unk0, dialog_id, 0xE, actor->position, ZOOMBOX_SPRITE_3B_MOGGY);
                func_80102424(actor, 4);
            }
    }
    if (fatboy_data->unk8_31 && timer_reachedZeroRepeating(&fatboy_data->unk20, 1.4f)) {
        _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80801148_chboggyfatboy);
    }
    func_80800E80_chboggyfatboy(actor);
    _subaddietaxi_entrypoint_9(actor, 1);
    if (use_deflect) {
        _sudeflect_entrypoint_1(actor->position, 100.0f, 0.0f, 70.0f, 10);
    }
}

void func_8080052C_chboggyfatboy(Actor* arg0)
{
    func_80105834(arg0);
    func_80105230(arg0, NULL);
    _sudeflect_entrypoint_0(arg0->position, 100.0f, 50.0f, 0xA);
    if (func_80105A5C(arg0)) {
        if (flag_countTrue(FLAG_08C_WW_MOGGY_RETURNED, 3) != 3) {
            event_sendToActorsOfType(PROP_13F_MRS_BOGGY, EVENT_4F_FINISHED, 0);
        }
        actor_mark_delete(arg0);
    }
}

// func_808005AC_chboggyfatboy
s32 chboggyfatboy_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    s16* temp;
    s32 id;

    switch (msg) {
        case EVENT_3E_ACTOR_TOUCHED:
            func_80800AF0_chboggyfatboy(arg0, arg2);
            break;

        case EVENT_44_TAXI_PASSENGER_SPAWNED:
            func_80800C5C_chboggyfatboy(arg0, arg2);
            break;

        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_80801234_chboggyfatboy, arg0->scale);
            break;

        case EVENT_29_MODEL_LOADED:
            func_80800F40_chboggyfatboy(arg0);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            func_808009E0_chboggyfatboy(arg0);
            arg0->unk74_30 = flag_getValue(FLAG_0BA_DIALOG_WW_GROGGY);
            break;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            temp = (s16*)&arg2;
            func_80800808_chboggyfatboy(arg0, temp[0], temp[1]);
            break;

        case EVENT_B8_GET_DIALOG_ID:
            id = arg2 & 0xFFFF;
            switch (id) {
                case 1:
                    if (flag_getValue(FLAG_0BA_DIALOG_WW_GROGGY)) {
                        return func_80800FE0_chboggyfatboy(PROP_3CA_PICKUP_BURGER) ? 0x1093 : 0x1092;
                    }
                    return character_includedInTransformMask(character_getActiveIndex(), 0x200) ? 0x110F : 0x1091;

                case 2:
                    if (flag_getValue(FLAG_0BB_WW_GROGGY_FED)) {
                        return 0x1096;
                    }
                    return func_80800FE0_chboggyfatboy(PROP_3CA_PICKUP_BURGER) ? 0x1093 : 0x1092;
            }
            break;

        case EVENT_2D_ITEM_RECEIVED:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801244_chboggyfatboy);
            timed_playSfxAtPosition(1.0f, SFX_525_BOGGY_KID_HAPPY, 1.05f, 0x55F0, arg0->position, 200.0f, 3000.0f);
            break;

        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            return 3 - flag_countTrue(FLAG_08C_WW_MOGGY_RETURNED, 3);

        case EVENT_2A_MODEL_UNLOADED:
            func_80800FAC_chboggyfatboy(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800808_chboggyfatboy(Actor* arg0, s32 arg1, s32 arg2)
{
    BoggyFatboyMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case ASSET_1093_DIALOG_GROGGY_WW_SEES_BURGERS:
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_108B_DIALOG_BOGGY_KIDS_WW_GIVE_FOOD_QUESTION, 0x4E, arg0->position, ZOOMBOX_SPRITE_3D_GROGGY);
            break;

        case ASSET_1095_DIALOG_GROGGY_WW_FED:
        case ASSET_1111_DIALOG_GROGGY_WW_FED_AS_BANJO:
            func_80102424(arg0, 1);
            break;

        case ASSET_108B_DIALOG_BOGGY_KIDS_WW_GIVE_FOOD_QUESTION:
            if (arg2 > 0) {
                func_80102424(arg0, 0xF);
                _subaddieitem_entrypoint_2(&mem->unkC);
            } else {
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1094_DIALOG_GROGGY_WW_BURGER_REFUSED, 0xE, arg0->position, ZOOMBOX_SPRITE_3D_GROGGY);
            }
            break;

        default:
            if (_subaddiedialog_entrypoint_9(arg0, arg1, D_80801128_chboggyfatboy, 4) == 1) {
                flag_setValueTrue(FLAG_0BA_DIALOG_WW_GROGGY);
                if (func_80800FE0_chboggyfatboy(PROP_3CA_PICKUP_BURGER)) {
                    _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1093_DIALOG_GROGGY_WW_SEES_BURGERS, 0xE, arg0->position, ZOOMBOX_SPRITE_3D_GROGGY);
                } else {
                    func_800C01A8(0x64, 0);
                    func_800C0850();
                    func_80102424(arg0, 1);
                }
            } else {
                func_80102424(arg0, 1);
            }
            break;
    }
}

void func_80800978_chboggyfatboy(Actor* arg0)
{
    func_80800FAC_chboggyfatboy(arg0);
}

void func_80800998_chboggyfatboy(Actor* arg0)
{
    BoggyFatboyMem* mem;
    Actor* other;

    mem = actor_getAdditionalMem(arg0, 0);
    other = actorList_getFromMarker(arg0->unk3C);
    mem->unk6 = BOGGYFATBOY_ACTORDATA(other)->unk14;
    ml_vec3f_to_vec3s(mem->unk0, BOGGYFATBOY_ACTORDATA(other)->unk0);
}

void func_808009E0_chboggyfatboy(Actor* arg0)
{
    Actor* other;

    if (!func_80800018_chboggyfatboy(arg0)) {
        actor_mark_delete(arg0);
        return;
    }
    if (_subaddietaxi_entrypoint_13(arg0, 1, &_chboggyfatboy_entrypoint_0, 7)) {
        func_80800078_chboggyfatboy(arg0);
        func_80102FDC(arg0, 1.0f);
    } else {
        if (arg0->unk78_5) {
            actor_mark_delete(arg0);
            return;
        }
        func_80800078_chboggyfatboy(arg0);
        func_80102FDC(arg0, 1.0f);
    }
    other = _subaddiefind_entrypoint_2(PROP_13F_MRS_BOGGY, NULL);
    if (other != NULL) {
        arg0->unk3C = other->unk0;
    } else {
        arg0->unk3C = NULL;
    }
    if (func_80800FE0_chboggyfatboy(PROP_3CA_PICKUP_BURGER) && !flag_getValue(FLAG_0BB_WW_GROGGY_FED)) {
        flag_setValueFalse(FLAG_0BA_DIALOG_WW_GROGGY);
    }
    func_801088A8(arg0, 0x10002000, 0, NULL);
}

void func_80800AF0_chboggyfatboy(Actor* arg0, s32 arg1)
{
    if (flag_getValue(FLAG_0BB_WW_GROGGY_FED) && _subaddietaxi_entrypoint_2(arg0, 1)) {
        func_80102424(arg0, 9);
    }
}

void func_80800B38_chboggyfatboy(s32 arg0, f32* arg1, f32 arg2, s32 arg3)
{
    if (!flag_getValue(FLAG_08E_WW_GROGGY_RETURNED)) {
        _chbaddiesetup_entrypoint_6((void (*)()) _subaddietaxi_entrypoint_16, arg0, *(s32*)&arg1[0], *(s32*)&arg1[1], *(s32*)&arg1[2], *(s32*)&arg2, arg3);
    }
}

s32 func_80800BA0_chboggyfatboy(s32 arg0, f32* arg1, f32* arg2)
{
    Actor* other;

    other = _subaddiefind_entrypoint_2(PROP_13F_MRS_BOGGY, NULL);
    if (other != NULL && func_800CBC3C(arg1) + 1 == (s32)other->unk70_25) {
        ml_vec3f_copy(arg2, other->position);
        ml_translateAngleDist(arg2, other->rotation[1] - 45.0f, 180.0f);
        return 2;
    }
    gcdialog_showDialog(ASSET_1097_DIALOG_GROGGY_WW_WRONG_PLACE, 1, NULL, NULL, 0, 0, 0);
    return 1;
}

void func_80800C5C_chboggyfatboy(Actor* arg0, s32 arg1)
{
    f32 pos[3];
    Actor* other;

    func_80102FDC(arg0, 1.0f);
    switch (func_800CB3E0(arg1)) {
        case 1:
            func_80102424(arg0, 1);
            actor_enableCollision(arg0);
            break;

        case 3:
            _subaddietaxi_entrypoint_10(arg0, arg1, 0xB);
            break;

        case 4:
            other = _subaddiefind_entrypoint_2(PROP_13F_MRS_BOGGY, NULL);
            ml_vec3f_copy(pos, other->position);
            ml_translateAngleDist(pos, other->rotation[1] - 45.0f, 180.0f);
            actor_disableCollision(arg0);
            _subaddietaxi_entrypoint_0(arg0, arg1, pos, 0xA);
            break;

        case 6:
            _subaddiefind_entrypoint_2(PROP_13F_MRS_BOGGY, NULL);
            func_80102424(arg0, 0xC);
            actor_disableCollision(arg0);
            arg0->unk64_20 = TRUE;
            break;
    }
}

void func_80800D84_chboggyfatboy(Actor* arg0)
{
    BoggyFatboyMem* mem;
    f32 sp38[3];
    f32 sp2C[3];

    mem = actor_getAdditionalMem(arg0, 0);
    if (func_80101E14(arg0, 0.8f)) {
        mem->unk8_31 = TRUE;
    }
    if (_subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80801250_chboggyfatboy, D_80801290_chboggyfatboy) || _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_8080125C_chboggyfatboy, 0.64f)) {
        ml_vec3f_copy(sp38, arg0->position);
        sp38[1] += 120.0f;
        ml_vec3f_copy(sp2C, sp38);
        sp2C[1] -= 30.0f;
        func_800BBCB8(sp38, sp2C, 1.0f, 8, D_80801264_chboggyfatboy);
    }
}

void func_80800E80_chboggyfatboy(Actor* arg0)
{
    if (func_801022E4(arg0) == 0x246) {
        if (func_80101E14(arg0, 0.0f)) {
            func_800C4B7C(D_808012A0_chboggyfatboy[rand_iBounded(0, 5)]);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808012BC_chboggyfatboy);
        }
        if (func_80101E14(arg0, 0.5f)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808012CC_chboggyfatboy);
        }
        if (func_80101E4C(arg0, D_808012AC_chboggyfatboy)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808012E8_chboggyfatboy);
        }
    }
}

void func_80800F40_chboggyfatboy(Actor* arg0)
{
    if (!actor_getAdditionalMem(arg0, 1)) {
        _suexpression_entrypoint_7(arg0, 1, 0x3D);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 60.0f, 20.0f);
        _suexpression_entrypoint_17(actor_getAdditionalMem(arg0, 1), 1000);
    }
}

void func_80800FAC_chboggyfatboy(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
s32 func_80800FE0_chboggyfatboy(PropId arg0)
{
    s32 character;

    character = character_getActiveIndex();
    if (!character_includedInTransformMask(character, 0x201)) {
        return FALSE;
    }
    return character_getInventByProp(character, arg0) > 0;
}
