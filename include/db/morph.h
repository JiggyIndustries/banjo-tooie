#ifndef __DB_MORPH_H__
#define __DB_MORPH_H__

#include "common.h"
#include "core2/1E875C0.h"
#include "core2/1E8A670.h"
#include "core2/1ED9D70.h"
#include "core2/1EEF790.h"
#include "memory.h"

typedef struct {
    /* 0x00 */ s16 count;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ Vtx_t vtx[1];
} DbMorphTarget;

typedef struct {
    /* 0x00 */ s16 bone;
    /* 0x02 */ u8 id;
    /* 0x03 */ u8 count;
    /* 0x04 */ s16 vtxStart;
    /* 0x06 */ s16 vtxCount;
    /* 0x08 */ s32 size;
    /* 0x0C */ DbMorphTarget targets[1];
} DbMorphEntry;

typedef struct {
    /* 0x00 */ s16 count;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ DbMorphEntry entries[1];
} DbMorph;

typedef struct {
    /* 0x00 */ u8 pad0[0x16];
    /* 0x16 */ u16 pad16 : 15;
    /* 0x16 */ u16 morphed : 1;
} DbMorphVtxList;

void _dbmorph_entrypoint_3(DbMorph*, DbMorphVtxList*, void*, s32, f32*);
void _dbmorph_entrypoint_4(DbMorph*, DbMorphVtxList*, void*, s32, void*);

#endif
