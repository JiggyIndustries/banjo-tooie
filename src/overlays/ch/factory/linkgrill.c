#include "ch/factory/linkgrill.h"

extern void _bsbtrot_entrypoint_10();
extern void _chdoor_entrypoint_0();
extern void _chdoor_entrypoint_1();

void func_80800000_chfactorylinkgrill(Actor* arg0);
s32 func_8080006C_chfactorylinkgrill(Actor* arg0, s32 msg, s32 arg2);
void func_80800124_chfactorylinkgrill(Actor* arg0);
s32 func_80800150_chfactorylinkgrill(Actor* arg0, s32 msg, s32 arg2);
void func_808001B0_chfactorylinkgrill(Actor* arg0);

s32 D_80800200_chfactorylinkgrill = 0x1D09DD;
s32 D_80800204_chfactorylinkgrill[16] = {0x2B0600, 0x8000022, 0x2000280, 0x6000800,
    0x150000, 0x260019, 7, 0x2CFFEC, 0x14FFEC, 0x140028, 0x140020, 0x60606080, 0xAFFEC,
    0xFFCEFFEC, 0x140032, 0x140000};
s32 D_80800244_chfactorylinkgrill = 0x1304A0;
s32 D_80800248_chfactorylinkgrill[2] = {0x166D60, 0};
int D_80800250_chfactorylinkgrill[18] = {0x11C03E8,
                                         0x8810001,
                                         0x0,
                                         0x0,
                                         (u32) func_80105834,
                                         (u32) func_80101870,
                                         0x0,
                                         0x0,
                                         0x0,
                                         0x40000C00,
                                         0x0,
                                         (u32) func_80108ED0,
                                         0x0,
                                         (u32) func_80800000_chfactorylinkgrill,
                                         (u32) func_80107C2C,
                                         (u32) _bsbtrot_entrypoint_10,
                                         (u32) func_8080006C_chfactorylinkgrill,
                                         0x0};
ActorData D_80800298_chfactorylinkgrill = {835, 1009, 0x889, 1, (void *)0x8011A220, _chswitch_entrypoint_6, func_80105834,
    func_80101870, 0, 0, 0.0f, 0, 0, {{16384, 2056}}, NULL, func_80108ED0, 0, 0,
    func_80800124_chfactorylinkgrill, func_80107C2C, {{-32760, 11282}}, func_80800150_chfactorylinkgrill,
    0, 0};
ActorData D_808002E0_chfactorylinkgrill = {172, 1018, 0x887, 1, (void *)0x8011A220, _chdoor_entrypoint_0, func_80105834, func_80101870,
    0x9C4, 0, 0.0f, 0, 0, {{16384, 3072}}, NULL, NULL, 0, 0, func_808001B0_chfactorylinkgrill,
    func_80107C2C, {{-32760, 9234}}, _chdoor_entrypoint_1, 0, 0};

void func_80800000_chfactorylinkgrill(Actor* arg0)
{
    arg0->unk79_4 = _gccubesearch_entrypoint_10(0x3E8, arg0->unk6C_21);
    if (flag_getValue(arg0->unk79_4 + FLAG_1C0_UNK)) {
        actor_mark_delete(arg0);
    }
}

s32 func_8080006C_chfactorylinkgrill(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case 0x40:
            flag_setValueTrue(arg0->unk79_4 + FLAG_1C0_UNK);
            _chskeletonexplode_entrypoint_7(arg0, arg0->position);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800244_chfactorylinkgrill);
            func_800BBCB8(arg0->position, arg0->position, 1.0f, 5, &D_80800200_chfactorylinkgrill);
            return TRUE;

        case 0xF:
            actor_mark_delete(arg0);
            return TRUE;
    }
    return FALSE;
}

ActorData* chfactorylinkgrill_entrypoint_0()
{
    return &D_80800250_chfactorylinkgrill;
}
void func_80800124_chfactorylinkgrill(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG_1D9_UNK);
    _chswitch_entrypoint_9(arg0);
}

s32 func_80800150_chfactorylinkgrill(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == 7) {
        event_sendToActorsOfType(0x3FA, 7, 0);
    }
    return _chswitch_entrypoint_10(arg0, msg, arg2);
}

ActorData* chfactorylinkgrill_entrypoint_1()
{
    return &D_80800298_chfactorylinkgrill;
}

void func_808001B0_chfactorylinkgrill(Actor* arg0)
{
    _chdoormake_entrypoint_0(arg0, -90.0f, 0, FLAG_1D9_UNK);
    _chdoormake_entrypoint_5(arg0, 1.5f);
    _chdoormake_entrypoint_8(arg0, 2);
}

ActorData* chfactorylinkgrill_entrypoint_2()
{
    return &D_808002E0_chfactorylinkgrill;
}
