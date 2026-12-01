#include "ch/factory/smoke.h"

void func_808000A8_chfactorysmoke(Actor* arg0);

void chfactorysmoke_update(Actor* arg0);
void func_8080000C_chfactorysmoke(Actor* arg0);

ActorData D_80800100_chfactorysmoke = {MARKER_09D_GI_SMOKE, PROP_3D5_GI_SMOKE, 0, 1, NULL, chfactorysmoke_update, func_80105834, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 0}}, NULL, NULL, 0, 0, func_8080000C_chfactorysmoke, actor_new,
    {{-32768, 1538}}, NULL, NULL};
s16 D_80800148_chfactorysmoke[52] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 24, 0, 0, 3942, 4308, 1, 0, 0, 250, 0, 0, 350, 44, -51, 450, -65, 60, 550, 70, 11,
    109, 196, 0, 0, 31, -32572, -27648, 22, 512, 39, 13, 26, 49, 42, 34, 576, 688, 1338, 1653, 21,
    0, 204, 42, 0, 38, 384, 448, 0, 0, 0
};

ActorData* chfactorysmoke_entrypoint_0(void)
{
    return &D_80800100_chfactorysmoke;
}

void func_8080000C_chfactorysmoke(Actor* arg0)
{
    arg0->unk58 = rand_fBounded(0.55f, 0.65f);
}

// func_80800044_chfactorysmoke
void chfactorysmoke_update(Actor* arg0)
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
