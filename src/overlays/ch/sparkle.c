#include "ch/sparkle.h"

void func_80800000_chsparkle(Actor* arg0);

s16 D_80800120_chsparkle[6] = {ASSET_9E2_SPRITE_GOLD_SPARKLE, ASSET_9E3_SPRITE_ORANGE_SPARKLE, ASSET_9E6_SPRITE_BROWN_SPARKLE, ASSET_9EA_SPRITE_DARK_ORANGE_SPARKLE, ASSET_9E4_SPRITE_RED_SPARKLE, 0};
s16 D_8080012C_chsparkle[28] = {
    43, 102, 128, 44, 0, 50, 0, 0, 100, 0, 39, -200, -200, 200, 200, 34, 64, 76, 25, 38, 21, 51,
    179, 51, 2, 282, 0, 0
};
ActorData D_80800164_chsparkle = {MARKER_158_GENERIC, PROP_4D6_SPARKLE, 0, 1, NULL, func_80800000_chsparkle, func_80105834, func_8010A730, 0,
    0, 0.0f, 0, 0, {{0, 4}}, NULL, func_80108ED0, 0, 0, NULL, actor_new, {{-32768,
    2}}, NULL, NULL};

void func_80800000_chsparkle(Actor* arg0)
{
    f32 sp54[3];
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp34[2];
    s32 randInt;
    Emitter *temp_v0;

    randInt = rand_iBounded(0, 5);
    temp_v0 = func_800B53A4(1);
    func_800BA3FC(temp_v0, (enum asset_e)D_80800120_chsparkle[randInt]);
    viewport_getPosition_vec3f(sp54);
    ml_vec3f_copy(sp48, arg0->position);
    sp48[1] -= 200.0f;
    func_800F18FC(arg0->position, sp54, sp34);
    ml_vec3f_getVecFromYaw(sp3C, sp34[1] + rand_fBounded(-90.0f, 90.0f), 40.0f);
    ml_vec3f_add(sp3C, arg0->position);
    sp3C[1] += rand_fBounded(0.0f, 120.0f);
    func_800BABB8(temp_v0, sp3C, sp48, 1.0f, D_8080012C_chsparkle);
}

ActorData* chsparkle_entrypoint_0(void)
{
    return &D_80800164_chsparkle;
}
