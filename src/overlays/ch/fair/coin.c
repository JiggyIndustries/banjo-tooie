#include "ch/fair/coin.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
} FairCoinData;

#define FAIRCOIN_DATA(a) ((FairCoinData *) (a)->actorData)

void func_80800000_chfaircoin(Actor* arg0);

s16 D_80800150_chfaircoin[6] = {19, SFX_3F0_BOING, 22, 28000, 0, 0};
ActorData D_8080015C_chfaircoin = {MARKER_278_WW_COIN, PROP_166_WW_COIN, ASSET_7D2_MODEL_WW_COIN, 1, NULL, func_80800000_chfaircoin, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, NULL, actor_new, {{-32768,
    2}}, NULL, NULL};

void func_80800000_chfaircoin(Actor* arg0)
{
    f32 temp_f0;

    timer_reachedZero(&FAIRCOIN_DATA(arg0)->unkC);
    temp_f0 = ml_map_f(FAIRCOIN_DATA(arg0)->unkC, arg0->unk58, 0.0f, 0.0f, 1.0f);
    ml_vec3f_interpolate(arg0->position, FAIRCOIN_DATA(arg0)->unk10, FAIRCOIN_DATA(arg0)->unk0, temp_f0);
    arg0->position[1] += ml_sin_rad(temp_f0 * 3.1415927f) * 200.0f;
    if (FAIRCOIN_DATA(arg0)->unkC == 0.0f) {
        actor_mark_delete(arg0);
        func_800FC660(0xE);
    }
}

Actor* chfaircoin_entrypoint_0(f32* arg0, f32* arg1, f32 arg2)
{
    Actor* temp_v0;

    temp_v0 = actor_spawnWithYaw_f32(PROP_166_WW_COIN, arg0, 0);
    ml_vec3f_copy(FAIRCOIN_DATA(temp_v0)->unk0, arg1);
    ml_vec3f_copy(FAIRCOIN_DATA(temp_v0)->unk10, arg0);
    FAIRCOIN_DATA(temp_v0)->unkC = arg2;
    temp_v0->unk58 = arg2;
    sfx_playCommandList(NULL, D_80800150_chfaircoin);
    return temp_v0;
}

ActorData* chfaircoin_entrypoint_1(void)
{
    return &D_8080015C_chfaircoin;
}
