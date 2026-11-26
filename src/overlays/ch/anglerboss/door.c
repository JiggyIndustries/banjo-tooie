#include "ch/anglerboss/door.h"

extern void _chdoor_entrypoint_0(Actor *);
extern s32 _chdoor_entrypoint_1(Actor *, s32, s32);

void func_8080000C_changlerbossdoor(Actor* arg0);

ActorData D_80800110_changlerbossdoor = {172, 1132, 0x944, 4, NULL, _chdoor_entrypoint_0, func_80105834, func_80101870, 0,
    0, 0.0f, 0x377, 0, {{0, 1040}}, NULL, NULL, 0, 0, func_8080000C_changlerbossdoor,
    func_80107C2C, {{-32760, 11266}}, _chdoor_entrypoint_1, NULL};

ActorData* changlerbossdoor_entrypoint_0(void)
{
    return &D_80800110_changlerbossdoor;
}

void func_8080000C_changlerbossdoor(Actor* arg0)
{
    s32 isOpen;
    f32 angles[2];
    f32 dir[3];

    isOpen = flag_getValue(FLAG_1AF_RETRY_BOSS_LORD_WOO_FAK_FAK) || _glcutDll_entrypoint_20();
    if (isOpen) {
        func_80101FDC(arg0, 1);
    }
    func_80102FDC(arg0, arg0->scale * 1.75f);
    arg0->unk70_0 = TRUE;
    func_800EF6A8(dir, arg0->rotation, 0.0f, 500.0f, 0.0f);
    func_800F1A88(dir, angles);
    if (_chdoormake_entrypoint_3(arg0, angles[1], angles[0], 500.0f, 0x802, -1)) {
        _chdoormake_entrypoint_5(arg0, 3.0f);
        _chdoormake_entrypoint_6(arg0, 0.8f);
        _chdoormake_entrypoint_8(arg0, 5);
    }
}
