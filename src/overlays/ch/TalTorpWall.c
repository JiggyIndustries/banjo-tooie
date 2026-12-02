#include "ch/TalTorpWall.h"

void func_80800000_chTalTorpWall(Actor *arg0);
s32 func_80800008_chTalTorpWall(Actor* arg0, s32 msg, s32 arg2);

s16 D_80800080_chTalTorpWall[12] = {27, 19, SFX_4F4_SMASH, 10, 204, 22, 28000, 1, 1250, 2500, 0, 0};
ActorData D_80800098_chTalTorpWall = {MARKER_377_TAL_TORP_WALL, PROP_499_TAL_TORP_WALL, ASSET_951_MODEL_SM_TALON_TORPEDO_WALL, 1, NULL, func_80102EC0, func_80105834, actor_draw, 0, 0, 0.0f,
    FLAG_3AA_SM_JINJO_DOOR_SMASHED, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, func_80800000_chTalTorpWall,
    actor_new, {{-32768, 11264}}, func_80800008_chTalTorpWall, NULL};

void func_80800000_chTalTorpWall(Actor *arg0) 
{
}

s32 func_80800008_chTalTorpWall(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            _chexploder_entrypoint_3(arg0, arg0->position, 0xE);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800080_chTalTorpWall);
            flag_setValueTrue(FLAG_3AA_SM_JINJO_DOOR_SMASHED);
            return TRUE;
    }
    return FALSE;
}

ActorData* chTalTorpWall_entrypoint_0(void)
{
    return &D_80800098_chTalTorpWall;
}
