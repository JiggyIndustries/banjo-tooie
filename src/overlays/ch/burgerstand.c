#include "ch/burgerstand.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
} BurgerStandData;

#define BURGER_DATA(a) ((BurgerStandData*)(a)->actorData)

void func_808004DC_chburgerstand(Actor* arg0);
void func_808005AC_chburgerstand(Actor* arg0);
void func_808006B4_chburgerstand(Actor* arg0);
void func_80800754_chburgerstand(Actor* arg0);
void func_808007A0_chburgerstand(Actor* arg0, s32 arg1, s32 arg2);
void func_8080087C_chburgerstand(Actor* arg0, s32 arg1, s32 arg2);
void func_80800940_chburgerstand(Actor* arg0);

extern u8 boot_thread_stack[];
extern void _chdoor_entrypoint_0();
extern void _chdoor_entrypoint_1();
extern u8 D_8011A270[];

void func_808000C4_chburgerstand(Actor* arg0);
void func_80800284_chburgerstand(Actor* arg0);
void func_80800030_chburgerstand(Actor* arg0);
s32 func_808002A4_chburgerstand(Actor* arg0, s32 msg, s32 arg2);
void func_808009C4_chburgerstand(s32 arg0);
void func_808009CC_chburgerstand(Actor* arg0);
void func_80800A8C_chburgerstand(s32 arg0);
s32 func_80800AB8_chburgerstand(Actor* arg0, s32 msg, s32 arg2);

subaddiedialog_UnkStruct1 D_80800BC0_chburgerstand[5] = {{1, 4266, 1, 0}, {1, -1, 2, 0}, {0x200, 4357, 1, 0}, {0x200, -2, 2, 0}, {0xFFFEDFFF, 4624, 3, 0}};
u32 D_80800BE8_chburgerstand[10] = {0x0,      0x0,        0x41940000, 0xDC0001,   0x41940000,
                                    0xDC0001, 0x3FE00000, 0xDD0002,   0x41940000, 0xDC0001};
u32 D_80800C10_chburgerstand[6] = {0x0, 0x0, 0x3FE00000, 0xD90044, 0x3FE00000, 0xD90002};
int D_80800C28_chburgerstand[18] = {0x1B7032B,
                                    0x6AE0001,
                                    (u32) &D_80800BE8_chburgerstand,
                                    (u32) func_808000C4_chburgerstand,
                                    (u32) func_80105834,
                                    (u32) func_80101870,
                                    0x7D00000,
                                    0x0,
                                    0x0,
                                    0x40000160,
                                    (u32) func_80800284_chburgerstand,
                                    0x0,
                                    0x0,
                                    (u32) func_80800030_chburgerstand,
                                    (u32) func_80107C2C,
                                    (u32) ((u8 *) boot_thread_stack + 0x1F32),
                                    (u32) func_808002A4_chburgerstand,
                                    0x0};
ActorData D_80800C70_chburgerstand = {440, 812, 0x6AF, 1, D_80800C10_chburgerstand, func_80102EC0, func_80105834, func_80101870,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, func_808009C4_chburgerstand, func_80107C2C,
    {{-32752, 10258}}, NULL, 0, 0};
ActorData D_80800CB8_chburgerstand = {172, 815, 0x774, 1, NULL, _chdoor_entrypoint_0, func_80105834, func_80101870, 0,
    0, 0.0f, 0, 0, {{16384, 3072}}, NULL, NULL, 0, 0, func_808009CC_chburgerstand,
    func_80107C2C, {{-32768, 11266}}, _chdoor_entrypoint_1, 0, 0};
ActorData D_80800D00_chburgerstand = {835, 816, 0x760, 1, D_8011A270, _chswitch_entrypoint_6, func_80105834, func_80101870,
    0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, NULL, 0, 0, func_80800A8C_chburgerstand,
    func_80107C2C, {{-32768, 11282}}, func_80800AB8_chburgerstand, 0, 0};
u32 D_80800D48_chburgerstand[2] = {0x1303FF, 0};
f32 D_80800D50_chburgerstand[4] = {235.0f, 1.7e+02f, 1e+02f, 1.1e+02f};
u32 D_80800D60_chburgerstand[3] = {0x130430, 0xD0099, 0xB30000};
u32 D_80800D6C_chburgerstand[4] = {0x130449, 0xD00B3, 0xCC0016, 0x2EE00000};
u32 D_80800D7C_chburgerstand[3] = {0x130500, 0xD00F3, 0x10C0000};
u32 D_80800D88_chburgerstand[3] = {0x130502, 0xD00C0, 0xD90000};
u32 D_80800D94_chburgerstand[3] = {0x130503, 0xD00D9, 0xF30000};
u32 D_80800DA0_chburgerstand[3] = {0x130501, 0xD00F3, 0x10C0000};
u32 D_80800DAC_chburgerstand[3] = {0x3F1EB852, 0x3F266666, 0xBF800000};
u32 D_80800DB8_chburgerstand[5] = {0x3F051EB8, 0x3F0CCCCD, 0x3F3851EC, 0x3F400000, 0xBF800000};
u32 D_80800DCC_chburgerstand[4] = {0x3E4CCCCD, 0x3E77CED9, 0x3E99999A, 0xBF800000};
f32 D_80800DDC_chburgerstand[4] = {0.12f, 0.62f, 0.65f, -1.0f};
s32 D_80800DEC_chburgerstand[10] = {0x310001D, 0x9DD0016, 0x208001F, 0x50C05000, 0x220033, 0x4C00CC, 0x1000015, 153,
    0x2B0100, 0x1330000};
s32 D_80800E14_chburgerstand[7] = {0x9D0000, 0x1900050, 6, 0x7320200, 0, 0, 0};

ActorData* chburgerstand_entrypoint_0()
{
    return &D_80800C28_chburgerstand;
}
ActorData* chburgerstand_entrypoint_1()
{
    return &D_80800C70_chburgerstand;
}
ActorData* chburgerstand_entrypoint_2()
{
    return &D_80800CB8_chburgerstand;
}
ActorData* chburgerstand_entrypoint_3()
{
    return &D_80800D00_chburgerstand;
}
void func_80800030_chburgerstand(Actor* arg0)
{
    Actor* other;

    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 4);
    } else {
        arg0->unk64_16 = flag_getValue(FLAG_09F_UNK);
    }
    func_80103110(arg0, arg0->unk64_16);
    other = _subaddiefind_entrypoint_2(0x32F, 0);
    if (other) {
        ml_vec3f_copy(BURGER_DATA(arg0)->unk0, other->position);
        BURGER_DATA(arg0)->unk0[1] = arg0->position[1];
    }
}

void func_808000C4_chburgerstand(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 1)) {
        _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
        if (func_801022E4(arg0) != 0xDC || !func_80102320(arg0, 0.32f, 0.95f)) {
            _suexpression_entrypoint_18((s32)actor_getAdditionalMem(arg0, 1), 1);
        }
    }
    func_800F4EC8(character_getActiveIndex(), BURGER_DATA(arg0)->unk0, 300.0f, -10.0f, 260.0f);
    switch (arg0->unk70_10) {
        case 1:
            func_808004DC_chburgerstand(arg0);
            func_808005AC_chburgerstand(arg0);
            func_80800754_chburgerstand(arg0);
            break;

        case 2:
            func_808004DC_chburgerstand(arg0);
            func_808005AC_chburgerstand(arg0);
            break;

        case 3:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800D48_chburgerstand, 0.7f);
            if (func_80101DDC(arg0)) {
                inventory_addValue(0x4B, 5 - inventory_getValue(0x4B));
                func_800FC660(0xE);
                func_80102424(arg0, 1);
                func_800FFA88(arg0->unk3C);
                arg0->unk3C = NULL;
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x10FE, 6, arg0->position, 0x51);
            }
            break;

        case 4:
            func_808004DC_chburgerstand(arg0);
            func_808005AC_chburgerstand(arg0);
            break;
    }
}

void func_80800284_chburgerstand(Actor* arg0)
{
    func_80800720_chburgerstand(arg0);
}

s32 func_808002A4_chburgerstand(Actor* arg0, s32 msg, s32 arg2)
{
    s32 id;

    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_808007A0_chburgerstand(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            break;

        case 0x2F:
            func_8080087C_chburgerstand(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            break;

        case 0x32:
            func_80090734(2, arg0->position);
            break;

        case 0x3D:
            func_80800940_chburgerstand(arg0);
            break;

        case 0x52:
            _gcdialogcamera_entrypoint_3(D_80800D50_chburgerstand, arg0->scale);
            break;

        case 0xA:
            arg0->unk64_16 = TRUE;
            func_80102424(arg0, 2);
            func_80101EE4(arg0, 0.0f);
            func_80103110(arg0, 1);
            if (arg0->unk3C != NULL) {
                func_80106790(arg0->unk3C)->unk64_16 = arg0->unk64_16;
            }
            _capod_entrypoint_13(arg0->unk0, NULL, 0x11, 0x30);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x10DF, 4, arg0->position, 0x50);
            break;

        case 0x29:
            func_808006B4_chburgerstand(arg0);
            break;

        case 0x2A:
            func_80800720_chburgerstand(arg0);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            if (!inventory_getValue(0x4B)) {
                func_80108B04(arg0, 0);
            }
            break;

        case 0xB8:
            id = arg2 & 0xFFFF;
            switch (id) {
                default:
                    return FALSE;

                case 1:
                    return (arg0->unk3C != NULL) ? 0x10AB : 0x10AC;

                case 2:
                    return (arg0->unk3C != NULL) ? 0x1106 : 0x1107;
            }

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808004DC_chburgerstand(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800D7C_chburgerstand, 0.02f);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800D88_chburgerstand, 0.04f);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800D94_chburgerstand, 0.11f);
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80800D60_chburgerstand, D_80800DAC_chburgerstand);
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80800D6C_chburgerstand, D_80800DB8_chburgerstand);
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80800DA0_chburgerstand, D_80800DCC_chburgerstand);
}

void func_808005AC_chburgerstand(Actor* arg0)
{
    f32 pos[3];
    s32 handle;

    if (func_80101E4C(arg0, D_80800DDC_chburgerstand) && _subaddieskeleton_entrypoint_3(arg0->unk0, 4, pos)) {
        pos[1] -= 30.0f;
        handle = func_800BABB8(0, pos, NULL, arg0->scale, D_80800DEC_chburgerstand);
        func_800BA994((unkStruct800BA198*)handle, 0x2D, arg0->rotation[1] - 50.0f, arg0->scale * 10.0f, 0x3C, arg0->rotation[1] + 50.0f, arg0->scale * 20.0f);
        func_800BA22C(handle, 3);
    }
}

void func_808006B4_chburgerstand(Actor* arg0)
{
    if (!actor_getAdditionalMem(arg0, 1)) {
        _suexpression_entrypoint_7(arg0, 1, 0x50);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 50.0f, 20.0f);
        _suexpression_entrypoint_17((s32)actor_getAdditionalMem(arg0, 1), 1000);
    }
}

void func_80800720_chburgerstand(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
void func_80800754_chburgerstand(Actor* arg0)
{
    if (_subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)D_80800E14_chburgerstand, (s32)D_80800BC0_chburgerstand, 5)) {
        func_80090734(1, arg0->position);
    }
}

void func_808007A0_chburgerstand(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case 0x10DF:
            _capod_entrypoint_14();
            func_80102424(arg0, 1);
            break;

        case 0x10FE:
            func_8008FC9C(0);
            func_80102424(arg0, 1);
            break;

        default:
            if (arg0->unk3C != NULL && _subaddiedialog_entrypoint_9(arg0, arg1, D_80800BC0_chburgerstand, 5) == 2) {
                func_80102424(arg0, 3);
                func_80102424(func_80106790(arg0->unk3C), 2);
            } else {
                func_80102424(arg0, 1);
                func_80090708(0);
            }
            break;
    }
}

void func_8080087C_chburgerstand(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 target[3];
    f32 playerPos[3];
    s32 pad[2];

    if (arg0->unk3C != NULL && _subaddiedialog_entrypoint_9(arg0, arg1, D_80800BC0_chburgerstand, 5) == 2) {
        func_8010D254(playerPos);
        ml_vec3f_copy(target, arg0->position);
        ml_translateAngleDist(target, arg0->rotation[1], 340.0f);
        if (ml_vec3f_distance(playerPos, target) > 50.0f) {
            func_80090708(0);
            func_8008F8B0();
            func_8008F904(func_8010D5DC, (s32)arg0->unk0);
            func_8008F990((s32)target, 170.0f);
        }
    }
}

void func_80800940_chburgerstand(Actor* arg0)
{
    Actor* other;
    s32 color[3];

    other = func_801084B0(0x32C, &arg0);
    func_80102FDC(other, arg0->scale);
    _subaddiefade_entrypoint_9(arg0, color);
    _subaddiefade_entrypoint_11(other, color);
    arg0->unk3C = other->unk0;
    other->unk64_16 = arg0->unk64_16;
}

void func_808009C4_chburgerstand(s32 arg0) 
{
}
void func_808009CC_chburgerstand(Actor* arg0)
{
    s32 flag;

    if (map_getCurrent() == MAP_124_WW_SAUCER_OF_PERIL) {
        func_8010A624(arg0);
    }
    arg0->position[1] -= 225.0f;
    if (_glcutDll_entrypoint_20()) {
        flag = -1;
        func_80101FDC(arg0, 4);
    } else {
        flag = FLAG_09F_UNK;
    }
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 225.0f, 0x20, flag)) {
        _chdoormake_entrypoint_5(arg0, 2.0f);
        _chdoormake_entrypoint_5(arg0, 2.0f);
        _chdoormake_entrypoint_8(arg0, 3);
    }
}

void func_80800A8C_chburgerstand(s32 arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG_09F_UNK);
    _chswitch_entrypoint_9(arg0);
}

s32 func_80800AB8_chburgerstand(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case 7:
            event_sendToActorsOfType(0x32F, 7, 0);
            event_sendToActorsOfType(0x32B, 0xA, 0);
            break;

        default:
            return _chswitch_entrypoint_10(arg0, msg, arg2);
    }
    return TRUE;
}
