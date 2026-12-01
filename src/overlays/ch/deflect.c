#include "ch/deflect.h"

void func_80800034_chdeflect(Actor* arg0);
void func_80800000_chdeflect(Actor* arg0);

ActorData D_80800090_chdeflect = {MARKER_158_GENERIC, PROP_535_DEFLECT, 0, 1, NULL, func_80800034_chdeflect, func_80105834, actor_draw, 0x7D0,
    0, 0.0f, 0, 0, {{0, 0}}, NULL, func_80108ED0, 0, 0, func_80800000_chdeflect,
    actor_new, {{-32768, 1024}}, NULL, NULL};

void func_80800000_chdeflect(Actor* arg0) {
    if (ability_getValue(ABILITY_14_GRIP_GRAB)) {
        actor_mark_delete(arg0);
    }
}

void func_80800034_chdeflect(Actor* arg0) {
    _sudeflect_entrypoint_0(arg0->position, 0.0f, arg0->scale * 100.0f, 2);
}

ActorData* chdeflect_entrypoint_0(void)
{
    return &D_80800090_chdeflect;
}
