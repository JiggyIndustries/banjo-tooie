#ifndef __DB_SHIFT_H__
#define __DB_SHIFT_H__

#include "common.h"
#include "core2/model/volumelist.h"
#include "core2/mlvec2.h"

typedef struct {
    /* 0x00 */ f32 unk0[2];
    /* 0x08 */ f32 unk8[2];
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ s16 vtxIndex;
    /* 0x1A */ s16 count;
    /* 0x1C */ f32 points[1][2];
} DbShiftEntry;

typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ DbShiftEntry entries[1];
} DbShift;

s32 _dbshift_entrypoint_0(DbShift*);
void _dbshift_entrypoint_1(DbShift*, VertexList *, s32, f32[2]);

#endif
