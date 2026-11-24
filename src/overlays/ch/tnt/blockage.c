#include "ch/tnt/blockage.h"

void func_80800184_chtntblockage(Actor* arg0);

void func_8080000C_chtntblockage(Actor* arg0);
void func_80800088_chtntblockage(Actor* arg0);
s32 func_808000B8_chtntblockage(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800240_chtntblockage = {344, 325, 0x692, 1, NULL, func_8080000C_chtntblockage, func_80105834, func_80101870,
    0, 0, 0.0f, 0, 0, {{0, 2052}}, NULL, NULL, 0, 0, func_80800088_chtntblockage,
    func_80107C2C, {{-32760, 11266}}, func_808000B8_chtntblockage, 0, 0};
s32 D_80800288_chtntblockage[5] = {0x13043F, 0xA00E6, 0x166D60, 0x104E2, 0x9C40000};
s32 D_8080029C_chtntblockage[29] = {0x510001D, 0x9DD002B, 0x8000A00, 0x220180, 0x2000480, 0x6000015, 38, 0x190000, 0x7002D,
    0x32004B, 0x20DEA7, 0x71C0000A, 0xFF9C0019, 0xFF9C0064, 0x4B0064, 0x51A0F10,
    0x160002, 0x1D0688, 0x14002D, 0x2580320, 0x1BFCE0, 0xFDA80022, 0x3800600, 0x2000300,
    0x1E0064, 0x64000D, 0x640F1A, 0, 0};

ActorData* chtntblockage_entrypoint_0()
{
    return &D_80800240_chtntblockage;
}
void func_8080000C_chtntblockage(Actor* arg0)
{
    if (arg0->unk70_10 == 2)
    {
        arg0->unk58 += time_getDelta();
        if (arg0->unk58 > 0.5f)
        {
            func_800C4AF0(arg0->position, D_80800288_chtntblockage);
            actor_mark_delete(arg0);
        }
    }
}

void func_80800088_chtntblockage(Actor* arg0)
{
    _subaddiefade_entrypoint_14(arg0);
}

s32 func_808000A8_chtntblockage(Actor* arg0)
{
    return arg0->unk74_7 + 0x4C;
}

s32 func_808000B8_chtntblockage(Actor* arg0, s32 msg, s32 arg2)
{
    f32 pos[3];

    switch (msg)
    {
    case 5:
        ml_vec3f_copy(pos, arg0->position);
        ml_translateAngleDist(pos, arg0->rotation[1], -300.0f);
        pos[1] -= 110.0f;
        _chexploder_entrypoint_3(arg0, pos, 0);
        break;
    case 0x90:
        func_80800184_chtntblockage(arg0);
        break;
    case EVENT_95_ACTOR_SPAWNED:
        _chtntdetonator_entrypoint_1(arg0, func_808000A8_chtntblockage(arg0));
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

void func_80800184_chtntblockage(Actor* arg0)
{
    Actor* exploder;

    exploder = func_80106790(func_80101080());
    _chexploder_entrypoint_12(exploder, 0x32);
    _chexploder_entrypoint_6(exploder, 1200.0f, 1400.0f);
    _chexploder_entrypoint_13((s32)exploder, 4);
    _chexploder_entrypoint_15((s32)exploder, 1, 1.2f);
    func_800BABB8(0, arg0->position, (f32*)exploder->actorData, arg0->scale, D_8080029C_chtntblockage);
    flag_setValueTrue(func_808000A8_chtntblockage(arg0));
    func_80101FDC(arg0, 2);
    func_80103110(arg0, 1);
}
