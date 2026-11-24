#include "ch/LagoonInnBlockedWall.h"

extern void _bsbtrot_entrypoint_8();

void func_80800000_chLagoonInnBlockedWall(Actor* arg0);
void func_808000C0_chLagoonInnBlockedWall(Actor* arg0);
s32 func_808000E0_chLagoonInnBlockedWall(Actor* arg0, s32 msg, s32 arg2);
s32 func_80800398_chLagoonInnBlockedWall(Actor* arg0, s32 msg, s32 arg2);

s32 D_80800400_chLagoonInnBlockedWall[27] = {0x610001D, 0x9DD002B, 0x2000300, 0x220180, 0x2000480, 0x6000015, 38, 0x190000, 0x7002D,
    0x320064, 0x20DEA7, 0x71C0000A, 0xFF9C0019, 0xFF9C0064, 0x4B0064, 0x61A1910,
    0x1D06A0, 0x14002D, 0x1900258, 0x1BFCE0, 0xFDA80022, 0xB300CC, 0xB300B3, 0x1E0032,
    0x32000D, 0x4B191A, 0};
s32 D_8080046C_chLagoonInnBlockedWall[5] = {0x130413, 0xA00E6, 0x166D60, 0x11964, 0x19640000};
ActorData D_80800480_chLagoonInnBlockedWall = {172, 1160, 0x8EF, 1, NULL, func_80800000_chLagoonInnBlockedWall, func_80105834,
    func_80101870, 0, 0, 0.0f, 0x3A9, 0, {{0, 1024}}, NULL, func_80108ED0, 0, 0,
    func_808000C0_chLagoonInnBlockedWall, func_80107C2C, {{-32760, 11266}}, func_808000E0_chLagoonInnBlockedWall,
    0, 0};
s32 D_808004C8_chLagoonInnBlockedWall[19] = {0x2CFE5C, 0x19AFE5C, 0x1E0035C, 0x1E0001B, 0xFB50FC18, 0x1EFFEC, 0x140024, 0x350063,
    0x2A0000, 0x200CC, 0x1330015, 89, 0x160004, 0x1D09EA, 0x190001, 0x60027, 0xFED4FED4,
    0x12C012C, 0};
s32 D_80800514_chLagoonInnBlockedWall[5] = {0x130413, 0xD00E6, 0x1000001, 0x3E81964, 0};
s32 D_80800528_chLagoonInnBlockedWall[9] = {0xC0050, 0x230300, 0x2B0180, 0x1A60015, 0xB300CC, 0x1D09BB, 0x180000, 0x90C00, 0xC000000};
s32 D_8080054C_chLagoonInnBlockedWall[9] = {0x1D06A3, 0x14002D, 0x2580320, 0x220066, 0x800033, 0x4C001E, 0x140014, 0xD003C, 0};
u32 D_80800570_chLagoonInnBlockedWall[20] = {0x3760491,
                                             0x6AA0001,
                                             0x0,
                                             (u32) func_80102EC0,
                                             (u32) func_80105834,
                                             (u32) func_80101870,
                                             0x0,
                                             0x0,
                                             0x3A90000,
                                             0x800,
                                             0x0,
                                             (u32) func_80108ED0,
                                             0x0,
                                             0x0,
                                             (u32) func_80107C2C,
                                             (u32) _bsbtrot_entrypoint_8,
                                             (u32) func_80800398_chLagoonInnBlockedWall,
                                             0x0,
                                             0x0,
                                             0x0};

void func_80800000_chLagoonInnBlockedWall(Actor* arg0)
{
    f32 sp24[3];

    switch (arg0->unk70_10) {
        case 3:
            if (timer_reachedZero(&arg0->unk58)) {
                ml_vec3f_copy(sp24, arg0->position);
                ml_translateAngleDist(sp24, arg0->rotation[1], -100.0f);
                _chexploder_entrypoint_3(arg0, sp24, 3);
                flag_setValueTrue(FLAG_3A9_PHYSICAL_JRL_SecretWallDestroyed);
            }
            break;
        case 2:
            if (timer_reachedZero(&arg0->unk58)) {
                func_800F82D4(character_getActiveIndex(), 0);
                _glcutDll_entrypoint_6(0x1A7, 0x32);
                actor_mark_delete(arg0);
            }
            break;
    }
}

void func_808000C0_chLagoonInnBlockedWall(Actor* arg0)
{
    func_8010A63C(arg0);
}

s32 func_808000E0_chLagoonInnBlockedWall(Actor* arg0, s32 msg, s32 arg2)
{
    f32 sp34[3];

    switch (msg) {
        case 0x49:
            if (_glcutDll_entrypoint_19(0x32)) {
                arg0->unk58 = 0.4f;
                func_80103110(arg0, 1);
                func_80101FDC(arg0, 3);
                _capod_entrypoint_13(arg0->unk0, NULL, 0x1C, 0x910);
                return TRUE;
            }
            break;
        case 5:
            actor_disableCollision(arg0);
            ml_vec3f_copy(sp34, arg0->position);
            ml_translateAngleDist(sp34, arg0->rotation[1], 100.0f);
            _chexploder_entrypoint_3(arg0, sp34, 3);
            func_800F8300(character_getActiveIndex(), 2, arg0->position);
            return TRUE;
        case 0x90:
            if (map_getCurrent() == MAP_ED_JRL_JOLLYS) {
                func_80101FDC(arg0, 2);
                func_80103110(arg0, 1);
                arg0->unk58 = 0.8f;
            } else {
                actor_mark_delete(arg0);
            }
            func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_80800400_chLagoonInnBlockedWall);
            func_800C4AF0(arg0->position, D_8080046C_chLagoonInnBlockedWall);
            return TRUE;
    }
    return FALSE;
}

ActorData* chLagoonInnBlockedWall_entrypoint_0()
{
    return &D_80800480_chLagoonInnBlockedWall;
}
void func_8080025C_chLagoonInnBlockedWall(Actor* arg0, s32 arg1)
{
    f32 sp34[3];

    ml_vec3f_copy(sp34, arg0->position);
    sp34[1] += 80.0f;
    func_800BBCB8(sp34, NULL, arg0->scale * 1.2f, 8, D_80800528_chLagoonInnBlockedWall);
    func_800BBCB8(sp34, NULL, arg0->scale * 1.2f, 0x10, D_808004C8_chLagoonInnBlockedWall);
    func_800BBCB8(sp34, sp34, arg0->scale, 0xF, D_8080054C_chLagoonInnBlockedWall);
    func_80109704(arg0, 8, -0x28, 0xC8, 1.85f, 0xB4, 0x3C, 0x50);
    _subaddieaudioquick_entrypoint_2(arg0, sp34, D_80800514_chLagoonInnBlockedWall);
    actor_mark_delete(arg0);
    event_sendToActorsOfType(0x488, 5, 0);
}

s32 func_80800398_chLagoonInnBlockedWall(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == 0x40) {
        func_8080025C_chLagoonInnBlockedWall(arg0, *(s32*)&arg2);
        return TRUE;
    }
    return FALSE;
}

ActorData* chLagoonInnBlockedWall_entrypoint_1()
{
    return &D_80800570_chLagoonInnBlockedWall;
}
