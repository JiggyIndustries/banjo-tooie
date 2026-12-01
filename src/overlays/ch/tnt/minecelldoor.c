#include "ch/tnt/minecelldoor.h"

void func_808000F4_chtntminecelldoor(Actor* arg0);

void func_8080000C_chtntminecelldoor(Actor* arg0);
s32 func_80800034_chtntminecelldoor(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800140_chtntminecelldoor = {MARKER_0AC_DOOR, PROP_14B_TNT_MINE_CELL_DOOR, ASSET_6AB_MODEL_GGM_GLOOMY_CAVERNS_CELL_DOOR, 1, NULL, func_80102EC0, func_80105834, actor_draw, 0, 0, 0.0f,
    0, 0, {{0, 0}}, NULL, NULL, 0, 0, func_8080000C_chtntminecelldoor, actor_new,
    {{-32760, 11266}}, func_80800034_chtntminecelldoor, NULL};
s16 D_80800188_chtntminecelldoor[36] = {
    784, 29, 2525, 43, 2048, 2560, 34, 512, 640, 1536, 2048, 21, 0, 38, 25, 0, 7, 45, 50, 80, 32,
    -8537, 29120, 10, -50, 25, -50, 50, 40, 50, 794, 0, 0, 0, 0, 0
};

ActorData* chtntminecelldoor_entrypoint_0(void)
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
    case EVENT_05_EXPLODE:
        ml_vec3f_copy(pos, arg0->position);
        ml_translateAngleDist(pos, arg0->rotation[1], 100.0f);
        pos[1] += 25.0f;
        _chexploder_entrypoint_3(arg0, pos, 0x28);
        break;
    case EVENT_90_EXPLODER_CREATED:
        func_808000F4_chtntminecelldoor(arg0);
        break;
    case EVENT_95_ACTOR_SPAWNED:
        _chtntdetonator_entrypoint_1(arg0, FLAG_085_GGM_GLOOMY_CAVERNS_CELL_DOOR_BLOWN_UP);
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

void func_808000F4_chtntminecelldoor(Actor* arg0)
{
    Actor* exploder;

    exploder = actorList_getFromMarker(event_getPointer());
    _chexploder_entrypoint_13(exploder, 1);
    _chexploder_entrypoint_12(exploder, 0x3C);
    flag_setValueTrue(FLAG_085_GGM_GLOOMY_CAVERNS_CELL_DOOR_BLOWN_UP);
}
