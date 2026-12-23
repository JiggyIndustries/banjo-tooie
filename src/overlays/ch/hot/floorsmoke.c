#include "ch/hot/floorsmoke.h"

void func_808000FC_chhotfloorsmoke(Actor* arg0);
void func_808001E8_chhotfloorsmoke(Actor* arg0, f32 arg1[3]);

void chhotfloorsmoke_update(Actor* arg0);
void func_8080000C_chhotfloorsmoke(Actor* arg0);

ActorData D_808002D0_chhotfloorsmoke = {MARKER_1B3_HFP_HOT_FLOOR_SMOKE, PROP_326_HFP_HOT_FLOOR_SMOKE, 0, 1, NULL, chhotfloorsmoke_update, func_80105834, func_8010A730,
    0x7D0, 0, 0.0f, 0, 0, {{0, 1}}, NULL, NULL, 0, 0, func_8080000C_chhotfloorsmoke,
    actor_new, {{-32768, 1538}}, NULL, NULL};
s16 D_80800318_chhotfloorsmoke[28] = {
    3088, 29, 2525, 45, 1000, 1200, 11, 0, 20, 0, 0, 24578, 34, 153, 256, 768, 896, 21, 0, 153, 42,
    0, 10, 256, 384, 15, 0, 0
};
s16 D_80800350_chhotfloorsmoke[28] = {
    1040, 29, 2525, 45, 100, 200, 11, 0, 20, 0, 0, -32766, 34, 153, 256, 768, 896, 21, 0, 153, 42,
    0, 10, 256, 384, 15, 0, 0
};
s16 D_80800388_chhotfloorsmoke[20] = {19, SFX_4DC_SIZZLING_NOISE, 13, 256, 332, 21, 0, 128, 102, 1, 500, 2500, 0, 0, 0, 0, 0, 0, 0, 0};

ActorData* chhotfloorsmoke_entrypoint_0(void)
{
    return &D_808002D0_chhotfloorsmoke;
}

void func_8080000C_chhotfloorsmoke(Actor* arg0)
{
    arg0->unk64_20 = 1;
    switch (map_getCurrent()) {
        case MAP_12B_HFP_CHILLI_BILLI:
            arg0->unk64_20 = 0;
            arg0->unk6C_0 = 2;
            break;

        case MAP_D1_GGM_INSIDE_CHUFFY_BOILER:
            arg0->unk6C_0 = 1;
            break;

        default:
            arg0->unk6C_0 = 0;
            break;
    }
}

// func_80800090_chhotfloorsmoke
void chhotfloorsmoke_update(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 1:
            func_808000FC_chhotfloorsmoke(arg0);
            break;

        case 2:
            if (timer_reachedZero(&arg0->unk58)) {
                func_80101FDC(arg0, 1);
            }
            break;
    }
}

void func_808000FC_chhotfloorsmoke(Actor* arg0)
{
    f32 duration;
    f32 pos[3];

    switch (arg0->unk6C_0) {
        case 1:
            if (!flag_getValue(FLAG2_66F_GGM_CHUFFY_BOILER_STOKED)) {
                return;
            }
            duration = rand_fBounded(1.0f, 1.5f);
            break;

        case 2:
            duration = rand_fBounded(1.0f, 1.5f);
            break;

        default:
            duration = rand_fBounded(2.0f, 3.0f);
            break;
    }
    func_800CD08C(arg0->unk70_25 - 1, pos);
    pos[1] = arg0->position[1];
    func_808001E8_chhotfloorsmoke(arg0, pos);
    func_80101FDC(arg0, 2);
    arg0->unk58 = duration;
}

void func_808001E8_chhotfloorsmoke(Actor* arg0, f32 arg1[3])
{
    f32 end[3];
    f32 start[3];

    if (func_800E3E8C(arg1, 500.0f)) {
        ml_vec3f_copy(end, arg1);
        end[1] -= 400.0f;
        ml_vec3f_copy(start, arg1);
        start[1] -= 20.0f;
        func_800BABB8(0, start, end, 1.0f, (arg0->unk6C_0 == 2) ? D_80800350_chhotfloorsmoke : D_80800318_chhotfloorsmoke);
    }
    if (arg0->unk64_20 && !flag_getValue(FLAG2_66F_GGM_CHUFFY_BOILER_STOKED)) {
        _subaddieaudioquick_entrypoint_2(arg0, arg1, D_80800388_chhotfloorsmoke);
    }
}
