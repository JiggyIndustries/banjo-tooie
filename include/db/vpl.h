#ifndef __DB_VPL_H__
#define __DB_VPL_H__

#include "common.h"

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ s16 unk4[3];
    /* 0x0A */ s16 unkA[3];
    /* 0x10 */ s32 unk10;
} DbVplBlock;

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
} DbVplRange;

typedef struct DbVplEntry {
    /* 0x00 */ s32 id;
    /* 0x04 */ u8 pad4[0x4];
    /* 0x08 */ s16 lo[3];
    /* 0x0E */ s16 hi[3];
    /* 0x14 */ DbVplRange ranges[1];
} DbVplEntry;

typedef struct DbVpl {
    /* 0x00 */ s16 min[3];
    /* 0x06 */ s16 max[3];
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u16 unkE;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u8 pad12[0x2];
    /* 0x14 */ s32 blockCount;
    /* 0x18 */ f32 scale;
    /* 0x1C */ s32 blockOffset;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ u8 pad24[0x8];
    /* 0x2C */ s32 count;
    /* 0x30 */ s32 offsets[1];
} DbVpl;

#include "memory.h"
#include "core2/model/volumelist.h"

struct VertexList;

s32* _dbvpl_entrypoint_0(DbVpl*, s32);
void _dbvpl_entrypoint_1(DbVpl *, Vtx*, struct VertexList *, s32[3]);

#endif
