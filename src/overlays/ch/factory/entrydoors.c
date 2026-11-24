#include "ch/factory/entrydoors.h"

typedef struct {
    u8 pad0[0x1C];
    f32 unk1C;
} EntryDoorsData;

#define ENTRYDOORS_DATA(a) ((EntryDoorsData*)(a)->actorData)

void func_80800000_chfactoryentrydoors(Actor* arg0);
s32 func_808000CC_chfactoryentrydoors(Actor* arg0, s32 msg, s32 arg2);
void func_808001A0_chfactoryentrydoors(Actor* arg0);
void func_8080014C_chfactoryentrydoors(Actor* arg0);
s32 func_808001F0_chfactoryentrydoors(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808002B0_chfactoryentrydoors = {172, 1163, 0x971, 1, NULL, _chdoor_entrypoint_0, func_80105834, func_80101870, 0,
    0, 0.0f, 0, 0, {{0, 3072}}, NULL, NULL, 0, 0, func_80800000_chfactoryentrydoors,
    func_80107C2C, {{-32768, 9218}}, func_808000CC_chfactoryentrydoors, 0, 0};
s32 D_808002F8_chfactoryentrydoors[38] = {0x510001D, 0x9DD002B, 0x2000300, 0x220180, 0x2000480, 0x6000015, 38, 0x190000, 0x7002D,
    0x320064, 0x20A7A7, 0xA7C0000A, 0xFF9C0019, 0xFF9C0064, 0x4B0064, 0x51A0110,
    0x1D0973, 0x1BFCE0, 0xFD44002E, 0xD7012C, 0x32000F5, 0x14A03E8, 0x160002, 0x2100E6,
    0, 0x27012C, 0x12C012C, 0x12C0025, 0x1000100, 0x150000, 0xE6002B, 0xA000A00,
    0x400A6, 0x70006, 0x30417, 0x3A980008, 0xE60100, 0x11A0000};
u8 D_80800390_chfactoryentrydoors[16] = {0, 0x13, 4, 0x13, 0, 0xA, 0, 0xE6, 0, 0x16, 0x6D, 0x60, 0, 2, 0, 0};
ActorData D_808003A0_chfactoryentrydoors = {344, 1243, 0x973, 1, NULL, func_808001A0_chfactoryentrydoors, func_80105834, func_80101870,
    0, 0, 0.0f, 0x397, 0, {{0, 0}}, NULL, NULL, 0, 0, func_8080014C_chfactoryentrydoors,
    func_80107C2C, {{-32768, 11266}}, func_808001F0_chfactoryentrydoors, 0, 0};

void func_80800000_chfactoryentrydoors(Actor* arg0)
{
    f32 var_f0;
    s32 var_a3;

    if (_sujiggy_entrypoint_20(5)) {
        flag_setValueTrue(FLAG_397_PROGRESS_OPENED_WORLD_GI);
    }
    if (cheat_isActive(0xB) && !_glcutDll_entrypoint_19(0x7F)) {
        var_a3 = -1;
        func_80101FDC(arg0, 4);
    } else {
        var_a3 = FLAG_397_PROGRESS_OPENED_WORLD_GI;
    }
    if (arg0->unk74_7 == 0x33) {
        var_f0 = -75.0f;
    } else {
        var_f0 = 75.0f;
    }
    _chdoormake_entrypoint_0(arg0, var_f0, 0, var_a3);
    _chdoormake_entrypoint_8(arg0, 1);
    _chdoormake_entrypoint_5(arg0, 0.0f);
}

s32 func_808000CC_chfactoryentrydoors(Actor* arg0, s32 msg, s32 arg2)
{
    s32 id;

    if (msg == 0x95) {
        id = (arg0->unk74_7 == 0x33) ? 0x971 : 0x972;
        func_80103140(arg0, (u16)id, arg0->unk0->unk16);
    }
    return _chdoor_entrypoint_1(arg0, msg, arg2);
}

ActorData* chfactoryentrydoors_entrypoint_0()
{
    return &D_808002B0_chfactoryentrydoors;
}
void func_8080014C_chfactoryentrydoors(Actor* arg0)
{
    if ((flag_getValue(FLAG_397_PROGRESS_OPENED_WORLD_GI) || cheat_isActive(0xB)) && !_glcutDll_entrypoint_19(0x7F)) {
        actor_mark_delete(arg0);
    }
}

void func_808001A0_chfactoryentrydoors(Actor* arg0)
{
    if (timer_reachedZero_dupe(&arg0->unk58)) {
        event_sendToActorsOfType(0x48B, 7, ENTRYDOORS_DATA(arg0)->unk1C);
        actor_mark_delete(arg0);
    }
}

s32 func_808001F0_chfactoryentrydoors(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == 7) {
        func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_808002F8_chfactoryentrydoors);
        func_800C4AF0(arg0->position, D_80800390_chfactoryentrydoors);
        arg0->unk64_16 = FALSE;
        arg0->unk58 = 2.0f;
        func_80103110(arg0, 1);
        ENTRYDOORS_DATA(arg0)->unk1C = arg2;
        return TRUE;
    }
    return FALSE;
}

ActorData* chfactoryentrydoors_entrypoint_1()
{
    return &D_808003A0_chfactoryentrydoors;
}
