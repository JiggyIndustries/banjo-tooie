#ifndef __CA_DBMGRDLL_H__
#define __CA_DBMGRDLL_H__

#include "common.h"
#include "memory.h"
#include "core1/handle.h"
#include "core1/heap.h"
#include "core2/nc/cameranodelist.h"
#include "core2/sfx/source.h"
#include "core2/viewport.h"
#include "ca/dbfunc.h"

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
} D_80119540_Entry;

typedef struct {
    /* 0x00 */ s32 unk0[8];
    /* 0x20 */ s16 unk20[8];
    /* 0x30 */ s32 unk30;
    /* 0x34 */ u8 *unk34;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ D_80119540_Entry unk3C[1];
} D_80119540_Data;

void _cadbmgrDll_entrypoint_0(D_80119540_Data**, s32);
void _cadbmgrDll_entrypoint_1(D_80119540_Data**);
s32 _cadbmgrDll_entrypoint_2(D_80119540_Data*, s32, s32);

#endif
