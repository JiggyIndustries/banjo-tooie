#include "ch/tnt/minecelldoor.h"

void func_808000F4_chtntminecelldoor(Actor* arg0);

void func_8080000C_chtntminecelldoor(Actor* arg0);
s32 func_80800034_chtntminecelldoor(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800140_chtntminecelldoor = {172, 331, 0x6AB, 1, NULL, func_80102EC0, func_80105834, func_80101870, 0, 0, 0.0f,
    0, 0, {{0, 0}}, NULL, NULL, 0, 0, func_8080000C_chtntminecelldoor, func_80107C2C,
    {{-32760, 11266}}, func_80800034_chtntminecelldoor, 0, 0};
s32 D_80800188_chtntminecelldoor[18] = {0x310001D, 0x9DD002B, 0x8000A00, 0x220200,
    0x2800600, 0x8000015, 0x26, 0x190000, 0x7002D, 0x320050, 0x20DEA7, 0x71C0000A,
    0xFFCE0019, 0xFFCE0032, 0x280032, 0x31A0000, 0, 0};

ActorData* chtntminecelldoor_entrypoint_0()
{
    return &D_80800140_chtntminecelldoor;
}
void func_8080000C_chtntminecelldoor(Actor* arg0)
{
    _subaddiefade_entrypoint_14(arg0);
    func_8010A63C(arg0);
}
s32 func_80800034_chtntminecelldoor(Actor* arg0, s32 msg, s32 arg2)
{
    f32 pos[3];

    switch (msg)
    {
    case 5:
        ml_vec3f_copy(pos, arg0->position);
        ml_translateAngleDist(pos, arg0->rotation[1], 100.0f);
        pos[1] += 25.0f;
        _chexploder_entrypoint_3(arg0, pos, 0x28);
        break;
    case 0x90:
        func_808000F4_chtntminecelldoor(arg0);
        break;
    case EVENT_95_ACTOR_SPAWNED:
        _chtntdetonator_entrypoint_1(arg0, FLAG_085_UNK);
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

void func_808000F4_chtntminecelldoor(Actor* arg0)
{
    Actor* exploder;

    exploder = func_80106790(func_80101080());
    _chexploder_entrypoint_13((s32)exploder, 1);
    _chexploder_entrypoint_12(exploder, 0x3C);
    flag_setValueTrue(FLAG_085_UNK);
}
