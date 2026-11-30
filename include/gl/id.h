#ifndef __GL_ID_H__
#define __GL_ID_H__

#include "common.h"
#include "core2/model/volumelist.h"
#include "core2/model/modelbin.h"
#include "core2/asset.h"
#include "db/vtxnormal.h"
#include "gl/idmake.h"

struct VertexList;

typedef void (*GlIdRunFunc)(s32 id, Vtx* src, Vtx* dst, s32 count, void* arg);
typedef void (*GlIdRunPairFunc)(Vtx* src, Vtx* dst, Vtx* dst2, s32 count, void* arg);
typedef void (*GlIdVtxFunc)(s32 id, Vtx* src, Vtx* dst, void* arg);
typedef void (*GlIdNormalFunc)(Vtx* src, Vtx* dst, void* arg, s8* normal);

void _glid_entrypoint_0(GlIdMake *, s32, GlIdRunFunc, void *);
void _glid_entrypoint_1(GlIdMake *, s32, GlIdRunPairFunc, void *);
void glid_entrypoint_0(GlIdMake*, s32, GlIdRunFunc, void *);
void glid_entrypoint_1(GlIdMake*, s32, GlIdRunPairFunc, void*);
void _glid_entrypoint_2(GlIdMake *, s32, GlIdVtxFunc, void *);
void glid_entrypoint_2(GlIdMake*, s32, GlIdVtxFunc, void *);
void _glid_entrypoint_3(GlIdMake *, s32, GlIdNormalFunc, Unk80132ED0 *);
void glid_entrypoint_3(GlIdMake*, s32, GlIdNormalFunc, Unk80132ED0 *);
void glid_entrypoint_4(GlIdMake*, GlIdVtxFunc, void*);
void _glid_entrypoint_5(GlIdMake*, struct VertexList *);
void glid_entrypoint_5(GlIdMake*, struct VertexList *);
void _glid_entrypoint_6(GlIdMake*, struct VertexList *);
void glid_entrypoint_6(GlIdMake*, struct VertexList *);

#endif
