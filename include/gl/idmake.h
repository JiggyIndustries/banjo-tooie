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

typedef struct {
    /* 0x00 */ s32 assetId;
    /* 0x04 */ s32 count;
    /* 0x08 */ f32 position[3];
    /* 0x14 */ void* vtxList;
    /* 0x18 */ void* vtxList2;
} GlIdMake; /* followed by count GlIdMakeEntry */

#include "memory.h"
#include "core1/heap.h"
#include "core2/1E8A670.h"
#include "core2/1E8BFE0.h"
#include "core2/1EAF950.h"
#include "core2/1EC8070.h"
#include "db/id.h"
#include "gl/reflight.h"

s32 _glreflight_entrypoint_0();
void glidmake_entrypoint_0(GlIdMake*, s32, s16 center[3]);
DbId* _glidmake_entrypoint_1(GlIdMake*);
DbId* glidmake_entrypoint_1(GlIdMake*);
void _glidmake_entrypoint_2(GlIdMake*, s32, s16 lo[3], s16 hi[3]);
void glidmake_entrypoint_2(GlIdMake*, s32, s16 lo[3], s16 hi[3]);
s32 _glidmake_entrypoint_3(GlIdMake*, s32);
s32 glidmake_entrypoint_3(GlIdMake*, s32);
void _glidmake_entrypoint_4(s32);
void glidmake_entrypoint_4(void*);
GlIdMake* _glidmake_entrypoint_5(s32, f32 position[3]);
GlIdMake* glidmake_entrypoint_5(s32, f32 position[3]);


#endif
