#include "ch/bobpanel.h"

void func_80800000_chbobpanel(Actor* arg0);
s32 func_8080004C_chbobpanel(Actor* arg0, s32 arg1, s32 arg2);

ActorData D_808000C0_chbobpanel = {344, 1330, 0x8C8, 1, NULL, func_80800000_chbobpanel, func_80105834, func_801018A4,
    0, 0, 0.0f, 0, 0, {{0, 4096}}, NULL, func_80108ED0, 0, 0, NULL, func_80107C2C,
    {{-32768, 1026}}, func_8080004C_chbobpanel, NULL};

void func_80800000_chbobpanel(Actor* arg0)
{
    _sudeflect_entrypoint_1(arg0->position, func_80103EF4(arg0), 0.0f, func_80103EAC(arg0), 0x1E);
}

s32 func_8080004C_chbobpanel(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x1F)
    {
        func_801015D0(arg0);
        func_800DF744(2, 3);
        func_800DF744(3, 1);
        func_800DF744(4, 1);
        return 1;
    }
    return 0;
}
ActorData* chbobpanel_entrypoint_0(void)
{
    return &D_808000C0_chbobpanel;
}
