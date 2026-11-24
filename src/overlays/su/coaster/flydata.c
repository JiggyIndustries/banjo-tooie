#include "su/coasterflydata.h"

typedef struct {
    s32 unk0;
    f32 unk4;
    s16 unk8;
} CoasterFlyDataUnk;

CoasterFlyData D_80800290_sucoasterflydata[5] = {{0x2FD, {0, 0xB9, 3, 0xFF, 0x2E, 0xE0, 0, 0xCC, 0, 0x40, 5, 0x36, 0x6D, 0x60, 0,
    0xCC, 0, 0, 5, 0x37, 0x6D, 0x60, 0, 0xB3, 0, 0, 5, 0x37, 0x6D, 0x60, 0, 0xCC,
    0, 0x80, 0, 2, 0, 0xA}}, {0x1A4, {0, 0xB8, 3, 0xFF, 0x2E, 0xE0, 1, 0x40, 0, 0x8C,
    0, 0, 0x6D, 0x60, 1, 0, 0, 0, 4, 0xC2, 0x6D, 0x60, 1, 0x4C, 0, 0, 4, 0xC2, 0x6D,
    0x60, 1, 0x66, 0, 0xCC, 0, 2, 0, 0xA}}, {0x1A5, {0, 0xB8, 3, 0xFF, 0x2E, 0xE0,
    1, 0x40, 0, 0x8C, 0, 0, 0x6D, 0x60, 1, 0, 0, 0, 4, 0xC2, 0x6D, 0x60, 1, 0x4C,
    0, 0, 4, 0xC2, 0x6D, 0x60, 1, 0x66, 0, 0xCC, 0, 3, 0, 0xC}}, {0x2AA, {0, 0x99,
    0, 0, 0, 0, 1, 0, 1, 0, 5, 0x36, 0x6D, 0x60, 0, 0xCC, 0, 0, 6, 0x10, 0x55, 0xF0,
    1, 0, 0, 0, 4, 0xB3, 0x55, 0xF0, 1, 0, 0, 0xCC, 0, 2, 0, 0xA}}, {0x2AD, {0, 0xBA,
    0, 0, 0x2E, 0xE0, 0, 0xCC, 0, 0x40, 5, 0x49, 0x61, 0xA8, 1, 0x80, 0, 0, 5, 0x4A,
    0x61, 0xA8, 1, 0x73, 0, 0, 5, 0x4A, 0x61, 0xA8, 1, 0x99, 0, 0x73, 0, 2, 0, 0xA}}};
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
