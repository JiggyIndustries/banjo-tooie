#include "ch/transparencypot.h"

void func_80800148_chtransparencypot(Actor* arg0, s32 arg1);

extern u8 boot_thread_stack[];

void func_808000B8_chtransparencypot(Actor* arg0);
void func_8080000C_chtransparencypot(Actor* arg0);
s32 func_80800104_chtransparencypot(Actor* arg0, s32 msg, s32 arg2);

int D_808001B0_chtransparencypot[18] = {0x15802BB,
                                        0x6A60001,
                                        0x0,
                                        (u32) func_808000B8_chtransparencypot,
                                        (u32) func_80105834,
                                        (u32) func_80101870,
                                        0x0,
                                        0x0,
                                        0x0,
                                        0x100,
                                        0x0,
                                        (u32) func_80108ED0,
                                        0x0,
                                        (u32) func_8080000C_chtransparencypot,
                                        (u32) func_80107C2C,
                                        (u32) ((u8 *) boot_thread_stack + 0x1F20),
                                        (u32) func_80800104_chtransparencypot,
                                        0x0};
s32 D_808001F8_chtransparencypot[6] = {0x13065F, 0x166D60, 0, 0, 0, 0};

ActorData* chtransparencypot_entrypoint_0()
{
    return &D_808001B0_chtransparencypot;
}
void func_8080000C_chtransparencypot(Actor* arg0)
{
    arg0->scale = 0.5f;
}

void func_8080001C_chtransparencypot(Actor* arg0, s32 state)
{
    f32 time;

    switch (state)
    {
    case 2:
        arg0->unk64_16 = 0;
        actor_disableCollision(arg0);
        time = arg0->rotation[1] * rand_fBounded(0.5f, 1.0f);
        arg0->unk58 = time;
        break;
    case 1:
        arg0->unk64_16 = 1;
        actor_enableCollision(arg0);
        _subaddiefade_entrypoint_2(arg0);
        break;
    }
    func_80101FDC(arg0, state);
}

void func_808000B8_chtransparencypot(Actor* arg0)
{
    if ((arg0->unk70_10 == 2) && timer_reachedZero(&arg0->unk58))
    {
        func_8080001C_chtransparencypot(arg0, 1);
    }
}

s32 func_80800104_chtransparencypot(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg)
    {
    case EVENT_3E_ACTOR_TOUCHED:
        func_80800148_chtransparencypot(arg0, (*(Unk80132ED0**)&arg2)->unk18_5);
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

void func_80800148_chtransparencypot(Actor* arg0, s32 arg1)
{
    f32 angle;

    angle = arg0->rotation[1];
    func_800F7C0C(arg1, 0x67, angle);
    _fxsparkle_entrypoint_1(arg0->position, 2);
    func_800C4AF0(arg0->position, D_808001F8_chtransparencypot);
    func_8080001C_chtransparencypot(arg0, 2);
}
