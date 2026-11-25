#include "ch/factory/smoke.h"

void func_808000A8_chfactorysmoke(Actor* arg0);

void func_80800044_chfactorysmoke(Actor* arg0);
void func_8080000C_chfactorysmoke(Actor* arg0);

ActorData D_80800100_chfactorysmoke = {157, 981, 0, 1, NULL, func_80800044_chfactorysmoke, func_80105834, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 0}}, NULL, NULL, 0, 0, func_8080000C_chfactorysmoke, func_80107C2C,
    {{-32768, 1538}}, NULL, NULL};
s16 D_80800148_chfactorysmoke[2] = {29, 2525};
s32 D_8080014C_chfactorysmoke[25] = {0x180000, 0xF66, 0x10D40001, 0, 0xFA0000, 0x15E,
    0x2CFFCD, 0x1C2FFBF, 0x3C0226, 0x46000B, 0x6D00C4, 0, 0x1F80C4, 0x94000016, 0x2000027,
    0xD001A, 0x31002A, 0x220240, 0x2B0053A, 0x6750015, 0xCC, 0x2A0000, 0x260180,
    0x1C00000, 0};

ActorData* chfactorysmoke_entrypoint_0()
{
    return &D_80800100_chfactorysmoke;
}

void func_8080000C_chfactorysmoke(Actor* arg0)
{
    arg0->unk58 = rand_fBounded(0.55f, 0.65f);
}

void func_80800044_chfactorysmoke(Actor* arg0)
{
    if (arg0->unk70_10 == 1 && timer_reachedZero(&arg0->unk58)) {
        func_808000A8_chfactorysmoke(arg0);
        arg0->unk58 = rand_fBounded(0.55f, 0.65f);
    }
}

void func_808000A8_chfactorysmoke(Actor* arg0)
{
    func_800BBCB8(arg0->position, NULL, 1.0f, 4, D_80800148_chfactorysmoke);
}
