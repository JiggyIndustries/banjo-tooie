#include "su/coasterflydata.h"

typedef struct {
    s32 unk0;
    f32 unk4;
    s16 unk8;
} CoasterFlyDataUnk;

CoasterFlyData D_80800290_sucoasterflydata[5] = {
    {MARKER_2FD_LIL_TERRY, 185, {{SFX_3FF_CLAW_SWIPE, 12000, 204, 64}, {SFX_536_TERRY_BABY_ALERT, 28000, 204, 0}, {SFX_537_TERRY_BABY_OW, 28000, 179, 0}, {SFX_537_TERRY_BABY_OW, 28000, 204, 128}}, 2, 10},
    {MARKER_1A4_GRUNTYDACTYL_1, 184, {{SFX_3FF_CLAW_SWIPE, 12000, 320, 140}, {0, 28000, 256, 0}, {SFX_4C2_DIGGER_GROUND_DIE, 28000, 332, 0}, {SFX_4C2_DIGGER_GROUND_DIE, 28000, 358, 204}}, 2, 10},
    {MARKER_1A5_GRUNTYDACTYL_2, 184, {{SFX_3FF_CLAW_SWIPE, 12000, 320, 140}, {0, 28000, 256, 0}, {SFX_4C2_DIGGER_GROUND_DIE, 28000, 332, 0}, {SFX_4C2_DIGGER_GROUND_DIE, 28000, 358, 204}}, 3, 12},
    {MARKER_2AA_ZUBBA, 153, {{0, 0, 256, 256}, {SFX_536_TERRY_BABY_ALERT, 28000, 204, 0}, {SFX_610_ZUBBA_OW, 22000, 256, 0}, {SFX_4B3_GLOBBLE_DIE, 22000, 256, 204}}, 2, 10},
    {MARKER_2AD_FIRE_IMP, 186, {{0, 12000, 204, 64}, {SFX_549_CAPTAIN_BLACKEYE_TALK_2, 25000, 384, 0}, {SFX_54A_CAPTAIN_BLACKEYE_TALK_3, 25000, 371, 0}, {SFX_54A_CAPTAIN_BLACKEYE_TALK_3, 25000, 409, 115}}, 2, 10},
};
CoasterFlyDataUnk D_80800358_sucoasterflydata[7] = {{18, 2.2f, 554}, {44, 1.6f, 558}, {1, 1.6f, 530}, {22, 1.6f, 540}, {8, 1.6f, 526},
    {24, 1.4f, 513}, {10, 1.4f, 513}};
CoasterFlyDataUnk D_808003AC_sucoasterflydata[6] = {{43, 2.5f, 556}, {1, 1.6f, 530}, {22, 1.6f, 540}, {8, 1.6f, 526}, {24, 1.4f, 513}, {10, 1.4f, 513}};
CoasterFlyDataUnk D_808003F4_sucoasterflydata[6] = {{18, 1.2f, 554}, {30, 1.0f, 28}, {16, 1.0f, 14}, {20, 1.0f, 24}, {6, 1.0f, 10}, {51, 1.2f, 566}};
CoasterFlyDataUnk D_8080043C_sucoasterflydata[6] = {{42, 1.5f, 43}, {3, 1.0f, 18}, {30, 0.7f, 28}, {16, 0.7f, 14}, {20, 0.7f, 24}, {6, 0.7f, 10}};

s32 sucoasterflydata_entrypoint_0(Actor* arg0)
{
    s32 id;
    s32 i;

    id = arg0->unk0->unk24_22;
    for (i = 0; i < 5; i++) {
        if (id == D_80800290_sucoasterflydata[i].unk0) {
            return i;
        }
    }
    return 0;
}

CoasterFlyData* sucoasterflydata_entrypoint_1(s32 arg0)
{
    return &D_80800290_sucoasterflydata[arg0];
}

void* sucoasterflydata_entrypoint_2(u32 arg0, s32* count)
{
    switch (arg0) {
        case 0:
            *count = 7;
            return D_80800358_sucoasterflydata;
        case 1:
        case 2:
            *count = 6;
            return D_808003AC_sucoasterflydata;
        case 3:
            *count = 6;
            return D_808003F4_sucoasterflydata;
        case 4:
            *count = 6;
            return D_8080043C_sucoasterflydata;
    }
    *count = 0;
    return NULL;
}

s32 sucoasterflydata_entrypoint_3(u32 arg0)
{
    switch (arg0) {
        case 0:
            return 300;
        case 1:
            return 250;
        case 2:
            return 250;
        case 3:
            return 300;
        case 4:
            return 300;
    }
    return 0;
}

s32 sucoasterflydata_entrypoint_4(u32 arg0)
{
    switch (arg0) {
        case 0:
            return 400;
        case 1:
            return 300;
        case 2:
            return 300;
        case 3:
            return 400;
        case 4:
            return 400;
    }
    return 0;
}

s32 sucoasterflydata_entrypoint_5(u32 arg0)
{
    switch (arg0) {
        case 0:
            return 800;
        case 1:
            return 600;
        case 2:
            return 600;
        case 3:
            return 1200;
        case 4:
            return 1000;
    }
    return 0;
}
