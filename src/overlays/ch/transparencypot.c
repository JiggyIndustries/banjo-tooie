#include "ch/transparencypot.h"

void func_80800148_chtransparencypot(Actor* arg0, s32 arg1);


void func_808000B8_chtransparencypot(Actor* arg0);
void func_8080000C_chtransparencypot(Actor* arg0);
s32 func_80800104_chtransparencypot(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808001B0_chtransparencypot = {
    MARKER_158_GENERIC, PROP_2BB_TRANSPARENCY_POT, ASSET_6A6_MODEL_TRANSPARENCY_POT, 1, NULL, func_808000B8_chtransparencypot, func_80105834, actor_draw, 0, 0,
    0.0f, 0, 0, {{0, 256}}, NULL, func_80108ED0, 0, 0, func_8080000C_chtransparencypot,
    actor_new, {{-0x8000, 25600}}, func_80800104_chtransparencypot, NULL
};
s16 D_808001F8_chtransparencypot[12] = {19, SFX_65F_TRANSPARENCY_POT_TOUCH, 22, 28000, 0, 0, 0, 0, 0, 0, 0, 0};

ActorData* chtransparencypot_entrypoint_0(void)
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
    sfx_playCommandList(arg0->position, D_808001F8_chtransparencypot);
    func_8080001C_chtransparencypot(arg0, 2);
}
