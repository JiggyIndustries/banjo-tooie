#include "ch/hot/watersteam.h"

void func_808000D8_chhotwatersteam(Actor* arg0);
s32 func_8080014C_chhotwatersteam(Actor* arg0, f32 arg1[3]);
s32 func_808001E8_chhotwatersteam(Actor* arg0);

void chhotwatersteam_update(Actor* arg0);
void func_8080000C_chhotwatersteam(Actor* arg0);
s32 func_808000C4_chhotwatersteam(Actor *arg0, s32 arg1, s32 arg2);

ActorData D_80800240_chhotwatersteam = {MARKER_158_GENERIC, PROP_46F_HFP_HOT_WATER_STEAM, 0, 1, NULL, chhotwatersteam_update, func_80105834, func_8010A730,
    0x9C4, 0, 0.0f, 0, 0, {{0, 5}}, NULL, NULL, 0, 0, func_8080000C_chhotwatersteam,
    actor_new, {{-32768, 1538}}, func_808000C4_chhotwatersteam, NULL};
s16 D_80800288_chhotwatersteam[28] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 22, 4608, 45, 20, 40, 27, 250, 350, 24578, 34, 153, 256, 768, 896, 21, 0, 153, 43,
    256, 384, 0, 0, 0, 0, 0, 0
};

ActorData* chhotwatersteam_entrypoint_0(void)
{
    return &D_80800240_chhotwatersteam;
}

void func_8080000C_chhotwatersteam(Actor* arg0)
{
    if (!func_808001E8_chhotwatersteam(arg0)) {
        actorMarker_mark_delete(arg0->unk0);
    }
}

// func_8080003C_chhotwatersteam
void chhotwatersteam_update(Actor* arg0)
{
    if (!func_808001E8_chhotwatersteam(arg0)) {
        actorMarker_mark_delete(arg0->unk0);
        return;
    }
    switch (arg0->unk70_10) {
        case 1:
            func_808000D8_chhotwatersteam(arg0);
            break;

        case 2:
            if (timer_reachedZero(&arg0->unk58)) {
                func_80101FDC(arg0, 1);
            }
            break;
    }
}

s32 func_808000C4_chhotwatersteam(Actor *arg0, s32 arg1, s32 arg2) 
{
    return 0;
}

void func_808000D8_chhotwatersteam(Actor* arg0)
{
    f32 pos[3];

    func_800CD08C(arg0->unk70_25 - 1, pos);
    pos[1] = arg0->position[1];
    if (func_8080014C_chhotwatersteam(arg0, pos)) {
        func_80101FDC(arg0, 2);
        arg0->unk58 = rand_fBounded(0.3f, 0.4f);
    }
}

s32 func_8080014C_chhotwatersteam(Actor* arg0, f32 arg1[3])
{
    f32 end[3];
    f32 start[3];

    if (func_800E3E8C(arg1, 500.0f)) {
        ml_vec3f_copy(end, arg1);
        end[1] -= 400.0f;
        ml_vec3f_copy(start, arg1);
        start[1] -= 20.0f;
        func_800BBCB8(start, end, 1.0f, 1, D_80800288_chhotwatersteam);
        return TRUE;
    }
    return FALSE;
}

s32 func_808001E8_chhotwatersteam(Actor* arg0)
{
    if (arg0->unk74_7 == 0x33) {
        return !flag_getValue(FLAG_31B_HFP_WATER_COOLED);
    }
    return TRUE;
}
