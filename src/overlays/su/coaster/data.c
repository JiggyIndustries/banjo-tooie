#include "su/coasterdata.h"

typedef struct {
    s32 unk0;
    f32 unk4;
    s16 unk8;
} CoasterDataUnk;

CoasterData D_808003C0_sucoasterdata[9] = {{0x15A, {0, 0xBE, 4, 0xBB, 0x6D, 0x60, 0, 0xE6, 0, 0x33, 3, 0xFF, 0x6D, 0x60, 1,
    0, 0, 0x80, 4, 0xBD, 0x6D, 0x60, 0, 0xB3, 0, 0x19, 4, 0xBD, 0x6D, 0x60, 0, 0xCC,
    0, 0x19, 4, 0x43, 0x6D, 0x60, 1, 0xB3, 0, 0, 0, 0, 0x6D, 0x60, 1, 0, 0, 0, 0,
    0, 0x6D, 0x60, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0x20, 0, 0, 0, 0, 0, 0xFF, 0xFF},
    0x8C, {0x3D, 0xF5, 0xC2, 0x8F, 0, 8, 0, 0xC8, 0, 0x50, 0, 0x32, 0, 0, 0, 0}},
    {0x1A2, {0, 0xBF, 4, 0xBE, 0x6D, 0x60, 1, 0, 0, 0x19, 3, 0xFF, 0x3E, 0x80, 1,
    0, 0, 0x73, 4, 0xBE, 0x6D, 0x60, 0, 0xE6, 0, 0x4C, 4, 0xC2, 0x6D, 0x60, 1, 0,
    0, 0x19, 4, 0x43, 0x6D, 0x60, 1, 0xB3, 0, 0, 4, 0x16, 0x3E, 0x80, 1, 0, 0, 0x99,
    0, 0, 0x6D, 0x60, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0xFF, 0xFF},
    0x50, {0x3D, 0xF5, 0xC2, 0x8F, 0, 8, 0, 0x96, 0, 0x3C, 0, 0x32, 0, 1, 0, 0}},
    {0x1A1, {0, 0xC0, 0, 0, 0x6D, 0x60, 1, 0, 0, 0x19, 3, 0xFF, 0x3E, 0x80, 1, 0,
    0, 0x66, 4, 0xD0, 0x6D, 0x60, 0, 0xE6, 0, 0, 4, 0xD0, 0x6D, 0x60, 1, 0, 0, 0x19,
    4, 0x43, 0x6D, 0x60, 1, 0xB3, 0, 0, 0, 0, 0x6D, 0x60, 1, 0, 0, 0, 0, 0, 0x6D,
    0x60, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xFF, 0xFF}, 0x64, {0x3D,
    0xF5, 0xC2, 0x8F, 0, 8, 0, 0xC8, 0, 0x50, 0, 0x41, 0, 1, 0, 0}}, {0x190, {0,
    0xC1, 4, 0xF9, 0x61, 0xA8, 1, 0xB3, 0, 0x33, 0, 0, 0x6D, 0x60, 1, 0, 0, 0, 4,
    0xF8, 0x61, 0xA8, 1, 0x8C, 0, 0x19, 4, 0xF8, 0x61, 0xA8, 1, 0xB3, 0, 0x19, 4,
    0x43, 0x6D, 0x60, 1, 0xB3, 0, 0, 4, 0x16, 0x3E, 0x80, 1, 0, 0, 0x82, 0, 0, 0x6D,
    0x60, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0x80, 0, 0, 0, 0, 2, 0xFF, 0xFF}, 0xC8, {0x3D,
    0xF5, 0xC2, 0x8F, 0, 8, 0, 0xC8, 0, 0x64, 0, 0x46, 0, 2, 0, 0}}, {0x2FE, {0,
    0x58, 5, 0xCF, 0x6D, 0x60, 0, 0x99, 0, 0x33, 5, 0xBC, 0x6D, 0x60, 0, 0x80, 0,
    0x66, 5, 0x10, 0x6D, 0x60, 0, 0x99, 0, 0x19, 4, 0xF3, 0x6D, 0x60, 0, 0x80, 0,
    0, 4, 0x43, 0x6D, 0x60, 1, 0xB3, 0, 0, 0, 0, 0x6D, 0x60, 1, 0, 0, 0, 0, 0, 0x6D,
    0x60, 1, 0, 0, 0, 0, 3, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0xFF, 0xFF}, 0x96, {0x3D,
    0xF5, 0xC2, 0x8F, 0, 8, 0, 0xC8, 0, 0x64, 0, 0x46, 0, 0, 0, 0}}, {0x32B, {0,
    0xC2, 5, 0xE5, 0x61, 0xA8, 1, 0x99, 0, 0x33, 3, 0xFF, 0x3E, 0x80, 1, 0, 0, 0x80,
    5, 0x4A, 0x61, 0xA8, 1, 0x40, 0, 0x19, 5, 0x4A, 0x61, 0xA8, 1, 0x66, 0, 0x19,
    4, 0x43, 0x6D, 0x60, 1, 0xB3, 0, 0, 0, 0, 0x6D, 0x60, 1, 0, 0, 0, 0, 0, 0x6D,
    0x60, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xFF, 0xFF}, 0x8C, {0x3D,
    0xF5, 0xC2, 0x8F, 0, 8, 0, 0xC8, 0, 0x46, 0, 0x46, 0, 2, 0, 0}}, {0x326, {0,
    0xC3, 5, 0xE9, 0x61, 0xA8, 1, 0x33, 0, 0x33, 3, 0xFF, 0x3E, 0x80, 1, 0, 0, 0x66,
    5, 0xEA, 0x61, 0xA8, 0, 0xE6, 0, 0x19, 5, 0xEB, 0x61, 0xA8, 0, 0xE6, 0, 0x19,
    4, 0x43, 0x6D, 0x60, 1, 0xB3, 0, 0, 5, 0xC1, 0x55, 0xF0, 0, 0xCC, 0, 0x94, 0,
    0, 0x6D, 0x60, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0xFF, 0xFF}, 0x96,
    {0x3D, 0xF5, 0xC2, 0x8F, 0, 8, 0, 0xC8, 0, 0x64, 0, 0x64, 0, 2, 0, 0}}, {0xAA,
    {0, 0xC4, 6, 0x17, 0x75, 0x30, 0, 0xD9, 0, 0x33, 3, 0xFF, 0x3E, 0x80, 1, 0, 0,
    0x80, 6, 0x18, 0x75, 0x30, 0, 0xE6, 0, 0x19, 6, 0x19, 0x75, 0x30, 0, 0xE6, 0,
    0x19, 4, 0x43, 0x6D, 0x60, 1, 0xB3, 0, 0, 0, 0, 0x6D, 0x60, 1, 0, 0, 0, 5, 0xEC,
    0x6D, 0x60, 0, 0xCC, 0, 0x66, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xFF, 0xFF},
    0x78, {0x3D, 0xF5, 0xC2, 0x8F, 0, 8, 0, 0x96, 0, 0x64, 0, 0x46, 0, 5, 0, 0}},
    {0x2F7, {0, 0xC5, 0, 0, 0x61, 0xA8, 1, 0, 0, 0x33, 3, 0xFF, 0x3E, 0x80, 1, 0,
    0, 0x80, 5, 0xED, 0x6D, 0x60, 1, 0, 0, 0x4C, 5, 0xEE, 0x6D, 0x60, 1, 0, 0, 0x33,
    4, 0x43, 0x6D, 0x60, 1, 0xB3, 0, 0, 0, 0, 0x6D, 0x60, 1, 0, 0, 0, 0, 0, 0x6D,
    0x60, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xFF, 0xFF}, 0xA0, {0x3D,
    0xF5, 0xC2, 0x8F, 0, 8, 0, 0xC8, 0, 0x46, 0, 0x46, 0, 2, 0, 0}}};
CoasterDataUnk D_808006FC_sucoasterdata[7] = {{42, 1.8f, 555}, {30, 1.5f, 540}, {16, 1.5f, 526}, {20, 1.85f, 536}, {6, 1.85f,
    522}, {3, 2.2f, 274}, {68, 1.6f, 583}};
CoasterDataUnk D_80800750_sucoasterdata[7] = {{18, 2.2f, 555}, {30, 1.5f, 540}, {16, 1.5f, 526}, {20, 1.85f, 536}, {6, 1.85f,
    522}, {3, 2.2f, 274}, {68, 1.6f, 583}};
CoasterDataUnk D_808007A4_sucoasterdata[7] = {{18, 2.2f, 556}, {30, 1.5f, 540}, {16, 1.5f, 526}, {20, 1.85f, 536}, {6, 1.85f,
    522}, {3, 2.2f, 274}, {68, 1.6f, 583}};
CoasterDataUnk D_808007F8_sucoasterdata[7] = {{18, 2.5f, 252}, {30, 1.5f, 540}, {16, 1.5f, 526}, {20, 1.85f, 536}, {6, 1.85f,
    522}, {3, 2.2f, 274}, {68, 1.6f, 583}};
CoasterDataUnk D_8080084C_sucoasterdata[7] = {{44, 0.8f, 554}, {30, 0.8f, 540}, {16, 0.8f, 526}, {20, 0.7f, 511}, {6, 0.7f, 511},
    {1, 1.2f, 18}, {68, 0.95f, 253}};
CoasterDataUnk D_808008A0_sucoasterdata[7] = {{42, 1.0f, 18}, {30, 1.0f, 540}, {16, 1.0f, 526}, {20, 1.0f, 536}, {6, 1.0f, 522},
    {3, 0.8f, 274}, {44, 1.1f, 299}};
CoasterDataUnk D_808008F4_sucoasterdata[7] = {{42, 1.4f, 43}, {30, 1.4f, 540}, {16, 1.4f, 526}, {20, 1.4f, 536}, {6, 1.4f, 522},
    {3, 2.1f, 274}, {46, 2.4f, 557}};
CoasterDataUnk D_80800948_sucoasterdata[6] = {{18, 1.6f, 252}, {30, 1.3f, 284}, {16, 1.3f, 270}, {20, 1.0f, 536}, {6, 1.0f, 522}, {1, 1.5f, 274}};
CoasterDataUnk D_80800990_sucoasterdata[7] = {{3, 1.8f, 42}, {30, 1.0f, 28}, {16, 1.0f, 14}, {28, 1.0f, 30}, {14, 1.0f, 16}, {20,
    0.7f, 24}, {6, 0.7f, 10}};

s32 sucoasterdata_entrypoint_0(Actor* arg0)
{
    s32 id;
    s32 i;

    id = arg0->unk0->unk24_22;
    for (i = 0; i < 9; i++) {
        if (id == D_808003C0_sucoasterdata[i].unk0) {
            return i;
        }
    }
    return 0;
}

CoasterData* sucoasterdata_entrypoint_1(s32 arg0)
{
    return &D_808003C0_sucoasterdata[arg0];
}

s32 sucoasterdata_entrypoint_2(u32 arg0)
{
    switch (arg0) {
        case 0:
            return 60;
        case 1:
            return 60;
        case 2:
            return 90;
        case 3:
            return 120;
        case 4:
            return 50;
        case 5:
            return 120;
        case 6:
            return 80;
        case 7:
            return 40;
        case 8:
            return 120;
    }
    return 0;
}

s32 sucoasterdata_entrypoint_3(u32 arg0)
{
    switch (arg0) {
        case 0:
            return 240;
        case 1:
            return 210;
        case 2:
            return 180;
        case 3:
            return 300;
        case 4:
            return 120;
        case 5:
            return 300;
        case 6:
            return 200;
        case 7:
            return 170;
        case 8:
            return 200;
    }
    return 0;
}

s32 sucoasterdata_entrypoint_4(u32 arg0)
{
    switch (arg0) {
        case 0:
            return 320;
        case 1:
            return 300;
        case 2:
            return 340;
        case 3:
            return 360;
        case 4:
            return 400;
        case 5:
            return 380;
        case 6:
            return 420;
        case 7:
            return 440;
        case 8:
            return 460;
    }
    return 0;
}

void* sucoasterdata_entrypoint_5(u32 arg0, s32 id, s32* count)
{
    switch (arg0) {
        case 0:
            *count = 7;
            return D_8080084C_sucoasterdata;
        case 1:
            *count = 7;
            return D_80800990_sucoasterdata;
        case 3:
            switch (id) {
                case 0x327:
                    *count = 7;
                    return D_808006FC_sucoasterdata;
                case 0x328:
                    *count = 7;
                    return D_80800750_sucoasterdata;
                case 0x329:
                    *count = 7;
                    return D_808007A4_sucoasterdata;
                case 0x32A:
                    *count = 7;
                    return D_808007F8_sucoasterdata;
            }
            break;
        case 5:
            *count = 7;
            return D_808008A0_sucoasterdata;
        case 6:
            *count = 7;
            return D_808008F4_sucoasterdata;
        case 7:
            *count = 6;
            return D_80800948_sucoasterdata;
    }
    *count = 0;
    return NULL;
}
