#include "ch/jigsawdance.h"

void chjigsawdance_update(Actor* arg0);
void func_808000AC_chjigsawdance(Actor* arg0);
void func_80800000_chjigsawdance(Actor* arg0);

ActorAnimation D_80800460_chjigsawdance[5] = {{0.0f, 0, 0}, {2.0f, 0, 0}, {1.5f, ASSET_76_ANIM_JIGSAW_DANCE_HOLD, 0}, {1.5f, ASSET_76_ANIM_JIGSAW_DANCE_HOLD, 0}, {5.0f, ASSET_30_ANIM_JIGSAW_DANCE_DANCE, 0}};
ActorData D_80800488_chjigsawdance = {MARKER_068_JIGSAW_DANCE, PROP_22C_JIGSAW_DANCE, ASSET_60F_MODEL_JIGGY_DANCE, 1, D_80800460_chjigsawdance, chjigsawdance_update, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{0, 4}}, func_808000AC_chjigsawdance, NULL,
    0, 0, func_80800000_chjigsawdance, actor_new, {{-32768, 2}}, NULL, NULL};

void func_80800000_chjigsawdance(Actor* arg0)
{
    if (collectable_getSpecialColorIdx_DUPE((s32)arg0->unk50, TYPE_1_JIGGY) != -1) {
        arg0->unk6C_0 = light_createNew();
        func_800CF9E4((s32)arg0->unk50, 1, arg0->unk6C_0);
        light_setPosition(arg0->unk6C_0, arg0->position);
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

// func_808000F0_chjigsawdance
void chjigsawdance_update(Actor* arg0)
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
            light_setPosition(arg0->unk6C_0, position);
        }
    }
    switch (arg0->unk70_10) {
        case 1:
            break;

        case 2:
            func_8010D254(arg0->position);
            arg0->rotation[1] = activePlayer_getYaw();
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
            arg0->rotation[1] = activePlayer_getYaw();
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
            arg0->rotation[1] = activePlayer_getYaw();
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
            actorMarker_mark_delete(arg0->unk0);
            break;
    }
}

ActorData* chjigsawdance_entrypoint_2(void)
{
    return &D_80800488_chjigsawdance;
}
