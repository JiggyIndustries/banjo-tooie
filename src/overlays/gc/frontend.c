#include "gc/frontend.h"
#include "maps.h"

void func_80800738_gcfrontend(FrontendEntry* entry, FrontendScript* script, s32 arg2, s32 arg3);

s32 func_80800450_gcfrontend(s32 index);
void func_80800520_gcfrontend(FrontendScript *script);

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
FrontendCmd D_808008E0_gcfrontend[7] = {{2, 64}, {2, 65}, {2, 66}, {2, 67}, {2, 68}, {2, 70}, {2, 71}};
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
FrontendGroup D_80800D80_gcfrontend[4] = {
    {0x60, 0x17, 3043, D_80800A4C_gcfrontend, D_80800D44_gcfrontend},
    {0x20, 0xD, 3016, D_8080097C_gcfrontend, D_80800D0C_gcfrontend},
    {0x80, 6, 3066, D_8080091C_gcfrontend, D_80800D74_gcfrontend},
    {0x40, 0xE, 3029, D_80800BBC_gcfrontend, D_80800D28_gcfrontend},
};
FrontendOverride D_80800DB0_gcfrontend[16] = {{32, 193, 0, 0}, {33, 442, 0, 0}, {34, 183, 0, 0}, {35, 136, 0, 0}, {36, 377, 0,
    0}, {37, 383, 0, 0}, {38, 431, 0, 0}, {39, 370, 0, 0}, {40, 372, 0, 0}, {41,
    467, 0, 0}, {42, 468, 0, 0}, {43, 1032, 0, 0}, {44, 68, 410, 1}, {104, 430, 0,
    0}, {105, 1048, 0, 0}, {107, 880, 0, 0}};

void gcfrontend_entrypoint_0(void) {
    s32 i;
    s32 first;
    s32 count;

    func_800D3970();
    first = gcfrontend_entrypoint_5(3);
    count = gcfrontend_entrypoint_4(3);
    for (i = 0; i < count; i++) {
        gcfrontend_entrypoint_9(first + i);
    }
}

s32 gcfrontend_entrypoint_1(s32 group) {
    s32 flag;
    s32 end;

    flag = D_80800D80_gcfrontend[group].flag;
    end = D_80800D80_gcfrontend[group].count + flag;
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
    s32 group = func_80800450_gcfrontend(id);

    return flag_getValue(D_80800D80_gcfrontend[group].flag + id - D_80800D80_gcfrontend[group].firstId);
}

s32 gcfrontend_entrypoint_4(s32 group) {
    return D_80800D80_gcfrontend[group].count;
}

s32 gcfrontend_entrypoint_5(s32 group) {
    return D_80800D80_gcfrontend[group].firstId;
}

s32 gcfrontend_entrypoint_6(s32 id) {
    s32 group = func_80800450_gcfrontend(id);

    return D_80800D80_gcfrontend[group].entries[id - D_80800D80_gcfrontend[group].firstId].unkC;
}

void gcfrontend_entrypoint_7(s32 id, s32 arg1) {
    s32 group;
    s32 arg3;
    FrontendEntry* entries;
    FrontendScript* script;
    FrontendEntry* entry;

    group = func_80800450_gcfrontend(id);
    if (group < 4) {
        script = NULL;
        func_800D3CF8(id);
        id -= D_80800D80_gcfrontend[group].firstId;
        arg3 = 2;
        entries = D_80800D80_gcfrontend[group].entries;
        if (group != 2) {
            script = &entries[id].script;
        }
        entry = &entries[id];
        if (group == 3) {
            arg3 = 3;
        }
        func_800D3D10(arg1);
        func_80800738_gcfrontend(entry, script, 0, arg3);
    }
}

void func_808002DC_gcfrontend(s32 id, s32 arg1) {
    func_80800738_gcfrontend(&D_80800C9C_gcfrontend[id - 0xA0], &D_80800C9C_gcfrontend[id - 0xA0].script, D_80800C9C_gcfrontend[id - 0xA0].unkD, arg1);
}

void gcfrontend_entrypoint_8(s32 id, s32 arg1) {
    func_808002DC_gcfrontend(id, arg1 ? TRUE : FALSE);
}

// Sets entry id's flag, unlocking its replay?
void gcfrontend_entrypoint_9(s32 id) {
    s32 group = func_80800450_gcfrontend(id);

    flag_setValueTrue(D_80800D80_gcfrontend[group].flag + id - D_80800D80_gcfrontend[group].firstId);
}

// Goes to the game select.
void gcfrontend_entrypoint_10(void) {
    func_800D3CF8(0);
    func_808002DC_gcfrontend(0xA0, -1);
}

void gcfrontend_entrypoint_11(void) {
    gcfrontend_entrypoint_7(func_800D3D04(), 0);
}

void gcfrontend_entrypoint_12(void) {
    func_800AA074();
    func_800AA00C();
    gcfrontend_entrypoint_10();
}

// Goes back to the startup intro.
void gcfrontend_entrypoint_13(void) {
    func_800D37D4();
    func_808002DC_gcfrontend(0xA6, -1);
}

// Returns the group an item index belongs to, or 4 if none.
s32 func_80800450_gcfrontend(s32 index)
{
    s32 i;
    s32 end;
    for (i = 0; i < 4; i++) {
        end = D_80800D80_gcfrontend[i].firstId + D_80800D80_gcfrontend[i].count;

        if (index >= D_80800D80_gcfrontend[i].firstId && index < end) {
            return i;
        }
    }
    return 4;
}

// Runs the commands of a setup script (flags, abilities, transformation, random choice).
void func_80800520_gcfrontend(FrontendScript *script)
{
    s32 i;
    s16 arg;

    for (i = 0; i < script->count; i++) {
        arg = script->cmds[i].arg;

        switch (script->cmds[i].type) {
            case 0:
                func_800D3A54(arg, 1);
                continue;
            case 1:
                func_800D3A88();
                continue;
            case 2:
                func_800D3AF0(arg);
                continue;
            case 3:
                func_800D3A14(arg);
                continue;
            case 4:
                func_800D3A20(arg);
                continue;
            case 5:
                func_80800520_gcfrontend(&D_808008FC_gcfrontend[arg]);
                continue;
            case 6:
                func_800D3A54(arg, 0);
                continue;
            case 7:
                if (rand_percentChance(0.5f)) {
                    func_800D3A20(arg);
                } else {
                    func_800D3A20(arg + 1);
                }
                continue;
        }
    }
}

void func_8080068C_gcfrontend(s32* map, s32* exit) {
    s32 id;
    s32 i;

    if (func_800D3D1C() == 0) {
        id = func_800D3D04();
        for (i = 0; i < 16; i++) {
            if (id == D_80800DB0_gcfrontend[i].id) {
                func_800D3A20(D_80800DB0_gcfrontend[i].unk2);
                if (D_80800DB0_gcfrontend[i].map != 0) {
                    *map = D_80800DB0_gcfrontend[i].map;
                }
                if (D_80800DB0_gcfrontend[i].exit != 0) {
                    *exit = D_80800DB0_gcfrontend[i].exit;
                }
            }
        }
    }
}

void func_80800738_gcfrontend(FrontendEntry* entry, FrontendScript* script, s32 arg2, s32 arg3) {
    s32 exit;
    s32 map;

    exit = entry->exit;
    map = entry->map;
    func_800D39A8();
    func_800D39DC(arg3);
    if (script != NULL) {
        func_800D3B24();
        func_80800520_gcfrontend(script);
        func_8080068C_gcfrontend(&map, &exit);
    }
    if (arg2 == 0) {
        func_800EA334(0);
    }
    game_transitionToMapResettingLevel(map, exit, 1);
}

s32 gcfrontend_entrypoint_14(s32 id) {
    s32 group = func_80800450_gcfrontend(id);

    return D_80800D80_gcfrontend[group].unk8[id - D_80800D80_gcfrontend[group].firstId];
}
