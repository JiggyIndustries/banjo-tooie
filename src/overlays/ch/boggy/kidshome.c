#include "ch/boggy/kidshome.h"

void func_80800214_chboggykidshome(Actor* arg0);
s32 func_808002C0_chboggykidshome(Actor* arg0);
void func_80800300_chboggykidshome(Actor* arg0);

void func_80800068_chboggykidshome(Actor* arg0);
void func_808000DC_chboggykidshome(Actor* arg0);
void func_80800024_chboggykidshome(Actor* arg0);
s32 func_808000FC_chboggykidshome(Actor* arg0, s32 msg, s32 arg2);

s32 D_808003C0_chboggykidshome[10] = {1537, 0x12B50100, 1, 0x12B60200, 512, 0x12B60200, 1024, 0x12B60200, 0xFFFEDFFF, 0x120B0300};
s32 D_808003E8_chboggykidshome[8] = {513, 0x12B70100, 1537, 0x12B80200, 1024, 0x12B70100, 0xFFFEDFFF, 0x120B0300};
s32 D_80800408_chboggykidshome[6] = {1537, 0x12B90100, 1537, 0x12BA0200, 0xFFFEDFFF, 0x120B0300};
u32 D_80800420_chboggykidshome[6] = {0x0, 0x0, 0x4089999A, 0x2420000, 0x4089999A, 0x2420000};
u32 D_80800438_chboggykidshome[6] = {0x0, 0x0, 0x40133333, 0x2440000, 0x40133333, 0x2440000};
u32 D_80800450_chboggykidshome[6] = {0x0, 0x0, 0x409CCCCD, 0x2460000, 0x409CCCCD, 0x2460000};
ActorData D_80800468_chboggykidshome = {344, 1053, 0x759, 1, D_80800420_chboggykidshome, func_80800068_chboggykidshome,
    func_80105834, func_80101870, 0, 0, 1.0f, 0, 0, {{0, 288}}, func_808000DC_chboggykidshome,
    NULL, 0, 0, func_80800024_chboggykidshome, func_80107C2C, {{-32768, 1026}}, func_808000FC_chboggykidshome,
    0, 0};
ActorData D_808004B0_chboggykidshome = {344, 996, 0x75A, 1, D_80800438_chboggykidshome, func_80800068_chboggykidshome, func_80105834,
    func_80101870, 0, 0, 1.0f, 0, 0, {{0, 296}}, func_808000DC_chboggykidshome, NULL,
    0, 0, func_80800024_chboggykidshome, func_80107C2C, {{-32768, 1026}}, func_808000FC_chboggykidshome,
    0, 0};
ActorData D_808004F8_chboggykidshome = {344, 846, 0x75B, 1, D_80800450_chboggykidshome, func_80800068_chboggykidshome, func_80105834,
    func_80101870, 0, 0, 2.0f, 0, 0, {{0, 288}}, func_808000DC_chboggykidshome, NULL,
    0, 0, func_80800024_chboggykidshome, func_80107C2C, {{-32768, 1026}}, func_808000FC_chboggykidshome,
    0, 0};
f32 D_80800540_chboggykidshome[4] = {1.6e+02f, 1.4e+02f, 1.4e+02f, 7e+01f};
f32 D_80800550_chboggykidshome[4] = {1.6e+02f, 1.4e+02f, 1.4e+02f, 7e+01f};
f32 D_80800560_chboggykidshome[4] = {1.8e+02f, 1.4e+02f, 1.4e+02f, 8e+01f};
s32 D_80800570_chboggykidshome[4] = {0xB80000, 0x12C003B, 12, 0x63C0200};
s32 D_80800580_chboggykidshome[4] = {0xB90000, 0x12C003C, 12, 0x63C0200};
s32 D_80800590_chboggykidshome[4] = {0xBA0000, 0x12C003D, 12, 0x63C0200};
s16 D_808005A0_chboggykidshome[6] = {1344, 1067, 1368, 1369, 1367, 0};
f32 D_808005AC_chboggykidshome[4] = {0.6f, 0.72f, 0.86f, -1.0f};
s32 D_808005BC_chboggykidshome[4] = {0x21000D, 0xD900F3, 0x194E20, 0x5DC00000};
s32 D_808005CC_chboggykidshome[7] = {0x130486, 0xD00C0, 0xD90019, 0x6D607D00, 0x15000C, 0xCC0033, 0};
s32 D_808005E8_chboggykidshome[6] = {0x1305CA, 0xD00D9, 0xF30018, 0, 0, 0};

ActorData* chboggykidshome_entrypoint_0()
{
    return &D_80800468_chboggykidshome;
}
ActorData* chboggykidshome_entrypoint_1()
{
    return &D_808004B0_chboggykidshome;
}
ActorData* chboggykidshome_entrypoint_2()
{
    return &D_808004F8_chboggykidshome;
}
void func_80800024_chboggykidshome(Actor* arg0)
{
    if (!flag_getValue(FLAG_1CD_UNK) && !_glcutDll_entrypoint_20()) {
        actor_mark_delete(arg0);
    }
}

void func_80800068_chboggykidshome(Actor* arg0)
{
    if (arg0->unk70_10 == 1) {
        func_80800214_chboggykidshome(arg0);
    }
    _sudeflect_entrypoint_0(arg0->position, 100.0f, 50.0f, 0xA);
    _suexpression_entrypoint_10((u32*)_suexpression_entrypoint_20(arg0), arg0->unk0, 0);
    func_80800300_chboggykidshome(arg0);
}

void func_808000DC_chboggykidshome(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
s32 func_808000FC_chboggykidshome(Actor* arg0, s32 msg, s32 arg2)
{
    s32 expression;

    switch (msg) {
        case 0x2E:
            func_80102424(arg0, 1);
            break;

        case 0x95:
            expression = _suexpression_entrypoint_7(arg0, 1, func_808002C0_chboggykidshome(arg0));
            _suexpression_entrypoint_12((void*)expression, 60.0f, 20.0f);
            _suexpression_entrypoint_17(expression, 0x3E8);
            break;

        case 0x52:
            switch (arg0->unk6C_9) {
                case 0x41D:
                    _gcdialogcamera_entrypoint_3(D_80800540_chboggykidshome, arg0->scale);
                    break;
                case 0x3E4:
                    _gcdialogcamera_entrypoint_3(D_80800550_chboggykidshome, arg0->scale);
                    break;
                case 0x34E:
                    _gcdialogcamera_entrypoint_3(D_80800560_chboggykidshome, arg0->scale);
                    break;
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800214_chboggykidshome(Actor* arg0)
{
    switch (arg0->unk6C_9) {
        case 0x41D:
            _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)D_80800570_chboggykidshome, (s32)D_808003C0_chboggykidshome, 5);
            break;
        case 0x3E4:
            _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)D_80800580_chboggykidshome, (s32)D_808003E8_chboggykidshome, 4);
            break;
        case 0x34E:
            _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)D_80800590_chboggykidshome, (s32)D_80800408_chboggykidshome, 3);
            break;
    }
}

s32 func_808002C0_chboggykidshome(Actor* arg0)
{
    s32 id;

    id = arg0->unk6C_9;
    if (id == 0x41D) {
        return 0x3B;
    }
    if (id == 0x3E4) {
        return 0x3C;
    }
    return 0x3D;
}

void func_80800300_chboggykidshome(Actor* arg0)
{
    if (func_801022E4(arg0) == 0x246) {
        if (func_80101E14(arg0, 0.0f)) {
            func_800C4B7C(D_808005A0_chboggykidshome[rand_iBounded(0, 5)]);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808005BC_chboggykidshome);
        }
        if (func_80101E14(arg0, 0.5f)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808005CC_chboggykidshome);
        }
        if (func_80101E4C(arg0, D_808005AC_chboggykidshome)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808005E8_chboggykidshome);
        }
    }
}
