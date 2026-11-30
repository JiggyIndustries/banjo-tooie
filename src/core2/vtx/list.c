#include "core2/vtx/list.h"

Vtx* func_800B2190(VertexList *list)
{

    return list->vertices;
}

void func_800B2198(VertexList *list, s32 min[3], s32 max[3])
{

    min[0] = list->minCoord[0];
    min[1] = list->minCoord[1];
    min[2] = list->minCoord[2];

    max[0] = list->maxCoord[0];
    max[1] = list->maxCoord[1];
    max[2] = list->maxCoord[2];
}

void func_800B21CC(VertexList *list, f32 min[3], f32 max[3])
{

    min[0] = list->minCoord[0];
    min[1] = list->minCoord[1];
    min[2] = list->minCoord[2];

    max[0] = list->maxCoord[0];
    max[1] = list->maxCoord[1];
    max[2] = list->maxCoord[2];
}

s32 func_800B2248(VertexList *list)
{
    s32 max;
    s32 val;

    max = mlAbsF(list->minCoord[0]);
    val = mlAbsF(list->minCoord[2]);
    if (max < val) {
        max = val;
    }
    val = mlAbsF(list->maxCoord[0]);
    if (max < val) {
        max = val;
    }
    val = mlAbsF(list->maxCoord[2]);
    if (max < val) {
        max = val;
    }
    return max;
}

void func_800B2324(VertexList *list, Vtx** begin, Vtx** end)
{

    *begin = list->vertices;
    *end = &(*begin)[list->count];
}

s32 func_800B2344(VertexList *list)
{

    return list->count;
}

f32 func_800B2354(VertexList *list)
{

    return list->global_norm;
}

void func_800B237C(VertexList *list, f32* center, f32* norm)
{

    center[0] = list->centerCoord[0];
    center[1] = list->centerCoord[1];
    center[2] = list->centerCoord[2];
    *norm = list->local_norm;
}

void func_800B23E0(void* arg0) 
{
    heap_free(arg0);
}

// func_800B2400
VertexList *vtxList_clone(VertexList *list, s32 arg1)
{
    void* new;
    s32 size;

    size = sizeof(VertexList) + list->count * sizeof(Vtx);
    new = heap_alloc_sided(size, arg1 ? 1 : 2);
    aligned4_memcpy(new, list, size);
    return new;
}

void func_800B2464(VertexList *this, s32 color[3], VertexList *src)
{
    Vtx* start;
    Vtx* end;
    Vtx* vtx;
    Vtx* srcVtx;
    s32 i;

    if (color[0] == 0xFF && color[1] == 0xFF && color[2] == 0xFF) {
        return;
    }
    start = this->vertices;
    end = start + this->count;
    for (vtx = start, srcVtx = src->vertices; vtx < end; vtx++, srcVtx++) {
        for (i = 0; i < 3; i++) {
            vtx->v.cn[i] = (srcVtx->v.cn[i] * color[i]) >> 8;
        }
    }
    osWritebackDCache(start, (end - start) * sizeof(Vtx));
}

void func_800B2540(VertexList* this, s32 color[3])
{
    Vtx* start;
    Vtx* end;
    Vtx* vtx;
    int i;

    start = this->vertices;
    end = start + this->count;
    for (vtx = start; vtx < end; vtx++) {
        for (i = 0; i < 3; i++) {
            vtx->v.cn[i] = color[i];
        }
    }
    osWritebackDCache(start, (end - start) * sizeof(Vtx));
}

// Vertex colors = src color * palette color / 256.
void func_800B25D8(VertexList *dst_list, VertexList *src_list, u32 *unk_0)
{
    unsigned char unk_1;
    long rgb[4];
    Vtx *dst_verts;
    Vtx *dst_end;
    Vtx *dst;
    Vtx *src;
    s32 i;
    dst_verts = dst_list->vertices;
    dst_end = dst_list->count + dst_list->vertices;
    dst = dst_verts;
    src = src_list->vertices;
    for (; dst < dst_end; dst++, src++) {
        _dbpalette_entrypoint_0(unk_0, src->v.flag & 0x1FF, rgb);
        for (i = 0; i < 3; i++) {
            dst->v.cn[i] = (src->v.cn[i] * rgb[i]) >> 8;
        }
    }
    osWritebackDCache(dst_verts, (dst_end - dst_verts) * sizeof(Vtx));
}

void func_800B26C8(void* arg0)
{
    defrag(arg0);
}
