#include "ch/iciclebits.h"

#define ICICLEBITS_DATA(a) ((IcicleBitsData*)((a)->actorData))

void func_808000D0_chiciclebits(Actor* arg0);
void func_8080000C_chiciclebits(Actor* arg0);
s32 func_80800240_chiciclebits(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808003A0_chiciclebits = {MARKER_0AF_ICICLE_BITS, PROP_41C_ICICLE_BITS, ASSET_7B1_MODEL_HFP_ICICLE_GROTTO_CEILING_ICICLE_1, 1, NULL, func_808000D0_chiciclebits, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, func_8080000C_chiciclebits,
    actor_new, {{-32768, 3072}}, func_80800240_chiciclebits, NULL};
IcicleBitsInfo D_808003E8_chiciclebits[7] = {{{53, 20, -18}, FLAG_1ED_HFP_ICICLE_GROTTO_CEILING_ICICLE_1_FALLEN, ASSET_7B1_MODEL_HFP_ICICLE_GROTTO_CEILING_ICICLE_1}, {{53, 21, -14}, FLAG_1EE_HFP_ICICLE_GROTTO_CEILING_ICICLE_2_FALLEN, ASSET_7B2_MODEL_HFP_ICICLE_GROTTO_CEILING_ICICLE_2}, {{53, 22, -9}, FLAG_1EF_HFP_ICICLE_GROTTO_CEILING_ICICLE_3_FALLEN,
    ASSET_7B3_MODEL_HFP_ICICLE_GROTTO_CEILING_ICICLE_3}, {{53, 23, -5}, FLAG_1F0_HFP_ICICLE_GROTTO_CEILING_ICICLE_4_FALLEN, ASSET_7B4_MODEL_HFP_ICICLE_GROTTO_CEILING_ICICLE_4}, {{53, 24, -1}, FLAG_1F1_HFP_ICICLE_GROTTO_CEILING_ICICLE_5_FALLEN, ASSET_7B5_MODEL_HFP_ICICLE_GROTTO_CEILING_ICICLE_5}, {{53, 25,
    2}, FLAG_1F2_HFP_ICICLE_GROTTO_CEILING_ICICLE_6_FALLEN, ASSET_7B6_MODEL_HFP_ICICLE_GROTTO_CEILING_ICICLE_6}, {{53, 26, 8}, FLAG_1F3_HFP_ICICLE_GROTTO_CEILING_ICICLE_7_FALLEN, ASSET_7B7_MODEL_HFP_ICICLE_GROTTO_CEILING_ICICLE_7}};
s16 D_80800430_chiciclebits[28] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 32, -32513, -16256, 22, 520, 34, 409, 460, 640, 768, 21, 51, 153, 43, 307, 358, 11,
    60, 80, 20, 0, 45, 100, 150, 0, 0
};
s16 D_80800468_chiciclebits[32] = {
    29, ASSET_75E_MODEL_ICE_SHARD, 22, 512, 43, 307, 358, 39, 200, 200, 400, 400, 45, 350, 450, 27, -1000, -800, 34, 384,
    512, 192, 256, 21, 0, 204, 11, 60, 80, 20, 0, 0
};
s16 D_808004A8_chiciclebits[8] = {19, SFX_5B8_UNKNOWN, 13, 243, 268, 24, 2, 0};
s16 D_808004B8_chiciclebits[8] = {19, SFX_52B_FREEZE, 24, 2, 13, 230, 281, 0};
s16 D_808004C8_chiciclebits[12] = {19, SFX_407_EGGSHELL_BREAKING, 2, 13, 332, 358, 0, 0, 0, 0, 0, 0};

ActorData* chiciclebits_entrypoint_0(void)
{
    return &D_808003A0_chiciclebits;
}

void func_8080000C_chiciclebits(Actor* arg0)
{
    s32 index;

    index = arg0->unk74_7 - 0x32;
    ml_vec3s_to_vec3f(arg0->position, D_808003E8_chiciclebits[index].position);
    ml_vec3f_apply_scale(arg0->position, 100.0f);
    ICICLEBITS_DATA(arg0)->index = index;
    ICICLEBITS_DATA(arg0)->baseY = arg0->position[1];
    ICICLEBITS_DATA(arg0)->speed = 600.0f;
    arg0->position[1] += 2500.0f;
    if (flag_getValue(D_808003E8_chiciclebits[index].flag)) {
        arg0->position[1] = ICICLEBITS_DATA(arg0)->baseY;
        actor_disableCollision(arg0);
        func_80101FDC(arg0, 4);
    }
}

void func_808000D0_chiciclebits(Actor* arg0)
{
    f32 dt;

    switch (arg0->unk70_10) {
        case 1:
            break;

        case 2:
            _subaddieDll_entrypoint_7(arg0, 8);
            if (timer_reachedZero(&arg0->unk58)) {
                func_800BBCB8(arg0->position, arg0->position, 1.0f, 6, D_80800430_chiciclebits);
                func_800BBCB8(arg0->position, arg0->position, 1.0f, 8, D_80800468_chiciclebits);
                func_80101FDC(arg0, 3);
            }
            break;

        case 3:
            dt = time_getDelta();
            arg0->position[1] -= ICICLEBITS_DATA(arg0)->speed * dt;
            ICICLEBITS_DATA(arg0)->speed += 2500.0f * dt;
            if (arg0->position[1] < ICICLEBITS_DATA(arg0)->baseY) {
                arg0->position[1] = ICICLEBITS_DATA(arg0)->baseY;
                ICICLEBITS_DATA(arg0)->speed = 600.0f;
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808004A8_chiciclebits);
                func_80101FDC(arg0, 4);
                func_80103110(arg0, 0);
                flag_setValueTrue(D_808003E8_chiciclebits[ICICLEBITS_DATA(arg0)->index].flag);
                func_80018820(0, 5.0f, 0.4f);
            }
            break;
    }
}

s32 func_80800240_chiciclebits(Actor* arg0, s32 msg, s32 arg2)
{
    s32 podless;

    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            podless = !event_sendToActorsOfType(PROP_41C_ICICLE_BITS, EVENT_43_ICICLE_ALREADY_BROKEN, 0);
            _subaddieaudioquick_entrypoint_2(arg0, NULL, D_808004B8_chiciclebits);
            _subaddieaudioquick_entrypoint_2(arg0, NULL, D_808004C8_chiciclebits);
            actor_disableCollision(arg0);
            func_80101FDC(arg0, 2);
            func_80103110(arg0, 1);
            func_80018820(0, 3.0f, 0.5f);
            arg0->unk58 = 1.4f;
            if (podless) {
                _capod_entrypoint_13(arg0->unk0, NULL, 0, 0x11);
            }
            break;

        case EVENT_43_ICICLE_ALREADY_BROKEN:
            if (arg0->unk70_10 == 1) {
                return FALSE;
            }
            break;

        case EVENT_95_ACTOR_SPAWNED:
            func_80103140(arg0, D_808003E8_chiciclebits[ICICLEBITS_DATA(arg0)->index].sfx, arg0->unk0->unk16);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}
