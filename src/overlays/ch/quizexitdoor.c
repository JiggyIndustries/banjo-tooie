#include "ch/quizexitdoor.h"

void func_80800000_chquizexitdoor(Actor* arg0);
void func_80800124_chquizexitdoor(Actor *arg0);
s32 func_8080012C_chquizexitdoor(Actor* arg0, s32 arg1, s32 arg2);

ActorData D_80800190_chquizexitdoor = {MARKER_158_GENERIC, PROP_4CD_QUIZ_EXIT_DOOR, ASSET_94E_MODEL_CK_TOWER_OF_TRAGEDY_EXIT_DOOR, 1, NULL, func_80800000_chquizexitdoor, func_80105834, actor_draw,
    0, 0, 0.0f, FLAG_440_CK_TOWER_OF_TRAGEDY_EXIT_DOOR_OPEN, 0, {{0, 0}}, func_80800124_chquizexitdoor, NULL, 0, 0, NULL,
    actor_new, {{-32768, 1026}}, func_8080012C_chquizexitdoor, NULL};

void func_80800000_chquizexitdoor(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 1:
            func_80103110(arg0, 0);
            break;
        case 2:
            if (timer_reachedZero_dupe(&arg0->unk58)) {
                flag_setValueTrue(FLAG_440_CK_TOWER_OF_TRAGEDY_EXIT_DOOR_OPEN);
                actor_mark_delete(arg0);
            }
            arg0->alpha = ml_map_f(arg0->unk58, 2.0f, 0.0f, 255.0f, 0.0f);
            break;
    }
}

void func_80800124_chquizexitdoor(Actor *arg0) 
{
}
s32 func_8080012C_chquizexitdoor(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == EVENT_07_ACTIVATE) {
        arg0->unk58 = 2.0f;
        func_80101FDC(arg0, 2);
        func_80103110(arg0, 1);
        return TRUE;
    }
    return FALSE;
}

ActorData* chquizexitdoor_entrypoint_0(void)
{
    return &D_80800190_chquizexitdoor;
}
