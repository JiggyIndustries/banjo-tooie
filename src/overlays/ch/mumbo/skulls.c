#include "ch/mumbo/skulls.h"

void func_8080007C_chmumboskulls(Actor* arg0);

void func_8080002C_chmumboskulls(Actor *arg0);
void func_8080000C_chmumboskulls(Actor* arg0);
s32 func_80800034_chmumboskulls(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808000C0_chmumboskulls = {MARKER_158_GENERIC, PROP_463_MUMBO_SKULLS, 0xFFFF, 1, NULL, func_8080002C_chmumboskulls, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 1024}}, NULL, NULL, 0, 0, func_8080000C_chmumboskulls,
    actor_new, {{-32768, 11266}}, func_80800034_chmumboskulls, NULL};
u16 D_80800108_chmumboskulls[4] = {ASSET_648_MODEL_GGM_MUMBOS_SKULL, ASSET_8E0_MODEL_TDL_MUMBOS_SKULL, ASSET_8E1_MODEL_CCL_MUMBOS_SKULL_1, ASSET_867_MODEL_CCL_MUMBOS_SKULL_2};

ActorData* chmumboskulls_entrypoint_0(void)
{
    return &D_808000C0_chmumboskulls;
}
void func_8080000C_chmumboskulls(Actor* arg0)
{
    func_8010A800(arg0,1);
}

void func_8080002C_chmumboskulls(Actor *arg0) 
{
}

s32 func_80800034_chmumboskulls(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            func_8080007C_chmumboskulls(arg0);
            func_8010A63C(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_8080007C_chmumboskulls(Actor* arg0)
{
    s32 idx;

    idx = arg0->unk74_7 - 0x32;
    func_80103140(arg0, D_80800108_chmumboskulls[idx], 0);
}
