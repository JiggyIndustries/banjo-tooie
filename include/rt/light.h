#ifndef __RT_LIGHT_H__
#define __RT_LIGHT_H__

#include "common.h"

struct VertexList;

// Map light grid: a header, then the cells (each AABB padded by 20 units), then the vertex records
// (baked color per vertex).
typedef struct {
    s16 origin[3];
    s16 max[3];
    u16 stride_y;
    u16 stride_z;
    u16 cell_count;
    s16 cell_size;
    s32 vertex_count;
    u16 cells[1][2];
} RtSrc;
typedef struct {
    u8 slots[15];
    s8 dirty; // -1 = no vertices, > 0 = vertex colors need rewriting
    s16 min[3];
    s16 max[3];
    s16 first;
    s16 count;
} RtCell;

typedef struct {
    RtCell *list[150];
    RtCell **cur;
} RtCellList;
typedef struct {
    s16 sum[3];
    s16 vertex_idx;
    u8 baked_col[3];
    u8 pad_B;
} RtLight;
typedef struct RtOut {
    RtSrc *src;
    s16 cell_size;
    s16 cell_count;
    f32 inv_cell_size;
    RtCell cells[1];
} RtOut;

void _rtlight_entrypoint_0(void *);
RtOut *_rtlight_entrypoint_1(RtSrc *, struct VertexList *, void *);
void _rtlight_entrypoint_2(RtOut *, struct VertexList *, void *, s32);

#endif
