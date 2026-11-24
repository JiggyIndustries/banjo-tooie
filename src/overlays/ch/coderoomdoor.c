#include "ch/coderoomdoor.h"

s32 func_8080000C_chcoderoomdoor(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808000E0_chcoderoomdoor = {409, 272, 0x651, 1, NULL, func_80102EC0, func_80105834, func_80101870, 0, 0, 0.0f,
    0x366, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, NULL, func_80107C2C, {{-32768,
    10240}}, func_8080000C_chcoderoomdoor, 0, 0};
s32 D_80800128_chcoderoomdoor[18] = {0x510001D, 0x9DD002B, 0x3000400, 0x220200, 0x2800600, 0x8000015, 153, 0x190000,
    0x7002C, 0xFFEC0014, 0xFFEC0014, 0x280014, 0x20B4B4, 0xB4A0000A, 0xFF380019,
    0xFF3800C8, 0x4B00C8, 0x51A0000};
s32 D_80800170_chcoderoomdoor[4] = {0x1304F4, 0x180000, 0, 0};

ActorData* chcoderoomdoor_entrypoint_0()
{
    return &D_808000E0_chcoderoomdoor;
}

s32 func_8080000C_chcoderoomdoor(Actor* arg0, s32 msg, s32 arg2)
{
    f32 pos[3];

    switch (msg) {
        case 0x40:
            ml_vec3f_copy(pos, arg0->position);
            ml_translateAngleDist(pos, arg0->rotation[1], -100.0f);
            _chexploder_entrypoint_3(arg0, pos, 0xF);
            break;

        case 0x90:
            func_800BABB8(0, arg0->position, arg0->position, 1.0f, D_80800128_chcoderoomdoor);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800170_chcoderoomdoor);
            flag_setValueTrue(FLAG_366_UNK);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}
