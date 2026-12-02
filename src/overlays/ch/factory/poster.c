#include "ch/factory/poster.h"

void func_8080005C_chfactoryposter(Actor* arg0);
void func_8080000C_chfactoryposter(Actor* arg0);

ActorData D_80800110_chfactoryposter = {MARKER_158_GENERIC, PROP_4ED_GI_POSTER, 0, 1, NULL, func_8080005C_chfactoryposter, func_80105834, actor_draw,
    0x12C, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, func_8080000C_chfactoryposter,
    actor_new, {{-32768, 1026}}, NULL, NULL};
s16 D_80800158_chfactoryposter[4] = {19, SFX_484_SWOOSH, 0, 0};

ActorData* chfactoryposter_entrypoint_0(void)
{
    return &D_80800110_chfactoryposter;
}

void func_8080000C_chfactoryposter(Actor* arg0)
{
    if (flag_getValue(FLAG_03D_GI_WORKERS_QUARTERS_POSTER_PASSED) != 0)
    {
        func_800BF744(2, 2);
        actor_mark_delete(arg0);
        return;
    }
    func_800BF744(2, 1);
}

void func_8080005C_chfactoryposter(Actor* arg0)
{
    f32 sp24[3];

    if (arg0->unk70_10 == 1 && func_800F6438(character_getActiveIndex()) != 0)
    {
        character_getCoords(character_getActiveIndex(), sp24);
        if (sp24[0] < arg0->position[0]) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800158_chfactoryposter);
            func_800BF744(2, 2);
            flag_setValueTrue(FLAG_03D_GI_WORKERS_QUARTERS_POSTER_PASSED);
            actor_mark_delete(arg0);
        }
    }
}