#include "ch/lavaexplodbuild.h"

void func_80800138_chlavaexplodbuild(Actor* arg0);

void func_80800048_chlavaexplodbuild(Actor* arg0);
void func_80800084_chlavaexplodbuild(Actor* arg0);
void func_80800000_chlavaexplodbuild(Actor* arg0);
s32 func_808000A8_chlavaexplodbuild(Actor* arg0, s32 msg, s32 arg2);

s32 D_80800290_chlavaexplodbuild[5] = {0x130413, 0xA0099, 0x167D00, 0x11F40, 0x1F400000};
s32 D_808002A4_chlavaexplodbuild[15] = {0x1D09DD, 0x2B0200, 0x2990022, 0x1800200, 0x3800400, 0x150000, 0x990027, 0xFF9CFF9C,
    0x640064, 0x190000, 0x7002D, 0x15E01C2, 0x2080C0, 0xC0C0011A, 0};
ActorData D_808002E0_chlavaexplodbuild = {344, 1188, 0x8F0, 1, NULL, func_80800048_chlavaexplodbuild, func_80105834, func_80101870,
    0, 0, 0.0f, 0x49, 0, {{0, 3072}}, func_80800084_chlavaexplodbuild, func_80108ED0,
    0, 0, func_80800000_chlavaexplodbuild, func_80107C2C, {{-32768, 9218}}, func_808000A8_chlavaexplodbuild,
    0, 0};

void func_80800000_chlavaexplodbuild(Actor* arg0)
{
    arg0->rotation[1] = 45.0f;
    ml_vec3f_assign_value(arg0->position, -9300.0f, 50.0f, -500.0f);
    func_80103014(arg0);
}

void func_80800048_chlavaexplodbuild(Actor* arg0)
{
    flag_setValue(FLAG3_A24_UNK, func_8010CB0C(arg0->position, 0x708, 0x7D0, -0x1F4));
}

void func_80800084_chlavaexplodbuild(Actor* arg0)
{
    flag_setValueFalse(FLAG3_A24_UNK);
}

s32 func_808000A8_chlavaexplodbuild(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case 0x40:
            _chexploder_entrypoint_3(arg0, arg0->position, 0xC);
            func_80800138_chlavaexplodbuild(arg0);
            func_800C4AF0(arg0->position, D_80800290_chlavaexplodbuild);
            func_800E15CC(0, 80.0f, 0.95f);
            func_80018820(0, 4.0f, 0.45f);
            flag_setValueTrue(FLAG_049_PHYSICAL_HFP_StoneBuildingBroken);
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
    s32 particle;

    ml_vec3f_copy(pos, arg0->position);
    particle = func_800B53A4(0xA);
    for (i = 0; i < 10; i++) {
        ml_vec3f_getVecFromYaw(vec, i * 36.0f, rand_fBounded(300.0f, 400.0f));
        ml_vec3f_add(vec, arg0->position);
        vec[1] += rand_fBounded(400.0f, 600.0f);
        func_800BABB8(particle, vec, pos, 2.25f, D_808002A4_chlavaexplodbuild);
    }
}

ActorData* chlavaexplodbuild_entrypoint_0()
{
    return &D_808002E0_chlavaexplodbuild;
}
