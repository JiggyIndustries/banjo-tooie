#include "ch/heggy.h"

typedef struct Unk80100094 {
    Vec3f unk0[5];
    Vec3f unk3C;
    s32 unk48[5];
    Unk80132ED0 *unk5C[2];
    f32 unk64[3];
    f32 unk70[3];
} Unk80100094;

void func_80800ECC_chheggy(Actor*, s32);

void func_808009DC_chheggy(Actor* arg0);
void func_808008C4_chheggy(Actor* arg0);
s32 func_80801570_chheggy(Actor* arg0, s32 arg1, s32 arg2);
void func_808019CC_chheggy(Actor* arg0);
s32 func_80801A00_chheggy(Actor* arg0, s32 arg1, s32 arg2);

ActorAnimation D_80801D60_chheggy[21] = {
    {0.0f, 0, 0},
    {4.0f, ASSET_4A5_ANIM_HEGGY_IDLE, 9},
    {4.0f, ASSET_4A5_ANIM_HEGGY_IDLE, 9},
    {4.0f, ASSET_4A5_ANIM_HEGGY_IDLE, 9},
    {4.0f, ASSET_4A5_ANIM_HEGGY_IDLE, 9},
    {4.0f, ASSET_4A5_ANIM_HEGGY_IDLE, 9},
    {4.0f, ASSET_4A5_ANIM_HEGGY_IDLE, 9},
    {4.0f, ASSET_4A5_ANIM_HEGGY_IDLE, 9},
    {4.0f, ASSET_4A5_ANIM_HEGGY_IDLE, 9},
    {4.0f, ASSET_4A5_ANIM_HEGGY_IDLE, 9},
    {4.0f, ASSET_4A5_ANIM_HEGGY_IDLE, 9},
    {4.0f, ASSET_4A5_ANIM_HEGGY_IDLE, 9},
    {0.75f, ASSET_4A7_ANIM_HEGGY_UNKNOWN, 9},
    {5.5f, ASSET_4A6_ANIM_HEGGY_HATCH, 10},
    {5.5f, ASSET_4A6_ANIM_HEGGY_HATCH, 10},
    {5.5f, ASSET_4A6_ANIM_HEGGY_HATCH, 10},
    {4.0f, ASSET_4A5_ANIM_HEGGY_IDLE, 9},
    {4.0f, ASSET_4A5_ANIM_HEGGY_IDLE, 9},
    {0.75f, ASSET_4A7_ANIM_HEGGY_UNKNOWN, 9},
    {4.0f, ASSET_4A5_ANIM_HEGGY_IDLE, 9},
    {4.0f, ASSET_4A5_ANIM_HEGGY_IDLE, 9},
};
Vec2f D_80801E08_chheggy[6] = {{0.0f, 0.2f}, {0.2f, 0.5f}, {0.45f, 1.0f}, {0.5f, 0.2f}, {0.7f, 0.5f}, {0.95f, 1.0f}};
s16 D_80801E38_chheggy[20] = {
    29, ASSET_9C9_SPRITE_PARTICLE_UNKNOWN, 43, 256, 384, 34, 128, 256, 384, 384, 21, 51, 51, 25, 0, 7, 32, -29576, 10380, 0
};
s16 D_80801E60_chheggy[22] = {
    29, ASSET_8A2_MODEL_PARTICLE_UNKNOWN, 22, 5124, 43, 384, 512, 34, 512, 384, 256, 256, 21, 25, 230, 39, 100, 100, 200, 200, 0, 0
};
f32 D_80801E8C_chheggy[4] = {250.0f, 120.0f, 120.0f, 100.0f};
ActorData D_80801E9C_chheggy = {MARKER_158_GENERIC, PROP_514_HEGGY, ASSET_914_MODEL_HEGGY, 1, D_80801D60_chheggy, func_808009DC_chheggy, func_808009DC_chheggy,
    actor_draw, 0, 0, 2.0f, 0, 0, {{132, 256}}, NULL, func_80108ED0, 0x7C, 0,
    func_808008C4_chheggy, actor_new, {{-32768, 1042}}, func_80801570_chheggy,
    NULL};
s16 D_80801EE4_chheggy[28] = {
    29, ASSET_611_MODEL_NORMAL_EGG_SHARD, 20, 22, 4102, 45, 600, 800, 43, 256, 512, 27, -1000, -800, 34, 768, 1024, 256, 256, 7,
    3, 13, 100, 49, -50, -25, 0, 0
};
s16 D_80801F1C_chheggy[30] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 43, 1024, 1280, 22, 4096, 34, 384, 512, 1152, 1536, 21, 0, 38, 25, 0, 7, 45, 50, 100,
    32, -8537, 29120, 13, 100, 49, -50, -25, 0
};
ActorData D_80801F58_chheggy = {MARKER_112_HEGGY_SPLIT_UP_COVER, PROP_52A_HEGGY_SPLIT_UP_COVER, ASSET_999_MODEL_IOH_HEGGY_SPLIT_UP_COVER, 1, NULL, func_808019CC_chheggy, func_80105834, actor_drawWithPreDrawEvent,
    0, 0, 0.0f, FLAG_581_IOH_HEGGY_SPLIT_UP_COVER_BROKEN, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, NULL, actor_new,
    {{-32760, 3072}}, func_80801A00_chheggy, NULL};

void func_80800000_chheggy(Actor* arg0, Unk80100094* arg1, s32 arg2)
{
    func_8008F8B0();
    func_8008F8D8(1);
    func_8008F904(&actor_sendGotoDone, arg0->unk0);
    func_8008F938(1);
    func_8008F990(arg1->unk0[arg2].f, 500.0f);
}

s32 func_8080006C_chheggy(void) 
{
    return
        (flag_getValue(FLAG_3E3_SNS_BLUE_EGG_ACQUIRED) != 0 ? 1 : 0) +
        (flag_getValue(FLAG_3E5_SNS_PINK_EGG_ACQUIRED) != 0 ? 1 : 0);
}

s32 func_808000C0_chheggy(Actor* arg0)
{
    f32 sp24;

    sp24 = arg0->rotation[1];
    func_80105A9C(arg0, func_800F3780(func_80101F24(arg0), D_80801E08_chheggy, 6) * 500.0f);
    func_80105834(arg0);
    arg0->unk54 = arg0->rotation[1];
    arg0->rotation[1] = sp24;
    func_80102BAC(arg0, 0.1f, 0.1f, 6.0f);
    return func_80105A5C(arg0);
}

void func_8080015C_chheggy(Actor* arg0)
{
    f32 sp6C[3];
    s32 sp68;
    s32 sp64;
    s32 sp60;
    s32 sp5C;
    Emitter *sp58;
    Emitter *sp54;
    f32 sp48[3];
    f32 sp3C[3];

    sp68 = 0;
    sp64 = 0;
    sp60 = 0;
    sp5C = 0;
    switch (func_801022E4(arg0))
    {                              /* irregular */
    case 0x4A5:
        sp5C = func_80101E14(arg0, 0.0f) != 0 || func_80101E14(arg0, 0.8f) != 0;
        sp60 = func_80101E14(arg0, 0.35f);
        sp64 = func_80101E14(arg0, 0.45f) != 0 || func_80101E14(arg0, 0.5f) != 0 || func_80101E14(arg0, 0.56f) != 0;
        break;
    case 0x4A7:
        sp64 = func_80101E14(arg0, 0.4f) != 0 || func_80101E14(arg0, 0.9f) != 0;
        if (func_80101E14(arg0, 0.0f) != 0)
        {
            _subaddieskeleton_entrypoint_0(arg0, 0x2F, sp6C);
            sp68 = 1;
        }
        else if (func_80101E14(arg0, 0.5f) != 0)
        {
            _subaddieskeleton_entrypoint_0(arg0, 0x2C, sp6C);
            sp68 = 1;
        }
        break;
    case 0x4A6:
        sp5C = func_80101E14(arg0, 0.07f);
        sp60 = func_80101E14(arg0, 0.88f);
        sp64 = func_80101E14(arg0, 0.46f) != 0 || func_80101E14(arg0, 0.54f) != 0 || func_80101E14(arg0, 0.6f) != 0;
        if (func_80101E14(arg0, 0.035f) != 0)
        {
            ml_vec3f_copy(sp6C, arg0->position);
            sp68 = 1;
        }
        else if (func_80101E14(arg0, 0.92f) != 0)
        {
            ml_vec3f_copy(sp6C, arg0->position);
            sp68 = 1;
        }
        break;
    }
    if (sp68 != 0)
    {
        sp58 = func_800B53A4(2);
        sp54 = func_800B53A4(3);
        func_800EEC30(sp48, 10.0f, arg0->rotation[1] - 180.0f, 50.0f);
        func_800EEC30(sp3C, 25.0f, arg0->rotation[1] - 180.0f, 150.0f);
        func_800BA930(sp58, (s16)sp48[0], (s16)sp48[1], (s16)sp48[2], sp3C[0], sp3C[1], sp3C[2]);
        func_800BA930(sp54, (s16)sp48[0], (s16)sp48[1], (s16)sp48[2], sp3C[0], sp3C[1], sp3C[2]);
        ml_vec3f_apply_scale(sp48, -0.5f);
        ml_vec3f_apply_scale(sp3C, -0.5f);
        func_800BA450(sp58, (s16)sp48[0], -0xC8, (s16)sp48[2], sp3C[0], -0x190, sp3C[2]);
        func_800BA450(sp54, (s16)sp48[0], -0xC8, (s16)sp48[2], sp3C[0], -0x190, sp3C[2]);
        func_800BABB8(sp58, sp6C, NULL, 1.0f, D_80801E38_chheggy);
        func_800BA22C(sp58, 2);
        func_800BABB8(sp54, sp6C, NULL, 1.0f, D_80801E60_chheggy);
        func_800BA22C(sp54, 3);
        sfx_playFadeShorthand(0xA62FA000 + SFX_404_BANJO_LANDING_04, arg0->position, 0x0FA00064);
    }
    if (gcdialog_hasCurrentTextId() == 0)
    {
        if (sp64 != 0)
        {
            sfx_playFadeShorthand(((rand_f() < 0.5f) ? SFX_674_HEGGY_TALK_1 : SFX_675_HEGGY_TALK_2) + 0x7FEBB800, arg0->position, 0x0FA00064);
        }
        if (sp60 != 0)
        {
            sfx_playFadeShorthand(0x7FEBB800 + SFX_676_HEGGY_TALK_3, arg0->position, 0x0FA00064);
        }
        if (sp5C != 0)
        {
            sfx_playFadeShorthand(0x7FEBB800 + SFX_677_HEGGY_TALK_4, arg0->position, 0x0FA00064);
        }
    }
}

void func_808006C4_chheggy(Actor* arg0, Unk80132ED0* arg1, s32 arg2, s32 arg3)
{

    switch (arg0->actorData[4])
    {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x28U, 0);
    case 1:
        arg0->actorData[4] = 2;
    case 3:
        arg0->actorData[4] = 2;
    case 2:
        _capod_entrypoint_6(arg1, arg2, arg3);
        return;
    }
}

void func_80800750_chheggy(Actor* arg0, Unk80132ED0* arg1, s32 arg2, s32 arg3)
{
    switch (arg0->actorData[4])
    {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0x28U, 0);
        case 1:
        case 2:
            arg0->actorData[4] = 3;
        case 3:
            _capod_entrypoint_20(arg1, arg2, arg3);
            return;
    }
}

void func_808007D4_chheggy(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg0->actorData[4])
    {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x28U, 0);
    case 2:
    case 3:
        arg0->actorData[4] = 1;
        _capod_entrypoint_8(1);
        arg1 = 2;
        arg2 = 1;
        _gcdialogcamera_entrypoint_6(arg0->unk0);
        _gcdialogcamera_entrypoint_8();
    case 1:
        _capod_entrypoint_7(arg1, arg2);
        return;
    }
}

void func_8080087C_chheggy(Actor* arg0)
{
    if ((arg0->actorData[4] != 0) && (flag_getValue(FLAG2_64B_ANTI_TAMPER_HEGGY) != 0))
    {
        _capod_entrypoint_3(0);
        arg0->actorData[4] = 0;
    }
}

void func_808008C4_chheggy(Actor* arg0)
{
    Prop* banjoPathProps[10];
    s32 var_s0;
    s32 temp_s1_2;
    Unk80100094* temp_s5;
    s32 numFound;
    f32 sp3C[3];

    temp_s5 = actor_getAdditionalMem(arg0, 0);
    numFound = _gccubesearch_entrypoint_9(PROP_299_POINT_D_UNKNOWN, banjoPathProps, 6);
    for (var_s0 = 0; var_s0 < numFound; var_s0++)
    {
        _gspropctrl_entrypoint_11(
            banjoPathProps[var_s0],
            temp_s5->unk0[_gspropctrl_entrypoint_8(banjoPathProps[var_s0])-50].f
        );
    }
    numFound = _gccubesearch_entrypoint_9(PROP_511_POINT_E_UNKNOWN, banjoPathProps, 5);
    for (var_s0 = 0; var_s0 < numFound; var_s0++)
    {
        temp_s1_2 = _gspropctrl_entrypoint_8(banjoPathProps[var_s0]) - 0x32;
        _gspropctrl_entrypoint_11(banjoPathProps[var_s0], sp3C);
        temp_s5->unk48[temp_s1_2] = _glsplinefind_entrypoint_3(sp3C);
    }
    ml_vec3f_copy(temp_s5->unk3C.f, arg0->position);
}

void func_808009DC_chheggy(Actor* arg0)
{
    BaddieItem *sp54;
    Unk80100094* sp50;
    Actor* sp4C;
    Unk80100094* sp48;
    f32 sp44;
    Unk80100094* sp40;
    f32 sp3C;
    u32 var_a1;

    switch (arg0->unk70_10)
    {
    case 7:
        if (timer_reachedZero_dupe(&arg0->unk58) != 0)
        {
            func_80800ECC_chheggy(arg0, 8);
        }
        break;

    case 8:
        sp54 = actor_getAdditionalMem(arg0, 1U);
        sp50 = actor_getAdditionalMem(arg0, 0U);
        sp4C = _subaddiefind_entrypoint_2(arg0->actorData[7], 0);
        if (sp4C != NULL)
        {
            if (arg0->unk3C != NULL)
            {
                actorList_getFromMarker(arg0->unk3C)->rotation[1] = sp4C->rotation[1];
            }
        }
        if (_subaddieitem_entrypoint_3(arg0, sp50->unk0[arg0->actorData[7] == 0x515 ? 3 : 4].f, sp54) != 0)
        {
            if (arg0->actorData[7] == 0x515)
            {
                flag_setValueFalse(FLAG_3E3_SNS_BLUE_EGG_ACQUIRED);
                arg0->unk64_20 = 1;
                if (flag_getValue(FLAG_3E5_SNS_PINK_EGG_ACQUIRED) != 0)
                {
                    func_80800ECC_chheggy(arg0, 6);
                }
                else
                {
                    func_80800ECC_chheggy(arg0, 9);
                }
            }
            else
            {
                flag_setValueFalse(FLAG_3E5_SNS_PINK_EGG_ACQUIRED);
                arg0->unk64_19 = 1;
                func_80800ECC_chheggy(arg0, 9);
            }
        }
        break;
    case 10:
        if (timer_reachedZero_dupe(&arg0->unk58) != 0)
        {
            func_80800ECC_chheggy(arg0, 0xB);
        }
        break;
    case 12:

        if (func_808000C0_chheggy(arg0) != 0)
        {
            func_80800ECC_chheggy(arg0, 0xD);
        }
        break;
    case 13:
        sp48 = actor_getAdditionalMem(arg0, 0U);
        sp44 = func_80101F24(arg0);
        if (sp44 < 0.035f)
        {
            sp44 = 0.0f;
        }
        else if (sp44 <= 0.16f)
        {
            sp44 = ml_map_f(func_80101F24(arg0), 0.035f, 0.16f, 0.0f, 1.0f);
        }
        else
        {
            sp44 = 1.0f;
            func_80800ECC_chheggy(arg0, 0xE);
        }
        ml_vec3f_interpolate(arg0->position, sp48->unk64, sp48->unk70, sp44);
        break;
    case 14:
        if (func_80101E14(arg0, 0.84f) != 0)
        {
            func_80800ECC_chheggy(arg0, 0xF);
        }
        break;
    case 15:
        sp40 = actor_getAdditionalMem(arg0, 0U);
        if (func_80101F24(arg0) <= 0.92f)
        {
            sp3C = ml_map_f(func_80101F24(arg0), 0.84f, 0.92f, 0.0f, 1.0f);
        }
        else
        {
            sp3C = 1.0f;
            func_80800ECC_chheggy(arg0, 0x10);
        }
        ml_vec3f_interpolate(arg0->position, sp40->unk64, sp40->unk70, sp3C);
        inventory_decrementValue(ITEM_52_SNS_EGG);
        break;
    case 16:
        if (timer_reachedZero_dupe(&arg0->unk58) != 0)
        {
            func_80800ECC_chheggy(arg0, 0x11);
        }
        func_80102BAC(arg0, 0.2f, 0.1f, 8.0f);
        break;
    case 18:
        if (func_808000C0_chheggy(arg0) != 0)
        {
            func_80800ECC_chheggy(arg0, 0x13);
        }
        break;
    case 19:
        _sudeflect_entrypoint_1(arg0->position, func_80103EF4(arg0), 0.0f, func_80103EAC(arg0) * 0.8f, 0xE);
        if (_subaddiedialog_entrypoint_6(arg0->position, (s32)arg0->rotation[1], 0x258U, 0x3CU, 0) != 0)
        {
            if ((flag_getValue(FLAG_3E4_SNS_BLUE_EGG_HATCHED) == 0) && (flag_getValue(FLAG_3E6_SNS_PINK_EGG_HATCHED) == 0))
            {
                var_a1 = ASSET_1546_DIALOG_HEGGY_FIND_SPECIAL_EGGS;
            }
            else if ((flag_getValue(FLAG_3E4_SNS_BLUE_EGG_HATCHED) != 0) && (flag_getValue(FLAG_3E6_SNS_PINK_EGG_HATCHED) != 0))
            {

                if (flag_getValue(FLAG_3E7_SNS_YELLOW_EGG_HATCHED) != 0)
                {
                    var_a1 = ASSET_1549_DIALOG_HEGGY_ALL_EGGS_HATCHED;
                }
                else
                {
                    var_a1 = ASSET_1548_DIALOG_HEGGY_HATCH_OTHER_EGG;
                }
            }
            else
            {
                var_a1 = ASSET_1547_DIALOG_HEGGY_EGG_STILL_TO_FIND;
            }
            _subaddiedialog_entrypoint_11(arg0->unk0, var_a1, 0xEU, arg0->position, ZOOMBOX_SPRITE_CB_HEGGY);
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 9:
    case 11:
    case 17:
    case 20:
        break;
    }
    func_8080015C_chheggy(arg0);
    if (((flag_getValue(FLAG_3E4_SNS_BLUE_EGG_HATCHED) == 0) || (flag_getValue(FLAG_3E6_SNS_PINK_EGG_HATCHED) == 0)) && (_glcutDll_entrypoint_20() == 0))
    {
        inventory_showValue(ITEM_52_SNS_EGG);
    }
}


void func_80800ECC_chheggy(Actor* arg0, s32 arg1)
{
    Unk80100094* sp34;
    Actor* temp_v0;

    BaddieItem *sp2C;

    sp34 = actor_getAdditionalMem(arg0, 0U);
    if (arg0->unk70_10 == 8)
    {
        temp_v0 = _subaddiefind_entrypoint_2(arg0->actorData[7], 0);
        if (temp_v0 != NULL)
        {
            actorMarker_mark_delete(temp_v0->unk0);
        }
        actorList_getFromMarker(arg0->unk3C)->unk64_16 = 1;
    }
    switch (arg1)
    {
    case 1:
        func_80800000_chheggy(arg0, actor_getAdditionalMem(arg0, 0U), 0);
        flag_setValueTrue(FLAG_3E8_DIALOG_IOH_HEGGY);
        func_80800750_chheggy(arg0, arg0->unk0, 8, 0x40);
        break;
    case 3:
        _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_153C_DIALOG_HEGGY_NO_SPECIAL_EGGS, 0xEU, arg0->position, ZOOMBOX_SPRITE_CB_HEGGY);
        break;
    case 4:
        if ((flag_getValue(FLAG_3E4_SNS_BLUE_EGG_HATCHED) != 0) || (flag_getValue(FLAG_3E6_SNS_PINK_EGG_HATCHED) != 0))
        {
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_153E_DIALOG_HEGGY_ANOTHER_SPECIAL_EGG, 0xEU, arg0->position, ZOOMBOX_SPRITE_CB_HEGGY);
        }
        else
        {
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_153D_DIALOG_HEGGY_ONE_SPECIAL_EGG, 0xEU, arg0->position, ZOOMBOX_SPRITE_CB_HEGGY);
        }
        break;
    case 5:
        _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_153F_DIALOG_HEGGY_BOTH_SPECIAL_EGGS, 0xEU, arg0->position, ZOOMBOX_SPRITE_CB_HEGGY);
        break;
    case 6:
        if (flag_getValue(FLAG_3E3_SNS_BLUE_EGG_ACQUIRED) != 0)
        {
            arg0->actorData[7] = PROP_515_PICKUP_BLUE_EGG;
        }
        else
        {
            arg0->actorData[7] = PROP_516_PICKUP_PINK_EGG;
        }
        func_80800000_chheggy(arg0, sp34, arg0->actorData[7] == 0x515 ? 1 : 2);
        func_80800750_chheggy(arg0, arg0->unk0, flag_getValue(FLAG_3E3_SNS_BLUE_EGG_ACQUIRED) != 0 ? 3 : 1, 0x40);
        break;
    case 7:
        func_80090734(2, sp34->unk0[arg0->actorData[7] == 0x515 ? 3 : 4].f);
        arg0->unk58 = 0.5f;
        break;
    case 8:
        sp2C = actor_getOrAllocAdditionalMem(arg0, 1, 0x14);
        func_80090708(0);
        _subaddieitem_entrypoint_0(sp2C, arg0->actorData[7], 0x3E8, 2);
        _subaddieitem_entrypoint_2(sp2C);
        actor_queueSpawnCall(arg0, 0U);
        break;
    case 9:
        func_80800000_chheggy(arg0, actor_getAdditionalMem(arg0, 0U), 0);
        break;
    case 10:
        func_80090734(2, sp34->unk0[arg0->actorData[7] == 0x515 ? 1 : 2].f);
        arg0->unk58 = 0.5f;
        break;
    case 11:
        func_80090708(0);
        _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1540_DIALOG_HEGGY_HATCH, 0xEU, arg0->position, ZOOMBOX_SPRITE_CB_HEGGY);
        break;
    case 12:
        func_800F82D4(character_getActiveIndex(), 2);
        if (arg0->unk64_20)
        {
            if (flag_getValue(FLAG_3E4_SNS_BLUE_EGG_HATCHED) != 0)
            {
                arg0->unk3C = sp34->unk5C[1];
                func_801058C4(arg0, sp34->unk48[4], 500.0f, 1U);
                arg0->unk64_20 = 0;
                func_80800750_chheggy(arg0, arg0->unk0, 2, 0x11);
            }
            else
            {
                arg0->unk3C = sp34->unk5C[0];
                func_801058C4(arg0, sp34->unk48[0], 500.0f, 1U);
                func_80800750_chheggy(arg0, arg0->unk0, 3, 0x11);
            }
        }
        else if (arg0->unk64_19)
        {
            arg0->unk3C = sp34->unk5C[1];
            func_801058C4(arg0, sp34->unk48[2], 500.0f, 1U);
            func_80800750_chheggy(arg0, arg0->unk0, 2, 0x11);
        }
        func_80105BAC(arg0);
        break;
    case 13:
        func_80105634(arg0);
        arg0->unk58 = 1.0f;
        ml_vec3f_copy(sp34->unk64, arg0->position);
        ml_vec3f_copy(sp34->unk70, actorList_getFromMarker(arg0->unk3C)->position);
        if (arg0->unk64_20)
        {
            func_808006C4_chheggy(arg0, arg0->unk0, 4, 0x30);
        }
        else
        {
            func_808006C4_chheggy(arg0, arg0->unk0, 6, 0x30);
        }
        break;
    case 15:
        event_sendToActorByMarker(arg0->unk3C, EVENT_18_HATCH, 0);
        arg0->unk58 = 1.0f;
        ml_vec3f_copy(sp34->unk64, arg0->position);
        if (arg0->unk64_20)
        {
            func_800C7A68(func_800D7520(sp34->unk48[1]), 0.0f, sp34->unk70);
        }
        else if (arg0->unk64_19)
        {
            func_800C7A68(func_800D7520(sp34->unk48[3]), 0.0f, sp34->unk70);
        }
        break;
    case 16:
        arg0->unk58 = 2.0f;
        arg0->unk54 = func_8010CD50(arg0, character_getActiveIndex());
        break;
    case 17:
        func_800F82D4(character_getActiveIndex(), 0);
        if (arg0->unk64_20)
        {
            flag_setValueTrue(FLAG_3E4_SNS_BLUE_EGG_HATCHED);
            cheat_setTypeable(0xC);
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1541_DIALOG_HEGGY_HATCH_BLUE_EGG, 0xEU, arg0->position, ZOOMBOX_SPRITE_CB_HEGGY);
        }
        else
        {
            flag_setValueTrue(FLAG_3E6_SNS_PINK_EGG_HATCHED);
            ability_setValueWithEvent(ABILITY_32_BREEGULL_BASH, 1);
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1542_DIALOG_HEGGY_HATCH_PINK_EGG, 0xEU, arg0->position, ZOOMBOX_SPRITE_CB_HEGGY);
        }
        break;
    case 18:
        if (arg0->unk64_20)
        {
            arg0->unk64_20 = 0;
            func_801058C4(arg0, sp34->unk48[1], 500.0f, 1U);
            func_80800750_chheggy(arg0, arg0->unk0, 3, 0x11);
        }
        else if (arg0->unk64_19)
        {
            arg0->unk64_19 = 0;
            func_801058C4(arg0, sp34->unk48[3], 500.0f, 1U);
            func_80800750_chheggy(arg0, arg0->unk0, 1, 0x11);
        }
        func_80105BAC(arg0);
        break;
    case 19:
        func_8080087C_chheggy(arg0);
        break;
    }
    func_80102424(arg0, arg1);
}

s32 func_80801570_chheggy(Actor* arg0, s32 arg1, s32 arg2)
{
    Unk80100094* temp_v1;
    Actor* temp_v0_2;
    s32 temp_a0;
    u32 temp_a1;

    switch (arg1)
    {
    case EVENT_95_ACTOR_SPAWNED:
        if (_glcutDll_entrypoint_20() != 0)
        {
            func_80800ECC_chheggy(arg0, 0x14);
            return 1;
        }
        if (flag_getValue(FLAG_3E8_DIALOG_IOH_HEGGY) != 0)
        {
            if ((flag_getValue(FLAG_3E3_SNS_BLUE_EGG_ACQUIRED) != 0) || (flag_getValue(FLAG_3E5_SNS_PINK_EGG_ACQUIRED) != 0))
            {
                func_80800ECC_chheggy(arg0, 1);
                return 1;
            }
            func_80800ECC_chheggy(arg0, 0x13);
            return 1;
        }
        func_80800ECC_chheggy(arg0, 1);
        return 1;
    case EVENT_32_PLAYER_GOTO_DONE:
        switch (arg0->unk70_10)
        {
        case 1:
            func_808007D4_chheggy(arg0, 2, 0);
            _subaddiedialog_entrypoint_11(arg0->unk0, flag_getValue(FLAG_3E8_DIALOG_IOH_HEGGY) != 0 ? ASSET_153B_DIALOG_HEGGY_REPEAT : ASSET_153A_DIALOG_HEGGY_FIRST_MEET, 0xEU, arg0->position, ZOOMBOX_SPRITE_CB_HEGGY);
            return 1;
        case 6:
            func_80800ECC_chheggy(arg0, 7);
            return 1;
        case 9:
            func_80800ECC_chheggy(arg0, 0xA);
        default:
            return 1;
        }
        break;
    case EVENT_2E_ACTOR_DIALOG_ENDED:
        switch (((s16*)&arg2)[0])
        {
        case ASSET_153A_DIALOG_HEGGY_FIRST_MEET:
        case ASSET_153B_DIALOG_HEGGY_REPEAT:
            switch (func_8080006C_chheggy())
            {
            case 0:
                func_80800ECC_chheggy(arg0, 3);
                return 1;
            case 1:
                func_80800ECC_chheggy(arg0, 4);
                return 1;
            case 2:
                func_80800ECC_chheggy(arg0, 5);
            default:
                return 1;
            }
            break;
        case ASSET_153D_DIALOG_HEGGY_ONE_SPECIAL_EGG:
        case ASSET_153E_DIALOG_HEGGY_ANOTHER_SPECIAL_EGG:
        case ASSET_153F_DIALOG_HEGGY_BOTH_SPECIAL_EGGS:
            func_80800ECC_chheggy(arg0, 6);
            return 1;
        case ASSET_1540_DIALOG_HEGGY_HATCH:
            func_80800ECC_chheggy(arg0, 0xC);
            return 1;
        case ASSET_1541_DIALOG_HEGGY_HATCH_BLUE_EGG:
            func_80800ECC_chheggy(arg0, arg0->unk64_19 ? 0xC : 0x12);
            cheat_setTypeable(0xC);
            return 1;
        case ASSET_1542_DIALOG_HEGGY_HATCH_PINK_EGG:
            func_80800ECC_chheggy(arg0, 0x12);
            ability_setValueWithEvent(ABILITY_32_BREEGULL_BASH, 1);
            return 1;
        case ASSET_1543_DIALOG_HEGGY_HATCH_YELLOW_EGG:
            flag_setValueTrue(GFLAG_C0B_JINJO_IN_MULTIPLAYER);
            return 1;
        case ASSET_153C_DIALOG_HEGGY_NO_SPECIAL_EGGS:
            func_80800ECC_chheggy(arg0, 0x13);
        default:
            return 1;
        }
        break;
    case EVENT_3D_SPAWN_QUEUE_CALL:
        temp_v1 = actor_getAdditionalMem(arg0, 0U);
        temp_v0_2 = func_80108528(PROP_517_SECRET_EGGS, temp_v1->unk0[arg0->actorData[7] == 0x515 ? 3 : 4].f, 0, &arg0);
        arg0->unk3C = temp_v0_2->unk0;
        temp_v0_2->unk64_16 = 0;
        if (arg0->actorData[7] == 0x515)
        {
            temp_v1->unk5C[0] = temp_v0_2->unk0;
            func_80103140(temp_v0_2, ASSET_975_MODEL_BLUE_EGG, arg0->unk0->unk16);
            func_80102424(temp_v0_2, 1);
            return 1;
        }
        temp_v1->unk5C[1] = temp_v0_2->unk0;
        func_80103140(temp_v0_2, ASSET_974_MODEL_PINK_EGG, arg0->unk0->unk16);
        func_80102424(temp_v0_2, 1);
        return 1;
    case EVENT_18_HATCH:
        if (arg2 != 0)
        {
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1543_DIALOG_HEGGY_HATCH_YELLOW_EGG, 0xEU, arg0->position, ZOOMBOX_SPRITE_CB_HEGGY);
        }
        return 1;
    case EVENT_52_DIALOG_CAMERA_FRAMING:
        _gcdialogcamera_entrypoint_4(arg0->position);
        _gcdialogcamera_entrypoint_3(D_80801E8C_chheggy,arg0->scale);
        return 3;
    case EVENT_57_DIALOG_CAMERA_REQUEST:
        temp_a0 = arg2 & 0xFFFF;
        temp_a1 = (arg2 & 0xFFFF0000) >> 0x10;
        if (_gcdialogcamera_entrypoint_0(temp_a0, temp_a1) != 0)
        {
            func_808007D4_chheggy(arg0, temp_a0, temp_a1);
            return 2;
        }
        return 1;
    default:
        return 0;
    }
}

ActorData* chheggy_entrypoint_0(void)
{
    return &D_80801E9C_chheggy;
}

void func_808019CC_chheggy(Actor* arg0)
{
    if (_subaddieDll_entrypoint_6(arg0, 0xB) != 0)
    {
        actor_queueSpawnCall(arg0, 1);
    }
}

s32 func_80801A00_chheggy(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* sp34;

    switch (arg1)
    {                                 /* irregular */
    default:
        if (arg1 == EVENT_40_ACTOR_KILLED)
        {
            func_80103110(arg0, 1U);
            _subaddieDll_entrypoint_5(arg0, (Unk80132ED0 *) arg2);
            func_80101FDC(arg0, 2U);
            return 1;
        }
        break;
    case EVENT_3D_SPAWN_QUEUE_CALL:
        flag_setValueTrue(FLAG_581_IOH_HEGGY_SPLIT_UP_COVER_BROKEN);
        _chskeletonexplode_entrypoint_7(arg0, arg0->position);
        actor_disableCollision(arg0);
        func_8010A624(arg0);
        return 1;
    case EVENT_0F_SKELETON_EXPLODE_CREATED:
        sp34 = actorList_getFromMarker(event_getPointer());
        sfx_playFadeShorthand(0x59919000 + SFX_413_EXPLOSION_1, arg0->position, 0x04B000FA);
        func_800BBCB8(arg0->position, arg0->position, 1.0f, 6, D_80801EE4_chheggy);
        func_800BBCB8(arg0->position, arg0->position, 1.0f, 3, D_80801F1C_chheggy);
        _chskeletonexplode_entrypoint_3(sp34, 1, 0);
        _chskeletonexplode_entrypoint_3(sp34, 2, 1);
        actorMarker_mark_delete(arg0->unk0);
        return 1;
    case EVENT_1F_ACTOR_PRE_DRAW:
        actor_predrawMethod(arg0);
        modelRender_setAppendageVisibility(1, 1);
        modelRender_setAppendageVisibility(2, 0);
        return 1;
    }
    return 0;
}

ActorData* chheggy_entrypoint_1(void) 
{
    return &D_80801F58_chheggy;
}
