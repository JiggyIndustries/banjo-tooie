#include "gc/sectionskip.h"

s32 func_80800000_gcsectionskip(Vec3f*, Vec3f*, f32, s32);
void func_808002A0_gcsectionskip(s32, Prop*);
s32 func_80800D3C_gcsectionskip(MapId*, s32*);
void func_80800EF8_gcsectionskip(s32, s32);
extern u8 D_8012762C;

u8 D_80801040_gcsectionskip[16] = {0, 0x16, 0x23, 0x28, 0x17, 0x13, 0x24, 0x25, 0x15, 0x14, 0, 0, 0, 0, 0, 0};

s32 func_80800000_gcsectionskip(Vec3f* arg0, Vec3f* arg1, f32 arg2, s32 arg3)
{
    f32 sp54[3];
    f32 temp_f2;
    f32 var_f20;
    f32 var_f22;
    s32 pad[2];
    f32 sp3C;
    f32 sp38;

    ml_vec3f_copy(sp54, arg0->f);
    if (arg3 == 0)
    {
        var_f20 = (arg1->f[0] + arg2) - arg0->f[0];
        if (arg2 < var_f20)
        {
            var_f20 -= 2.0f * arg2;
        }
        var_f22 = (arg1->f[2] + arg2) - arg0->f[2];
        if (arg2 < var_f22)
        {
            var_f22 -= 2.0f * arg2;
        }
        if (mlAbsF(var_f20) < mlAbsF(var_f22))
        {
            arg0->f[0] += var_f20;
        }
        else
        {
            arg0->f[2] += var_f22;
        }
    }
    else
    {
        var_f20 = (2.0f * arg2) / sqrtf(2.0f);
        sp3C = arg0->f[0] - arg1->f[0];
        sp38 = arg0->f[2] - arg1->f[2];

        temp_f2 = mlAbsF(sp3C) + mlAbsF(sp38);
        sp3C = (sp3C * var_f20) / temp_f2;
        sp38 = (sp38 * var_f20) / temp_f2;
        arg0->f[0] = arg1->f[0] + sp3C;
        arg0->f[2] = arg1->f[2] + sp38;
    }
    if (ml_vec3f_is_equal(sp54, arg0->f) != 0)
    {
        return 0;
    }
    return 1;
}

void func_8080019C_gcsectionskip(Vec3f* arg0, Vec3f* arg1, Vec3f* arg2, f32 arg3, f32 arg4) {
    f32 sp64[3];
    Vec3f sp58;
    f32 temp;
    s32 i;
    ml_vec3f_copy(sp64, arg1->f);
    for (i = 0; i < 4; i++) {
        temp = (f32)i / 4;
        // @fake
        if (i) {}
        ml_vec3f_interpolate(sp58.f, arg1->f, arg0->f, temp);
        if (func_80800000_gcsectionskip(&sp58, arg2, arg3, arg4) == 0) {
            break;
        }
        ml_vec3f_copy(sp64, sp58.f);
    }
    ml_vec3f_copy(arg1->f, sp64);
}

void func_808002A0_gcsectionskip(s32 arg0, Prop* arg1)
{
    Vec3f sp54;
    Vec3f sp48;
    f32 sp3C[3];
    Vec3f sp30;
    s32 sp2C;
    f32 temp_t9;



    if (arg1 != NULL)
    {
        sp2C = arg1->unk12_7;
        temp_t9 = arg1->unk6_7;
        func_800F5D9C(arg0, sp30.f);
        character_get_velocity_vec3f(arg0, sp3C);
        ml_vec3f_apply_scale(sp3C, time_getDelta());
        ml_getdiff_vec3f(sp48.f, sp30.f, sp3C);
        ml_vec3s_to_vec3f(sp54.f, arg1->position);
        func_8080019C_gcsectionskip(&sp48, &sp30, &sp54, temp_t9, sp2C);
        func_800F8418(arg0, sp30.f);
    }
}

void func_80800374_gcsectionskip(s32 arg0, Prop* arg1) {
    func_800F7E3C(arg0, 0);
    func_808002A0_gcsectionskip(arg0, arg1);
}

void gcsectionskip_entrypoint_0(s32 arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0xDAA)
    {
        flag_setValueFalse(FLAG2_6C9_UNKNOWN);
    }
}


s32 gcsectionskip_entrypoint_1(Prop* arg0, MapId mapToEnter, s32 mapEntranceToUse, u32 arg3, ActorMarker *arg4)
{
    s32 sp2C;
    s32 temp_v0;
    TransformationId sp24;
    u32 temp_a0;
    u32 sp1C;
    s32 currentSection;
    s32 nextSection;
    s32 Same;
    sp2C = 1;
    if (_gcgoto_entrypoint_15() != 0) {
        return 0;
    }
    temp_v0 = character_getActiveIndex();
    if ((arg4 != NULL) && (temp_v0 != (arg4->unk18_5)))
    {
        return 0;
    }
    sp24 = character_getTransform(temp_v0);
    _gcgoto_entrypoint_0(&mapToEnter, &mapEntranceToUse);
    if ((func_800F6D24(temp_v0) != 0) || (func_800F8004(temp_v0) != 0) || (func_800F6CC8(temp_v0) != 0) || (func_800F66F0(temp_v0) != 0) || (character_inTaxiState(character_getActiveIndex()) != 0))
    {
        func_808002A0_gcsectionskip(temp_v0, arg0);
        return 0;
    }
    if (bs_getSplitStatus() == SPLIT_STATE_TALON_TORPEDO && sp24 == TRANSFORM_B_KAZOOIE)
    {

        func_800F7B9C(temp_v0, 0x88U);
        return 0;

    }
    else
    {
        switch (arg3)
        {
        case 0:
            if (func_800F4BE4(temp_v0) == 0)
            {
                func_80800374_gcsectionskip(temp_v0, arg0);
                return 0;
            }
            break;
        case 1:
            if (_chchuffycont_entrypoint_0(&mapToEnter, &mapEntranceToUse) == 0)
            {
                return 0;
            }
            break;
        case 2:
            if (_chchuffycont_entrypoint_1(&mapToEnter, &mapEntranceToUse) == 0)
            {
                return 0;
            }
            sp2C = 0;
            break;
        case 3:
            if (flag_getValue(FLAG_0B2_WW_CRAZY_CASTLE_INFLATED) == 0)
            {
                return 0;
            }
            break;
        case 4:
            if (sp24 != TRANSFORM_1_BK)
            {
                func_80800374_gcsectionskip(temp_v0, arg0);
                return 0;
            }
            break;
        case 29:
            if (sp24 != TRANSFORM_1_BK)
            {
                func_808002A0_gcsectionskip(temp_v0, arg0);
                func_800F7E3C(temp_v0, ASSET_1228_DIALOG_GRUNTY_WW_DODGEMS_REFUSE_SPLIT_UP);
                return 0;
            }
            break;
        case 5:
            if (sp24 != TRANSFORM_B_KAZOOIE)
            {
                func_80800374_gcsectionskip(temp_v0, arg0);
                return 0;
            }
            break;
        case 6:
            if (sp24 != TRANSFORM_A_BANJO)
            {
                func_80800374_gcsectionskip(temp_v0, arg0);
                return 0;
            }
            sp2C = 0;
            break;
        case 7:
            if (flag_getValue(FLAG_0B6_JRL_UFO_LEFT_JRL) != 0)
            {
                return 0;
            }
            break;
        case 8:
            if (flag_getMultipleValue(FLAG3_A34_WW_SAUCER_OF_PERIL_STAGE, 3) != 0)
            {
                return 0;
            }
            break;
        case 14:
            mapEntranceToUse = D_80801040_gcsectionskip[flag_getMultipleValue(FLAG_3A4_JRL_DAVY_JONES_LOCKER_PATTERN, 4)];
            break;
        case 11:
            if (flag_getValue(FLAG_327_TDL_DIPPYS_POOL_FULL) != 0)
            {
                mapEntranceToUse += 1;
            }
            break;
        case 12:
            if (flag_getAndSetValue(FLAG_409_CCL_SKULL_PATTERN_SET, 1) == 0)
            {
                flag_setValue(FLAG_40A_CCL_SKULL_PATTERN, rand_percentChance(0.5f) != 0 ? 0 : 1);
            }
            switch (map_getCurrent())
            {
            case MAP_136_CCL_CLOUD_CUCKOOLAND:
                switch (mapToEnter)
                {
                case MAP_13E_CCL_MUMBO:
                    if (flag_getValue(FLAG_40A_CCL_SKULL_PATTERN) == 0)
                    {
                        mapToEnter = MAP_13F_CCL_MINGY_JONGO;
                    }
                    break;
                case MAP_13F_CCL_MINGY_JONGO:
                    if (flag_getValue(FLAG_40A_CCL_SKULL_PATTERN) == 0)
                    {
                        mapToEnter = MAP_13E_CCL_MUMBO;
                    }
                    break;
                default:
                    return 0;
                }
                break;
            case MAP_13E_CCL_MUMBO:
                if (flag_getValue(FLAG_40A_CCL_SKULL_PATTERN) == 0)
                {
                    mapEntranceToUse = 9;
                }
                break;
            case MAP_13F_CCL_MINGY_JONGO:
                if (flag_getValue(FLAG_40A_CCL_SKULL_PATTERN) == 0)
                {
                    mapEntranceToUse = 0x16;
                }
                break;
            }
            break;
        case 13:
            if (func_80800D3C_gcsectionskip(&mapToEnter, &mapEntranceToUse) == 0)
            {
                func_80800374_gcsectionskip(temp_v0, arg0);
                return 0;
            }
            break;
        case 9:
            if (sp24 != TRANSFORM_1_BK)
            {
                func_808002A0_gcsectionskip(temp_v0, arg0);
                return 0;
            }
            if (ability_getValue(ABILITY_1B_AIRBORNE_EGG_AIM) == 0)
            {
                func_808002A0_gcsectionskip(temp_v0, arg0);
                func_80800EF8_gcsectionskip(ASSET_10FB_DIALOG_GRUNTY_WW_BALLOON_BURST_NEED_AIRBORNE_EGG_AIM, ZOOMBOX_SPRITE_22_GRUNTY);
                return 0;
            }
            break;
        case 16:
            if ((sp24 != TRANSFORM_1_BK) && (sp24 != TRANSFORM_8_STONY))
            {
                func_80800374_gcsectionskip(temp_v0, arg0);
                return 0;
            }
            sp2C = 0;
            break;
        case 17:
            if (sp24 != TRANSFORM_C_SUB)
            {
                func_80800EF8_gcsectionskip(ASSET_1219_DIALOG_JAMJARS_JRL_NEED_SUBMARINE, ZOOMBOX_SPRITE_22_GRUNTY);
                return 0;
            }
            break;
        case 18:
            if (sp24 == TRANSFORM_A_BANJO)
            {
                func_80800EF8_gcsectionskip(ASSET_1545_DIALOG_HEGGY_REFUSE_AS_BANJO, ZOOMBOX_SPRITE_CB_HEGGY);
                return 0;
            }
            if (sp24 == TRANSFORM_B_KAZOOIE)
            {
                func_80800EF8_gcsectionskip(ASSET_1544_DIALOG_HEGGY_REFUSE_AS_KAZOOIE, ZOOMBOX_SPRITE_CB_HEGGY);
                return 0;
            }
            break;
        case 19:
            if (sp24 != TRANSFORM_8_STONY)
            {
                func_80800EF8_gcsectionskip(ASSET_F56_DIALOG_OFFICER_UNOGOPAZ_STONIES_ONLY, ZOOMBOX_SPRITE_CB_HEGGY);
                func_808002A0_gcsectionskip(temp_v0, arg0);
                return 0;
            }
            break;
        case 20:
            if (sp24 != TRANSFORM_1_BK)
            {
                func_808002A0_gcsectionskip(temp_v0, arg0);
                func_80800EF8_gcsectionskip(ASSET_1221_DIALOG_GRUNTY_CK_HAG_1_REFUSE_SPLIT_UP, ZOOMBOX_SPRITE_22_GRUNTY);
                return 0;
            }
            if (ability_getValue(ABILITY_15_BREEGULL_BLASTER) == 0) {
                func_808002A0_gcsectionskip(temp_v0, arg0);
                func_80800EF8_gcsectionskip(ASSET_1227_DIALOG_GRUNTY_CK_HAG_1_NEED_BREEGULL_BLASTER, ZOOMBOX_SPRITE_22_GRUNTY);
                return 0;
            }
            if (ability_getValue(ABILITY_2E_EGGS_CLOCKWORK) == 0)
            {
                func_808002A0_gcsectionskip(temp_v0, arg0);
                func_80800EF8_gcsectionskip(ASSET_122A_DIALOG_GRUNTY_CK_HAG_1_NEED_CLOCKWORK_EGGS, ZOOMBOX_SPRITE_22_GRUNTY);
                return 0;
            }
            if ((flag_getValue(FLAG_044_HAS_ENTERED_HAG_1_FIGHT) != 0) && (flag_getValue(FLAG_043_CK_HAG_1_DEFEATED) == 0))
            {
                mapToEnter = 0x19A;
                mapEntranceToUse = 1;
            }
            break;
        case 21:
            if (flag_getValue(FLAG_360_JINGALING_LIFE_SAPPED) != 0) {
                mapToEnter = 0x19B;
            }
            break;
        case 22:
            if (character_includedInTransformMask(temp_v0, ALLOW_BANJO | ALLOW_KAZOOIE | ALLOW_BK) == 0)
            {
                func_80800EF8_gcsectionskip(ASSET_1211_DIALOG_JAMJARS_REFUSE_ENTRANCE_AS_TRANSFORMATION, ZOOMBOX_SPRITE_6F_JAMJARS);
                func_808002A0_gcsectionskip(temp_v0, arg0);
                return 0;
            }
            break;
        case 23:
            if (character_includedInTransformMask(temp_v0, ALLOW_SUB | ALLOW_BK) == 0)
            {
                func_80800EF8_gcsectionskip(ASSET_1223_DIALOG_NPC_REFUSE_TOO_DANGEROUS, ZOOMBOX_SPRITE_6F_JAMJARS);
                func_808002A0_gcsectionskip(temp_v0, arg0);
                return 0;
            }
            if (((ability_getValue(ABILITY_1F_SUB_AQUA_EGG_AIM) == 0) || (ability_getValue(ABILITY_2D_EGGS_GRENADE) == 0)))
            {
                func_80800EF8_gcsectionskip(ASSET_1226_DIALOG_JAMJARS_JRL_NEED_UNDERWATER_GRENADE_EGGS, ZOOMBOX_SPRITE_6F_JAMJARS);
                func_808002A0_gcsectionskip(temp_v0, arg0);
                return 0;
            }
            break;
        case 24:
            if (sp24 == TRANSFORM_11_CLOCKWORK)
            {
                func_80800374_gcsectionskip(temp_v0, arg0);
                return 0;
            }
            break;
        case 25:
            temp_a0 = character_getActiveIndex();
            if (sp24 == TRANSFORM_11_CLOCKWORK)
            {
                func_80800374_gcsectionskip(temp_v0, arg0);
                return 0;
            }
            func_800F7C9C(temp_a0, 0x95, map_getCurrent(), 2);
            break;
        case 26:
            sp1C = character_getActiveIndex();
            if (sp24 == TRANSFORM_11_CLOCKWORK)
            {
                func_80800374_gcsectionskip(temp_v0, arg0);
                return 0;
            }
            func_800F7C9C(sp1C, 0x95, map_getCurrent(), 2);
            func_800F7B9C(sp1C, 0x96U);
            break;
        case 27:
            if (sp24 == TRANSFORM_11_CLOCKWORK)
            {
                func_80800374_gcsectionskip(temp_v0, arg0);
                return 0;
            }
            if (sp24 != TRANSFORM_1_BK)
            {
                if (func_800F7E3C(temp_v0, ASSET_1224_DIALOG_MR_TANNOY_REPAIR_DEPOT_REFUSE_SPLIT_UP) != 0)
                {
                    _chmrtannoy_entrypoint_0();
                }
                func_808002A0_gcsectionskip(temp_v0, arg0);
                return 0;
            }
            if (ability_getValue(ABILITY_2D_EGGS_GRENADE) == 0)
            {
                if (func_800F7E3C(temp_v0, ASSET_122B_DIALOG_MR_TANNOY_REPAIR_DEPOT_NEED_GRENADE_EGGS) != 0)
                {
                    _chmrtannoy_entrypoint_0();
                }
                func_808002A0_gcsectionskip(temp_v0, arg0);
                return 0;
            }
            break;
        case 28:
            if (sp24 == TRANSFORM_8_STONY)
            {
                func_80800374_gcsectionskip(temp_v0, arg0);
                func_808002A0_gcsectionskip(temp_v0, arg0);
                return 0;
            }
            break;
        case 30:
            if (sp24 == TRANSFORM_D_MUMBO)
            {
                func_800F7E3C(temp_v0, ASSET_1215_DIALOG_MUMBO_REFUSE_ENTRANCE);
                func_808002A0_gcsectionskip(temp_v0, arg0);
                return 0;
            }
            break;
        case 31:
            if ((flag_getValue(FLAG_360_JINGALING_LIFE_SAPPED) == 0) && (flag_getValue(FLAG_03B_KING_JINGALING_REVIVED) == 0)) {
                func_800F7E3C(temp_v0, ASSET_1566_DIALOG_KING_JINGALING_EXIT_BLOCKED);
                func_808002A0_gcsectionskip(temp_v0, arg0);
                return 0;
            }
            break;
        case 32:
            if (ability_getValue(ABILITY_2F_EGGS_ICE) == 0)
            {
                func_800F7E3C(temp_v0, ASSET_122C_DIALOG_CHILLI_BILLI_NEED_ICE_EGGS);
                func_808002A0_gcsectionskip(temp_v0, arg0);
                return 0;
            }
            break;
        default:
            break;
        }
    }
    if ((game_isReplayMinigame() != 0) || (game_isMultiplayer() != 0))
    {
        func_808002A0_gcsectionskip(temp_v0, arg0);
        return 0;
    }
    if ((sp2C != 0) && (sp24 != TRANSFORM_1_BK))
    {
        currentSection = D_8012762C;
        nextSection = _gcsectionDll_entrypoint_4(mapToEnter);

        Same = (nextSection == currentSection) && (sp24 == TRANSFORM_D_MUMBO);

        if ((currentSection != nextSection) || ((currentSection == LEVEL_1A_ISLE_O_HAGS) && (Same == 0)))
        {
            func_80800374_gcsectionskip(temp_v0, arg0);
            return 0;
        }

    }
    if (game_isMapChangeRequested() != 0)
    {
        return 0;
    }
    _gcgoto_entrypoint_3(arg0, mapToEnter, mapEntranceToUse);
    return 1;
}

s32 func_80800D3C_gcsectionskip(MapId* arg0, s32* arg1)
{

    if (character_getTransform(character_getActiveIndex()) != TRANSFORM_1_BK)
    {
        return 0;
    }
    switch (map_getCurrent())
    {
    case MAP_AF_SM_SPIRAL_MOUNTAIN:
        if (flag_getValue(FLAG_318_KLUNGO_1_DEFEATED) != 0)
        {
            *arg0 = MAP_142_JV_JINJO_VILLAGE;
            *arg1 = 3;
        }
        break;
    case MAP_142_JV_JINJO_VILLAGE:
        if (flag_getValue(FLAG_318_KLUNGO_1_DEFEATED) != 0) {
            *arg0 = MAP_AF_SM_SPIRAL_MOUNTAIN;
            *arg1 = 3;
        }
        else {
            *arg1 = 1;
        }
        break;
    case MAP_15A_IOH_WASTELAND:
        if (flag_getValue(FLAG_319_KLUNGO_2_DEFEATED) != 0) {
            *arg0 = MAP_154_IOH_PINE_GROVE;
            *arg1 = 3;
        }
        else {
            *arg1 = 1;
        }
        break;
    case MAP_154_IOH_PINE_GROVE:
        if (flag_getValue(FLAG_319_KLUNGO_2_DEFEATED) != 0) {
            *arg0 = MAP_15A_IOH_WASTELAND;
            *arg1 = 1;
        }
        break;
    case MAP_15D_CK_CAULDRON_KEEP:
        if (flag_getValue(FLAG_31A_KLUNGO_3_DEFEATED) != 0) {
            *arg0 = MAP_15F_CK_QUIZ;
            if (flag_getValue(FLAG_441_CK_TOWER_OF_TRAGEDY_WON) != 0) {
                *arg1 = 3;
            }
            else {
                *arg1 = 1;
            }
        }
        break;
    case MAP_15F_CK_QUIZ:
        if (flag_getValue(FLAG_31A_KLUNGO_3_DEFEATED) != 0) {
            *arg0 = MAP_15D_CK_CAULDRON_KEEP;
            *arg1 = 2;
        }
        else {
            *arg1 = 1;
        }
        break;

    }
    return 1;
}

void func_80800EF8_gcsectionskip(s32 arg0, s32 arg1)
{
    gcdialog_showDialog(arg0, 0, NULL, NULL, 0, 0, arg1);
}
