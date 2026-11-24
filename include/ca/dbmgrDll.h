#ifndef __CA_DBMGRDLL_H__
#define __CA_DBMGRDLL_H__

#include "common.h"
#include "memory.h"
#include "core1/1E32FE0.h"
#include "core1/heap.h"
#include "core2/1E7EE40.h"
#include "core2/1E9A960.h"
#include "core2/1EBCFC0.h"
#include "ca/dbfunc.h"

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
} D_80119540_Entry;

typedef struct {
    /* 0x00 */ s32 unk0[8];
    /* 0x20 */ s16 unk20[8];
    /* 0x30 */ s32 unk30;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ D_80119540_Entry unk3C[1];
} D_80119540_Data;

void _cadbmgrDll_entrypoint_0(D_80119540_Data**, s32);
void _cadbmgrDll_entrypoint_1(D_80119540_Data**);
s32 _cadbmgrDll_entrypoint_2(D_80119540_Data*, s32, s32);

#endif
