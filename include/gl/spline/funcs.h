#ifndef __GL_SPLINE_FUNCS_H__
#define __GL_SPLINE_FUNCS_H__

#include "common.h"
#include "core1/1E32FE0.h"
#include "core2/1EA1270.h"
#include "core2/1EAF950.h"
#include "core2/1EDED00.h"
#include "core2/1EE1510.h"
#include "gl/splinefind.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    union {
        struct {
            /* 0x04 */ u32 unk4_21 : 11;
            /* 0x04 */ u32 unk4_20 : 1;
            /* 0x04 */ u32 unk4_18 : 2;
            /* 0x04 */ u32 unk4_16 : 2;
            /* 0x04 */ u32 unk4_7 : 9;
            /* 0x04 */ u32 unk4_4 : 3;
            /* 0x04 */ u32 unk4_1 : 3;
            /* 0x04 */ u32 unk4_0 : 1;
        };
        struct {
            /* 0x04 */ u32 unk31 : 1;
            /* 0x04 */ u32 unk16 : 15;
            /* 0x04 */ u32 unk8 : 8;
            /* 0x04 */ u32 unk4 : 4;
        } type7;
        /* 0x04 */ u16 flag;
    };
    /* 0x08 */ u32 unk8_22 : 10;
    /* 0x08 */ u32 unk8_11 : 11;
    /* 0x08 */ u32 unk8_10 : 1;
    /* 0x08 */ u32 unk8_9 : 1;
    /* 0x08 */ u32 unk8_8 : 1;
    /* 0x08 */ u32 unk8_0 : 8;
    union {
        struct {
            /* 0x0C */ u32 unkC_23 : 9;
            /* 0x0C */ u32 unkC_12 : 11;
            /* 0x0C */ u32 unkC_1 : 11;
            /* 0x0C */ u32 unkC_0 : 1;
        };
        struct {
            /* 0x0C */ u32 unk22 : 10;
            /* 0x0C */ u32 unk21 : 1;
            /* 0x0C */ u32 unk13 : 8;
        } type7C;
        /* 0x0C */ u8 type0C;
    };
    union {
        struct {
            /* 0x10 */ u32 id : 11;
            /* 0x10 */ u32 unk10_9 : 12;
            /* 0x10 */ u32 unk10_8 : 1;
            /* 0x10 */ u32 unk10_7 : 1;
            /* 0x10 */ u32 unk10_1 : 6;
            /* 0x10 */ u32 unk10_0 : 1;
        };
        struct {
            /* 0x10 */ u32 unk10 : 22;
            /* 0x10 */ u32 unk4 : 6;
            /* 0x10 */ u32 unk3 : 1;
        } type7_10;
    };
} GlSplineNode;

typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ GlSplineNode nodes[1];
} GlSplineNodes;

typedef struct {
    /* 0x00 */ u32 unk0 : 8;
    /* 0x00 */ u32 unk0_11 : 13;
    /* 0x00 */ s32 unk2_1 : 10;
    /* 0x00 */ u32 unk2_0 : 1;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ u8 pad10[0x4];
    /* 0x14 */ f32 unk14;
    /* 0x18 */ u8 pad18[0x4];
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ u32 unk24_17 : 15;
    /* 0x24 */ u32 unk24_16 : 1;
    /* 0x24 */ u32 unk24_15 : 1;
    /* 0x24 */ u32 unk24_14 : 1;
    /* 0x24 */ u32 unk24_13 : 1;
    /* 0x24 */ u32 unk24_9 : 4;
    /* 0x24 */ u32 unk24_6 : 3;
    /* 0x24 */ u32 unk24_0 : 6;
    /* 0x28 */ u32 unk28_29 : 3;
    /* 0x28 */ u32 unk28_28 : 1;
    /* 0x28 */ u32 unk28_26 : 2;
    /* 0x28 */ u32 unk28_6 : 20;
    /* 0x28 */ u32 unk28_0 : 6;
    /* 0x2C */ u8 pad2C[0x4];
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
    /* 0x3C */ f32 unk3C;
    /* 0x40 */ u32 unk40_23 : 9;
    /* 0x40 */ u32 unk40_14 : 9;
    /* 0x40 */ u32 unk40_5 : 9;
    /* 0x40 */ u32 unk40_0 : 5;
    /* 0x44 */ u32 unk44_31 : 1;
    /* 0x44 */ u32 unk44_29 : 2;
    /* 0x44 */ u32 unk44_20 : 9;
    /* 0x44 */ u32 unk44_0 : 20;
} GlSplineFollower;

s32 glsplinefuncs_entrypoint_0(s32, s32*, f32*, f32[3], s32, f32*, f32*);
s32 _glsplinefuncs_entrypoint_0(s32, s32*, f32*, f32[3], s32, f32*, f32*);
void _glsplinefuncs_entrypoint_1(s32, s32, s32);

#endif
