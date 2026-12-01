#include "ch/bobpanel.h"

void func_80800000_chbobpanel(Actor* arg0);
s32 func_8080004C_chbobpanel(Actor* arg0, s32 arg1, s32 arg2);

ActorData D_808000C0_chbobpanel = {MARKER_158_GENERIC, PROP_532_BOB_PANEL, ASSET_8C8_MODEL_BOB_CONTROL, 1, NULL, func_80800000_chbobpanel, func_80105834, actor_drawWithPreDrawEvent,
    0, 0, 0.0f, 0, 0, {{0, 4096}}, NULL, func_80108ED0, 0, 0, NULL, actor_new,
    {{-32768, 1026}}, func_8080004C_chbobpanel, NULL};

void func_80800000_chbobpanel(Actor* arg0)
{
    _sudeflect_entrypoint_1(arg0->position, func_80103EF4(arg0), 0.0f, func_80103EAC(arg0), 0x1E);
}

s32 func_8080004C_chbobpanel(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == EVENT_1F_ACTOR_PRE_DRAW)
    {
        actor_predrawMethod(arg0);
        modelRender_setAppendageVisibility(2, 3);
        modelRender_setAppendageVisibility(3, 1);
        modelRender_setAppendageVisibility(4, 1);
        return 1;
    }
    return 0;
}
ActorData* chbobpanel_entrypoint_0(void)
{
    return &D_808000C0_chbobpanel;
}
