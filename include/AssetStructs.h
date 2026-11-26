#ifndef __ASSET_STRUCT_H__
#define __ASSET_STRUCT_H__
#include "common.h"

typedef struct ImageStruct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    union {
        s32 unk10;
        struct {
            u32 unk10_28 : 4;
            u32 unk10_25 : 3;
            u32 unk10_23 : 2;
            u32 unk10_21 : 2;
            u32 pad10_0 : 21;
        };
    };
    s32 unk14;
    s32 unk18;
    s16 unk1C[3][6];
} ImageStruct;

typedef struct ModelBin {
    /* 0x00 */ u32 magic; // 0x0000000B
    /* 0x04 */ u32 unk4; // geometry layout offset
    /* 0x08 */ s16 unk8; // texture setup offset
    /* 0x0A */ s16 unkA; // geo type
    /* 0x0C */ s32 unkC; // displaylist setup offset
    /* 0x10 */ s32 unk10; // vertex store setup offset
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ u8 pad44[0x48 - 0x44];
    /* 0x48 */ f32 unk48;
} ModelBin; /* Size: 0x50 */

#endif
