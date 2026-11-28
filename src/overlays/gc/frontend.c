#include "gc/frontend.h"
#include "maps.h"

void __gcfrontend_startEntry(FrontendEntry* entry, FrontendScript* script, s32 arg2, s32 arg3);

s32 __gcfrontend_getGroup(s32 index);
void __gcfrontend_runScript(FrontendScript *script);

FrontendCmd D_80800840_gcfrontend[3] = {{1, 0}, {6, 50}, {5, 0}};
FrontendCmd D_8080084C_gcfrontend[1] = {{3, 8}};
FrontendCmd D_80800850_gcfrontend[7] = {{5, 2}, {4, 87}, {4, 233}, {4, 232}, {4, 43}, {4, 44}, {4, 47}};
FrontendCmd D_8080086C_gcfrontend[2] = {{5, 2}, {3, 12}};
FrontendCmd D_80800874_gcfrontend[2] = {{5, 2}, {3, 6}};
FrontendCmd D_8080087C_gcfrontend[2] = {{5, 3}, {3, 9}};
FrontendCmd D_80800884_gcfrontend[1] = {{3, 11}};
FrontendCmd D_80800888_gcfrontend[3] = {{5, 2}, {6, 40}, {3, 11}};
FrontendCmd D_80800894_gcfrontend[2] = {{5, 2}, {4, 87}};
FrontendCmd D_8080089C_gcfrontend[6] = {{4, 179}, {4, 148}, {4, 235}, {4, 234}, {4, 236}, {4, 178}};
FrontendCmd D_808008B4_gcfrontend[2] = {{5, 2}, {7, 1410}};
FrontendCmd D_808008BC_gcfrontend[3] = {{5, 2}, {4, 1410}, {4, 1411}};
FrontendCmd D_808008C8_gcfrontend[3] = {{5, 2}, {6, 18}, {6, 6}};
FrontendCmd D_808008D4_gcfrontend[3] = {{3, 11}, {6, 40}, {6, 6}};
FrontendCmd D_808008E0_gcfrontend[7] = {{2, ITEM_40_NORMAL_EGGS}, {2, ITEM_41_FIRE_EGGS}, {2, ITEM_42_ICE_EGGS}, {2, ITEM_43_GRENADE_EGGS}, {2, ITEM_44_CLOCKWORK_KAZOOIE_EGGS}, {2, ITEM_46_RED_FEATHER}, {2, ITEM_47_GOLD_FEATHER}};
FrontendScript D_808008FC_gcfrontend[4] = {{7, D_808008E0_gcfrontend}, {2, D_8080087C_gcfrontend}, {3, D_80800840_gcfrontend},
    {7, D_80800850_gcfrontend}};
FrontendEntry D_8080091C_gcfrontend[6] = {
    {161, 0, {3, D_80800840_gcfrontend}, 0, 1},
    {398, 0, {3, D_80800840_gcfrontend}, 0, 1},
    {404, 0, {3, D_80800840_gcfrontend}, 0, 1},
    {401, 0, {3, D_80800840_gcfrontend}, 0, 1},
    {412, 0, {3, D_80800840_gcfrontend}, 0, 0},
    {413, 0, {3, D_80800840_gcfrontend}, 0, 0},
};
FrontendEntry D_8080097C_gcfrontend[13] = {
    {321, 3, {7, D_80800850_gcfrontend}, 0, 0},
    {347, 3, {7, D_80800850_gcfrontend}, 0, 0},
    {350, 3, {7, D_80800850_gcfrontend}, 0, 0},
    {378, 1, {2, D_8080087C_gcfrontend}, 0, 0},
    {209, 1, {7, D_80800850_gcfrontend}, 0, 0},
    {249, 2, {7, D_80800850_gcfrontend}, 0, 0},
    {252, 1, {7, D_80800850_gcfrontend}, 0, 0},
    {275, 4, {7, D_80800850_gcfrontend}, 0, 0},
    {272, 2, {7, D_80800850_gcfrontend}, 0, 0},
    {300, 2, {7, D_80800850_gcfrontend}, 0, 0},
    {299, 2, {7, D_80800850_gcfrontend}, 0, 0},
    {319, 2, {7, D_80800850_gcfrontend}, 0, 0},
    {349, 6, {7, D_80800850_gcfrontend}, 0, 0},
};
FrontendEntry D_80800A4C_gcfrontend[23] = {
    {198, 1, {1, D_8080084C_gcfrontend}, 0, 0},
    {200, 1, {1, D_8080084C_gcfrontend}, 0, 0},
    {201, 1, {1, D_8080084C_gcfrontend}, 0, 0},
    {220, 1, {2, D_8080087C_gcfrontend}, 0, 0},
    {222, 1, {3, D_80800840_gcfrontend}, 0, 0},
    {223, 1, {3, D_80800840_gcfrontend}, 0, 0},
    {224, 1, {3, D_80800840_gcfrontend}, 0, 0},
    {229, 1, {1, D_80800884_gcfrontend}, 0, 0},
    {228, 1, {3, D_80800840_gcfrontend}, 0, 0},
    {292, 8, {6, D_8080089C_gcfrontend}, 0, 0},
    {385, 1, {2, D_8080086C_gcfrontend}, 0, 0},
    {291, 1, {2, D_80800894_gcfrontend}, 0, 0},
    {354, 1, {2, D_8080087C_gcfrontend}, 0, 0},
    {266, 1, {3, D_80800840_gcfrontend}, 0, 0},
    {302, 1, {1, D_8080084C_gcfrontend}, 0, 0},
    {303, 1, {1, D_8080084C_gcfrontend}, 0, 0},
    {304, 1, {1, D_8080084C_gcfrontend}, 0, 0},
    {317, 2, {3, D_80800840_gcfrontend}, 0, 0},
    {311, 3, {3, D_80800888_gcfrontend}, 0, 0},
    {313, 1, {2, D_80800874_gcfrontend}, 0, 0},
    {351, 1, {3, D_80800840_gcfrontend}, 0, 0},
    {351, 1, {2, D_808008B4_gcfrontend}, 0, 0},
    {351, 1, {3, D_808008BC_gcfrontend}, 0, 0},
};
FrontendEntry D_80800BBC_gcfrontend[14] = {
    {358, 1, {2, D_8080087C_gcfrontend}, 1, 0},
    {383, 1, {1, D_8080084C_gcfrontend}, 0, 0},
    {357, 1, {2, D_8080087C_gcfrontend}, 1, 0},
    {390, 1, {3, D_80800840_gcfrontend}, 0, 0},
    {380, 1, {3, D_808008D4_gcfrontend}, 0, 0},
    {379, 1, {3, D_80800840_gcfrontend}, 0, 0},
    {386, 1, {2, D_8080086C_gcfrontend}, 2, 0},
    {387, 1, {2, D_8080087C_gcfrontend}, 0, 0},
    {356, 1, {2, D_8080087C_gcfrontend}, 1, 0},
    {381, 1, {3, D_808008C8_gcfrontend}, 0, 0},
    {384, 1, {1, D_8080084C_gcfrontend}, 0, 0},
    {389, 1, {3, D_80800888_gcfrontend}, 0, 0},
    {392, 1, {2, D_80800874_gcfrontend}, 2, 0},
    {393, 1, {3, D_80800840_gcfrontend}, 3, 0},
};
// Entries 0xA0 to 0xA6.
FrontendEntry D_80800C9C_gcfrontend[7] = {
    {MAP_158_GAME_SELECT, 0, {0, NULL}, 0, 0},
    {MAP_A1_CS_INTRO, 0, {0, NULL}, 0, 0},
    {MAP_AF_SM_SPIRAL_MOUNTAIN, 4, {0, NULL}, 0, 0},
    {MAP_142_JV_JINJO_VILLAGE, 3, {0, NULL}, 0, 0},
    {MAP_142_JV_JINJO_VILLAGE, 1, {0, NULL}, 0, 0},
    {MAP_194_CS_ABOUT_TO_BOB, 0, {0, NULL}, 0, 0},
    {MAP_18B_CS_STARTUP_INTRO, 0, {0, NULL}, 0, 0},
};
s16 D_80800D0C_gcfrontend[14] = {171, 171, 171, 178, 66, 58, 180, 87, 181, 117, 118, 119, 34, 0};
s16 D_80800D28_gcfrontend[14] = {178, 96, 63, 120, 13, 12, 3, 179, 163, 163, 96, 106, 153, 34};
s16 D_80800D44_gcfrontend[24] = {
    96, 96, 96, 63, 120, 120, 120, 13, 12, 65, 3, 179, 163, 163, 96, 96, 96, 34, 106, 153, 34, 34,
    34, 0
};
s16 D_80800D74_gcfrontend[6] = {12, 174, 15, 34, 111, 13};
// D_80800D80_gcfrontend
FrontendGroup sFrontendGroups[4] = {
    {0x60, 0x17, GFLAG_BE3_MINIGAME_REPLAY_MAYAN_KICKBALL_QUARTERFINAL_UNLOCKED, D_80800A4C_gcfrontend, D_80800D44_gcfrontend},
    {0x20, 0xD, GFLAG_BC8_BOSS_REPLAY_KLUNGO_1_UNLOCKED, D_8080097C_gcfrontend, D_80800D0C_gcfrontend},
    {0x80, 6, GFLAG_BFA_CINEMA_REPLAY_1_OPENING_STORY_UNLOCKED, D_8080091C_gcfrontend, D_80800D74_gcfrontend},
    {0x40, 0xE, GFLAG_BD5_MULTIPLAYER_TARGITZANS_TEMPLE_SHOOTOUT_UNLOCKED, D_80800BBC_gcfrontend, D_80800D28_gcfrontend},
};
// D_80800DB0_gcfrontend
FrontendOverride sFrontendOverrides[16] = {{32, 193, 0, 0}, {33, 442, 0, 0}, {34, 183, 0, 0}, {35, 136, 0, 0}, {36, 377, 0,
    0}, {37, 383, 0, 0}, {38, 431, 0, 0}, {39, 370, 0, 0}, {40, 372, 0, 0}, {41,
    467, 0, 0}, {42, 468, 0, 0}, {43, 1032, 0, 0}, {44, 68, 410, 1}, {104, 430, 0,
    0}, {105, 1048, 0, 0}, {107, 880, 0, 0}};

void gcfrontend_entrypoint_0(void) {
    s32 i;
    s32 first;
    s32 count;

    gameState_reset();
    first = gcfrontend_entrypoint_5(3);
    count = gcfrontend_entrypoint_4(3);
    for (i = 0; i < count; i++) {
        gcfrontend_entrypoint_9(first + i);
    }
}

s32 gcfrontend_entrypoint_1(s32 group) {
    s32 flag;
    s32 end;

    flag = sFrontendGroups[group].flag;
    end = sFrontendGroups[group].count + flag;
    for (; flag < end; flag++) {
        if (flag_getValue(flag)) {
            return TRUE;
        }
    }
    return FALSE;
}

int gcfrontend_entrypoint_2(void) {
    return gcfrontend_entrypoint_1(0) || gcfrontend_entrypoint_1(1) || gcfrontend_entrypoint_1(2);
}

s32 gcfrontend_entrypoint_3(s32 id) {
    s32 group = __gcfrontend_getGroup(id);

    return flag_getValue(sFrontendGroups[group].flag + id - sFrontendGroups[group].firstId);
}

s32 gcfrontend_entrypoint_4(s32 group) {
    return sFrontendGroups[group].count;
}

s32 gcfrontend_entrypoint_5(s32 group) {
    return sFrontendGroups[group].firstId;
}

s32 gcfrontend_entrypoint_6(s32 id) {
    s32 group = __gcfrontend_getGroup(id);

    return sFrontendGroups[group].entries[id - sFrontendGroups[group].firstId].unkC;
}

void gcfrontend_entrypoint_7(s32 id, s32 arg1) {
    s32 group;
    s32 arg3;
    FrontendEntry* entries;
    FrontendScript* script;
    FrontendEntry* entry;

    group = __gcfrontend_getGroup(id);
    if (group < 4) {
        script = NULL;
        gameState_setReplayId(id);
        id -= sFrontendGroups[group].firstId;
        arg3 = 2;
        entries = sFrontendGroups[group].entries;
        if (group != 2) {
            script = &entries[id].script;
        }
        entry = &entries[id];
        if (group == 3) {
            arg3 = 3;
        }
        func_800D3D10(arg1);
        __gcfrontend_startEntry(entry, script, 0, arg3);
    }
}

// func_808002DC_gcfrontend
void __gcfrontend_startScreen(s32 id, s32 gameType) {
    __gcfrontend_startEntry(&D_80800C9C_gcfrontend[id - 0xA0], &D_80800C9C_gcfrontend[id - 0xA0].script, D_80800C9C_gcfrontend[id - 0xA0].unkD, gameType);
}

// Starts the story at screen id, as Bottles' Revenge when arg1 is set.
void gcfrontend_entrypoint_8(s32 id, s32 arg1) {
    __gcfrontend_startScreen(id, arg1 ? TRUE : FALSE);
}

// Sets entry id's flag, unlocking its replay?
void gcfrontend_entrypoint_9(s32 id) {
    s32 group = __gcfrontend_getGroup(id);

    flag_setValueTrue(sFrontendGroups[group].flag + id - sFrontendGroups[group].firstId);
}

// Goes to the game select.
void gcfrontend_entrypoint_10(void) {
    gameState_setReplayId(0);
    __gcfrontend_startScreen(0xA0, -1);
}

void gcfrontend_entrypoint_11(void) {
    gcfrontend_entrypoint_7(gameState_getReplayId(), 0);
}

void gcfrontend_entrypoint_12(void) {
    func_800AA074();
    func_800AA00C();
    gcfrontend_entrypoint_10();
}

// Goes back to the startup intro.
void gcfrontend_entrypoint_13(void) {
    gameState_clearFile();
    __gcfrontend_startScreen(0xA6, -1);
}

// Returns the group an item index belongs to, or 4 if none.
// func_80800450_gcfrontend
s32 __gcfrontend_getGroup(s32 index)
{
    s32 i;
    s32 end;
    for (i = 0; i < 4; i++) {
        end = sFrontendGroups[i].firstId + sFrontendGroups[i].count;

        if (index >= sFrontendGroups[i].firstId && index < end) {
            return i;
        }
    }
    return 4;
}

// Runs the commands of a setup script (flags, abilities, transformation, random choice).
// func_80800520_gcfrontend
void __gcfrontend_runScript(FrontendScript *script)
{
    s32 i;
    s16 arg;

    for (i = 0; i < script->count; i++) {
        arg = script->cmds[i].arg;

        switch (script->cmds[i].type) {
            case 0:
                gameState_queueSetAbility(arg, 1);
                continue;
            case 1:
                gameState_queueGiveAllAbilities();
                continue;
            case 2:
                gameState_queueSetItemToMax(arg);
                continue;
            case 3:
                gameState_setTransformation(arg);
                continue;
            case 4:
                gameState_queueSetFlag(arg);
                continue;
            case 5:
                __gcfrontend_runScript(&D_808008FC_gcfrontend[arg]);
                continue;
            case 6:
                gameState_queueSetAbility(arg, 0);
                continue;
            case 7:
                if (rand_percentChance(0.5f)) {
                    gameState_queueSetFlag(arg);
                } else {
                    gameState_queueSetFlag(arg + 1);
                }
                continue;
        }
    }
}

// func_8080068C_gcfrontend
void __gcfrontend_applyOverrides(s32* map, s32* exit) {
    s32 id;
    s32 i;

    if (func_800D3D1C() == 0) {
        id = gameState_getReplayId();
        for (i = 0; i < 16; i++) {
            if (id == sFrontendOverrides[i].id) {
                gameState_queueSetFlag(sFrontendOverrides[i].unk2);
                if (sFrontendOverrides[i].map != 0) {
                    *map = sFrontendOverrides[i].map;
                }
                if (sFrontendOverrides[i].exit != 0) {
                    *exit = sFrontendOverrides[i].exit;
                }
            }
        }
    }
}

// func_80800738_gcfrontend
void __gcfrontend_startEntry(FrontendEntry* entry, FrontendScript* script, s32 arg2, s32 gameType) {
    s32 exit;
    s32 map;

    exit = entry->exit;
    map = entry->map;
    gameState_newSetupCommands();
    gameState_queueGameType(gameType);
    if (script != NULL) {
        gameState_queueRandomSeed();
        __gcfrontend_runScript(script);
        __gcfrontend_applyOverrides(&map, &exit);
    }
    if (arg2 == 0) {
        func_800EA334(0);
    }
    map_travelToTarget(map, exit, 1);
}

s32 gcfrontend_entrypoint_14(s32 id) {
    s32 group = __gcfrontend_getGroup(id);

    return sFrontendGroups[group].unk8[id - sFrontendGroups[group].firstId];
}
