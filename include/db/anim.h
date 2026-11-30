#ifndef __DB_ANIM_H__
#define __DB_ANIM_H__

#include "common.h"
#include "core2/anim/anim_defrag.h"
#include "core2/model/volumelist.h"
#include "core2/vtxcache.h"
#include "core2/nc/camaim.h"

struct AnimMtxList;
struct VertexList;

typedef struct DbAnim {
    /* 0x00 */ s16 hasNormals;
    /* 0x02 */ s16 count;
    /* 0x04 */ s16 data[1];
} DbAnim;

void _dbanim_entrypoint_0(DbAnim*, struct VertexList *, struct AnimMtxList *);
void _dbanim_entrypoint_1(DbAnim*, struct VertexList *, struct AnimMtxList *, s8[][4]);

#endif
