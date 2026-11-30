#ifndef __CORE2_MODEL_VOLUMELIST_H__
#define __CORE2_MODEL_VOLUMELIST_H__

#include "common.h"
#include "core2/asset.h"
#include "core2/vtx/list.h"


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

s32 func_800B1F8C(VolumeSet *, f32*, f32*, f32, f32 *, struct AnimMtxList *, f32*, f32, f32*, s32);

#endif
