#include "ch/crackarchwall.h"

s32 func_80800000_chcrackarchwall(Actor* arg0, s32 msg, s32 arg2);

s16 D_808000F0_chcrackarchwall[32] = {
    2320, 29, 2525, 43, 512, 768, 34, 384, 512, 1152, 1536, 21, 0, 38, 25, 0, 7, 45, 50, 100, 32,
    -8537, 29120, 10, -100, 25, -100, 100, 75, 100, 2330, 0
};
s16 D_80800130_chcrackarchwall[10] = {19, 1043, 10, 230, 22, 28000, 1, 1250, 2500, 0};
ActorData D_80800144_chcrackarchwall = {172, 299, 0x8F9, 1, NULL, func_80102EC0, func_80105834, func_80101870, 0, 0, 0.0f,
    0, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, NULL, func_80107C2C, {{-32768,
    11264}}, func_80800000_chcrackarchwall, NULL};

s32 func_80800000_chcrackarchwall(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case 0x95:
            if (flag_getValue(arg0->unk74_7)) {
                actor_mark_delete(arg0);
            }
            break;

        case 0x40:
            flag_setValueTrue(arg0->unk74_7);
            _chexploder_entrypoint_3(arg0, arg0->position, 0xC);
            break;

        case 0x90:
            func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_808000F0_chcrackarchwall);
            func_800C4AF0(arg0->position, D_80800130_chcrackarchwall);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

ActorData* chcrackarchwall_entrypoint_0(void)
{
    return &D_80800144_chcrackarchwall;
}
