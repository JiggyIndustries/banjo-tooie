#include "ch/TalTorpWall.h"

void func_80800000_chTalTorpWall(s32 arg0);
s32 func_80800008_chTalTorpWall(Actor* arg0, s32 msg, s32 arg2);

s32 D_80800080_chTalTorpWall[6] = {0x1B0013, 0x4F4000A, 0xCC0016, 0x6D600001, 0x4E209C4, 0};
ActorData D_80800098_chTalTorpWall = {887, 1177, 0x951, 1, NULL, func_80102EC0, func_80105834, func_80101870, 0, 0, 0.0f,
    0x3AA, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, func_80800000_chTalTorpWall,
    func_80107C2C, {{-32768, 11264}}, func_80800008_chTalTorpWall, 0, 0};

void func_80800000_chTalTorpWall(s32 arg0) 
{
}

s32 func_80800008_chTalTorpWall(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case 0x40:
            _chexploder_entrypoint_3(arg0, arg0->position, 0xE);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800080_chTalTorpWall);
            flag_setValueTrue(FLAG_3AA_PHYSICAL_SM_JinjoDoorSmashed);
            return TRUE;
    }
    return FALSE;
}

ActorData* chTalTorpWall_entrypoint_0()
{
    return &D_80800098_chTalTorpWall;
}
