#include "ch/ufoextdoor.h"

s32 func_80800000_chufoextdoor(Actor* arg0, s32 msg, s32 arg2);

s32 D_80800100_chufoextdoor[5] = {0x1304A0, 0xA00E6, 0x166D60, 0x2001B, 0};
s32 D_80800114_chufoextdoor[13] = {0x1D09DD, 0x2B0300, 0x4000022, 0x1800200, 0x4800600, 0x150000, 0x990019, 7, 0x2D0032,
    0x4B0020, 0x80C8C0C0, 0xE0050, 0x640000};
ActorData D_80800148_chufoextdoor = {892, 1178, 0x93C, 1, NULL, func_80102EC0, func_80105834, func_80101870, 0, 0, 0.0f,
    0x3AB, 0, {{0, 2052}}, NULL, func_80108ED0, 0, 0, NULL, func_80107C2C, {{-32768,
    11264}}, func_80800000_chufoextdoor, 0, 0};

s32 func_80800000_chufoextdoor(Actor* arg0, s32 msg, s32 arg2)
{
    Unk80132ED0* other;
    f32 sp30[3];

    if (msg == EVENT_3E_ACTOR_TOUCHED)
    {
        other = *(Unk80132ED0**)&arg2;
        if (other->unk24_22 != 0)
        {
            return FALSE;
        }
        if (func_800F52B8(other->unk18_5, arg0->unk0) != 0x14)
        {
            return FALSE;
        }
        ml_vec3f_copy(sp30, arg0->position);
        ml_translateAngleDist(sp30, arg0->rotation[1], -100.0f);
        _chexploder_entrypoint_3(arg0, sp30, 0xE);
        func_800BBCB8(arg0->position, sp30, 0.8f, 5, D_80800114_chufoextdoor);
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800100_chufoextdoor);
        flag_setValueTrue(FLAG_3AB_PHYSICAL_JRL_UfoDoorSmashed);
        return TRUE;
    }
    return FALSE;
}

ActorData* chufoextdoor_entrypoint_0()
{
    return &D_80800148_chufoextdoor;
}
