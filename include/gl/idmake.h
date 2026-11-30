#ifndef __GL_IDMAKE_H__
#define __GL_IDMAKE_H__

#include "common.h"

typedef struct {
    /* 0x00 */ s16 start;
    /* 0x02 */ s16 count;
} GlIdMakeRun;

typedef struct {
    /* 0x00 */ s16 id;
    /* 0x02 */ s16 runCount;
    /* 0x04 */ s32 size;
} GlIdMakeEntry; /* followed by the runs, then the Vtx copies */

typedef struct GlIdMake {
    /* 0x00 */ s32 assetId;
    /* 0x04 */ s32 count;
    /* 0x08 */ f32 position[3];
    /* 0x14 */ struct VertexList *vtxList;
    /* 0x18 */ struct VertexList *vtxList2;
} GlIdMake; /* followed by count GlIdMakeEntry */

// The void * each callback takes is the mesh animation's data.
typedef void (*IdInitFunc)(void *, s32, GlIdMake *, s32, s32);
typedef void (*IdApplyFunc)(void *, GlIdMake *, s32);
typedef void (*IdFreeFunc)(void *);

#include "memory.h"
#include "core1/heap.h"
#include "core2/model/volumelist.h"
#include "core2/model/modelbin.h"
#include "core2/asset.h"
#include "core2/ml.h"
#include "db/id.h"
#include "gl/reflight.h"

struct VertexList;

s32 _glreflight_entrypoint_0(void);
void glidmake_entrypoint_0(GlIdMake*, s32, s16 center[3]);
DbId* _glidmake_entrypoint_1(GlIdMake*);
DbId* glidmake_entrypoint_1(GlIdMake*);
void _glidmake_entrypoint_2(GlIdMake*, s32, s16 lo[3], s16 hi[3]);
void glidmake_entrypoint_2(GlIdMake*, s32, s16 lo[3], s16 hi[3]);
s32 _glidmake_entrypoint_3(GlIdMake*, s32);
s32 glidmake_entrypoint_3(GlIdMake*, s32);
void _glidmake_entrypoint_4(GlIdMake *);
void glidmake_entrypoint_4(GlIdMake *);
GlIdMake* _glidmake_entrypoint_5(s32, f32 position[3]);
GlIdMake* glidmake_entrypoint_5(s32, f32 position[3]);


#endif
