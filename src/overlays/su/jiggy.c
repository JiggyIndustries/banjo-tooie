#include "su/jiggy.h"

// D_808008E0_sujiggy
JiggyData sJiggywiggyChallenges[11] = {
    {1, 0, 0, 0, ROM_HIDDEN(0x9400CC0, MAP_C5_MT_TREASURE_CHAMBER), 1, 0x64, 0, 0, ROM_HIDDEN(0x5400B74, MAP_14F_IOH_WOODED_HOLLOW), 0x7A, 0xF, 0, 0, PROP_391_MT_ENTRY_DOOR, 0},
    {4, 0, 0, 0, ROM_HIDDEN(0x954, MAP_D8_GGM_PROSPECTORS_HUT), 1, 0x64, 0, 0, ROM_HIDDEN(0x5400290, MAP_152_IOH_PLATEAU), 0x7B, 0xD, 0, 0, PROP_393_GGM_ENTRY_GRILLE, 0},
    {8, 0, 0, 0, ROM_HIDDEN(0xB20, MAP_E1_WW_CRAZY_CASTLE_STOCKADE), 1, 0x64, 0, 0, ROM_HIDDEN(0x6E40A68, MAP_154_IOH_PINE_GROVE), 0x7C, 0xB, 0, 0, PROP_489_WW_ENTRY_GATES, 0},
    {0xE, 0, 0, 0, ROM_HIDDEN(0x96C, 0xF4), 1, 0x64, 0, 0, ROM_HIDDEN(0x5400C68, MAP_155_IOH_CLIFF_TOP), 0x7D, 9, 0, 0, PROP_392_JRL_ENTRY_GATE, 0},
    {0x14, 0, 0, 0, ROM_HIDDEN(0xDAE0CC8, MAP_114_TDL_TRAIN_STATION), 1, 0x64, 0, 0, ROM_HIDDEN(0x5400CC8, MAP_15A_IOH_WASTELAND), 0x7E, 7, 0, 0, PROP_396_TERRY_TEETH, 0},
    {0x1C, 0, 0, 0, ROM_HIDDEN(0xDAE, MAP_107_GI_FLOOR_2_ELECTROMAGNET_CHAMBER), 1, 0x64, 0, 0, ROM_HIDDEN(0x5400004, MAP_15C_IOH_QUAGMIRE), 0x7F, 5, 0, 0, PROP_4DB_NO_ENTRY_SIGN, 0},
    {0x24, 0, 0, 0, ROM_HIDDEN(0xAF60CC0, MAP_129_HFP_LAVA_TRAIN_STATION), 1, 0x64, 0, 0, ROM_HIDDEN(0x5400C68, MAP_155_IOH_CLIFF_TOP), 0x80, 4, 0, 1, PROP_394_HFP_ENTRY_DOOR, 0},
    {0x2D, 0, 0, 0, ROM_HIDDEN(0x9E60004, MAP_13A_CCL_CENTRAL_CAVERN), 1, 0x64, 0, 0, ROM_HIDDEN(0x5400CC8, MAP_15A_IOH_WASTELAND), 0x81, 3, 0, 1, PROP_412_BUBBLE_ELEVATOR, 0},
    {0x37, 0, 0, 0, ROM_HIDDEN(0x5400B98, MAP_15D_CK_CAULDRON_KEEP), 1, 0x64, 0, 0, ROM_HIDDEN(0x5400004, MAP_15C_IOH_QUAGMIRE), 0x82, 2, 0, 1, PROP_48D_CK_ENERGY_BARS, 0},
    {0x46, 0, 0, 0, ROM_HIDDEN(0x5400480, MAP_160_CK_GUN_CHAMBER), 1, 0x64, 0, 0, ROM_HIDDEN(0x5400B98, MAP_15D_CK_CAULDRON_KEEP), 0x83, 0, 0, 0, PROP_48D_CK_ENERGY_BARS, 0},
    {0, 0, 0, 0, ROM_HIDDEN(0x5400B80, MAP_151_IOH_JIGGYWIGGY_TEMPLE), 1, 0x64, 0, 0, ROM_HIDDEN(0, 0x12E0), 0, 0, 0xF, 0, 0, 0}, // no second map: offset 0 gives 0x12E0
};

// Reads a ROM_HIDDEN value: the sum of the ROM halfwords at its two offsets, plus 0xA0.
// func_80800000_sujiggy
s32 __sujiggy_unhide(s32 arg0)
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

// How many challenges are complete; also the next challenge's index.
s32 sujiggy_entrypoint_0(void)
{
    return flag_getMultipleValue(FLAG_35C_JIGGYWIGGY_CHALLENGE_COMPLETION, 4);
}

// The number of challenges.
s32 sujiggy_entrypoint_1(void) 
{
    return 0xB;
}

// Challenge arg0's cost in Jiggies.
s32 world_getJiggyRequirement(s32 arg0)
{
    return sJiggywiggyChallenges[arg0].WorldCost;
}

// Challenge arg0's time limit in seconds.
f32 sujiggy_entrypoint_3(s32 arg0)
{
    return (f32)(_glreflight_entrypoint_0() & sJiggywiggyChallenges[arg0].timeLimit & 0x7F);
}

// The map challenge arg0's picture shows.
s32 sujiggy_entrypoint_4(s32 arg0)
{
    return __sujiggy_unhide(sJiggywiggyChallenges[arg0].pictureMap);
}

// The exit challenge arg0's demo starts from.
s32 sujiggy_entrypoint_5(s32 arg0)
{
    return sJiggywiggyChallenges[arg0].pictureExit;
}

// How many of challenge arg0's 20 pieces start in place.
u8 sujiggy_entrypoint_6(s32 arg0)
{
    return sJiggywiggyChallenges[arg0].placedPieces;
}

// How many of challenge arg0's pieces start turned.
u8 sujiggy_entrypoint_7(s32 arg0)
{
    return sJiggywiggyChallenges[arg0].turnedPieces;
}

// Starts the next challenge: copies its dialogue's file flags into flag block 5 and plays the demo.
void sujiggy_entrypoint_8(void)
{
    s32 sp24;
    s32 s20;
    s32 sp1C;

    sp24 = sujiggy_entrypoint_0();
    if (flag_getValue(FLAG_3E9_JIGGYWIGGY_CHALLENGE_ATTEMPTED) == 0)
    {
        flag_setMultipleValue(GFLAG_C0D_JIGGYWIGGY_BEST_TIME, 0, 8);
        flag_setMultipleValue(FLAG5_D57_JIGGYWIGGY_ATTEMPTS, 0, 4);
    }
    flag_setValueFalse(FLAG5_D4D_JIGGYWIGGY_WON);
    flag_setValueTrue(FLAG5_D4E_JIGGYWIGGY_CHALLENGE_ON);
    if (sp24 >= 0xA)
    {
        flag_setValue(FLAG5_D49_TEMPCOPY_ATTEMPTED_JIGGYWIGGY_PUZZLE, flag_getValue(FLAG_589_JIGGYWIGGY_SPECIAL_CHALLENGE_ATTEMPTED));
    }
    else
    {
        flag_setValue(FLAG5_D49_TEMPCOPY_ATTEMPTED_JIGGYWIGGY_PUZZLE, flag_getValue(FLAG_3E9_JIGGYWIGGY_CHALLENGE_ATTEMPTED));
    }
    flag_setValue(FLAG5_D74_TEMPCOPY_DIALOG_JIGGYWIGGY_TIMER_REMOVED, flag_getValue(FLAG_57B_DIALOG_JIGGYWIGGY_TIMER_REMOVED));
    flag_setMultipleValue(FLAG5_D50_JIGGYWIGGY_CHALLENGE, sp24, 4);
    flag_setValueFalse(FLAG5_D73_JIGGYWIGGY_SPECIAL_TIME_RECORD_PENDING);
    func_800FE844(2);
    func_800FE734(1);
    comusic_playTrack(0x2E);
    func_800A9B84();
    demo_setReturnMap(MAP_151_IOH_JIGGYWIGGY_TEMPLE, 3);
    sp1C = sujiggy_entrypoint_4(sp24);
    demo_playDemo(DEMO_1_JIGGYWIGGY, sp1C, sujiggy_entrypoint_5(sp24));
}

// Marks the challenge won.
void sujiggy_entrypoint_9(void)
{
    flag_setValueTrue(FLAG5_D4D_JIGGYWIGGY_WON);
}

// Leaves the challenge: counts the attempt (a win starts the count over) and goes back to the temple.
void sujiggy_entrypoint_10(void)
{
    func_800FE844(2U);
    func_800FE734(1U);
    flag_setValueTrue(FLAG5_D4F_JIGGYWIGGY_RETURNING);
    if (flag_getValue(FLAG5_D4D_JIGGYWIGGY_WON) != 0)
    {
        flag_setMultipleValue(FLAG5_D57_JIGGYWIGGY_ATTEMPTS, 0, 4);
    }
    else
    {
        flag_setMultipleValue(FLAG5_D57_JIGGYWIGGY_ATTEMPTS, sujiggy_entrypoint_19() + 1, 4);
    }
    demo_leave();
}

// Retries challenge arg0: counts the attempt and plays the picture's demo again.
void sujiggy_entrypoint_11(s32 arg0)
{
    comusic_playTrack(0x2EU);
    func_800FE844(2U);
    func_800FE734(1U);
    flag_setMultipleValue(FLAG5_D57_JIGGYWIGGY_ATTEMPTS, sujiggy_entrypoint_19() + 1, 4);
    demo_playDemo(DEMO_1_JIGGYWIGGY, sujiggy_entrypoint_4(arg0), sujiggy_entrypoint_5(arg0));
}

// The challenge being played.
s32 sujiggy_entrypoint_12(void)
{
    return flag_getMultipleValue(FLAG5_D50_JIGGYWIGGY_CHALLENGE, 4);
}

// Whether a challenge has been left and the temple has not taken its result yet.
s32 sujiggy_entrypoint_13(void)
{
    return flag_getValue(FLAG5_D4F_JIGGYWIGGY_RETURNING);
}

// In the temple after a challenge: copies its flags back from block 5 into the file, counts a win and
// ends the challenge. Returns 0 lost, 1 won, 2 the special one won, 3 the special one lost.
s32 sujiggy_entrypoint_14(void)
{
    s32 sp1C;

    if (sujiggy_entrypoint_21() != 0)
    {
        if (flag_getValue(FLAG5_D4D_JIGGYWIGGY_WON) != 0)
        {
            sp1C = 2;
        }
        else
        {
            sp1C = 3;
        }
    }
    else if (flag_getValue(FLAG5_D4D_JIGGYWIGGY_WON) != 0)
    {
        sp1C = 1;
    }
    else
    {
        sp1C = 0;
    }
    flag_setMultipleValue(FLAG_35C_JIGGYWIGGY_CHALLENGE_COMPLETION, flag_getMultipleValue(FLAG5_D50_JIGGYWIGGY_CHALLENGE, 4), 4);
    if (sujiggy_entrypoint_21() != 0)
    {
        flag_setValue(FLAG_589_JIGGYWIGGY_SPECIAL_CHALLENGE_ATTEMPTED, flag_getValue(FLAG5_D49_TEMPCOPY_ATTEMPTED_JIGGYWIGGY_PUZZLE));
    }
    else
    {
        flag_setValue(FLAG_3E9_JIGGYWIGGY_CHALLENGE_ATTEMPTED, flag_getValue(FLAG5_D49_TEMPCOPY_ATTEMPTED_JIGGYWIGGY_PUZZLE));
    }
    flag_setValue(FLAG_57B_DIALOG_JIGGYWIGGY_TIMER_REMOVED, flag_getValue(FLAG5_D74_TEMPCOPY_DIALOG_JIGGYWIGGY_TIMER_REMOVED));
    if (sp1C == 1)
    {
        flag_incrementMultipleValue(FLAG_35C_JIGGYWIGGY_CHALLENGE_COMPLETION, 4);
    }
    flag_setValueFalse(FLAG5_D4F_JIGGYWIGGY_RETURNING);
    flag_setValueFalse(FLAG5_D4E_JIGGYWIGGY_CHALLENGE_ON);
    if (flag_getValue(FLAG5_D73_JIGGYWIGGY_SPECIAL_TIME_RECORD_PENDING) != 0)
    {
        minigameRecords_submit(1, RECORD_96_JIGGYWIGGY_SPECIAL_TIME, sujiggy_entrypoint_24());
        flag_setValueFalse(FLAG5_D73_JIGGYWIGGY_SPECIAL_TIME_RECORD_PENDING);
    }
    return sp1C;
}

// Plays the opening cutscene (0x7A + arg0) of the world challenge arg0 opens. Before flag 0x58A, the call from
// ch/masterjiggy.c's beam (arg1 set) plays cutscene 0x67 in Wooded Hollow instead, and ch/jiggy/temple.c's beam
// there calls again with arg1 clear: that sets the flag and plays the opening, returning to the temple.
void sujiggy_entrypoint_15(s32 arg0, s32 arg1)
{
    if (flag_getValue(FLAG_58A_JIGGYWIGGY_FIRST_WORLD_OPENING_CUTSCENE) != 0)
    {
        _glcutDll_entrypoint_6(__sujiggy_unhide(sJiggywiggyChallenges[arg0].openingCutsceneMap), arg0 + 0x7A);
        return;
    }
    if (arg1 != 0)
    {
        _glcutDll_entrypoint_6(0x14FU, 0x67U);
        return;
    }
    flag_setValueTrue(FLAG_58A_JIGGYWIGGY_FIRST_WORLD_OPENING_CUTSCENE);
    _glcutDll_entrypoint_24(__sujiggy_unhide(sJiggywiggyChallenges[arg0].openingCutsceneMap), 0x151, arg0 + 0x7A);
}

// How many more Jiggies the next challenge needs, 0 when none is left.
s32 sujiggy_entrypoint_16(void)
{
    s32 sp24;
    s32 temp_v1;
    s32 sp1C;

    sp24 = sujiggy_entrypoint_0();
    if (sujiggy_entrypoint_1() == sp24)
    {
        return 0;
    }
    sp1C = world_getJiggyRequirement(sp24);
    temp_v1 = sp1C - collectable_getCollectedTotal(TYPE_1_JIGGY);
    if (temp_v1 > 0)
    {
        sp1C = temp_v1;
    }
    else
    {
        sp1C = 0;
    }
    return sp1C;
}

// Whether there are enough Jiggies for the next challenge, -1 when none is left.
s32 sujiggy_entrypoint_17(void)
{
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 var_v1;

    sp24 = sujiggy_entrypoint_0();
    if (sujiggy_entrypoint_1() == sp24)
    {
        return -1;
    }
    sp1C = collectable_getCollectedTotal(TYPE_1_JIGGY);
    if (sp1C >= world_getJiggyRequirement(sp24))
    {
        var_v1 = 1;
    }
    else
    {
        var_v1 = 0;
    }
    return var_v1;
}

// Whether the challenge has been tried three times or more.
s32 sujiggy_entrypoint_18(void)
{
    return (sujiggy_entrypoint_19() < 3) ^ 1;
}

// How many times the challenge has been tried.
s32 sujiggy_entrypoint_19(void)
{
    return flag_getMultipleValue(FLAG5_D57_JIGGYWIGGY_ATTEMPTS, 4);
}

// Whether world arg0's opening is due: its challenge is done, its cutscene unseen and the world not open.
int sujiggy_entrypoint_20(s32 arg0)
{
    return (_glcutDll_entrypoint_19(arg0 + 0x7A) == 0) && (arg0 < sujiggy_entrypoint_0()) && flag_getValue(arg0 + FLAG_392_MT_OPEN) == 0;
}

// Whether the challenge being played, or the next one, is the special one (10).
s32 sujiggy_entrypoint_21(void)
{
    s32 var_v0;
    if (flag_getValue(FLAG5_D4E_JIGGYWIGGY_CHALLENGE_ON) != 0)
    {
        var_v0 = flag_getMultipleValue(FLAG5_D50_JIGGYWIGGY_CHALLENGE, 4);
    }
    else
    {
        var_v0 = sujiggy_entrypoint_0();
    }
    return var_v0 >= 10;
}

u8 sujiggy_entrypoint_22(s32 arg0)
{
    return sJiggywiggyChallenges[arg0].unk13;
}

u16 sujiggy_entrypoint_23(s32 arg0)
{
    return sJiggywiggyChallenges[arg0].unk14;
}

// The special challenge's best time, 0 when it has none.
s32 sujiggy_entrypoint_24(void)
{
    return flag_getMultipleValue(GFLAG_C0D_JIGGYWIGGY_BEST_TIME, 8);
}

// Records time arg0: 2 and stored if it is a new best, 1 if it equals the best, else 0.
s32 sujiggy_entrypoint_25(s32 arg0)
{
    s32 temp_v0;

    temp_v0 = sujiggy_entrypoint_24();
    if (arg0 == 0)
    {
        return 0;
    }
    if ((temp_v0 == 0) || (arg0 < temp_v0))
    {
        flag_setMultipleValue(GFLAG_C0D_JIGGYWIGGY_BEST_TIME, arg0, 8);
        return 2;
    }
    if (temp_v0 == arg0)
    {
        return 1;
    }
    return 0;
}
