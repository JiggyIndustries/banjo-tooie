#ifndef __GS_PROPPROP_H__
#define __GS_PROPPROP_H__

#include "common.h"

typedef struct PropPropRecord {
    union {
        /* 0x00 */ Unk80132ED0* marker;
        struct {
            /* 0x00 */ u32 unk0_20 : 12;
            /* 0x00 */ u32 unk0_19 : 1;
            /* 0x00 */ u32 unk0_16 : 3;
            /* 0x00 */ u32 unk0_13 : 3;
            /* 0x00 */ u32 unk0_10 : 3;
            /* 0x00 */ u32 unk0_2 : 8; // sprite scale
            /* 0x00 */ u32 unk0_1 : 1;
            /* 0x00 */ u32 unk0_0 : 1;
        };
        struct {
            /* 0x00 */ u16 unk0;
            /* 0x02 */ u8 unk2;
            /* 0x03 */ u8 unk3;
        };
    };
    /* 0x04 */ s16 position[3];
    union {
        struct {
            /* 0x0A */ u16 unkA_11 : 5;
            /* 0x0A */ u16 unkA_6 : 5;
            /* 0x0A */ u16 unkA_5 : 1;
            /* 0x0A */ u16 unkA_4 : 1;
            /* 0x0A */ u16 unkA_3 : 1;
            /* 0x0A */ u16 unkA_2 : 1;
            /* 0x0A */ u16 unkA_1 : 1;
            /* 0x0A */ u16 unkA_0 : 1;
        };
        struct {
            /* 0x0A */ u8 unkA; // model scale
            /* 0x0B */ u8 unkB;
        };
        /* 0x0A */ u16 flags;
    };
} PropPropRecord;

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 pad2_2 : 14;
    /* 0x02 */ u16 unk2_1 : 1;
    /* 0x02 */ u16 pad2_0 : 1;
    /* 0x04 */ s16 position[3];
    /* 0x0A */ u16 unkA_11 : 5;
    /* 0x0A */ u16 unkA_6 : 5;
    /* 0x0A */ u16 unkA_5 : 1;
    /* 0x0A */ u16 padA_1 : 4;
    /* 0x0A */ u16 unkA_0 : 1;
} PropPropFlags;

#include "core1/1E29B60.h"
#include "core2/1E88E90.h"
#include "core2/1E8A670.h"
#include "core2/1E8BFE0.h"
#include "core2/1E993C0.h"
#include "core2/1EC4CC0.h"
#include "core2/1EC8070.h"
#include "gs/proplookup.h"

void _gspropprop_entrypoint_2(PropPropRecord*);
void _gspropprop_entrypoint_3(PropPropRecord*, GraphicsBuffers*);

#endif
