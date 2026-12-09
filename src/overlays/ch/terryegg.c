#include "ch/terryegg.h"

typedef struct {
    /* 0x00 */ s32 unk0;
} TerryeggMem;

void func_80800BD0_chterryegg(Actor*, s32, s32);
void func_80800C08_chterryegg(Actor*);
s32 func_80800CF4_chterryegg(Actor*, f32);
void func_80800E88_chterryegg(Actor*, s32);
void func_80800FE0_chterryegg(Actor*);
void func_80801050_chterryegg(Actor*);
void func_80801080_chterryegg(Actor*);
void func_808010B0_chterryegg(Actor*);
s32 func_808010DC_chterryegg(void);
s32 func_80801138_chterryegg(Actor*);
f32 func_80801188_chterryegg(Actor*, s32);

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk10;
} TerryeggData;

#define TERRYEGG_DATA(a) ((TerryeggData *) (a)->actorData)

s32 func_80800E0C_chterryegg(s32 arg0, f32 *arg1, f32* arg2);
void func_80800D20_chterryegg(s32 arg0, f32 *arg1, f32 arg2, s32 arg3);
void func_808000A8_chterryegg(Actor* arg0);
void func_80800030_chterryegg(Actor* arg0);
s32 func_8080023C_chterryegg(Actor* arg0, s32 arg1, s32 arg2);
void func_808005C4_chterryegg(Actor *actor);
void func_808009B4_chterryegg(Actor* arg0);
void func_8080057C_chterryegg(Actor* arg0);
s32 func_80800A2C_chterryegg(Actor* arg0, s32 arg1, s32 arg2);
void func_80800C48_chterryegg(Actor* arg0);
s32 func_80800C70_chterryegg(Actor* arg0, s32 arg1, s32 arg2);

Prop* B_80801460_chterryegg[4];
TaxiCallbacks D_80801260_chterryegg = {func_80800E0C_chterryegg, func_80800D20_chterryegg};
u8 D_80801268_chterryegg[4] = {0x14, 0x10, 0xD, 0x4E};
s16 D_8080126C_chterryegg[10] = {19, SFX_562_UNKNOWN, 13, 243, 268, 1, 400, 1500, 0, 0};
ActorAnimation D_80801280_chterryegg[8] = {
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {5.5f, ASSET_1D4_ANIM_EGG_IDLE, 1},
    {5.5f, ASSET_1D4_ANIM_EGG_IDLE, 1},
    {0.96f, ASSET_1D5_ANIM_EGG_HATCH, 2},
    {0.0f, 0, 0},
};
ActorAnimation D_808012C0_chterryegg[13] = {
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {1.5f, ASSET_1F9_ANIM_TERRY_BABY_HATCH, 2},
    {3.93f, ASSET_1FB_ANIM_TERRY_BABY_UNKNOWN, 1},
    {8.6f, ASSET_1FA_ANIM_TERRY_BABY_IDLE, 1},
    {0.4f, ASSET_168_ANIM_TERRY_BABY_FLY, 1},
    {8.6f, ASSET_1FA_ANIM_TERRY_BABY_IDLE, 1},
    {8.6f, ASSET_1FA_ANIM_TERRY_BABY_IDLE, 1},
    {8.6f, ASSET_1FA_ANIM_TERRY_BABY_IDLE, 1},
    {3.93f, ASSET_1FB_ANIM_TERRY_BABY_UNKNOWN, 1},
    {8.6f, ASSET_1FA_ANIM_TERRY_BABY_IDLE, 1},
    {3.93f, ASSET_1FB_ANIM_TERRY_BABY_UNKNOWN, 1},
    {8.6f, ASSET_1FA_ANIM_TERRY_BABY_IDLE, 1},
};
ActorData D_80801328_chterryegg = {MARKER_312_TERRY_EGG, PROP_3AA_TERRY_EGG, ASSET_702_MODEL_TERRY_EGG, 1, D_80801280_chterryegg, func_808000A8_chterryegg, func_80105834,
    actor_drawWithPreDrawEvent, 0x3E8, 0, 0.8f, 0, ASSET_7BD_PALETTE_TERRY_EGG_1, {{16384, 2056}}, NULL, NULL, 0, 0x810,
    func_80800030_chterryegg, actor_new, {{-32255, 9218}}, func_8080023C_chterryegg,
    NULL};
ActorData D_80801370_chterryegg = {MARKER_09E_TERRY_BABY, PROP_3D6_TERRY_BABY, ASSET_703_MODEL_TERRY_BABY_2, 1, D_808012C0_chterryegg, func_808005C4_chterryegg, func_808009B4_chterryegg,
    actor_draw, 0x7D0, 0, 0.4f, 0, 0, {{16388, 260}}, NULL, func_80108ED0, 4,
    0, func_8080057C_chterryegg, actor_new, {{-32768, 16}}, func_80800A2C_chterryegg,
    NULL};
ActorData D_808013B8_chterryegg = {MARKER_09E_TERRY_BABY, PROP_3D7_TERRY_BABY_IN_NEST, ASSET_703_MODEL_TERRY_BABY_2, 11, D_808012C0_chterryegg, func_80800C48_chterryegg, func_80105834,
    actor_draw, 0x7D0, 0, 0.4f, 0, 0, {{20608, 8448}}, NULL, NULL, 0, 0, NULL,
    actor_new, {{-32256, 9234}}, func_80800C70_chterryegg, NULL};
s16 D_80801400_chterryegg[8] = {19, SFX_3FF_CLAW_SWIPE, 13, 294, 320, 22, 12000, 0};
s16 D_80801410_chterryegg[10] = {19, SFX_563_TERRY_BABY_IDLE, 13, 243, 268, 1, 400, 1500, 23045, 0};
s16 D_80801424_chterryegg[10] = {19, SFX_563_TERRY_BABY_IDLE, 13, 243, 268, 1, 400, 1500, 0, 0};
f32 D_80801438_chterryegg[6] = {0.1f, 0.15f, 0.21f, 0.6f, 0.96f, -1.0f};
s16 D_80801450_chterryegg[8] = {19, SFX_561_EGG_HATCH, 2, 24, 0, 0, 0, 0};

TaxiCallbacks *chterryegg_entrypoint_0(void) {
    return &D_80801260_chterryegg;
}
ActorData* chterryegg_entrypoint_1(void)
{
    return &D_80801328_chterryegg;
}
ActorData* chterryegg_entrypoint_2(void)
{
    return &D_80801370_chterryegg;
}
ActorData* chterryegg_entrypoint_3(void)
{
    return &D_808013B8_chterryegg;
}
void func_80800030_chterryegg(Actor* arg0)
{
    if ((flag_getValue((arg0->unk74_7) - 0x32 + FLAG_175_TDL_TERRY_EGG_1_RETURNED) != 0) || (func_80801138_chterryegg(arg0) != 0))
    {
        actor_mark_delete(arg0);
        return;
    }
    _glsplinefind_entrypoint_0(PROP_357_TERRY_BABY_PATH_START, arg0->position);
    func_80103014(arg0);
    func_80800CF4_chterryegg(arg0, 4.0f);
}

void func_808000A8_chterryegg(Actor* arg0)
{
    s32 temp_v0;
    s32 temp_v0_2;

    switch (arg0->unk70_10)
    {
    case 1:
        temp_v0 = _marker_getCharacterOnTop(arg0->unk0);
        if (temp_v0 != -1)
        {
            func_800F7BC8(temp_v0, 0x53, arg0->unk0);
        }
        break;
    case 3:
        if ((arg0->unk7C_12) && (timer_reachedZero(&arg0->unk58) != 0))
        {
            _subaddiepalette_entrypoint_2(arg0, actor_getAdditionalMem(arg0, 1U), ASSET_7BE_PALETTE_TERRY_EGG_2, 2.5f);
            func_80102424(arg0, 4);
            arg0->unk58 = 2.5f;
        }
        break;
    case 4:
        if (timer_reachedZero(&arg0->unk58) != 0)
        {
            func_80102424(arg0, 5);
            _subaddieDll_entrypoint_4(arg0, 0U);
        }
        TERRYEGG_DATA(arg0)->unk10 = ml_map_f(arg0->unk58, 0, 2.5f, 0.0f, 255.0f);
        break;
    case 5:
        temp_v0_2 = _marker_getCharacterOnTop(arg0->unk0);
        if (temp_v0_2 != -1)
        {
            func_800F7BC8(temp_v0_2, 0x53, arg0->unk0);
        }
        break;
    case 6:
        func_808010B0_chterryegg(arg0);
        if (func_80101E14(arg0, 0.3f) != 0)
        {
            _chexploder_entrypoint_3(arg0, arg0->position, 8U);
            func_80102424(arg0, 7);
        }
        break;
    }
    _subaddiepalette_entrypoint_1(arg0, actor_getAdditionalMem(arg0, 1U));
}

s32 func_8080023C_chterryegg(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* temp_v0;
    f32 sp40[3];
    s32 temp_v1;
    Actor* temp_v0_2;

    switch (arg1)
    {
    case EVENT_18_HATCH:
        ml_vec3f_copy(sp40, arg0->position);
        ml_translateAngleDist(sp40, arg0->rotation[1] - 40.0f, 150.0f);
        func_800F77E8(character_getActiveIndex(), sp40);
        func_800F8300(character_getActiveIndex(), 2, arg0->position);
        func_80102424(arg0, 6);
        temp_v0 = actorList_getFromMarker(arg0->unk3C);
        func_80102424(temp_v0, 2);
        func_80102FDC(temp_v0, func_80801188_chterryegg(temp_v0, 1));
        break;
    case EVENT_A0_KAZOOIE_HATCH_QUERY:
        temp_v1 = flag_getValue(FLAG_0E5_TDL_TERRY_DEFEATED) == 0;
        if ((arg2 != NULL) && (temp_v1 != 0))
        {
            if (flag_getAndSetValue(FLAG_039_DIALOG_TDL_TERRYS_EGG, 1) == 0)
            {
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_180B_DIALOG_TERRY_HATCH_EGG, 0xEU, NULL, ZOOMBOX_SPRITE_57_TERRY);
            }
            else
            {
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_180C_DIALOG_TERRY_HATCH_EGG_REPEAT, 0xFU, NULL, ZOOMBOX_SPRITE_57_TERRY);
            }
            func_80102424(arg0, 2);
        }
        return temp_v1;
    case EVENT_2E_ACTOR_DIALOG_ENDED:
        func_80102424(arg0, 1);
        break;
    case EVENT_90_EXPLODER_CREATED:
        temp_v0 = actorList_getFromMarker(event_getPointer());
        _chexploder_entrypoint_6(temp_v0, 600.0f, 800.0f);
        _chexploder_entrypoint_12(temp_v0, 0xA);
        _chexploder_entrypoint_9(temp_v0, 1, 2);
        break;
    case EVENT_1F_ACTOR_PRE_DRAW:
        actor_predrawMethod(arg0);
        func_800DF6BC(TERRYEGG_DATA(arg0)->unk10, 0xFF);
        _subaddiepalette_entrypoint_3(arg0, actor_getAdditionalMem(arg0, 1U), (ModelBin *) arg2);
        break;
    case EVENT_29_MODEL_LOADED:
        _subaddiepalette_entrypoint_4(arg0, actor_getAdditionalMem(arg0, 1U));
        break;
    case EVENT_95_ACTOR_SPAWNED:
        if (_glcutDll_entrypoint_19(0x33U) != 0)
        {
            _subaddiepalette_entrypoint_0(arg0, actor_getAdditionalMem(arg0, 1U), ASSET_7BD_PALETTE_TERRY_EGG_1);
            func_80102424(arg0, 3);
            _subaddieDll_entrypoint_4(arg0, 1U);
            arg0->unk58 = 3.0f;
            TERRYEGG_DATA(arg0)->unk10 = 255.0f;
        }
        else if (flag_getValue(FLAG_0E5_TDL_TERRY_DEFEATED) != 0)
        {
            func_80102424(arg0, 5);
            _subaddiepalette_entrypoint_0(arg0, actor_getAdditionalMem(arg0, 1U), ASSET_7BE_PALETTE_TERRY_EGG_2);
            TERRYEGG_DATA(arg0)->unk10 = 0.0f;
        }
        else
        {
            _subaddiepalette_entrypoint_0(arg0, actor_getAdditionalMem(arg0, 1U), ASSET_7BD_PALETTE_TERRY_EGG_1);
            TERRYEGG_DATA(arg0)->unk10 = 255.0f;
        }
        _subaddiefind_entrypoint_7(arg0, PROP_3D6_TERRY_BABY, 0x64);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_8080057C_chterryegg(Actor* arg0)
{
    func_80102FDC(arg0, func_80801188_chterryegg(arg0, 0));
    func_801088A8(arg0, 0x10002000, 0, 0);
}

//R_80801228_chterryegg needs something special maybe after data migration
// Matching: the line breaks in this function are needed for the match.
void func_808005C4_chterryegg(Actor *actor)
{
    s32 draw_shadow;
    TerryeggMem *spline;
    f32 target_pos[3];
    // Matching: needed for the match.
    s32 k0 = 1;
    draw_shadow = 1;

    switch (actor->unk70_10) {
        case 1:
            draw_shadow = 0;
            actor->unk64_16 = 0; actor->unk74_20 = 0;
            if (flag_getValue(FLAG_0E5_TDL_TERRY_DEFEATED)) {
                func_80800FE0_chterryegg(actor);
            }
            break;
        case 2:
            actor->unk64_16 = 1;
            actor->unk74_20 = actor->unk64_16;
            draw_shadow = 0;
            if (func_80101DDC(actor)) {
                func_800F82D4(character_getActiveIndex(), 0);
                if (func_808010DC_chterryegg() == k0) {
                    _subaddiedialog_entrypoint_11(actor->unk0, ASSET_17FE_DIALOG_TERRY_BIG_BABY, 0xF, actor->position, 0);
                    flag_setMultipleValue(FLAG_361_TDL_TERRYS_BIG_BABY, actor->unk74_7 - 0x31, 3);
                    func_80102424(actor, 4);
                    actor_enableCollision(actor);
                } else {
                    spline = actor_getAdditionalMem(actor, 0);
                    flag_setValueTrue(actor->unk74_7 - 0x32 + FLAG_175_TDL_TERRY_EGG_1_RETURNED);
                    func_800CB698(actor->unk74_7 - 0x2B, 6);
                    func_80102424(actor, 5);
                    _subaddiedialog_entrypoint_11(actor->unk0, ASSET_17E1_DIALOG_TERRY_BABY_RETURNED, 0x44, actor->position, 0);
                    _subaddieDll_entrypoint_4(actor, 1);
                    if (spline->unk0 != -1) {
                        _capod_entrypoint_13(actor->unk0, 0, D_80801268_chterryegg[actor->unk74_7 - 0x32], 0x31);
                        func_801058C4(actor, spline->unk0, 200.0f, 1);
                    }
                }
            }
            break;
        case 3:
            func_80801080_chterryegg(actor);
            break;
        case 4:
            func_80801050_chterryegg(actor);
            break;
        case 5:
            actor_mark_delete(actor);
            break;
        case 6:
            func_80801050_chterryegg(actor);
            break;
        case 7:
            func_80801050_chterryegg(actor);
            break;
        case 8:
            draw_shadow = 0;
            break;
        case 9:
            draw_shadow = 0;
            func_80801080_chterryegg(actor);
            if (_subaddietaxi_entrypoint_1(actor, actor->unk74_7 - 0x2B)) {
                func_80102424(actor, 0xB);
                flag_setValueTrue(actor->unk74_7 - 0x32 + FLAG_175_TDL_TERRY_EGG_1_RETURNED);
                event_sendToActorsOfType(PROP_36F_TERRY, EVENT_31_RETURNED, actor->unk74_7 - 0x32);
            }
            break;
        case 10:
            func_80801050_chterryegg(actor);
            if (_subaddietaxi_entrypoint_11(actor, actor->unk74_7 - 0x2B)) {
                if (_subaddietaxi_entrypoint_5(actor, actor->unk74_7 - 0x2B)) {
                    _subaddietaxi_entrypoint_14(actor, actor->unk74_7 - 0x2B);
                    func_80102424(actor, 0xC);
                }
            }
            draw_shadow = _subaddietaxi_entrypoint_12(actor, actor->unk74_7 - 0x2B);
            break;
        case 11:
            ml_vec3f_clear(target_pos);
            actor->unk54 = func_80102D78(actor, target_pos);
            func_80102BF8(actor, 0.1f, 4.0f, 80.0f);
            func_80801080_chterryegg(actor);
            break;
        case 12:
            if (_subaddietaxi_entrypoint_15(actor, actor->unk74_7 - 0x2B)) {
                func_80102424(actor, 6);
                actor_enableCollision(actor);
            }
    }

    _subaddietaxi_entrypoint_9(actor, actor->unk74_7 - 0x2B);

    if (draw_shadow) {
        func_800F4F34(character_getActiveIndex(), actor->position, actor->scale * 20.0f, actor->scale * 20.0f);
    }
}

void func_808009B4_chterryegg(Actor* arg0)
{
    if ((arg0->unk70_10) == 5)
    {
        func_80105834(arg0);
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801400_chterryegg, 0.25f);
        if (func_80105A5C(arg0) != 0)
        {
            _capod_entrypoint_14();
            actor_mark_delete(arg0);
        }
    }
}

s32 func_80800A2C_chterryegg(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case EVENT_3E_ACTOR_TOUCHED:
        if (_subaddietaxi_entrypoint_2(arg0, (arg0->unk74_7) - 0x2B) != 0)
        {
            func_80102424(arg0, 8);
        }
        break;
    case EVENT_2E_ACTOR_DIALOG_ENDED:
        func_80800BD0_chterryegg(arg0, ((s16*)(&arg2))[0], ((s16*)(&arg2))[1]);
        break;
    case EVENT_44_TAXI_PASSENGER_SPAWNED:
        func_80800E88_chterryegg(arg0, arg2);
        break;
    case EVENT_95_ACTOR_SPAWNED:
        if (_glcutDll_entrypoint_19(0x33U) != 0)
        {
            _subaddieDll_entrypoint_4(arg0, 1U);
        }
        if (_subaddietaxi_entrypoint_13(arg0, arg0->unk74_7 - 0x2B, &_chterryegg_entrypoint_0, 3) != 0)
        {
            func_80800C08_chterryegg(arg0);
            if (func_80801138_chterryegg(arg0) != 0)
            {
                arg0->unk64_16 = 1;
                arg0->unk74_20 = arg0->unk64_16;
                func_80102424(arg0, 6);
            }
            else
            {
                actor_disableCollision(arg0);
                arg0->unk64_16 = 0;
                arg0->unk74_20 = arg0->unk64_16;
            }
        }
        else if (arg0->unk7A_5)
        {
            actor_mark_delete(arg0);
        }
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800BD0_chterryegg(Actor* arg0, s32 arg1, s32 arg2)
{
    if ((arg1 != ASSET_17E1_DIALOG_TERRY_BABY_RETURNED) && (arg1 == ASSET_17FE_DIALOG_TERRY_BIG_BABY))
    {
        func_80102424(arg0, 6);
    }
}

void func_80800C08_chterryegg(Actor* arg0)
{
    s32* sp1C;

    sp1C = actor_getAdditionalMem(arg0, 0U);
    *sp1C = _glsplinefind_entrypoint_0(PROP_357_TERRY_BABY_PATH_START, arg0->position);
}

void func_80800C48_chterryegg(Actor* arg0)
{
    func_8010C964(arg0);
    func_80801080_chterryegg(arg0);
}
s32 func_80800C70_chterryegg(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == EVENT_95_ACTOR_SPAWNED)
    {
        func_80800CF4_chterryegg(arg0, func_80801188_chterryegg(arg0, 0));
        func_80101EE4(arg0, rand_f());
        if (flag_getValue((arg0->unk74_7) - 0x32 + FLAG_175_TDL_TERRY_EGG_1_RETURNED) == 0)
        {
            actor_mark_delete(arg0);
        }
        return 1;
    }
    return 0;
}

s32 func_80800CF4_chterryegg(Actor* arg0, f32 arg1)
{
    func_80102FDC(arg0, arg1);
    return 1;
}

void func_80800D20_chterryegg(s32 arg0, f32 *arg1, f32 arg2, s32 arg3)
{
    if (flag_getValue(arg0 + 0x16E) == 0)
    {
        _chbaddiesetup_entrypoint_6((void (*)()) _subaddietaxi_entrypoint_16, arg0, *(s32*)&arg1[0], *(s32*)&arg1[1], *(s32*)&arg1[2], *(s32*)&arg2, arg3);
    }
}

void func_80800D88_chterryegg(s32 arg0, f32* arg1)
{
    s32 index;
    s32 temp_v0;

    temp_v0 = _gccubesearch_entrypoint_9(PROP_3D7_TERRY_BABY_IN_NEST, B_80801460_chterryegg, 4);
    for (index = 0; index < temp_v0; index++)
    {
        if ((arg0 + 0x2B) == (B_80801460_chterryegg[index]->unk6_7))
        {
            ml_vec3s_to_vec3f(arg1, B_80801460_chterryegg[index]->position);
            return;
        }
    }
}

s32 func_80800E0C_chterryegg(s32 arg0, f32 *arg1, f32* arg2)
{
    if ((map_getCurrent() == MAP_113_TDL_TERRYS_NEST) && (func_800CBD84(arg1) != -1))
    {
        func_80800D88_chterryegg(arg0, arg2);
        return 2;
    }
    gcdialog_showDialog(ASSET_17E0_DIALOG_TERRY_BABY_LEFT_OUTSIDE_NEST, 1, NULL, NULL, 0, 0, 0);
    return 1;
}

void func_80800E88_chterryegg(Actor* arg0, s32 arg1)
{
    f32 sp2C[3];

    func_80100120(arg0);
    func_80800CF4_chterryegg(arg0, func_80801188_chterryegg(arg0, 0));
    switch (func_800CB3E0(arg1))
    {
    case 1:
        if ((flag_getValue((arg0->unk74_7) - 0x32 + FLAG_175_TDL_TERRY_EGG_1_RETURNED) != 0) || (func_80801138_chterryegg(arg0) != 0))
        {
            func_80102424(arg0, 6);
            actor_enableCollision(arg0);
            return;
        }
        func_80800C08_chterryegg(arg0);
        func_80102424(arg0, 1);
        actor_disableCollision(arg0);
        arg0->unk64_16 = 0;
        arg0->unk74_20 = arg0->unk64_16;
        return;
    case 3:
        _subaddietaxi_entrypoint_10(arg0, arg1, 0xA);
        return;
    case 4:
        func_80800D88_chterryegg(arg1, sp2C);
        actor_disableCollision(arg0);
        _subaddietaxi_entrypoint_0(arg0, arg1, sp2C, 9);
        return;
    case 6:
        func_80102424(arg0, 0xB);
        actor_disableCollision(arg0);
        return;
    }
}

void func_80800FE0_chterryegg(Actor* arg0)
{
    timer_reachedZero(&arg0->unk58);
    if (arg0->unk58 <= 0.0f)
    {
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801410_chterryegg);
        arg0->unk58 = rand_fBounded(1.5f, 2.5f);
    }
}

void func_80801050_chterryegg(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801424_chterryegg, 0.81f);
}

void func_80801080_chterryegg(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_8080126C_chterryegg, D_80801438_chterryegg);
}

void func_808010B0_chterryegg(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801450_chterryegg, 0.0f);
}

s32 func_808010DC_chterryegg(void)
{
    s32 temp_v0;
    s32 var_v1;

    temp_v0 = flag_getMultipleValue(FLAG_175_TDL_TERRY_EGG_1_RETURNED, 4);
    var_v1 = 0;
    if (temp_v0 & 1)
    {
        var_v1 = 1;
    }
    if (temp_v0 & 2)
    {
        var_v1 += 1;
    }
    if (temp_v0 & 4)
    {
        var_v1 += 1;
    }
    if (temp_v0 & 8)
    {
        var_v1 += 1;
    }
    return 4 - var_v1;
}

s32 func_80801138_chterryegg(Actor* arg0)
{
    s32 temp_v0;

    temp_v0 = flag_getMultipleValue(FLAG_361_TDL_TERRYS_BIG_BABY, 3);
    if (temp_v0 == 0)
    {
        return 0;
    }
    return (arg0->unk74_7) == (temp_v0 + 0x31);
}

f32 func_80801188_chterryegg(Actor* arg0, s32 arg1)
{
    if (arg1 != NULL)
    {
        return func_808010DC_chterryegg() == 1 ? 4.0f : 2.0f;
    }

    return func_80801138_chterryegg(arg0) != 0 ? 4.0f : 2.0f;
}