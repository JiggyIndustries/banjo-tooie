#include "su/jiggy.h"

JiggyData D_808008E0_sujiggy[11] = {
    {1, 0, 0, 0, ROM_HIDDEN(0x9400CC0, MAP_C5_MT_TREASURE_CHAMBER), 1, 0x64, 0, 0, ROM_HIDDEN(0x5400B74, MAP_14F_IOH_WOODED_HOLLOW), 0x7A, 0xF, 0, 0, 0x391, 0},
    {4, 0, 0, 0, ROM_HIDDEN(0x954, MAP_D8_GGM_PROSPECTORS_HUT), 1, 0x64, 0, 0, ROM_HIDDEN(0x5400290, MAP_152_IOH_PLATEAU), 0x7B, 0xD, 0, 0, 0x393, 0},
    {8, 0, 0, 0, ROM_HIDDEN(0xB20, MAP_E1_WW_CRAZY_CASTLE_STOCKADE), 1, 0x64, 0, 0, ROM_HIDDEN(0x6E40A68, MAP_154_IOH_PINE_GROVE), 0x7C, 0xB, 0, 0, 0x489, 0},
    {0xE, 0, 0, 0, ROM_HIDDEN(0x96C, 0xF4), 1, 0x64, 0, 0, ROM_HIDDEN(0x5400C68, MAP_155_IOH_CLIFF_TOP), 0x7D, 9, 0, 0, 0x392, 0},
    {0x14, 0, 0, 0, ROM_HIDDEN(0xDAE0CC8, MAP_114_TDL_TRAIN_STATION), 1, 0x64, 0, 0, ROM_HIDDEN(0x5400CC8, MAP_15A_IOH_WASTELAND), 0x7E, 7, 0, 0, 0x396, 0},
    {0x1C, 0, 0, 0, ROM_HIDDEN(0xDAE, MAP_107_GI_FLOOR_2_ELECTROMAGNETIC_CHAMBER), 1, 0x64, 0, 0, ROM_HIDDEN(0x5400004, MAP_15C_IOH_QUAGMIRE), 0x7F, 5, 0, 0, 0x4DB, 0},
    {0x24, 0, 0, 0, ROM_HIDDEN(0xAF60CC0, MAP_129_HP_FIRE_TRAIN_STATION), 1, 0x64, 0, 0, ROM_HIDDEN(0x5400C68, MAP_155_IOH_CLIFF_TOP), 0x80, 4, 0, 1, 0x394, 0},
    {0x2D, 0, 0, 0, ROM_HIDDEN(0x9E60004, MAP_13A_CCL_CENTRAL_CAVERN), 1, 0x64, 0, 0, ROM_HIDDEN(0x5400CC8, MAP_15A_IOH_WASTELAND), 0x81, 3, 0, 1, 0x412, 0},
    {0x37, 0, 0, 0, ROM_HIDDEN(0x5400B98, MAP_15D_CK_CAULDRON_KEEP), 1, 0x64, 0, 0, ROM_HIDDEN(0x5400004, MAP_15C_IOH_QUAGMIRE), 0x82, 2, 0, 1, 0x48D, 0},
    {0x46, 0, 0, 0, ROM_HIDDEN(0x5400480, MAP_160_CK_GUN_CHAMBER), 1, 0x64, 0, 0, ROM_HIDDEN(0x5400B98, MAP_15D_CK_CAULDRON_KEEP), 0x83, 0, 0, 0, 0x48D, 0},
    {0, 0, 0, 0, ROM_HIDDEN(0x5400B80, MAP_151_IOH_JIGGYWIGGY_TEMPLE), 1, 0x64, 0, 0, ROM_HIDDEN(0, 0x12E0), 0, 0, 0xF, 0, 0, 0}, // no second map: offset 0 gives 0x12E0
};

s32 func_80800000_sujiggy(s32 arg0)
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

s32 sujiggy_entrypoint_0(void)
{
    return flag_getMultipleValue(FLAG_35C_JIGGYWIGGY_CHALLENGE_COMPLETION_1, 4);
}

s32 sujiggy_entrypoint_1(void) 
{
    return 0xB;
}

s32 sujiggy_entrypoint_2(s32 arg0)
{
    return D_808008E0_sujiggy[arg0].WorldCost;
}

f32 sujiggy_entrypoint_3(s32 arg0)
{
    return (f32)(_glreflight_entrypoint_0() & D_808008E0_sujiggy[arg0].unk9 & 0x7F);
}

s32 sujiggy_entrypoint_4(s32 arg0)
{
    return func_80800000_sujiggy(D_808008E0_sujiggy[arg0].unk4);
}

s32 sujiggy_entrypoint_5(s32 arg0)
{
    return D_808008E0_sujiggy[arg0].unk8;
}

u8 sujiggy_entrypoint_6(s32 arg0)
{
    return D_808008E0_sujiggy[arg0].unk11;
}

u8 sujiggy_entrypoint_7(s32 arg0)
{
    return D_808008E0_sujiggy[arg0].unk12;
}

void sujiggy_entrypoint_8(void)
{
    s32 sp24;
    s32 s20;
    s32 sp1C;

    sp24 = sujiggy_entrypoint_0();
    if (flag_getValue(FLAG_3E9_PHYSICAL_IoH_PineGroveDoorOpen) == 0)
    {
        flag_setMultipleValue(GFLAG_C0D_UNK, 0, 8);
        flag_setMultipleValue(FLAG5_D57_UNK, 0, 4);
    }
    flag_setValueFalse(FLAG5_D4D_UNK);
    flag_setValueTrue(FLAG5_D4E_UNK);
    if (sp24 >= 0xA)
    {
        flag_setValue(FLAG5_D49_TEMPCOPY_ATTEMPTED_JIGGYWIGGY_PUZZLE, flag_getValue(FLAG_589_ATTEMPTED_JIGGYWIGGY_SPECIAL_PUZZLE));
    }
    else
    {
        flag_setValue(FLAG5_D49_TEMPCOPY_ATTEMPTED_JIGGYWIGGY_PUZZLE, flag_getValue(FLAG_3E9_PHYSICAL_IoH_PineGroveDoorOpen));
    }
    flag_setValue(FLAG5_D74_UNK, flag_getValue(FLAG_57B_UNK));
    flag_setMultipleValue(FLAG5_D50_UNK, sp24, 4);
    flag_setValueFalse(FLAG5_D73_UNK);
    func_800FE844(2);
    func_800FE734(1);
    func_800FC6B0(0x2E);
    func_800A9B84();
    func_800A9B8C(0x151, 3);
    sp1C = sujiggy_entrypoint_4(sp24);
    demo_playDemo(DEMO_1_JIGGYWIGGY, sp1C, sujiggy_entrypoint_5(sp24));
}

void sujiggy_entrypoint_9(void)
{
    flag_setValueTrue(FLAG5_D4D_UNK);
}

void sujiggy_entrypoint_10(void)
{
    func_800FE844(2U);
    func_800FE734(1U);
    flag_setValueTrue(FLAG5_D4F_UNK);
    if (flag_getValue(FLAG5_D4D_UNK) != 0)
    {
        flag_setMultipleValue(FLAG5_D57_UNK, 0, 4);
    }
    else
    {
        flag_setMultipleValue(FLAG5_D57_UNK, sujiggy_entrypoint_19() + 1, 4);
    }
    func_800A9C50();
}

void sujiggy_entrypoint_11(s32 arg0)
{
    func_800FC6B0(0x2EU);
    func_800FE844(2U);
    func_800FE734(1U);
    flag_setMultipleValue(FLAG5_D57_UNK, sujiggy_entrypoint_19() + 1, 4);
    demo_playDemo(DEMO_1_JIGGYWIGGY, sujiggy_entrypoint_4(arg0), sujiggy_entrypoint_5(arg0));
}

s32 sujiggy_entrypoint_12(void)
{
    return flag_getMultipleValue(FLAG5_D50_UNK, 4);
}

s32 sujiggy_entrypoint_13(void)
{
    return flag_getValue(FLAG5_D4F_UNK);
}

s32 sujiggy_entrypoint_14(void)
{
    s32 sp1C;

    if (sujiggy_entrypoint_21() != 0)
    {
        if (flag_getValue(FLAG5_D4D_UNK) != 0)
        {
            sp1C = 2;
        }
        else
        {
            sp1C = 3;
        }
    }
    else if (flag_getValue(FLAG5_D4D_UNK) != 0)
    {
        sp1C = 1;
    }
    else
    {
        sp1C = 0;
    }
    flag_setMultipleValue(FLAG_35C_JIGGYWIGGY_CHALLENGE_COMPLETION_1, flag_getMultipleValue(FLAG5_D50_UNK, 4), 4);
    if (sujiggy_entrypoint_21() != 0)
    {
        flag_setValue(FLAG_589_ATTEMPTED_JIGGYWIGGY_SPECIAL_PUZZLE, flag_getValue(FLAG5_D49_TEMPCOPY_ATTEMPTED_JIGGYWIGGY_PUZZLE));
    }
    else
    {
        flag_setValue(FLAG_3E9_PHYSICAL_IoH_PineGroveDoorOpen, flag_getValue(FLAG5_D49_TEMPCOPY_ATTEMPTED_JIGGYWIGGY_PUZZLE));
    }
    flag_setValue(FLAG_57B_UNK, flag_getValue(FLAG5_D74_UNK));
    if (sp1C == 1)
    {
        func_800DA944(FLAG_35C_JIGGYWIGGY_CHALLENGE_COMPLETION_1, 4);
    }
    flag_setValueFalse(FLAG5_D4F_UNK);
    flag_setValueFalse(FLAG5_D4E_UNK);
    if (flag_getValue(FLAG5_D73_UNK) != 0)
    {
        func_800D2054(1, 0x96, sujiggy_entrypoint_24());
        flag_setValueFalse(FLAG5_D73_UNK);
    }
    return sp1C;
}

void sujiggy_entrypoint_15(s32 arg0, s32 arg1)
{
    if (flag_getValue(FLAG_58A_UNK) != 0)
    {
        _glcutDll_entrypoint_6(func_80800000_sujiggy(D_808008E0_sujiggy[arg0].unkC), arg0 + 0x7A);
        return;
    }
    if (arg1 != 0)
    {
        _glcutDll_entrypoint_6(0x14FU, 0x67U);
        return;
    }
    flag_setValueTrue(FLAG_58A_UNK);
    _glcutDll_entrypoint_24(func_80800000_sujiggy(D_808008E0_sujiggy[arg0].unkC), 0x151, arg0 + 0x7A);
}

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
    sp1C = sujiggy_entrypoint_2(sp24);
    temp_v1 = sp1C - func_800D035C(TYPE_1_JIGGY);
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
    sp1C = func_800D035C(TYPE_1_JIGGY);
    if (sp1C >= sujiggy_entrypoint_2(sp24))
    {
        var_v1 = 1;
    }
    else
    {
        var_v1 = 0;
    }
    return var_v1;
}

s32 sujiggy_entrypoint_18(void)
{
    return (sujiggy_entrypoint_19() < 3) ^ 1;
}

s32 sujiggy_entrypoint_19(void)
{
    return flag_getMultipleValue(FLAG5_D57_UNK, 4);
}

int sujiggy_entrypoint_20(s32 arg0)
{
    return (_glcutDll_entrypoint_19(arg0 + 0x7A) == 0) && (arg0 < sujiggy_entrypoint_0()) && flag_getValue(arg0 + FLAG_392_PROGRESS_OPENED_WORLD_MT) == 0;
}

s32 sujiggy_entrypoint_21(void)
{
    s32 var_v0;
    if (flag_getValue(FLAG5_D4E_UNK) != 0)
    {
        var_v0 = flag_getMultipleValue(FLAG5_D50_UNK, 4);
    }
    else
    {
        var_v0 = sujiggy_entrypoint_0();
    }
    return var_v0 >= 10;
}

u8 sujiggy_entrypoint_22(s32 arg0)
{
    return D_808008E0_sujiggy[arg0].unk13;
}

u16 sujiggy_entrypoint_23(s32 arg0)
{
    return D_808008E0_sujiggy[arg0].unk14;
}

s32 sujiggy_entrypoint_24(void)
{
    return flag_getMultipleValue(GFLAG_C0D_UNK, 8);
}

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
        flag_setMultipleValue(GFLAG_C0D_UNK, arg0, 8);
        return 2;
    }
    if (temp_v0 == arg0)
    {
        return 1;
    }
    return 0;
}
