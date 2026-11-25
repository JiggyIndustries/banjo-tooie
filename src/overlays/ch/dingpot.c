#include "ch/dingpot.h"

typedef struct {
    s16 id[2];
} DingPotSfx;

void func_808002B4_chdingpot(Actor* arg0, f32* arg1);
s32 func_80800350_chdingpot(Actor* arg0);
void func_80800388_chdingpot(Actor* arg0);

void func_80800040_chdingpot(Actor* arg0);
void func_8080000C_chdingpot(Actor* arg0);
s32 func_8080021C_chdingpot(Actor* arg0, s32 msg, s32 arg2);

subaddiedialog_UnkStruct1 D_808004B0_chdingpot[5] = {
    {1, 3305, 1, 0},
    {0x601, 3306, 2, 0},
    {512, 3336, 1, 0},
    {0x400, 3337, 1, 0},
    {0xFFFEDFFF, 4623, 3, 0},
};
ActorAnimation D_808004D8_chdingpot[5] = {{0.0f, 0, 0}, {6.4f, 688, 1}, {6.4f, 688, 1}, {3.4f, 689, 2}, {1.0f, 690, 2}};
ActorData D_80800500_chdingpot = {815, 977, 0x7A7, 1, D_808004D8_chdingpot, func_80800040_chdingpot, func_80105834,
    func_80101870, 0x9C4, 0, 4.0f, 0, 0, {{0, 2312}}, NULL, NULL, 0, 0, func_8080000C_chdingpot,
    func_80107C2C, {{-32768, 1026}}, func_8080021C_chdingpot, NULL};
f32 D_80800548_chdingpot[4] = {0.571f, 0.608f, 0.645f, 0.685f};
static u32 D_80800548_chdingpot_rest[4] = {0x3F374BC7, 0x3F400000, 0x3F4A7EFA, 0xBF800000};
f32 D_80800568_chdingpot[4] = {0.293f, 0.376f, 0.42f, 0.453f};
static u32 D_80800568_chdingpot_rest[11] = {0x3EF9DB23, 0x3F05A1CB, 0x3F0E5604, 0x3F170A3D,
                                            0x3F204189, 0x3F29374C, 0x3F316873, 0x3F3A9FBE,
                                            0x3F439581, 0x3F5CED91, 0xBF800000};
f32 D_808005A4_chdingpot[4] = {4e+02f, 4e+02f, 4e+02f, 1.8e+02f};
DingPotSfx D_808005B4_chdingpot = {{1365, 1366}};
s16 D_808005B8_chdingpot[8] = {774, 13, 256, 281, 22, 11000, 3, 0};
subaddiedialog_UnkStruct2 D_808005C8_chdingpot = {428, 0, 350, 164, 0, 12, 6, 60, 2};
s16 D_808005D8_chdingpot[12] = {19, 1055, 13, 192, 217, 0, 0, 0, 0, 0, 0, 0};

ActorData* chdingpot_entrypoint_0()
{
    return &D_80800500_chdingpot;
}

void func_8080000C_chdingpot(Actor* arg0)
{
    func_80102FDC(arg0, arg0->scale * 0.5f);
}

void func_80800040_chdingpot(Actor* arg0)
{
    f32 sp24[3];

    switch (arg0->unk70_10) {
        case 1:
            func_808002B4_chdingpot(arg0, D_80800548_chdingpot);
            if (!func_80800350_chdingpot(arg0)) {
                func_80800388_chdingpot(arg0);
            }
            break;

        case 2:
            func_808002B4_chdingpot(arg0, D_80800548_chdingpot);
            break;

        case 3:
            func_808002B4_chdingpot(arg0, D_80800568_chdingpot);
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 4);
            }
            break;

        case 4:
            if (func_80101E14(arg0, 0.596f)) {
                func_800C3F48(0x6CBF441E);
            }
            if (func_80101E14(arg0, 0.63f)) {
                ml_vec3f_copy(sp24, arg0->position);
                ml_translateAngleDist(sp24, arg0->rotation[1], 400.0f);
                func_800F4CC0(character_getActiveIndex());
                func_800F82D4(character_getActiveIndex(), 0);
                func_800F7844(character_getActiveIndex(), (s32)sp24, 1620.0f, -4100.0f);
                inventory_addValue(0x40, 9999);
                inventory_addValue(0x41, 9999);
                inventory_addValue(0x42, 9999);
                inventory_addValue(0x43, 9999);
                inventory_addValue(0x44, 9999);
                inventory_addValue(0x46, 9999);
                inventory_addValue(0x47, 9999);
            }
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 1);
                _subaddieDll_entrypoint_4(arg0, 0);
            }
            break;
    }
}

s32 func_8080021C_chdingpot(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case 0x2E:
            func_80102424(arg0, 1);
            break;

        case 0x52:
            _gcdialogcamera_entrypoint_3(D_808005A4_chdingpot, arg0->scale);
            break;

        case 0xB:
            func_800F7F98(character_getActiveIndex(), 0);
            return 3;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808002B4_chdingpot(Actor* arg0, f32* arg1)
{
    DingPotSfx sfx = D_808005B4_chdingpot;

    if (func_80101E4C(arg0, arg1)) {
        if (arg0->unk5F == 0) {
            arg0->unk5F = _subaddieaudioquick_entrypoint_1(arg0, arg0->position);
        }
        func_800C301C(arg0->unk5F, sfx.id[rand_iBounded(0, 2)]);
        func_800C4350(arg0->unk5F, arg0->position, D_808005B8_chdingpot);
        func_800C3BDC(arg0->unk5F);
    }
}

s32 func_80800350_chdingpot(Actor* arg0)
{
    return _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)&D_808005C8_chdingpot, (s32)D_808004B0_chdingpot, 5);
}

void func_80800388_chdingpot(Actor* arg0)
{
    s32 player;
    f32 sp28[3];

    if (!flag_getValue(FLAG_1AC_UNK)) {
        return;
    }
    player = _plsu_entrypoint_3(arg0->unk0);
    if (player != character_getActiveIndex() || player == -1 || !character_includedInTransformMask(player, 0xB)) {
        return;
    }
    character_getCoords(player, sp28);
    if (ml_vec3f_distance_sq(arg0->position, sp28) < 10000.0f) {
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808005D8_chdingpot);
        _subaddieDll_entrypoint_4(arg0, 1);
        func_80102424(arg0, 3);
        func_800F82D4(player, 2);
        func_800F7F98(player, 1);
        _capod_entrypoint_13(arg0->unk0, NULL, 2, 0x10);
        func_800F4CEC(player, 0x60);
        func_800C9C04(0.5f, 0x15, 0x55F0);
    }
}
