#ifndef __CORE2_MODEL_VOLUMELIST_H__
#define __CORE2_MODEL_VOLUMELIST_H__

#include "common.h"
#include "core2/asset.h"


struct AnimMtxList;
struct ImageStruct;

typedef struct {
    /* 0x00 */ s16 min[3];
    /* 0x06 */ s16 max[3];
    /* 0x0C */ s16 position[3];
    /* 0x12 */ u8 rotation[3];
    /* 0x15 */ u8 id;
    /* 0x16 */ s8 bone;
    /* 0x17 */ u8 pad17;
} VolumeBox;

typedef struct {
    /* 0x00 */ s16 radius;
    /* 0x02 */ s16 height;
    /* 0x04 */ s16 position[3];
    /* 0x0A */ u8 rotation[3];
    /* 0x0D */ u8 id;
    /* 0x0E */ s8 bone;
    /* 0x0F */ u8 padF;
} VolumeCylinder;

typedef struct {
    /* 0x00 */ s16 radius;
    /* 0x02 */ s16 position[3];
    /* 0x08 */ u8 id;
    /* 0x09 */ s8 bone;
    /* 0x0A */ u8 padA[2];
} VolumeSphere;

typedef struct VolumeSet {
    /* 0x00 */ s16 boxCount;
    /* 0x02 */ s16 cylinderCount;
    /* 0x04 */ s16 sphereCount;
    /* 0x06 */ u8 pad6[0x2];
    /* 0x08 */ VolumeBox boxes[]; // then the cylinders, then the spheres
} VolumeSet;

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

s32 func_800B1F8C(VolumeSet *, f32*, f32*, f32, f32 *, struct AnimMtxList *, f32*, f32, f32*, s32);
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
