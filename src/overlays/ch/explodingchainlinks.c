#include "ch/explodingchainlinks.h"

void func_8080010C_chexplodingchainlinks(Actor* arg0, f32* arg1);

void func_80800014_chexplodingchainlinks(Actor* arg0);
void func_80800034_chexplodingchainlinks(Actor* arg0, void* arg1);
void func_8080000C_chexplodingchainlinks(s32 arg0);
s32 func_80800070_chexplodingchainlinks(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800170_chexplodingchainlinks = {344, 1139, 0x7BC, 1, NULL, func_80800014_chexplodingchainlinks, func_80105834, func_80800034_chexplodingchainlinks,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, func_8080000C_chexplodingchainlinks,
    func_80107C2C, {{-32768, 2}}, func_80800070_chexplodingchainlinks, 0, 0};
s32 D_808001B8_chexplodingchainlinks[14] = {0x1D09E2, 0x220026, 0x260019, 0x190027, 200, 240, 0x150000, 0xCC002B, 0x14C01B3,
    0x2D00FA, 0x190000E, 0xA0014, 0x1BFC18, 0xFCE00000};

ActorData* chexplodingchainlinks_entrypoint_0()
{
    return &D_80800170_chexplodingchainlinks;
}

void func_8080000C_chexplodingchainlinks(s32 arg0) 
{
}

void func_80800014_chexplodingchainlinks(Actor* arg0)
{
    _subaddieDll_entrypoint_7(arg0,0xB);
}

void func_80800034_chexplodingchainlinks(Actor* arg0, void* arg1)
{
    Vec3f rotation;

    func_800E3A58(&rotation);
    arg0->rotation[1] = rotation.f[1];
    func_80101870(arg0, arg1);
}

s32 func_80800070_chexplodingchainlinks(Actor* arg0, s32 msg, s32 arg2)
{
    f32 position[3];

    switch (msg) {
        case 5:
            func_80101038(position);
            func_8080010C_chexplodingchainlinks(arg0, position);
            _chexploder_entrypoint_3(arg0, position, 8);
            break;

        case 0x90:
            _chexploder_entrypoint_6(func_80106790(func_80101080()), 300.0f, 400.0f);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_8080010C_chexplodingchainlinks(Actor* arg0, f32* arg1)
{
    f32 position[3];

    ml_vec3f_copy(position, arg0->position);
    position[1] = arg1[1];
    func_800BBCB8(position, position, 0.8f, 4, D_808001B8_chexplodingchainlinks);
}
