#include "ch/lavaexplodbuild.h"

void func_80800138_chlavaexplodbuild(Actor* arg0);

void chlavaexplodbuild_update(Actor* arg0);
void func_80800084_chlavaexplodbuild(Actor* arg0);
void func_80800000_chlavaexplodbuild(Actor* arg0);
s32 chlavaexplodbuild_eventHandler(Actor* arg0, s32 msg, s32 arg2);

s16 D_80800290_chlavaexplodbuild[10] = {19, SFX_413_EXPLOSION_1, 10, 153, 22, 32000, 1, 8000, 8000, 0};
s16 D_808002A4_chlavaexplodbuild[30] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 43, 512, 665, 34, 384, 512, 896, 1024, 21, 0, 153, 39, -100, -100, 100, 100, 25, 0, 7,
    45, 350, 450, 32, -32576, -16192, 282, 0, 0
};
ActorData D_808002E0_chlavaexplodbuild = {MARKER_158_GENERIC, PROP_4A4_HFP_EXPLODE_BUILDING, ASSET_8F0_MODEL_HFP_STONE_BUILDING, 1, NULL, chlavaexplodbuild_update, func_80105834, actor_draw,
    0, 0, 0.0f, FLAG_049_HFP_STONE_BUILDING_BROKEN, 0, {{0, 3072}}, func_80800084_chlavaexplodbuild, func_80108ED0,
    0, 0, func_80800000_chlavaexplodbuild, actor_new, {{-32768, 9218}}, chlavaexplodbuild_eventHandler,
    NULL};

void func_80800000_chlavaexplodbuild(Actor* arg0)
{
    arg0->rotation[1] = 45.0f;
    ml_vec3f_assign_value(arg0->position, -9300.0f, 50.0f, -500.0f);
    func_80103014(arg0);
}

// func_80800048_chlavaexplodbuild
void chlavaexplodbuild_update(Actor* arg0)
{
    flag_setValue(FLAG3_A24_HFP_PLAYER_NEAR_STONE_BUILDING, func_8010CB0C(arg0->position, 0x708, 0x7D0, -0x1F4));
}

void func_80800084_chlavaexplodbuild(Actor* arg0)
{
    flag_setValueFalse(FLAG3_A24_HFP_PLAYER_NEAR_STONE_BUILDING);
}

// func_808000A8_chlavaexplodbuild
s32 chlavaexplodbuild_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            _chexploder_entrypoint_3(arg0, arg0->position, 0xC);
            func_80800138_chlavaexplodbuild(arg0);
            sfx_playCommandList(arg0->position, D_80800290_chlavaexplodbuild);
            func_800E15CC(0, 80.0f, 0.95f);
            func_80018820(0, 4.0f, 0.45f);
            flag_setValueTrue(FLAG_049_HFP_STONE_BUILDING_BROKEN);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800138_chlavaexplodbuild(Actor* arg0)
{
    s32 i;
    f32 vec[3];
    f32 pos[3];
    Emitter *particle;

    ml_vec3f_copy(pos, arg0->position);
    particle = func_800B53A4(0xA);
    for (i = 0; i < 10; i++) {
        ml_vec3f_getVecFromYaw(vec, i * 36.0f, rand_fBounded(300.0f, 400.0f));
        ml_vec3f_add(vec, arg0->position);
        vec[1] += rand_fBounded(400.0f, 600.0f);
        func_800BABB8(particle, vec, pos, 2.25f, D_808002A4_chlavaexplodbuild);
    }
}

ActorData* chlavaexplodbuild_entrypoint_0(void)
{
    return &D_808002E0_chlavaexplodbuild;
}
