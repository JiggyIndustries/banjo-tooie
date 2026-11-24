#include "ch/caveofhorrorsdoors.h"

void func_80800144_chcaveofhorrorsdoors(Actor* arg0);
s32 func_808001A4_chcaveofhorrorsdoors(Actor* arg0);

extern void _bsbtrot_entrypoint_10();

void func_8080000C_chcaveofhorrorsdoors(Actor* arg0);
s32 func_8080006C_chcaveofhorrorsdoors(Actor* arg0, s32 msg, s32 arg2);

int D_808001C0_chcaveofhorrorsdoors[18] = {0x19A014C,
                                           0x78B0001,
                                           0x0,
                                           (u32) func_80102EC0,
                                           (u32) func_80105834,
                                           (u32) func_80101870,
                                           0x0,
                                           0x0,
                                           0x0,
                                           0x20000,
                                           0x0,
                                           (u32) func_80108ED0,
                                           0x0,
                                           (u32) func_8080000C_chcaveofhorrorsdoors,
                                           (u32) func_80107C2C,
                                           (u32) _bsbtrot_entrypoint_10,
                                           (u32) func_8080006C_chcaveofhorrorsdoors,
                                           0x0};
s32 D_80800208_chcaveofhorrorsdoors[6] = {0x1304C8, 0xA00E6, 0x180001, 0x3201388, 0, 0};

ActorData* chcaveofhorrorsdoors_entrypoint_0()
{
    return &D_808001C0_chcaveofhorrorsdoors;
}

void func_8080000C_chcaveofhorrorsdoors(Actor* arg0)
{
    if (flag_getValue(func_808001A4_chcaveofhorrorsdoors(arg0))) {
        actor_mark_delete(arg0);
    } else {
        func_80109EEC(arg0, 0x40);
        _subaddiefade_entrypoint_14(arg0);
        func_8010A63C(arg0);
    }
}

s32 func_8080006C_chcaveofhorrorsdoors(Actor* arg0, s32 msg, s32 arg2)
{
    f32 pos[3];

    switch (msg) {
        case 0x40:
            ml_vec3f_copy(pos, arg0->position);
            pos[1] += 150.0f;
            ml_translateAngleDist(pos, arg0->rotation[1], -80.0f);
            _chexploder_entrypoint_3(arg0, pos, 7);
            if ((s32)arg0->unk74_7 < 0x34) {
                func_800F8300(character_getActiveIndex(), 2, arg0->position);
            }
            break;

        case 0x90:
            func_80800144_chcaveofhorrorsdoors(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800144_chcaveofhorrorsdoors(Actor* arg0)
{
    _chexploder_entrypoint_12(func_80106790(func_80101080()), 0x3C);
    func_800C4AF0(arg0->position, D_80800208_chcaveofhorrorsdoors);
    flag_setValueTrue(func_808001A4_chcaveofhorrorsdoors(arg0));
    actor_mark_delete(arg0);
}

s32 func_808001A4_chcaveofhorrorsdoors(Actor* arg0)
{
    return arg0->unk74_7 + 0x65;
}
