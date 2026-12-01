#include "ch/jrinnlight.h"

void func_80800000_chjrinnlight(Actor* arg0);
s32 func_80800038_chjrinnlight(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808000F0_chjrinnlight = {MARKER_158_GENERIC, PROP_4BD_JRL_INN_LIGHT, 0, 1, NULL, func_80102EC0, func_80105834, func_8010A730, 0, 0, 0.0f,
    0, 0, {{0, 4}}, func_80800000_chjrinnlight, NULL, 0, 0, NULL, actor_new,
    {{-32768, 9730}}, func_80800038_chjrinnlight, NULL};

void func_80800000_chjrinnlight(Actor* arg0)
{
    if (arg0->unk58s) {
        func_800C8B84(arg0->unk58s);
        arg0->unk58s = 0;
    }
}

s32 func_80800038_chjrinnlight(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            if (flag_getValue(FLAG_3A9_JRL_SECRET_WALL_DESTROYED)) {
                arg0->unk58s = light_createNew();
                light_setPosition(arg0->unk58s, arg0->position);
                func_800C8E54(arg0->unk58s, 500.0f, 700.0f);
                func_800C8FB0(arg0->unk58s, 0xFF, 0xFF, 0xFF);
                func_800C8F64(arg0->unk58s, 0xB);
                return TRUE;
            }
            arg0->unk58s = 0;
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

ActorData* chjrinnlight_entrypoint_0(void)
{
    return &D_808000F0_chjrinnlight;
}
