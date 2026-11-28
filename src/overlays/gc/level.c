#include "gc/level.h"

extern u8 D_8012762C;
extern u8 D_8012762D;

s32 func_80800270_gclevel(s32, s32, s32);
LevelEntry* func_80800314_gclevel(s32);

void func_8080016C_gclevel(s32 old_level, s32 new_level, s32 map, s32 exit_id);

u8 D_808003C0_gclevel[16] = {0x45, 0, 0, 0, 0, 0, 0, 0x10, 0, 0x80, 0, 0, 0, 0, 0x40, 0};
LevelEntry D_808003D0_gclevel[10] = {{LEVEL_10_MAYAHEM_TEMPLE, FLAG_1E3_HAS_ENTERED_MT, MAP_B8_MT_MAYAHEM_TEMPLE, {10, -1}}, {LEVEL_F_GLITTER_GULCH_MINE, FLAG_1E4_HAS_ENTERED_GGM, MAP_C7_GGM_GLITTER_GULCH_MINE, {17, 16}}, {LEVEL_12_WITCHYWORLD, FLAG_1E5_HAS_ENTERED_WW, MAP_D6_WW_WITCHYWORLD, {18, -1}},
    {LEVEL_14_JOLLY_ROGERS_LAGOON, FLAG_1E6_HAS_ENTERED_JRL, MAP_1A7_JRL_JOLLY_ROGERS_LAGOON, {3, -1}}, {LEVEL_15_TERRYDACTYLAND, FLAG_1E7_HAS_ENTERED_TDL, MAP_112_TDL_TERRYDACTYLAND, {23, -1}}, {LEVEL_16_GRUNTY_INDUSTRIES, FLAG_1E8_HAS_ENTERED_GI, MAP_100_GI_OUTSIDE, {9, -1}},
    {LEVEL_17_HAILFIRE_PEAKS, FLAG_1E9_HAS_ENTERED_HFP, MAP_127_HFP_LAVA_SIDE, {21, -1}}, {LEVEL_18_CLOUD_CUCKOOLAND, FLAG_1EA_HAS_ENTERED_CCL, MAP_136_CCL_CLOUD_CUCKOOLAND, {20, -1}}, {LEVEL_19_CAULDRON_KEEP, FLAG_1EB_HAS_ENTERED_CK, MAP_15D_CK_CAULDRON_KEEP, {1,
    -1}}, {LEVEL_1A_ISLE_O_HAGS, FLAG_1EC_HAS_ENTERED_IOH, MAP_142_JV_JINJO_VILLAGE, {3, -1}}};

void gclevel_entrypoint_0(s32 arg0, s32 arg1)
{
    s32 sp1C;
    s32 sp18;

    sp1C = D_8012762C;
    sp18 = gclevel_entrypoint_2(arg0);
    if (func_800A824C() != 0)
    {
        func_800A8240();
        return;
    }
    if (func_80800270_gclevel(arg0, arg1, sp18) != 0)
    {
        D_8012762D = sp18;
    }
    _cosectionstor_entrypoint_0();
    func_800A13A0();
    func_800CE524();
    hudtimer_initAir();
    flag_initBlock3();
    func_8009E9A8();
    func_8080016C_gclevel(sp1C, sp18, arg0, arg1);
    func_800C75E8();
}

void gclevel_entrypoint_1(void)
{
    if (func_800A824C() == 0)
    {
        func_8009E9A0();
        hudtimer_saveAir();
        func_800CE7DC();
        _cosectionstor_entrypoint_1();
        func_800C75C0();
    }
}

s32 gclevel_entrypoint_2(s32 arg0)
{
    return D_8012762C = _gcsectionDll_entrypoint_4(arg0);
}

u32 gclevel_entrypoint_3(u32 arg0)
{
    LevelEntry* entry = func_80800314_gclevel(arg0);

    if (entry == NULL)
    {
        return TRUE;
    }
    return flag_getValue(entry->flag);
}

// Pushes or updates the return point after a level change.
void func_8080016C_gclevel(s32 old_level, s32 new_level, s32 map, s32 exit_id)
{
    s16 return_map;
    if ((old_level != new_level) && ((func_8009E958() == 1) || (game_isReplayMinigame() != 0))) {
        if (new_level != LEVEL_D_CUTSCENE) {
            if (new_level != LEVEL_19_CAULDRON_KEEP) {
                if (new_level == LEVEL_1A_ISLE_O_HAGS) {
                    map = 0x142;
                    exit_id = 3;
                }
                goto block_8;
            }
            if (old_level != LEVEL_D_CUTSCENE) {
            block_8:
                func_8009EB8C((s16) map, (s16) exit_id);

                goto block_9;
            }
        }
    } else {
    block_9:
        if (func_8009EC7C() == 0) {
            return_map = (s16) map;
            if (map == 0x194) {
                exit_id = 1;
                return_map = 0x15D;
            } else {
                // Matching: empty else block needed for the match.
            }
            func_8009EB8C(return_map, (s16) exit_id);
        }
    }
}

s32 gclevel_entrypoint_4(s32 arg0)
{
    if (D_8012762C >= LEVEL_D_CUTSCENE && D_8012762C <= LEVEL_1B_MULTIPLAYER)
    {
        return (D_808003C0_gclevel[D_8012762C - LEVEL_D_CUTSCENE]) & arg0;
    }
    return 0;
}

s32 func_80800270_gclevel(s32 arg0, s32 arg1, s32 arg2)
{
    LevelEntry* entry = func_80800314_gclevel(arg2);

    if (entry == NULL)
    {
        return TRUE;
    }
    if (entry->map == -1)
    {
        flag_setValueTrue(entry->flag);
    }
    else if (arg0 == entry->map && (arg1 == entry->exit[0] || arg1 == entry->exit[1]))
    {
        flag_setValueTrue(entry->flag);
    }
    else
    {
        return flag_getValue(entry->flag);
    }
    return TRUE;
}

LevelEntry* func_80800314_gclevel(s32 arg0)
{
    s32 i;

    for (i = 0; i < 10; i++)
    {
        if (arg0 == D_808003D0_gclevel[i].level)
        {
            return &D_808003D0_gclevel[i];
        }
    }
    return NULL;
}
