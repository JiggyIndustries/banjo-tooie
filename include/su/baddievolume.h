#ifndef __SU_BADDIE_VOLUME_H__
#define __SU_BADDIE_VOLUME_H__

#include "common.h"
#include "core1/mlmtx.h"
#include "core2/1E875C0.h"
#include "core2/rand.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1EDC070.h"
#include "core2/1EDCA30.h"

typedef struct {
    /* 0x00 */ s16 min[3];
    /* 0x06 */ s16 max[3];
    /* 0x0C */ s16 position[3];
    /* 0x12 */ u32 rotation_x : 8;
    /* 0x13 */ u32 rotation_y : 8;
    /* 0x14 */ u32 rotation_z : 8;
    /* 0x15 */ u32 pad15 : 8;
    /* 0x16 */ s8 bone;
    /* 0x17 */ u8 pad17;
} VolumeBox;

typedef struct {
    /* 0x00 */ s16 radius;
    /* 0x02 */ s16 height;
    /* 0x04 */ s16 position[3];
    /* 0x0A */ u32 rotation_x : 8;
    /* 0x0B */ u32 rotation_y : 8;
    /* 0x0C */ u32 rotation_z : 8;
    /* 0x0D */ u32 padD : 8;
    /* 0x0E */ s8 bone;
    /* 0x0F */ u8 padF;
} VolumeCylinder;

typedef struct {
    /* 0x00 */ s16 radius;
    /* 0x02 */ s16 position[3];
    /* 0x08 */ u8 pad8;
    /* 0x09 */ s8 bone;
    /* 0x0A */ u8 padA[2];
} VolumeSphere;

typedef struct {
    /* 0x00 */ s16 boxCount;
    /* 0x02 */ s16 cylinderCount;
    /* 0x04 */ s16 sphereCount;
    /* 0x08 */ VolumeBox boxes[1];
} VolumeSet;

s32 _subaddievolume_entrypoint_0(Actor*, f32 (*)[3], s32, s32, s32*);
#endif
