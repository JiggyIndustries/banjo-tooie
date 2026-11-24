#include "ch/pumproomgrill.h"

void func_808000AC_chpumproomgrill(Actor* arg0);

extern void _bsbtrot_entrypoint_10();

void func_8080000C_chpumproomgrill(s32 arg0);
s32 func_80800014_chpumproomgrill(Actor* arg0, s32 msg, s32 arg2);

int D_808000E0_chpumproomgrill[18] = {0x19B034A,
                                      0x8810001,
                                      0x0,
                                      (u32) func_80102EC0,
                                      (u32) func_80105834,
                                      (u32) func_80101870,
                                      0x0,
                                      0x0,
                                      0x1620000,
                                      0x40020C00,
                                      0x0,
                                      (u32) func_80108ED0,
                                      0x0,
                                      (u32) func_8080000C_chpumproomgrill,
                                      (u32) func_80107C2C,
                                      (u32) _bsbtrot_entrypoint_10,
                                      (u32) func_80800014_chpumproomgrill,
                                      0x0};
s32 D_80800128_chpumproomgrill[6] = {0x1304A0, 0xA00E6, 0x180000, 0, 0, 0};

ActorData* chpumproomgrill_entrypoint_0()
{
    return &D_808000E0_chpumproomgrill;
}
void func_8080000C_chpumproomgrill(s32 arg0) 
{
}

s32 func_80800014_chpumproomgrill(Actor* arg0, s32 msg, s32 arg2)
{
    f32 pos[3];

    switch (msg) {
        case 0x40:
            ml_vec3f_copy(pos, arg0->position);
            ml_translateAngleDist(pos, arg0->rotation[1], -400.0f);
            _chexploder_entrypoint_3(arg0, pos, 0xF);
            break;

        case 0x90:
            func_808000AC_chpumproomgrill(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808000AC_chpumproomgrill(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800128_chpumproomgrill);
    flag_setValueTrue(FLAG_162_UNK);
}
