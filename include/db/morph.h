#ifndef __DB_MORPH_H__
#define __DB_MORPH_H__

#include "common.h"
#include "core2/anim/anim_defrag.h"
#include "core2/model/volumelist.h"
#include "core2/vtxcache.h"
#include "core2/nc/camaim.h"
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

typedef struct DbMorph {
    /* 0x00 */ s16 count;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ DbMorphEntry entries[1];
} DbMorph;

void _dbmorph_entrypoint_3(DbMorph*, VertexList*, VertexList *, s32, f32*);
void _dbmorph_entrypoint_4(DbMorph*, VertexList*, VertexList *, s32, AnimMtxList *);

#endif
