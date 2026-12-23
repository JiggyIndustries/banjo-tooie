#include "co/themedll.h"

void func_80800524_cothemedll(ThemeState* arg0, s32 arg1);
void cothemedll_entrypoint_5(ThemeState *state, u32 unk_1, s32 unk_2);
#ifdef AVOID_UB
#define func_800FC348_4arg(volume, step, request, unused) func_800FC348(volume, step, request)
#else
// func_800FC348, called here with a fourth value it ignores.
s32 func_800FC348_4arg();
#endif

Unk80800730 D_80800730_cothemedll[235] = {{161, 0x7B, 1, 0}, {162, 0x7B, 1, 0}, {163, 0x7B, 1, 0}, {164, 0x7B, 1, 0}, {165,
    0x7B, 1, 0}, {166, 0x7B, 1, 0}, {167, 0x7B, 1, 0}, {395, 0x7D, 0, 0}, {403, -1,
    0, 0}, {168, 0x7B, 1, 0}, {169, 0x7B, 1, 0}, {170, 0x7B, 1, 0}, {171, 0x7B, 1,
    0}, {172, 0x7B, 1, 0}, {396, -1, 0, 0}, {397, -1, 0, 0}, {404, -1, 0, 0}, {405,
    -1, 0, 0}, {398, -1, 0, 0}, {399, -1, 0, 0}, {406, -1, 0, 0}, {407, -1, 0, 0},
    {400, -1, 0, 0}, {408, -1, 0, 0}, {382, -1, 0, 0}, {409, -1, 0, 0}, {401, -1,
    0, 0}, {402, -1, 0, 0}, {412, 0x82, 0, 0}, {413, 0x82, 0, 0}, {359, -1, 0, 0},
    {360, -1, 0, 0}, {361, -1, 0, 0}, {362, -1, 0, 0}, {173, 0x34, 0, 0}, {174, 0x32,
    1, 2}, {175, 0x32, 1, 1}, {371, 0x33, 0, 0}, {321, 0x32, 1, 2}, {344, 0x67, 0,
    0}, {184, 0x39, 1, 3}, {185, 0x39, 1, 3}, {186, 0x39, 1, 6}, {187, 0x39, 1, 5},
    {198, 0x39, 1, 8}, {200, 0x39, 1, 8}, {201, 0x39, 1, 8}, {188, 0x39, 1, 6}, {196,
    0x39, 1, 3}, {197, 0x39, 1, 6}, {182, 0x37, 0, 0}, {183, 0x1A, 0, 0}, {375, 0x39,
    1, 6}, {376, 0x39, 1, 6}, {377, 0x39, 1, 6}, {378, 0x39, 1, 6}, {383, 0x39, 1,
    8}, {199, 0x3E, 1, 11}, {202, 0x3E, 1, 12}, {203, 0x3E, 1, 14}, {204, 0x3E, 1,
    12}, {205, 0x3E, 1, 12}, {206, 0x3E, 1, 13}, {207, 0x3E, 1, 13}, {208, 0x3E,
    1, 14}, {209, 0x3E, 1, 13}, {210, 0x3E, 1, 12}, {211, 0x3E, 1, 13}, {212, 0x3E,
    1, 17}, {215, 0x3E, 1, 12}, {216, 0x3E, 1, 17}, {218, 0x3E, 1, 12}, {219, 0x3E,
    1, 12}, {220, 0x85, 0, 69}, {355, 0x3E, 1, 12}, {217, 0x1A, 0, 0}, {233, 0x37,
    0, 0}, {289, 0x3E, 1, 14}, {367, 0x3E, 1, 11}, {368, 0x3E, 1, 11}, {214, 0x40,
    1, 19}, {292, 0x40, 1, 19}, {213, 0x37, 0, 0}, {221, 0x40, 1, 26}, {222, 0x40,
    1, 26}, {223, 0x40, 1, 26}, {224, 0x40, 1, 26}, {390, 0x40, 1, 26}, {225, 0x40,
    1, 20}, {315, 0x40, 1, 20}, {226, 0x40, 1, 28}, {227, 0x40, 1, 28}, {228, 0x40,
    1, 28}, {379, 0x40, 1, 28}, {229, 0x40, 1, 28}, {380, 0x40, 1, 28}, {230, 0x40,
    1, 22}, {316, 0x40, 1, 22}, {231, 0x40, 1, 24}, {234, 0x40, 1, 24}, {235, 0x40,
    1, 24}, {236, 0x40, 1, 24}, {249, 0x40, 1, 23}, {374, 0x1A, 0, 0}, {237, 0x45,
    1, 31}, {238, 0x45, 1, 31}, {239, 0x1A, 0, 0}, {241, -1, 0, 0}, {244, 0x45, 1,
    29}, {246, 0x45, 1, 29}, {247, 0x45, 1, 29}, {248, 0x45, 1, 29}, {250, 0x45,
    1, 29}, {252, 0x45, 1, 29}, {255, 0x45, 1, 31}, {288, 0x37, 0, 0}, {293, 0x45,
    1, 29}, {294, 0x45, 1, 29}, {385, 0x45, 1, 29}, {386, 0x45, 1, 29}, {423, 0x45,
    1, 29}, {422, 0x45, 1, 29}, {424, 0x45, 1, 29}, {425, 0x45, 1, 29}, {274, 0x52,
    1, 38}, {275, 0x4A, 0, 0}, {276, 0x52, 1, 38}, {277, 0x52, 1, 39}, {278, 0x52,
    1, 39}, {279, 0x52, 1, 39}, {280, 0x52, 1, 39}, {281, 0x52, 1, 39}, {282, 0x52,
    1, 38}, {283, 0x52, 1, 39}, {286, 0x37, 0, 0}, {290, 0x37, 0, 0}, {291, 0x52,
    1, 39}, {387, 0x52, 1, 39}, {369, 0x1A, 0, 0}, {256, 0x3F, 1, 41}, {257, 0x3F,
    1, 42}, {258, 0x3F, 1, 42}, {259, 0x3F, 1, 42}, {260, 0x3F, 1, 43}, {261, 0x3F,
    1, 43}, {262, 0x3F, 1, 42}, {263, 0x3F, 1, 42}, {264, 0x3F, 1, 42}, {265, 0x3F,
    1, 42}, {266, 0x3F, 1, 42}, {267, 0x3F, 1, 42}, {268, 0x3F, 1, 43}, {269, 0x3F,
    1, 43}, {270, 0x3F, 1, 43}, {271, 0x3F, 1, 43}, {272, 0x3F, 1, 43}, {273, 0x3F,
    1, 43}, {287, 0x37, 0, 0}, {370, 0x1A, 0, 0}, {381, 0x3F, 1, 42}, {354, 0x86,
    1, 0}, {391, 0x3F, 1, 43}, {295, 0x41, 1, 44}, {296, 0x41, 1, 47}, {297, 0x41,
    1, 45}, {298, 0x41, 1, 48}, {299, 0x41, 1, 45}, {300, 0x41, 1, 48}, {301, 0x41,
    1, 45}, {305, 0x4D, 1, 0}, {306, 0x41, 1, 48}, {307, 0x41, 1, 45}, {308, 0x1A,
    0, 0}, {309, 0x37, 0, 0}, {384, 0x41, 0, 45}, {302, 0x41, 0, 45}, {303, 0x41,
    0, 45}, {304, 0x41, 0, 45}, {310, 0x57, 1, 50}, {311, 0x57, 1, 53}, {312, 0x57,
    1, 54}, {313, 0x57, 1, 54}, {314, 0x57, 1, 51}, {317, 0x57, 1, 52}, {318, 0x1A,
    0, 0}, {319, 0x1A, 0, 0}, {320, 0x37, 0, 0}, {389, 0x57, 1, 53}, {353, 0x57,
    1, 50}, {392, 0x57, 1, 54}, {349, 0x75, 1, 57}, {350, 0x75, 1, 58}, {351, 0x7E,
    1, 0}, {352, 0x75, 1, 58}, {393, 0x7E, 1, 0}, {394, 0x75, 1, 57}, {410, 0x75,
    1, 57}, {322, 0x59, 1, 55}, {323, 0x62, 0, 0}, {324, 0x5C, 1, 0}, {411, 0x5D,
    1, 0}, {325, 0x5A, 1, 0}, {326, 0x5A, 1, 0}, {327, 0x5A, 1, 0}, {328, 0x5A, 1,
    0}, {329, 0x5A, 1, 0}, {330, 0x5A, 1, 0}, {331, 0x5A, 1, 0}, {332, 0x5A, 1, 0},
    {333, 0x5A, 1, 0}, {334, 0x5A, 1, 0}, {335, 0x58, 1, 59}, {338, 0x58, 1, 59},
    {340, 0x58, 1, 59}, {341, 0x58, 1, 59}, {346, 0x58, 1, 59}, {348, 0x58, 1, 59},
    {336, 0x7F, 0, 0}, {337, 0x5E, 1, 0}, {339, 0x5F, 1, 0}, {343, 0x37, 0, 0}, {342,
    0x1A, 0, 0}, {347, 0x32, 1, 2}, {356, 0x86, 1, 0}, {357, 0x85, 0, 69}, {358,
    0x39, 1, 6}, {389, 0x57, 0, 53}, {-6, 0x40, 1, 24}, {-7, 0x3E, 1, 12}, {-8, 0x3F,
    1, 42}, {-9, 0x52, 1, 38}, {-10, 0x58, 1, 59}, {-11, 0x41, 1, 45}, {-12, 0x41,
    1, 48}, {0, 0, 0, 0}};
Unk80800CB4 D_80800CB4_cothemedll[32] = {{214, 1}, {423, 17}, {422, 22}, {424, 18}, {425, 19}, {244, 5}, {246, 5}, {247,
    5}, {250, 5}, {252, 5}, {248, 6}, {231, 7}, {241, 8}, {294, 11}, {293, 10}, {385,
    9}, {386, 9}, {187, 13}, {184, 14}, {198, 12}, {200, 12}, {201, 12}, {302, 12},
    {303, 12}, {304, 12}, {295, 20}, {384, 12}, {301, 23}, {349, 21}, {322, 15},
    {341, 16}, {-1, 0}};
Unk80800D34 D_80800D34_cothemedll[15] = {{208, -6, FLAG_4EE_TRAIN_PARKED_IN_WW}, {208, -7, FLAG_4ED_TRAIN_PARKED_IN_GGM}, {208, -8, FLAG_4EF_TRAIN_PARKED_IN_GI}, {208, -9, FLAG_4F0_TRAIN_PARKED_IN_TDL}, {208, -10, FLAG_4F3_TRAIN_PARKED_IN_IOH},
    {208, -11, FLAG_4F2_TRAIN_PARKED_IN_HFP_LAVA}, {208, -12, FLAG_4F1_TRAIN_PARKED_IN_HFP_ICY}, {289, -6, FLAG_4EE_TRAIN_PARKED_IN_WW}, {289, -7, FLAG_4ED_TRAIN_PARKED_IN_GGM}, {289, -8,
    FLAG_4EF_TRAIN_PARKED_IN_GI}, {289, -9, FLAG_4F0_TRAIN_PARKED_IN_TDL}, {289, -10, FLAG_4F3_TRAIN_PARKED_IN_IOH}, {289, -11, FLAG_4F2_TRAIN_PARKED_IN_HFP_LAVA}, {289, -12, FLAG_4F1_TRAIN_PARKED_IN_HFP_ICY},
    {0, 0, 0}};

s32 func_80800000_cothemedll(s32 arg0)
{
    s32 i;
    s32 map;

    map = arg0;
    for (i = 0; D_80800D34_cothemedll[i].map != 0; i++)
    {
        if (map == D_80800D34_cothemedll[i].map && flag_getValue(D_80800D34_cothemedll[i].flag))
        {
            map = D_80800D34_cothemedll[i].newMap;
        }
    }
    for (i = 0; D_80800730_cothemedll[i].map != 0; i++)
    {
        if (map == D_80800730_cothemedll[i].map)
        {
            return i;
        }
    }
    return 0;
}

void cothemedll_entrypoint_0(s32 map)
{
    s32 id;

    if (func_800FE890() == 0)
    {
        id = D_80800730_cothemedll[func_80800000_cothemedll(map)].unk2_15;
        if (id != -1)
        {
            musicTrack_load(id, 1);
        }
    }
}

s16 cothemedll_entrypoint_1(s32 map)
{
    return D_80800730_cothemedll[func_80800000_cothemedll(map)].unk4;
}

void cothemedll_entrypoint_2(ThemeState* arg0, s32 map)
{
    s32 id;
    s32 i;

    if (func_800FE890() == 0)
    {
        id = D_80800730_cothemedll[func_80800000_cothemedll(map)].unk2_15;
        if (id != -1)
        {
            if (comusic_isTrackQueued(id))
            {
                func_800FC74C(id);
            }
            musicTrack_release(id);
        }
    }
    if (flag_getAndSetValue(FLAG2_674_THEME_KEEP_MUSIC_OVERRIDE, 0) == 0)
    {
        func_800FDC28(0);
    }
    if (flag_getAndSetValue(FLAG2_675_THEME_KEEP_AMBIENT_SOUNDS, 0) == 0)
    {
        for (i = 0; i < 2; i++)
        {
            func_800FEDC4(i, 0, 1.0f, 0.0f);
        }
    }
    arg0->unk41 = TRUE;
}

void cothemedll_entrypoint_3(ThemeState* arg0)
{
    s32 map;
    s32 index;
    s32 i;

    map = map_getCurrent();
    index = func_80800000_cothemedll(map);
    arg0->unk41 = FALSE;
    arg0->unk28 = -1;
    arg0->unk2C = -1;
    arg0->unk10 = 0xFF;
    arg0->unk11 = 0xFF;
    if (func_800FE890() != 2)
    {
        arg0->unk1C = 0;
        arg0->unk22 = 0;
        arg0->unk20 = 0;
        arg0->unk12 = 0;
        arg0->unk13 = 0;
        arg0->unk14 = 1;
        arg0->unk15 = 1;
        arg0->unk4 = 1.0f;
        if (arg0->unk16)
        {
            arg0->unkC = D_80800730_cothemedll[index].unk2_1;
            arg0->unk8 = D_80800730_cothemedll[index].unk2_15;
            if (arg0->unk8 != -1)
            {
                arg0->unkA = gcMusic_getDefaultVolumeForTrack(arg0->unk8);
            }
            else
            {
                arg0->unkA = 20000;
            }
            arg0->unk24 = 0;
            for (i = 0; D_80800CB4_cothemedll[i].map != -1; i++)
            {
                if (map == D_80800CB4_cothemedll[i].map)
                {
                    arg0->unk20 = D_80800CB4_cothemedll[i].unk2;
                }
            }
        }
    }
}

void func_80800388_cothemedll(s32 prevMap)
{
    switch (map_getCurrent())
    {
        case MAP_B8_MT_MAYAHEM_TEMPLE:
        case MAP_BB_MT_MAYAN_KICKBALL_STADIUM:
        case MAP_C6_MT_MAYAN_KICKBALL_1:
        case MAP_C8_MT_MAYAN_KICKBALL_2:
        case MAP_C9_MT_MAYAN_KICKBALL_3:
            switch (prevMap)
            {
                case MAP_B8_MT_MAYAHEM_TEMPLE:
                case MAP_BB_MT_MAYAN_KICKBALL_STADIUM:
                case MAP_C6_MT_MAYAN_KICKBALL_1:
                case MAP_C8_MT_MAYAN_KICKBALL_2:
                case MAP_C9_MT_MAYAN_KICKBALL_3:
                    func_800FE870();
                    break;
            }
            break;
        case MAP_127_HFP_LAVA_SIDE:
        case MAP_12D_HFP_COLOSSEUM_KICKBALL_LOBBY:
        case MAP_12E_HFP_COLOSSEUM_KICKBALL_1:
        case MAP_12F_HFP_COLOSSEUM_KICKBALL_2:
        case MAP_130_HFP_COLOSSEUM_KICKBALL_3:
            switch (prevMap)
            {
                case MAP_127_HFP_LAVA_SIDE:
                case MAP_12D_HFP_COLOSSEUM_KICKBALL_LOBBY:
                case MAP_12E_HFP_COLOSSEUM_KICKBALL_1:
                case MAP_12F_HFP_COLOSSEUM_KICKBALL_2:
                case MAP_130_HFP_COLOSSEUM_KICKBALL_3:
                    func_800FE870();
                    break;
            }
            break;
    }
}

void cothemedll_entrypoint_4(ThemeState* arg0, s32 prevMap)
{
    s32 id;

    arg0->unk12 = 1;
    if (flag_getValue(FLAG2_674_THEME_KEEP_MUSIC_OVERRIDE) == 0)
    {
        func_800FDC28(0);
    }
    func_80800388_cothemedll(prevMap);
    if (func_800FE890() == 0)
    {
        id = D_80800730_cothemedll[func_80800000_cothemedll(prevMap)].unk2_15;
        if (id != arg0->unk8 || arg0->unk41)
        {
            func_800FC2C4(0, 2000);
            func_800FE3EC();
        }
        else
        {
            arg0->unkE = TRUE;
        }
    }
    arg0->unk41 = TRUE;
}

void func_80800524_cothemedll(ThemeState* arg0, s32 arg1)
{
    if (arg1)
    {
        func_800FC884();
    }
    if (arg0->unk8 != -1 && !comusic_isTrackQueued(arg0->unk8))
    {
        func_800FE89C();
    }
}

void cothemedll_entrypoint_5(ThemeState *state, u32 unk_1, s32 unk_2)
{
    if (unk_1 == 1) {
        func_800FC348(-1, 0xFA0, 4);
        func_800FECB8(2);
    }

    switch (unk_2) {
        case 1:
            func_800FC348_4arg(0, 0xFA0, 4, unk_2);
            func_800FEC60(2);
            return;
        case 0:;
        case 2:
            if (state->unkE == 0) {
                if (state->unkC & 1) {
                    func_80800524_cothemedll(state, 0);
                    return;
                }
                func_80800524_cothemedll(state, 1);
                return;
            }
            state->unkE = 0U;
    }
}
