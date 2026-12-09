#include "ch/warppad.h"

#define WARPPAD_DATA(arg0) ((WarppadActorData*)(arg0->actorData))

extern u8 D_8012762C;

void func_80800748_chwarppad(Actor* arg0);
void func_8080000C_chwarppad(Actor* arg0, GraphicsBuffers* arg1);
void func_80800EF8_chwarppad(Actor* arg0);
void func_80800C00_chwarppad(Actor* arg0);
s32 func_80800A1C_chwarppad(Actor* arg0, s32 arg1, s32 arg2);

u8 D_80801080_chwarppad[0x20] = {1, 0x1E, 0x13, 0x24, 0x12, 0x23, 0x11, 0x22, 0x10, 0x23, 0xF, 0x23, 0xE, 0x24, 0xD,
    0x21, 0xC, 0x23, 0xB, 0x20, 0xA, 0x1F, 8, 0x23, 7, 0x23, 2, 0x23, 6, 0x23, 0,
    0};
D_808010A0 D_808010A0_chwarppad[4] = {{0xCF2, LEVEL_10_MAYAHEM_TEMPLE, 0xE}, {0xD02, LEVEL_16_GRUNTY_INDUSTRIES, 7}, {0xCF2, LEVEL_15_TERRYDACTYLAND, 0x13}, {0xCF1, LEVEL_0_NONE, 0}};
D_808010B0 D_808010B0_chwarppad[49] = {
    {0xFFFFFFFF, LEVEL_10_MAYAHEM_TEMPLE, 0, 0, 0, 0},
    {ROM_HIDDEN(0x99C, MAP_B8_MT_MAYAHEM_TEMPLE), 30, ZOOMBOX_SPRITE_97_JIGGYWIGGY, 0, 0, 0x2000},
    {ROM_HIDDEN(0x99C, MAP_B8_MT_MAYAHEM_TEMPLE), 31, ZOOMBOX_SPRITE_10_MUMBO, 0, 0, 0x2000},
    {ROM_HIDDEN(0xAE0, MAP_B9_MT_PRISON_COMPOUND), 32, ZOOMBOX_SPRITE_32_DILBERTA, 0, 0, 0x2000},
    {ROM_HIDDEN(0x940, MAP_C4_MT_JADE_SNAKE_GROVE), 33, ZOOMBOX_SPRITE_40_WUMBA, 0, 0, 0x2000},
    {ROM_HIDDEN(0xC56, MAP_BB_MT_MAYAN_KICKBALL_STADIUM), 34, ZOOMBOX_SPRITE_35_FRIENDLY_STONY, 0, 0, 0x2000},
    {0xFFFFFFFF, LEVEL_F_GLITTER_GULCH_MINE, 0, 0, 0, 0},
    {ROM_HIDDEN(0xAD4, MAP_C7_GGM_GLITTER_GULCH_MINE), 30, ZOOMBOX_SPRITE_97_JIGGYWIGGY, 0, 0, 0},
    {ROM_HIDDEN(0xAD4, MAP_C7_GGM_GLITTER_GULCH_MINE), 31, ZOOMBOX_SPRITE_10_MUMBO, 0, 0, 0},
    {ROM_HIDDEN(0x9B6, MAP_E9_GGM_WUMBA), 32, ZOOMBOX_SPRITE_40_WUMBA, 0, 0, 0x1000},
    {ROM_HIDDEN(0xAD4, MAP_C7_GGM_GLITTER_GULCH_MINE), 33, ZOOMBOX_SPRITE_01_HUD_JIGGY, 0, 0, 0},
    {ROM_HIDDEN(0xAD4, MAP_C7_GGM_GLITTER_GULCH_MINE), 34, ZOOMBOX_SPRITE_42_OLD_KING_COAL, 0, 0, 0},
    {0xFFFFFFFF, LEVEL_12_WITCHYWORLD, 0, 0, 0, 0},
    {ROM_HIDDEN(0x9500B74, MAP_D6_WW_WITCHYWORLD), 30, ZOOMBOX_SPRITE_97_JIGGYWIGGY, 0, 0, 0},
    {ROM_HIDDEN(0x9500B74, MAP_D6_WW_WITCHYWORLD), 31, ZOOMBOX_SPRITE_52_CONGA, 0, 0, 0},
    {ROM_HIDDEN(0x9500B74, MAP_D6_WW_WITCHYWORLD), 32, ZOOMBOX_SPRITE_41_SAUCER, 0, 0, 0},
    {ROM_HIDDEN(0x9500B74, MAP_D6_WW_WITCHYWORLD), 33, ZOOMBOX_SPRITE_40_WUMBA, 0, 0, 0},
    {ROM_HIDDEN(0x91C0CB8, MAP_E7_WW_INFERNO), 34, ZOOMBOX_SPRITE_10_MUMBO, 0, 0, 0},
    {0xFFFFFFFF, LEVEL_14_JOLLY_ROGERS_LAGOON, 0, 0, 0, 0},
    {ROM_HIDDEN(0x3B6, MAP_1A7_JRL_JOLLY_ROGERS_LAGOON), 30, ZOOMBOX_SPRITE_53_PAWNO, 0, 0, 0x800},
    {ROM_HIDDEN(0x3B60CC0, MAP_1A8_JRL_ATLANTIS), 31, ZOOMBOX_SPRITE_63_CHRIS_P_BACON, 0, 0, 0x1400},
    {ROM_HIDDEN(0x3B60CC0, MAP_1A8_JRL_ATLANTIS), 32, ZOOMBOX_SPRITE_64_BLUBBER, 0, 0, 0x1400},
    {ROM_HIDDEN(0x506, MAP_1A9_JRL_SEA_BOTTOM), 33, ZOOMBOX_SPRITE_56_MERRY_MAGGIE, 0, 0, 0x1400},
    {ROM_HIDDEN(0x506, MAP_1A9_JRL_SEA_BOTTOM), 34, ZOOMBOX_SPRITE_B4_LORD_WOO_FAK_FAK, 0, 0, 0x1400},
    {0xFFFFFFFF, LEVEL_15_TERRYDACTYLAND, 0, 0, 0, 0},
    {ROM_HIDDEN(0x3DA0290, MAP_112_TDL_TERRYDACTYLAND), 30, ZOOMBOX_SPRITE_97_JIGGYWIGGY, 0, 0, 0x40000},
    {ROM_HIDDEN(0x3DA0CC8, MAP_11A_TDL_STOMPING_PLAINS), 31, ZOOMBOX_SPRITE_58_DINO_COASTER, 0, 0, 0x40000},
    {ROM_HIDDEN(0x3DA0290, MAP_112_TDL_TERRYDACTYLAND), 32, ZOOMBOX_SPRITE_10_MUMBO, 0, 0, 0x40000},
    {ROM_HIDDEN(0x3DA0290, MAP_112_TDL_TERRYDACTYLAND), 33, ZOOMBOX_SPRITE_40_WUMBA, 0, 0, 0x40000},
    {ROM_HIDDEN(0x3DA0290, MAP_112_TDL_TERRYDACTYLAND), 34, ZOOMBOX_SPRITE_57_TERRY, 0, 0, 0x40000},
    {0xFFFFFFFF, LEVEL_16_GRUNTY_INDUSTRIES, 0, 0, 0, 0},
    {ROM_HIDDEN(0x9780CC0, MAP_101_GI_FLOOR_1), 30, ZOOMBOX_SPRITE_8F_SKIVVY, 0, 0, 64},
    {ROM_HIDDEN(0x9140B74, MAP_106_GI_FLOOR_2), 31, ZOOMBOX_SPRITE_40_WUMBA, 0, 0, 64},
    {ROM_HIDDEN(0xDAE0CC0, MAP_108_GI_FLOOR_3), 32, ZOOMBOX_SPRITE_10_MUMBO, 0, 0, 64},
    {ROM_HIDDEN(0xDAE0B80, MAP_10B_GI_FLOOR_4), 33, ZOOMBOX_SPRITE_04_WASHING_MACHINE_TRANSFORMATION, 0, 0, 64},
    {ROM_HIDDEN(0x978, MAP_100_GI_OUTSIDE), 34, ZOOMBOX_SPRITE_0D_KAZOOIE, 0, 0, 64},
    {0xFFFFFFFF, LEVEL_17_HAILFIRE_PEAKS, 0, 0, 0, 0},
    {ROM_HIDDEN(0x3DA0BAA, MAP_127_HFP_LAVA_SIDE), 30, ZOOMBOX_SPRITE_10_MUMBO, 0, 0, 0},
    {ROM_HIDDEN(0x3DA0BAA, MAP_127_HFP_LAVA_SIDE), 31, ZOOMBOX_SPRITE_76_CHILLI_BILLI, 0, 0, 0},
    {ROM_HIDDEN(0xAF6, MAP_128_HFP_ICY_SIDE), 32, ZOOMBOX_SPRITE_A8_BIGGAFOOT, 0, 0, 0},
    {ROM_HIDDEN(0xAF6, MAP_128_HFP_ICY_SIDE), 33, ZOOMBOX_SPRITE_40_WUMBA, 0, 0, 0},
    {ROM_HIDDEN(0xAF60A68, MAP_132_HFP_ICICLE_GROTTO), 34, ZOOMBOX_SPRITE_A7_MILDRED, 0, 0, 0},
    {0xFFFFFFFF, LEVEL_18_CLOUD_CUCKOOLAND, 0, 0, 0, 0},
    {ROM_HIDDEN(0x9E609DA, MAP_136_CCL_CLOUD_CUCKOOLAND), 30, ZOOMBOX_SPRITE_97_JIGGYWIGGY, 0, 0, 0},
    {ROM_HIDDEN(0x9E60004, MAP_13A_CCL_CENTRAL_CAVERN), 31, ZOOMBOX_SPRITE_69_SUPERSTASH, 0, 0, 0},
    {0xFFFFFFFF, LEVEL_19_CAULDRON_KEEP, 0, 0, 0, 0},
    {ROM_HIDDEN(0x5400B98, MAP_15D_CK_CAULDRON_KEEP), 30, ZOOMBOX_SPRITE_AB_KLUNGO, 0, 0, 0},
    {ROM_HIDDEN(0x5400B98, MAP_15D_CK_CAULDRON_KEEP), 31, ZOOMBOX_SPRITE_22_GRUNTY, 0, 0, 0},
    {0xFFFFFFFE, 0, 0, 0, 0, 0},
};
ActorData D_808012FC_chwarppad = {MARKER_1C4_WARP_PAD, PROP_1E5_WARP_PAD, ASSET_641_MODEL_WARP_PAD, 1, NULL, func_80800748_chwarppad, func_80102EC0, func_8080000C_chwarppad,
    0xFA, 0, 0.0f, 0, 0, {{16384, 2064}}, func_80800EF8_chwarppad, func_80108ED0,
    0, 0, func_80800C00_chwarppad, actor_new, {{-32768, 9298}}, func_80800A1C_chwarppad,
    NULL};
s16 D_80801344_chwarppad[4] = {255, 255, 0, 0};
f32 D_8080134C_chwarppad[3] = {1.5e+02f, 1.5e+02f, 2e+02f};

ActorData* chwarppad_entrypoint_0(void) {
    return &D_808012FC_chwarppad;
}

void func_8080000C_chwarppad(Actor* arg0, GraphicsBuffers* arg1)
{
    NewOptionMenu* temp_v0;

    if (func_800EB854() == 3)
    {
        temp_v0 = (NewOptionMenu*)actor_getAdditionalMem(arg0, 0U);
        if (temp_v0 != NULL)
        {
            _gcnewoption_entrypoint_1(temp_v0, arg1);
        }
    }
    else
    {
        actor_draw(arg0, arg1);
    }
}

//Is the warppad at index available
s32 func_80800064_chwarppad(Actor* arg0, s32 warppadIndex)
{
    if ((arg0->unk74_7 == (warppadIndex + 0x32)))
    {
        return 0;
    }
    return flag_getValue((WARPPAD_DATA(arg0)->unk14 * 5) + warppadIndex - 5 + FLAG_3B0_MT_MAYAN_KICKBALL_STADIUM_LOBBY_WARP_PAD_ACTIVE);
}
//Get the number of warppads unlocked in the level
s32 func_808000B4_chwarppad(Actor* arg0)
{
    s32 i;
    s32 numPads;

    numPads = 0;
    for (i = 1; i <= WARPPAD_DATA(arg0)->unk4; i++)
    {
        if (func_80800064_chwarppad(arg0, i) != 0)
        {
            numPads += 1;
        }
    }
    return numPads;
}

void func_80800124_chwarppad(Actor* arg0, NewOptionMenu* arg1)
{
    s32 i;
    s32 var_s1;

    var_s1 = 0;
    _gcnewoption_entrypoint_32(arg1, ZOOMBOX_SPRITE_6F_JAMJARS);

    for (i = 1; i <= WARPPAD_DATA(arg0)->unk4; i++)
    {
        if (func_80800064_chwarppad(arg0, i) != 0)
        {
            _gcnewoption_entrypoint_31(arg1, var_s1, (s16)(&D_808010B0_chwarppad[WARPPAD_DATA(arg0)->unk10])[i].unk5);
            var_s1 += 1;
        }
    }
}

void func_808001F4_chwarppad(Actor* arg0, NewOptionMenu* arg1)
{
    s32 var_s0;
    u32 var_s1 = 0;

    for (var_s0 = 1; WARPPAD_DATA(arg0)->unk4 >= var_s0; var_s0++)
    {
        if (func_80800064_chwarppad(arg0, var_s0) != 0)
        {
            _gcnewoption_entrypoint_12(arg1, var_s1, (var_s0 + 9));
            if (activePlayer_includedInTransformMask(D_808010B0_chwarppad[WARPPAD_DATA(arg0)->unk10 + var_s0].unk8) != 0)
            {
                _gcnewoption_entrypoint_23(arg1, var_s1);
                _gcnewoption_entrypoint_13(arg1, var_s1, D_80801344_chwarppad);
            }
            var_s1++;
        }
    }
}

s32 func_808002F4_chwarppad(Actor* arg0, s32 arg1)
{
    s32 var_s0;
    s32 var_s1;

    var_s1 = 0;
    var_s0 = 1;
    for (var_s0 = 1; WARPPAD_DATA(arg0)->unk4 >= var_s0; var_s0++)
    {
        if (func_80800064_chwarppad(arg0, var_s0) != 0)
        {
            if (var_s1 == arg1)
            {
                return var_s0;
            }
            var_s1 += 1;
        }
    }
    return -1;
}

//Is this warp pad active
s32 func_80800380_chwarppad(Actor* arg0)
{
    return flag_getValue(WARPPAD_DATA(arg0)->unk14 * 5 + (arg0->unk74_7) - 0x37 + FLAG_3B0_MT_MAYAN_KICKBALL_STADIUM_LOBBY_WARP_PAD_ACTIVE);
}

//Enable warppad
void func_808003B8_chwarppad(Actor* arg0)
{
    flag_setValueTrue(WARPPAD_DATA(arg0)->unk14 * 5 + (arg0->unk74_7) - 0x37 + FLAG_3B0_MT_MAYAN_KICKBALL_STADIUM_LOBBY_WARP_PAD_ACTIVE);
    _subaddiefade_entrypoint_4(arg0);
    _chappearfx_entrypoint_1(arg0, 2, 3, 0.8f);
}

void func_80800418_chwarppad(Actor* arg0, u32 arg1)
{
    s32 temp_v0;
    NewOptionMenu* sp28;
    //If we want to change the warp pad state
    if (arg1 != arg0->unk70_10)
    {
        switch (arg0->unk70_10) //Check previous state
        {
        case 2: //We Just activated a warp pad
            if (flag_getValue(FLAG_3EE_DIALOG_FIRST_WARP_AVAILABLE) == 0)
            {
                //Enable Movement
                func_80090708(0);
            }
            if (func_808000B4_chwarppad(arg0) > 0)
            {
                flag_setValueTrue(FLAG_3EE_DIALOG_FIRST_WARP_AVAILABLE);
            }
            break;
        case 3: //Close the option menu
            _gcnewoption_entrypoint_6(arg0, 0U);
            //Enable Movement
            func_80090708(0);
            func_8010A828(arg0, 2);
            break;
        }
        arg0->unk70_10 = arg1;
        switch (arg1)
        {
        case 2: //This warp pad was disabled and someone walked near it
            if (flag_getValue(FLAG_3EE_DIALOG_FIRST_WARP_AVAILABLE) == 0)
            {
                //Disable Movement
                func_80090708(1);
                return;
            }
            func_808003B8_chwarppad(arg0);
            return;
        case 3:
            //Open the options menu
            temp_v0 = func_808000B4_chwarppad(arg0);
            _gcnewoption_entrypoint_4(arg0, 0, &_gcnewoption_entrypoint_35, 0, WARPPAD_DATA(arg0)->unk14 + 0x185A);
            sp28 = actor_getAdditionalMem(arg0, 0U);
            func_800C78CC(1U);
            //If the number of warppads exceeds 4 only show up to 4 at a time
            _gcnewoption_entrypoint_8(sp28, temp_v0 >= 5 ? 4 : temp_v0);
            _gcnewoption_entrypoint_9(sp28, temp_v0);
            _gcnewoption_entrypoint_10(sp28, 0U);
            func_80800124_chwarppad(arg0, sp28);
            _gcnewoption_entrypoint_14(sp28, 0, 0, 0, 0.0f);
            _gcnewoption_entrypoint_40(sp28, 0x41, 0x22, 0x20U, 0.8f, 1.0f);
            _gcnewoption_entrypoint_42(sp28, 0.1f);
            _gcnewoption_entrypoint_11(sp28);
            func_80090708(2);
            func_80800F34_chwarppad(arg0, 5, 1);
            func_8010A828(arg0, 0xA);
            return;
        case 4: //Actually Warp
            flag_setValueTrue(FLAG3_9FE_WARPING_VIA_WARP_PAD);
            _gcgoto_entrypoint_1(func_80800E10_chwarppad(D_808010B0_chwarppad[WARPPAD_DATA(arg0)->unk18 + WARPPAD_DATA(arg0)->unk10].unk0), D_808010B0_chwarppad[WARPPAD_DATA(arg0)->unk18 + WARPPAD_DATA(arg0)->unk10].unk4);
            break;
        }
    }
}

s16 func_808006C0_chwarppad(Actor *arg0)
{
    TransformationId temp_v0;
    u32 temp_a2;
    s32 var_a1;

    temp_a2 = D_8012762C;
    //Get Transformation
    temp_v0 = activePlayer_getTransformation();
    for (var_a1 = 0; D_808010A0_chwarppad[var_a1].unk2 != 0; var_a1++)
    {
        if ((temp_a2 == D_808010A0_chwarppad[var_a1].unk2) && (temp_v0 == D_808010A0_chwarppad[var_a1].unk3))
        {
            return D_808010A0_chwarppad[var_a1].unk0;
        }
    }
    return D_808010A0_chwarppad[var_a1].unk0;
}

void func_80800748_chwarppad(Actor* arg0)
{

    s32 numUnlockedWarppads;
    s32 controlledCharacter;
    s32 sp34;

    flag_setValueFalse(FLAG3_9FE_WARPING_VIA_WARP_PAD);
    switch (arg0->unk70_10)
    {
    case 1: //If we are standing near the warppad
        if (func_8010C9FC(arg0->position, 0xFA, 0xC8, -0x32) != 0)
        {
            numUnlockedWarppads = func_808000B4_chwarppad(arg0);
            controlledCharacter = character_getActiveIndex();
            if (func_80800380_chwarppad(arg0) == 0)
            {
                //Activate Warp Pad
                func_80800418_chwarppad(arg0, 2U);
            }
            else if ((numUnlockedWarppads > 0) && (character_includedInTransformMask(controlledCharacter, (&D_808010B0_chwarppad[WARPPAD_DATA(arg0)->unk10])[arg0->unk74_7 - 0x32].unk8) == 0) && (_subaddiedialog_entrypoint_4(arg0->position, 0x64, 4) != 0))
            {
                //Open the Options Menu
                func_80800418_chwarppad(arg0, 3U);
            }
            //Handles when you press the B button while standing near the warppad
            else if ((controller_getHeldFrames(0, 1) == 1) && (func_800F8004(controlledCharacter) == 0) && (func_800F4BB8(controlledCharacter, -1, 4) != 0))
            {
                if (numUnlockedWarppads > 0)
                {
                    if (character_includedInTransformMask(controlledCharacter, (&D_808010B0_chwarppad[WARPPAD_DATA(arg0)->unk10])[arg0->unk74_7 - 0x32].unk8) != 0) 
                    {
                        sp34 = func_808006C0_chwarppad(arg0);
                    }
                    else
                    {
                        sp34 = ASSET_CF0_DIALOG_WARP_PAD_INSTRUCTIONS;
                    }
                }
                else
                {
                    sp34 = ASSET_CEF_DIALOG_WARP_PAD_FIND_ANOTHER;
                }
                func_80800F34_chwarppad(arg0, 5, 1);
                _subaddiedialog_entrypoint_11(arg0->unk0, sp34, 0xF, NULL, 0);
            }
        }
        break;
    case 2:
        if ((flag_getValue(FLAG_3EE_DIALOG_FIRST_WARP_AVAILABLE) == 0) && !(arg0->unk74_30))
        {
            if (_subaddiedialog_entrypoint_11(arg0->unk0, func_808000B4_chwarppad(arg0) == 0 ? ASSET_CED_DIALOG_WARP_PAD_MEET : ASSET_CEE_DIALOG_WARP_PAD_FIRST_WARP_AVAILABLE, 0xA, arg0->position, 0) != 0)
            {
                arg0->unk74_30 = 1;
                func_808003B8_chwarppad(arg0);
                if (character_includedInTransformMask(character_getActiveIndex(), ALLOW_TREXLARGE | ALLOW_GOLDENGOLIATH) == 0)
                {
                    func_80800F34_chwarppad(arg0, 4, 1);
                }
            }
        }
        if (_subaddiefade_entrypoint_0(arg0) == 0xFF)
        {
            func_80800418_chwarppad(arg0, 1U);
        }
        break;
    case 3:
        _gcnewoption_entrypoint_0(actor_getAdditionalMem(arg0, 0U));
        break;
    }
    if (arg0->unk64_19)
    {
        arg0->unk64_19 = 0;
    }
}

s32 func_80800A1C_chwarppad(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
        case EVENT_91_ACTOR_STOOD_ON:
            arg0->unk64_19 = 1;
        case EVENT_95_ACTOR_SPAWNED:
            break;
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80800AB8_chwarppad(arg0, *(s16*)&arg2, *((s16*)&arg2 + 1));
            break;
        case EVENT_20_OPTION_MENU_CALLBACK:
            func_80800B34_chwarppad(arg0, (NewOptionMenu*)event_getPointer(), *(s16*)&arg2, *((s16*)&arg2 + 1));
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80800AB8_chwarppad(Actor* arg0, s32 arg1, s32 arg2)
{
    func_80801018_chwarppad(arg0);
}

u8 func_80800ADC_chwarppad(Actor *arg0)
{
    s32 temp_v0;
    u8 var_a0;
    u32 var_v1 = 0;
    //Get Transformation
    temp_v0 = activePlayer_getTransformation();
    var_a0 = D_80801080_chwarppad[0];
    for (var_v1 = 0; D_80801080_chwarppad[var_v1] != 0; var_v1 += 2)
    {
        if (temp_v0 == D_80801080_chwarppad[var_v1])
        {
            return D_80801080_chwarppad[var_v1 + 1];
        }
    }
    return 0;
}

void func_80800B34_chwarppad(Actor* arg0, NewOptionMenu* arg1, s32 arg2, s32 arg3)
{
    u32 sp24;
    u32 temp_v0;
    switch (arg3)
    {
    case 3:
        sp24 = func_808002F4_chwarppad(arg0, arg2);
        if (_gcnewoption_entrypoint_19(arg1, arg2) != 0)
        {
            temp_v0 = func_80800ADC_chwarppad(arg0);
            if (temp_v0 != 0)
            {
                _gcnewoption_entrypoint_34(arg1, temp_v0);
            }
        }
        else
        {
            WARPPAD_DATA(arg0)->unk18 = sp24;
            func_80800418_chwarppad(arg0, 4);
        }

        break;
    case 0:
        func_808001F4_chwarppad(arg0, arg1);
        break;
    case 2:
        func_800C78CC(0);
        func_80800418_chwarppad(arg0, 1);
        func_80801018_chwarppad(arg0);
        break;
    }
}

void func_80800C00_chwarppad(Actor* arg0)
{
    s32 var_a2;
    u32 levelIndex;
    s32 sp3C;
    f32 sp30[3];

    levelIndex = D_8012762C;
    //Get Character in control
    sp3C = character_getActiveIndex();
    var_a2 = 0;
    while (D_808010B0_chwarppad[var_a2].unk0 != -2)
    {
        if (D_808010B0_chwarppad[var_a2].unk0 == -1)
        {
            if (levelIndex == D_808010B0_chwarppad[var_a2].unk4)
            {
                break;
            }
            WARPPAD_DATA(arg0)->unk14 += 1;
        }
        var_a2++;
    }
    WARPPAD_DATA(arg0)->unk8 = _subaddiesect_entrypoint_1(arg0);
    WARPPAD_DATA(arg0)->unk10 = var_a2++;
    while (D_808010B0_chwarppad[var_a2].unk0 != -2) 
    {
        if (D_808010B0_chwarppad[var_a2].unk0 == -1)
        {
            break;
        }
        var_a2++;
    }

    WARPPAD_DATA(arg0)->unk4 = ((var_a2 - WARPPAD_DATA(arg0)->unk10) - 1);
    func_80800418_chwarppad(arg0, 1U);
    _subaddiefade_entrypoint_8(arg0, func_80800380_chwarppad(arg0) != 0 ? 0xFF : 0x87);
    if (WARPPAD_DATA(arg0)->unk8 != -1U)
    {
        _subaddiesect_entrypoint_2(arg0, WARPPAD_DATA(arg0)->unk8, 1);
    }
    func_8010A828(arg0, 2);
    if ((flag_getValue(FLAG3_9FE_WARPING_VIA_WARP_PAD) != 0) && (map_getCurrentExit() == (&D_808010B0_chwarppad[WARPPAD_DATA(arg0)->unk10])[arg0->unk74_7 - 0x32].unk4))
    {
        ml_vec3f_copy(sp30, arg0->position);
        sp30[1] += 15.0f * arg0->scale;
        func_800F608C(sp3C, 1);
        func_800F8294(sp3C, sp30);
        func_800F497C(sp3C);
        func_800C78CC(0U);
        flag_setValueFalse(FLAG3_9FE_WARPING_VIA_WARP_PAD);
    }
}

s32 func_80800E10_chwarppad(s32 arg0)
{
#if ANTI_TAMPER
    u32 sp2C;
    u32 temp_a2;
    u32 temp_t6;

    temp_a2 = (arg0 & 0xFFFF) + 0xB0000000;
    temp_t6 = ((arg0 & 0xFFFF0000) >> 0x10);
    if (temp_a2 & 2) 
    {
        temp_a2 = (temp_a2 >> 2) << 2;
        rom_read_word(temp_a2, &sp2C);
        arg0 = (sp2C & 0xFFFF0000) >> 0x10;
    }
    else 
    {
        rom_read_word(temp_a2, &sp2C);
        arg0 = sp2C & 0xFFFF;
    }

    if (temp_t6 != 0) 
    {
        temp_t6 += 0xB0000000;
        if (temp_t6 & 2) 
        {
            temp_t6 = (temp_t6 >> 2) << 2;
            rom_read_word(temp_t6, &sp2C);
            arg0 += (sp2C & 0xFFFF0000) >> 0x10;
        }
        else 
        {
            rom_read_word(temp_t6, &sp2C);
            arg0 += sp2C & 0xFFFF;
        }
    }
    return arg0 + 0xA0;
#else
    return arg0;
#endif
}

void func_80800EF8_chwarppad(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 0) != 0)
    {
        _gcnewoption_entrypoint_6(arg0, 0);
    }
    func_80801018_chwarppad(arg0);
}

void func_80800F34_chwarppad(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 sp2C[3];
    f32* var_a1;

    if (!(arg0->unk64_20))
    {
        ml_vec3f_assign_value(sp2C, 0.0f, func_8010CD28(arg0), 0.0f);
        _capod_entrypoint_2(arg0->unk0, 0x1AU, 0);
        _capod_entrypoint_8(1);
        _capod_entrypoint_9(0, D_8080134C_chwarppad);
        _capod_entrypoint_10(0, arg0->position);

        if (arg1 == 4)
        {
            var_a1 = sp2C;
        }
        else
        {
            var_a1 = arg0->rotation;
        }
        _capod_entrypoint_11(0, var_a1);
        _gcdialogcamera_entrypoint_8();
        arg0->unk64_20 = 1;
        _subaddieDll_entrypoint_4(arg0, 1);
    }
    _capod_entrypoint_7(arg1, arg2);
}

void func_80801018_chwarppad(Actor* arg0)
{
    if (arg0->unk64_20)
    {
        _capod_entrypoint_3(0);
        arg0->unk64_20 = 0;
        _subaddieDll_entrypoint_4(arg0, 0U);
    }
}
