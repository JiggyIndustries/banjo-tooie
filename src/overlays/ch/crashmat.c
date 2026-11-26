#include "ch/crashmat.h"

void func_80800000_chcrashmat(Actor* arg0);

ActorData D_808000A0_chcrashmat = {344, 1291, 0x92B, 1, NULL, func_80800000_chcrashmat, func_80105834, func_80101870,
    0x3E8, 0, 0.0f, 0, 0, {{2, 7176}}, NULL, func_80108ED0, 0, 0, NULL, func_80107C2C,
    {{-32768, 1026}}, NULL, NULL};

void func_80800000_chcrashmat(Actor* arg0)
{
    s32 found;

    found = _plsu_entrypoint_3(arg0->unk0);
    if (!found && timer_reachedZero_dupe(&arg0->unk58) && !arg0->unk64_20) {
        func_800C3F48(0x599C5699);
        arg0->unk58 = 0.5f;
    }
    arg0->unk64_20 = (found == 0);
}

ActorData* chcrashmat_entrypoint_0(void)
{
    return &D_808000A0_chcrashmat;
}
