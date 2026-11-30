#ifndef __CORE2_VTX_LIST_H__
#define __CORE2_VTX_LIST_H__

#include "common.h"
#include "core2/asset.h"

typedef struct VertexList {
    /* 0x00 */ s16 minCoord[3];
    /* 0x06 */ s16 maxCoord[3];
    /* 0x0C */ s16 centerCoord[3];
    /* 0x12 */ u16 local_norm;
    /* 0x14 */ u16 global_norm;
    /* 0x16 */ u16 count : 15;
    /* 0x16 */ u16 dirty : 1; // the vertices were changed from the model's (lit, morphed), to be restored first
    /* 0x18 */ Vtx vertices[];
} VertexList;

Vtx* func_800B2190(VertexList *);
void func_800B2198(VertexList *, s32[3], s32[3]);
void func_800B21CC(VertexList *, f32[3], f32[3]);
s32 func_800B2248(VertexList *);
void func_800B2324(VertexList *, Vtx**, Vtx**);
s32 func_800B2344(VertexList *);
f32 func_800B2354(VertexList *);
void func_800B237C(VertexList *, f32*, f32*);
void func_800B23E0(void*);
VertexList *vtxList_clone(VertexList *, s32);
void func_800B25D8(VertexList *, VertexList *, u32 *);

#endif
