#include "gc/frontend.h"

void func_80800738_gcfrontend(FrontendEntry* entry, FrontendScript* script, s32 arg2, s32 arg3);

typedef struct {
    u8 first;
    u8 count;
    u8 pad_2[10];
} FrR;
extern u8 D_80046A88[];

s32 func_80800450_gcfrontend();
void func_80800520_gcfrontend();

u32 D_80800840_gcfrontend[3] = {0x10000, 0x60032, 0x50000};
u32 D_8080084C_gcfrontend[1] = {0x30008};
u32 D_80800850_gcfrontend[7] = {0x50002, 0x40057, 0x400E9, 0x400E8, 0x4002B, 0x4002C, 0x4002F};
u32 D_8080086C_gcfrontend[2] = {0x50002, 0x3000C};
u32 D_80800874_gcfrontend[2] = {0x50002, 0x30006};
u32 D_8080087C_gcfrontend[2] = {0x50003, 0x30009};
u32 D_80800884_gcfrontend[1] = {0x3000B};
u32 D_80800888_gcfrontend[3] = {0x50002, 0x60028, 0x3000B};
u32 D_80800894_gcfrontend[2] = {0x50002, 0x40057};
u32 D_8080089C_gcfrontend[6] = {0x400B3, 0x40094, 0x400EB, 0x400EA, 0x400EC, 0x400B2};
u32 D_808008B4_gcfrontend[2] = {0x50002, 0x70582};
u32 D_808008BC_gcfrontend[3] = {0x50002, 0x40582, 0x40583};
u32 D_808008C8_gcfrontend[3] = {0x50002, 0x60012, 0x60006};
u32 D_808008D4_gcfrontend[3] = {0x3000B, 0x60028, 0x60006};
u32 D_808008E0_gcfrontend[7] = {0x20040, 0x20041, 0x20042, 0x20043, 0x20044, 0x20046, 0x20047};
FrontendScript D_808008FC_gcfrontend[4] = {{7, D_808008E0_gcfrontend}, {2, D_8080087C_gcfrontend}, {3, D_80800840_gcfrontend},
    {7, D_80800850_gcfrontend}};
u32 D_8080091C_gcfrontend[24] = {0xA10000,  0x3, (u32) &D_80800840_gcfrontend, 0x10000,
                                 0x18E0000, 0x3, (u32) &D_80800840_gcfrontend, 0x10000,
                                 0x1940000, 0x3, (u32) &D_80800840_gcfrontend, 0x10000,
                                 0x1910000, 0x3, (u32) &D_80800840_gcfrontend, 0x10000,
                                 0x19C0000, 0x3, (u32) &D_80800840_gcfrontend, 0x0,
                                 0x19D0000, 0x3, (u32) &D_80800840_gcfrontend, 0x0};
u32 D_8080097C_gcfrontend[52] = {0x1410003, 0x7, (u32) &D_80800850_gcfrontend, 0x0,
                                 0x15B0003, 0x7, (u32) &D_80800850_gcfrontend, 0x0,
                                 0x15E0003, 0x7, (u32) &D_80800850_gcfrontend, 0x0,
                                 0x17A0001, 0x2, (u32) &D_8080087C_gcfrontend, 0x0,
                                 0xD10001,  0x7, (u32) &D_80800850_gcfrontend, 0x0,
                                 0xF90002,  0x7, (u32) &D_80800850_gcfrontend, 0x0,
                                 0xFC0001,  0x7, (u32) &D_80800850_gcfrontend, 0x0,
                                 0x1130004, 0x7, (u32) &D_80800850_gcfrontend, 0x0,
                                 0x1100002, 0x7, (u32) &D_80800850_gcfrontend, 0x0,
                                 0x12C0002, 0x7, (u32) &D_80800850_gcfrontend, 0x0,
                                 0x12B0002, 0x7, (u32) &D_80800850_gcfrontend, 0x0,
                                 0x13F0002, 0x7, (u32) &D_80800850_gcfrontend, 0x0,
                                 0x15D0006, 0x7, (u32) &D_80800850_gcfrontend, 0x0};
u32 D_80800A4C_gcfrontend[92] = {0xC60001,  0x1, (u32) &D_8080084C_gcfrontend, 0x0,
                                 0xC80001,  0x1, (u32) &D_8080084C_gcfrontend, 0x0,
                                 0xC90001,  0x1, (u32) &D_8080084C_gcfrontend, 0x0,
                                 0xDC0001,  0x2, (u32) &D_8080087C_gcfrontend, 0x0,
                                 0xDE0001,  0x3, (u32) &D_80800840_gcfrontend, 0x0,
                                 0xDF0001,  0x3, (u32) &D_80800840_gcfrontend, 0x0,
                                 0xE00001,  0x3, (u32) &D_80800840_gcfrontend, 0x0,
                                 0xE50001,  0x1, (u32) &D_80800884_gcfrontend, 0x0,
                                 0xE40001,  0x3, (u32) &D_80800840_gcfrontend, 0x0,
                                 0x1240008, 0x6, (u32) &D_8080089C_gcfrontend, 0x0,
                                 0x1810001, 0x2, (u32) &D_8080086C_gcfrontend, 0x0,
                                 0x1230001, 0x2, (u32) &D_80800894_gcfrontend, 0x0,
                                 0x1620001, 0x2, (u32) &D_8080087C_gcfrontend, 0x0,
                                 0x10A0001, 0x3, (u32) &D_80800840_gcfrontend, 0x0,
                                 0x12E0001, 0x1, (u32) &D_8080084C_gcfrontend, 0x0,
                                 0x12F0001, 0x1, (u32) &D_8080084C_gcfrontend, 0x0,
                                 0x1300001, 0x1, (u32) &D_8080084C_gcfrontend, 0x0,
                                 0x13D0002, 0x3, (u32) &D_80800840_gcfrontend, 0x0,
                                 0x1370003, 0x3, (u32) &D_80800888_gcfrontend, 0x0,
                                 0x1390001, 0x2, (u32) &D_80800874_gcfrontend, 0x0,
                                 0x15F0001, 0x3, (u32) &D_80800840_gcfrontend, 0x0,
                                 0x15F0001, 0x2, (u32) &D_808008B4_gcfrontend, 0x0,
                                 0x15F0001, 0x3, (u32) &D_808008BC_gcfrontend, 0x0};
u32 D_80800BBC_gcfrontend[56] = {0x1660001, 0x2, (u32) &D_8080087C_gcfrontend, 0x1000000,
                                 0x17F0001, 0x1, (u32) &D_8080084C_gcfrontend, 0x0,
                                 0x1650001, 0x2, (u32) &D_8080087C_gcfrontend, 0x1000000,
                                 0x1860001, 0x3, (u32) &D_80800840_gcfrontend, 0x0,
                                 0x17C0001, 0x3, (u32) &D_808008D4_gcfrontend, 0x0,
                                 0x17B0001, 0x3, (u32) &D_80800840_gcfrontend, 0x0,
                                 0x1820001, 0x2, (u32) &D_8080086C_gcfrontend, 0x2000000,
                                 0x1830001, 0x2, (u32) &D_8080087C_gcfrontend, 0x0,
                                 0x1640001, 0x2, (u32) &D_8080087C_gcfrontend, 0x1000000,
                                 0x17D0001, 0x3, (u32) &D_808008C8_gcfrontend, 0x0,
                                 0x1800001, 0x1, (u32) &D_8080084C_gcfrontend, 0x0,
                                 0x1850001, 0x3, (u32) &D_80800888_gcfrontend, 0x0,
                                 0x1880001, 0x2, (u32) &D_80800874_gcfrontend, 0x2000000,
                                 0x1890001, 0x3, (u32) &D_80800840_gcfrontend, 0x3000000};
FrontendEntry D_80800C9C_gcfrontend[7] = {{344, 0, {0, NULL}, 0, 0}, {161, 0, {0, NULL}, 0, 0}, {175, 4, {0, NULL}, 0, 0},
    {322, 3, {0, NULL}, 0, 0}, {322, 1, {0, NULL}, 0, 0}, {404, 0, {0, NULL}, 0,
    0}, {395, 0, {0, NULL}, 0, 0}};
u32 D_80800D0C_gcfrontend[7] = {0xAB00AB, 0xAB00B2, 0x42003A, 0xB40057,
                                0xB50075, 0x760077, 0x220000};
u32 D_80800D28_gcfrontend[7] = {0xB20060, 0x3F0078, 0xD000C, 0x300B3, 0xA300A3, 0x60006A, 0x990022};
u32 D_80800D44_gcfrontend[12] = {0x600060, 0x60003F, 0x780078, 0x78000D, 0xC0041,  0x300B3,
                                 0xA300A3, 0x600060, 0x600022, 0x6A0099, 0x220022, 0x220000};
u32 D_80800D74_gcfrontend[3] = {0xC00AE, 0xF0022, 0x6F000D};
FrontendGroup D_80800D80_gcfrontend[1] = {{0x60, 0x17, 3043, D_80800A4C_gcfrontend, D_80800D44_gcfrontend}};
u32 D_80800D8C_gcfrontend[3] = {0x200D0BC8, (u32) &D_8080097C_gcfrontend,
                                (u32) &D_80800D0C_gcfrontend};
u32 D_80800D98_gcfrontend[3] = {(u32) ((u8 *) D_80046A88 + 0x1A172), (u32) &D_8080091C_gcfrontend,
                                (u32) &D_80800D74_gcfrontend};
FrontendGroup D_80800DA4_gcfrontend = {0x40, 0xE, 3029, D_80800BBC_gcfrontend, D_80800D28_gcfrontend};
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
        if (&D_80800DA4_gcfrontend == &D_80800D80_gcfrontend[group]) {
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

void gcfrontend_entrypoint_9(s32 id) {
    s32 group = func_80800450_gcfrontend(id);

    flag_setValueTrue(D_80800D80_gcfrontend[group].flag + id - D_80800D80_gcfrontend[group].firstId);
}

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

void gcfrontend_entrypoint_13(void) {
    func_800D37D4();
    func_808002DC_gcfrontend(0xA6, -1);
}

// Returns the group an item index belongs to, or 4 if none.
s32 func_80800450_gcfrontend(index)
s32 index;
{
    s32 i;
    s32 end;
    for (i = 0; i < 4; i++) {
        end = ((FrR *) D_80800D80_gcfrontend)[i].first + ((FrR *) D_80800D80_gcfrontend)[i].count;

if (index >= ((FrR *) D_80800D80_gcfrontend)[i].first && index < end) {
    return i;
}

}
return 4;
}

// Runs the commands of a setup script (flags, abilities, transformation, random choice).
void func_80800520_gcfrontend(script) FrontendScript *script;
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
    func_800A791C(map, exit, 1);
}

s32 gcfrontend_entrypoint_14(s32 id) {
    s32 group = func_80800450_gcfrontend(id);

    return D_80800D80_gcfrontend[group].unk8[id - D_80800D80_gcfrontend[group].firstId];
}
