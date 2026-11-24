#include "ch/jigsawdance.h"

void func_808000F0_chjigsawdance(Actor* arg0);
void func_808000AC_chjigsawdance(Actor* arg0);
void func_80800000_chjigsawdance(Actor* arg0);

u32 D_80800460_chjigsawdance[10] = {0x0,      0x0,        0x40000000, 0x0,        0x3FC00000,
                                    0x760000, 0x3FC00000, 0x760000,   0x40A00000, 0x300000};
ActorData D_80800488_chjigsawdance = {104, 556, 0x60F, 1, D_80800460_chjigsawdance, func_808000F0_chjigsawdance, func_80105834,
    func_80101870, 0, 0, 0.0f, 0, 0, {{0, 4}}, func_808000AC_chjigsawdance, NULL,
    0, 0, func_80800000_chjigsawdance, func_80107C2C, {{-32768, 2}}, NULL, 0, 0};

void func_80800000_chjigsawdance(Actor* arg0)
{
    if (collectable_getSpecialColorIdx_DUPE((s32)arg0->unk50, TYPE_1_JIGGY) != -1) {
        arg0->unk6C_0 = func_800C8A98();
        func_800CF9E4((s32)arg0->unk50, 1, arg0->unk6C_0);
        func_800C8CB8(arg0->unk6C_0, arg0->position);
    } else {
        arg0->unk6C_0 = 0;
    }
}

void func_808000AC_chjigsawdance(Actor* arg0)
{
    if (arg0->unk6C_0) {
        func_800C8B84(arg0->unk6C_0);
        arg0->unk6C_0 = 0;
    }
}

void func_808000F0_chjigsawdance(Actor* arg0)
{
    AnimCtrl* playerAnctrl;
    AnimCtrl* anctrl;
    f32 position[3];

    if (arg0->unk6C_0) {
        if (func_80101F24(arg0) > 0.85f) {
            func_800C8B84(arg0->unk6C_0);
            arg0->unk6C_0 = 0;
        } else {
            func_8008FE94(7, position);
            func_800C8CB8(arg0->unk6C_0, position);
        }
    }
    switch (arg0->unk70_10) {
        case 1:
            break;

        case 2:
            func_8010D254(arg0->position);
            arg0->rotation[1] = func_80090010();
            playerAnctrl = func_8008FD20();
            anctrl = func_80104248(arg0);
            anctrl_setSmoothTransition(anctrl, 0);
            anctrl_setIndex(anctrl, anctrl_getIndex(playerAnctrl));
            anctrl_setStart(anctrl, anctrl_getAnimTimer(playerAnctrl));
            anctrl_setDuration(anctrl, 1000.0f);
            anctrl_start(anctrl);
            break;

        case 3:
            playerAnctrl = func_8008FD20();
            anctrl = func_80104248(arg0);
            anctrl_setSmoothTransition(anctrl, 0);
            anctrl_setStart(anctrl, anctrl_getAnimTimer(playerAnctrl));
            anctrl_setDuration(anctrl, 1000.0f);
            anctrl_start(anctrl);
            break;

        case 4:
            func_8010D254(arg0->position);
            arg0->rotation[1] = func_80090010();
            playerAnctrl = func_8008FD20();
            anctrl = func_80104248(arg0);
            anctrl_setSmoothTransition(anctrl, 0);
            anctrl_setStart(anctrl, anctrl_getAnimTimer(playerAnctrl));
            anctrl_setDuration(anctrl, 1000.0f);
            anctrl_start(anctrl);
            break;
    }
}

void chjigsawdance_entrypoint_0(Actor* arg0, s32 arg1)
{
    arg0->unk50 = arg1;
}

void chjigsawdance_entrypoint_1(Actor* arg0, s32 arg1)
{
    AnimCtrl* anctrl;

    switch (arg1) {
        case 3:
            if (arg0->unk70_10 == 1) {
                func_80101FDC(arg0, 2);
                anctrl_setPlaybackType(func_80104248(arg0), 1);
            }
            break;

        case 2:
            func_80101FDC(arg0, 3);
            break;

        case 1:
            func_80101FDC(arg0, 4);
            break;

        case 4:
            func_8010D254(arg0->position);
            arg0->rotation[1] = func_80090010();
            anctrl = func_80104248(arg0);
            anctrl_setSmoothTransition(anctrl, 0);
            anctrl_setStart(anctrl, anctrl_getAnimTimer(func_8008FD20()));
            anctrl_setDuration(anctrl, 1000.0f);
            anctrl_start(anctrl);
            break;

        case 5:
            if (arg0->unk6C_0) {
                func_800C8B84(arg0->unk6C_0);
                arg0->unk6C_0 = 0;
            }
            func_800FFA88(arg0->unk0);
            break;
    }
}

ActorData* chjigsawdance_entrypoint_2()
{
    return &D_80800488_chjigsawdance;
}
