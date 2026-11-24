#include "ch/temple/brokendoorpiece.h"

void func_80800000_chtemplebrokendoorpiece(s32 arg0);
s32 func_80800068_chtemplebrokendoorpiece(Actor* arg0, s32 msg, s32 arg2);

s32 D_80800100_chtemplebrokendoorpiece[5] = {0x130413, 0xA00E6, 0x166D60, 0x104E2, 0x9C40000};
s32 D_80800114_chtemplebrokendoorpiece[18] = {0x510001D, 0x9DD002B, 0x3000400, 0x220200, 0x2800600, 0x8000015, 153, 0x190000,
    0x7002C, 0xFFEC0014, 0xFFEC0014, 0x280014, 0x2082B4, 0xB4A0000A, 0xFF380019,
    0xFF3800C8, 0x4B00C8, 0x51A0000};
ActorData D_8080015C_chtemplebrokendoorpiece = {407, 298, 0x656, 1, NULL, func_80102EC0, func_80105834, func_80101870, 0, 0, 0.0f,
    0xC9, 0, {{0, 3072}}, NULL, func_80108ED0, 0, 0, func_80800000_chtemplebrokendoorpiece,
    func_80107C2C, {{-32768, 11264}}, func_80800068_chtemplebrokendoorpiece, 0, 0};

void func_80800000_chtemplebrokendoorpiece(s32 arg0) 
{
}

void func_80800008_chtemplebrokendoorpiece(Actor* arg0)
{
    func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_80800114_chtemplebrokendoorpiece);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800100_chtemplebrokendoorpiece);
    flag_setValueTrue(FLAG_0C9_UNK);
}

s32 func_80800068_chtemplebrokendoorpiece(Actor* arg0, s32 msg, s32 arg2)
{
    f32 pos[3];

    switch (msg) {
        case 0x40:
            ml_vec3f_copy(pos, arg0->position);
            ml_translateAngleDist(pos, arg0->rotation[1], 400.0f);
            pos[1] -= 100.0f;
            _chexploder_entrypoint_3(arg0, pos, 0xC);
            func_80800008_chtemplebrokendoorpiece(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

ActorData* chtemplebrokendoorpiece_entrypoint_0()
{
    return &D_8080015C_chtemplebrokendoorpiece;
}
