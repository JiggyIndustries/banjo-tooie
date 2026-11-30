#ifndef __CORE2_VTX_LISTUTILS_H__
#define __CORE2_VTX_LISTUTILS_H__

#include "common.h"

struct VertexList;

typedef struct {
    /* 0x00 */ u16 start;
    /* 0x02 */ u16 count;
} CollisionGeo;

typedef struct CollisionList {
    /* 0x00 */ s16 min[3];
    /* 0x06 */ s16 max[3];
    /* 0x0C */ u16 stride_y;
    /* 0x0E */ u16 stride_z;
    /* 0x10 */ u16 geo_count;
    /* 0x12 */ s16 cell_size;
    /* 0x14 */ u16 tri_count;
    /* 0x16 */ u8 pad16[0x2];
    /* 0x18 */ CollisionGeo geos[];
} CollisionList;

typedef struct CollisionTri {
    /* 0x00 */ u16 vertex[3];
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u32 flags;
} CollisionTri;

typedef struct {
    /* 0x00 */ s16 position[3][3];
} CollisionTriPositions;

void func_800AAAE0(u8[3][4]);
void func_800AAD28(f32[3][3]);
s32 func_800AAD80(CollisionList *);
s32 func_800AAEF4(f32[3], f32, f32[3], f32[3]);
CollisionTri *func_800AB0BC(CollisionList *, struct VertexList *, f32[3], f32[3], f32[3], u32);
CollisionTri *func_800AB868(CollisionList *, struct VertexList *, f32[3], f32[3], f32, f32[3], f32[3], f32*, s32);
void func_800AB980(void);
void func_800AB9D0(void);
void func_800ABA9C(void);
CollisionTri *func_800AC638(CollisionList *, struct VertexList *, f32[3], f32[3], f32, f32 *, s32, u32);
CollisionTri *func_800AC848(CollisionList *, struct VertexList *, f32[3], f32[3], f32, f32*, f32*, f32, f32 *, s32, s32);
CollisionTri *func_800AC978(CollisionList *, struct VertexList *, f32[3], f32, f32[3], s32);
CollisionTri *func_800AD1AC(CollisionList *, struct VertexList *, f32[3], f32[3], f32, f32*, f32, f32*, s32);
s32 func_800AD2C8(CollisionList *, struct VertexList *, f32[3], f32[3], f32[3], CollisionTriPositions **, s32, f32);
s32 func_800AD894(CollisionList *, struct VertexList *, f32[3], f32[3], f32[3], f32[3], f32);

#endif
