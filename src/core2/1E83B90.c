#include "common.h"

#include "core2/1EC8070.h"
#include "core2/1ECB9F0.h"
#include "core1/mlmtx.h"
#include "core1/heap.h"
#include "memory.h"

// The collision list of a model; the triangles follow the geos.
typedef struct {
    /* 0x00 */ u16 start;
    /* 0x02 */ u16 count;
} CollisionGeo;

typedef struct {
    /* 0x00 */ u16 vertex[3];
    /* 0x06 */ u8 pad6[0x2];
    /* 0x08 */ u32 flags;
} CollisionTri;

typedef struct {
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

// Same as in core2/1E8A670.c.
typedef struct {
    /* 0x00 */ s16 minCoord[3];
    /* 0x06 */ s16 maxCoord[3];
    /* 0x0C */ s16 centerCoord[3];
    /* 0x12 */ u16 local_norm;
    /* 0x14 */ u16 global_norm;
    /* 0x16 */ u16 count : 15;
    /* 0x16 */ u16 unk16_0 : 1;
    /* 0x18 */ Vtx vertices[];
} VertexList;

typedef struct {
    /* 0x00 */ f32 position[3][3];
    /* 0x24 */ f32 color[3][4];
} HitCache;

typedef struct {
    /* 0x000 */ CollisionGeo *geos[100];
    /* 0x190 */ CollisionGeo **end;
} GeoList;

// The scratch list of candidate triangles used by the sweep query.
typedef struct {
    /* 0x00 */ f32 edgeAB[3];
    /* 0x0C */ f32 edgeAC[3];
    /* 0x18 */ f32 normal[3];
    /* 0x24 */ CollisionTri *triangle;
    /* 0x28 */ f32 vertices[3][3];
} ScratchEntry;

typedef struct ScratchBlock {
    /* 0x00 */ struct ScratchBlock *prev;
    /* 0x04 */ struct ScratchBlock *next;
    /* 0x08 */ s32 stamp;
    /* 0x0C */ s32 capacity;
    /* 0x10 */ ScratchEntry entries[];
} ScratchBlock;

typedef struct {
    s16 position[3][3];
    s16 pad12;
} LocalCachedTri;
typedef struct {
    s16 position[3][3];
} LocalOutput;
extern GeoList D_801277A0;
extern HitCache D_80127938;
extern ScratchBlock *D_8012798C;
extern struct {
    LocalCachedTri triangles[64];
    LocalCachedTri *end;
} D_80127990;
extern s32 func_8001211C(void);
extern Vtx *func_800B2190(void *);
extern s32 ml_vec3i_is_equal(s32 *, s32 *);

// Group: grid cell lookup, triangle ray/sphere/sweep/ground queries, local wrappers, hit cache.
// Converts a position to clamped grid cell coordinates.
void func_800AA2A0(CollisionList *grid, s32 *cell, f32 *pos)
{
    s32 i;
    f32 coord;
    CollisionList *hdr;
    s32 whole;
    if (!grid->cell_size) {
        cell[2] = 0;
        cell[1] = 0;
        cell[0] = 0;
        return;
    }
    for (i = 0; i < 3; i++) {
        coord = pos[i];
        if (coord >= 0.0f) {
            whole = (s32) coord;
            cell[i] = whole / grid->cell_size;
        } else {
            whole = (s32) coord;
            cell[i] = (whole / grid->cell_size) - 1;
        }
        // Matching: the extra copy of the grid pointer is needed for the match.
        hdr = grid;
        if (cell[i] < hdr->min[i]) {
            cell[i] = hdr->min[i];
        }
        if (cell[i] > hdr->max[i]) {
            cell[i] = hdr->max[i];
        }
    }
}

// Caches the triangle's vertex positions and colors in D_80127938.
void func_800AA3B4(CollisionTri *tri, VertexList *vtx_list)
{
    s32 i;
    s32 j;
    Vtx *vertex;
    Vtx *vertices;
    if (tri != 0) {
        vertices = vtx_list->vertices;
        for (i = 0; i < 3; i++) {
            vertex = vertices + tri->vertex[i];
            ml_vec3s_to_vec3f(D_80127938.position[i], vertex->v.ob);
            for (j = 0; j < 4; j++) {
                D_80127938.color[i][j] =
                    (u32) vertex->v.cn[j];
            }
        }
    }
}

// Lists the grid cells covered by a float bounding box (cell pointers go to D_801277A0).
void func_800AA4D4(CollisionList *grid, f32 *min_pos, f32 *max_pos, CollisionGeo ***out_begin, CollisionGeo ***out_end)
{
    s32 cell_min[3];
    s32 cell_max[3];
    s32 axis;
    s32 z;
    s32 y;
    s32 x;
    s32 unk_0;
    if (!grid->cell_size) {
        D_801277A0.end = D_801277A0.geos;
        *D_801277A0.end++ = grid->geos;
        *out_begin = D_801277A0.geos;
        *out_end = D_801277A0.end;
        return;
    }
    for (axis = 0; axis < 3; axis++) {
        if (min_pos[axis] >= 0.0f)
            cell_min[axis] = (s32) min_pos[axis] / grid->cell_size;
        else
            cell_min[axis] = (s32) min_pos[axis] / grid->cell_size - 1;
        if (max_pos[axis] >= 0.0f)
            cell_max[axis] = (s32) max_pos[axis] / grid->cell_size;
        else
            cell_max[axis] = (s32) max_pos[axis] / grid->cell_size - 1;
        if (cell_min[axis] < grid->min[axis])
            cell_min[axis] = grid->min[axis];
        if (cell_min[axis] > grid->max[axis])
            cell_min[axis] = grid->max[axis];
        if (cell_max[axis] < grid->min[axis])
            cell_max[axis] = grid->min[axis];
        if (cell_max[axis] > grid->max[axis])
            cell_max[axis] = grid->max[axis];
        cell_min[axis] -= grid->min[axis];
        cell_max[axis] -= grid->min[axis];
    }
    D_801277A0.end = D_801277A0.geos;
    for (z = cell_min[2]; z <= cell_max[2]; z++) {
        for (y = cell_min[1]; y <= cell_max[1]; y++) {
            for (x = cell_min[0]; x <= cell_max[0]; x++) {
                if (D_801277A0.end < &D_801277A0.geos[100]) {
                    *D_801277A0.end = (grid->stride_z * z + grid->geos) +
                                          x + y * grid->stride_y;
                    D_801277A0.end++;
                }
            }
        }
    }
    *out_begin = D_801277A0.geos;
    *out_end = D_801277A0.end;
}

// Same as func_800AA4D4 for an integer bounding box.
void func_800AA7FC(CollisionList *grid, s32 *min_pos, s32 *max_pos, CollisionGeo ***out_begin, CollisionGeo ***out_end)
{
    s32 cell_min[3];
    s32 cell_max[3];
    s32 axis;
    s32 z;
    s32 y;
    s32 x;
    s32 unk_0;
    if (!grid->cell_size) {
        D_801277A0.end = D_801277A0.geos;
        *D_801277A0.end++ = grid->geos;
        *out_begin = D_801277A0.geos;
        *out_end = D_801277A0.end;
        return;
    }
    for (axis = 0; axis < 3; axis++) {
        if (min_pos[axis] >= 0)
            cell_min[axis] = (s32) min_pos[axis] / grid->cell_size;
        else
            cell_min[axis] = (s32) min_pos[axis] / grid->cell_size - 1;
        if (max_pos[axis] >= 0)
            cell_max[axis] = (s32) max_pos[axis] / grid->cell_size;
        else
            cell_max[axis] = (s32) max_pos[axis] / grid->cell_size - 1;
        if (cell_min[axis] < grid->min[axis])
            cell_min[axis] = grid->min[axis];
        if (cell_min[axis] > grid->max[axis])
            cell_min[axis] = grid->max[axis];
        if (cell_max[axis] < grid->min[axis])
            cell_max[axis] = grid->min[axis];
        if (cell_max[axis] > grid->max[axis])
            cell_max[axis] = grid->max[axis];
        cell_min[axis] -= grid->min[axis];
        cell_max[axis] -= grid->min[axis];
    }
    D_801277A0.end = D_801277A0.geos;
    for (z = cell_min[2]; z <= cell_max[2]; z++) {
        for (y = cell_min[1]; y <= cell_max[1]; y++) {
            for (x = cell_min[0]; x <= cell_max[0]; x++) {
                if (D_801277A0.end < &D_801277A0.geos[100]) {
                    *D_801277A0.end = (grid->stride_z * z + grid->geos) +
                                          x + y * grid->stride_y;
                    D_801277A0.end++;
                }
            }
        }
    }
    *out_begin = D_801277A0.geos;
    *out_end = D_801277A0.end;
}

// Copies the cached vertex colors of the last hit triangle.
void func_800AAAE0(u8 colors[3][4])
{
    s32 i;
    s32 j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            colors[i][j] =
                (u32) D_80127938.color[i][j];
        }
    }
}

// Copies the cached vertex positions of the last hit triangle.
// Matching: the line breaks in this function are needed for the match.
void func_800AAD28(f32 out[3][3])
{
    f32 (*src)[3];
    f32 (*src_end)[3];
    f32 (*dst)[3];
    src = D_80127938.position; src_end = D_80127938.position + 3;
    dst = out;
    do
    {
        ml_vec3f_copy(*dst, *src);
        src++;
        dst++;
    }
    while (src != src_end);
}

// Counts the triangles whose flags include 0x20020.
int func_800AAD80(CollisionList *list)
{
    s32 count;
    CollisionTri *tris;
    CollisionTri *tris_end;
    CollisionTri *tri;
    count = 0;
    // Matching: `(*list).` is needed for the match, not `list->`.
    tris = (CollisionTri *) (((u32) list + ((*list).geo_count * 4)) + 0x18);
    tris_end = tris + list->tri_count;
    tri = tris;
    while (tri < tris_end) {
        if (tri->flags & 0x20020) {
            count++;
        }
        tri = (CollisionTri *) ((u32) tri + 12);
    }
    return count;
}

// Returns the triangle count of a collision list.
u16 func_800AADE4(CollisionList *list)
{
    return list->tri_count;
}

// Group: pure geometry (point-to-line distance test, sphere-vs-segment test).
// Tests whether a point is closer to a segment than sqrt(radius_sq).
int func_800AADEC(f32 *seg_start, f32 *seg_end, f32 *point, f32 radius_sq)
{
    f32 dir[3];
    f32 to_point[3];
    f32 cross[3];
    f32 len_sq;
    f32 inv_len;
    ml_getdiff_vec3f(dir, seg_end, seg_start);
    len_sq = ml_vec3f_magnitude_sq(dir);
    if (len_sq < 0.01f)
        return ml_vec3f_distance_sq(seg_start, point) < radius_sq;
    inv_len = 1.0f / sqrtf(len_sq);
    dir[0] *= inv_len;
    dir[1] *= inv_len;
    dir[2] *= inv_len;
    ml_getdiff_vec3f(to_point, point, seg_start);
    ml_vec3f_cross_product(cross, to_point, dir);
    return ml_vec3f_magnitude_sq(cross) < radius_sq;
}

int func_800AAEF4(f32 *point, f32 radius, f32 *seg_start, f32 *seg_end)
{
    f32 mid[3];
    f32 half_len_sq;
    f32 dist_sq;
    f32 radius_sq;
    radius_sq = radius * radius;
    if (!func_800AADEC(seg_start, seg_end, point, radius_sq))
        return 0;
    ml_vec3f_assign_value(mid, (seg_start[0] + seg_end[0]) * 0.5f, (seg_start[1] + seg_end[1]) * 0.5f,
                  (seg_start[2] + seg_end[2]) * 0.5f);
    dist_sq = ml_vec3f_distance_sq(mid, point);
    half_len_sq = ml_vec3f_distance_sq(mid, seg_start);
    if (half_len_sq + radius_sq + (2.0f * radius_sq) * half_len_sq <= dist_sq)
        return 0;
    return 1;
}

// Integer bounding box of a segment (padded by 1) and the segment's delta.
int func_800AAFEC(f32 start[3], f32 end[3], s32 *bbox_min, s32 *bbox_max, f32 *delta)
{
    s32 i;
    for (i = 0; i < 3; i++) {
        if (start[i] < end[i]) {
            bbox_min[i] = start[i];
            bbox_max[i] = end[i];
        } else {
            bbox_min[i] = end[i];
            bbox_max[i] = start[i];
        }
        bbox_min[i]--;
        bbox_max[i]++;
    }

    ml_getdiff_vec3f(delta, end, start);
}

// Segment raycast: returns the nearest hit triangle, moves end to the hit point and writes
// the unit hit normal to out_normal. Triangles with a flag in skip_mask are ignored.
CollisionTri *func_800AB0BC(CollisionList *coll, VertexList *vtx_list, f32 *start, f32 *end, f32 *out_normal,
                     u32 skip_mask)
{
    s32 i;
    CollisionGeo **cell_begin;
    CollisionGeo **cell;
    CollisionGeo **cell_end;
    s32 drop_axis;
    s32 bbox_min[3];
    s32 bbox_max[3];
    f32 delta[3];
    s32 unk_0;
    CollisionTri *hit;
    CollisionTri *tri_begin;
    CollisionTri *tri;
    CollisionTri *tri_end;
    f32 edge1[3];
    f32 edge2[3];
    f32 rel_start[3];
    f32 rel_end[3];
    s32 unk_1;
    f32 hit_pos[3];
    f32 proj_a[3];
    f32 proj_b[3];
    f32 t;
    f32 plane_d;
    f32 inv_det;
    f32 u;
    f32 v;
    s32 unk_2;
    s32 unk_3;
    f32 normal[3];
    s32 unk_4;
    s32 unk_5;
    f32 verts[3][3];
    Vtx *vertices;
    Vtx *vtx0;
    Vtx *vtx1;
    Vtx *vtx2;
    s32 c0;
    s32 c1;
    s32 c2;

    hit = 0;
    // Reject segments outside the vertex-list extent before visiting cells.
    t = (f32) (u32) vtx_list->global_norm;
    func_800AAFEC(start, end, bbox_min, bbox_max, delta);
    for (i = 0; i < 3; i++) {
        if (bbox_max[i] <= -t || t <= bbox_min[i])
            return 0;
    }
    func_800AA7FC(coll, bbox_min, bbox_max, &cell_begin, &cell_end);
    for (cell = cell_begin; cell < cell_end; cell++) {
        tri_begin = (CollisionTri *) (coll->geos + coll->geo_count) + (*cell)->start;
        tri_end = tri_begin + (*cell)->count;
        for (tri = tri_begin; tri < tri_end; tri++) {
            vertices = vtx_list->vertices;
            if (tri->flags & skip_mask)
                continue;
            vtx0 = &vertices[tri->vertex[0]];
            vtx1 = &vertices[tri->vertex[1]];
            vtx2 = &vertices[tri->vertex[2]];
            // Reject on each axis before converting that axis to float.
            c0 = vtx0->v.ob[0];
            c1 = vtx1->v.ob[0];
            c2 = vtx2->v.ob[0];
            if (c0 < bbox_min[0] && c1 < bbox_min[0] && c2 < bbox_min[0])
                continue;
            if (bbox_max[0] < c0 && bbox_max[0] < c1 && bbox_max[0] < c2)
                continue;
            verts[0][0] = c0;
            verts[1][0] = c1;
            verts[2][0] = c2;
            c0 = vtx0->v.ob[1];
            c1 = vtx1->v.ob[1];
            c2 = vtx2->v.ob[1];
            if (c0 < bbox_min[1] && c1 < bbox_min[1] && c2 < bbox_min[1])
                continue;
            if (bbox_max[1] < c0 && bbox_max[1] < c1 && bbox_max[1] < c2)
                continue;
            verts[0][1] = c0;
            verts[1][1] = c1;
            verts[2][1] = c2;
            c0 = vtx0->v.ob[2];
            c1 = vtx1->v.ob[2];
            c2 = vtx2->v.ob[2];
            if (c0 < bbox_min[2] && c1 < bbox_min[2] && c2 < bbox_min[2])
                continue;
            if (bbox_max[2] < c0 && bbox_max[2] < c1 && bbox_max[2] < c2)
                continue;
            verts[0][2] = c0;
            verts[1][2] = c1;
            verts[2][2] = c2;
            ml_getdiff_vec3f(edge1, verts[1], verts[0]);
            ml_getdiff_vec3f(edge2, verts[2], verts[0]);
            ml_vec3f_cross_product(normal, edge1, edge2);
            // Rescaling a huge normal limits intermediate magnitudes.
            if (mlAbsF(normal[0]) > 100000.0f || mlAbsF(normal[1]) > 100000.0f ||
                mlAbsF(normal[2]) > 100000.0f) {
                normal[0] *= 0.00001f;
                normal[1] *= 0.00001f;
                normal[2] *= 0.00001f;
            }
            ml_getdiff_vec3f(rel_start, start, verts[0]);
            ml_getdiff_vec3f(rel_end, end, verts[0]);
            t = ml_vec3f_dot_product(rel_start, normal);
            plane_d = ml_vec3f_dot_product(rel_end, normal);
            if (t >= 0.0f && plane_d >= 0.0f)
                continue;
            if (t <= 0.0f && plane_d <= 0.0f)
                continue;
            // Flag 0x10000 (two-sided) flips the normal toward the start point.
            if ((tri->flags & 0x10000) && t < 0.0f) {
                normal[0] = -normal[0];
                normal[1] = -normal[1];
                normal[2] = -normal[2];
            }
            plane_d = -ml_vec3f_dot_product(verts[0], normal);
            t = ml_vec3f_dot_product(normal, delta);
            if (t >= 0.0f)
                continue;
            t = -(ml_vec3f_dot_product(normal, start) + plane_d) / t;
            if (t <= 0.0f || 1.0f <= t)
                continue;
            ml_vec3f_assign_value(hit_pos, start[0] + delta[0] * t,
                          start[1] + delta[1] * t, start[2] + delta[2] * t);
            // Drop the dominant normal axis and solve the 2D barycentric test.
            drop_axis = mlAbsF(normal[0]) > mlAbsF(normal[1]) ? 0 : 1;
            if (mlAbsF(normal[2]) > mlAbsF(normal[drop_axis]))
                drop_axis = 2;
            i = (drop_axis + 1) % 3;
            ml_vec3f_assign_value(proj_a, hit_pos[i] - verts[0][i], edge1[i],
                          edge2[i]);
            i = (drop_axis + 2) % 3;
            ml_vec3f_assign_value(proj_b, hit_pos[i] - verts[0][i], edge1[i],
                          edge2[i]);
            inv_det = 1.0f / (proj_a[1] * proj_b[2] - proj_b[1] * proj_a[2]);
            u = (proj_a[0] * proj_b[2] - proj_b[0] * proj_a[2]) * inv_det;
            if (u < 0.0f || 1.0f < u)
                continue;
            v = (proj_a[1] * proj_b[0] - proj_b[1] * proj_a[0]) * inv_det;
            if (v < 0.0f || 1.0f < v || 1.0f < u + v)
                continue;
            // Shortening the segment makes later accepted hits nearer.
            hit = tri;
            ml_vec3f_copy(end, hit_pos);
            ml_vec3f_copy(out_normal, normal);
            func_800AAFEC(start, end, bbox_min, bbox_max, delta);
        }
    }
    if (hit)
        ml_vec3f_normalizeMagnitude(out_normal);
    func_800AA3B4(hit, vtx_list);
    return hit;
}

// Raycast against a model placed with pos/rot/scale; works in the model's local space.
// Matching: the line breaks in this function are needed for the match.
CollisionTri *func_800AB868(CollisionList *coll, VertexList *vtx_list, f32 *pos, f32 *rot, f32 scale, f32 *start, f32 *end, f32 *out_normal, s32 skip_mask)
{
    f32 local_start[3];
    f32 local_end[3];
    CollisionTri *hit;
    f32 (*vec_end)[3];
    s32 pad[1];
    f32 (*vec)[3];

    func_80019CD4();
    func_8001980C(pos, rot, scale, 0);
    func_800193C4(local_start, start);
    func_800193C4(local_end, end);
    hit = func_800AB0BC(coll, vtx_list, local_start, local_end, out_normal, skip_mask);
    if (hit == NULL) {
        return NULL;
    }
    func_80019CD4();
    func_80019750(pos, rot, scale, 0);
    func_800193C4(end, local_end);
    vec = D_80127938.position; vec_end = D_80127938.position + 3; do {
        func_80019224(*vec, *vec);
        vec++;
    } while (vec != vec_end);
    func_80019CD4();
    func_80019750(0, rot, 1.0f, 0);
    func_80019224(out_normal, out_normal);
    return hit;
}

// Group: chunked candidate-triangle scratch list used by the sweep query.
// Allocates the first block of the triangle scratch list.
void func_800AB980()
{
    D_8012798C = heap_alloc(sizeof(ScratchBlock) + 15 * sizeof(ScratchEntry));
    D_8012798C->prev = NULL;
    D_8012798C->next = NULL;
    D_8012798C->capacity = 0xf;
    D_8012798C->stamp = 0x40000000;
}

// Frees every block of the scratch list.
void func_800AB9D0()
{
    ScratchBlock *block = D_8012798C;
    while (block) {
        ScratchBlock *next = block->next;
        heap_free(block);
        block = next;
    }
    D_8012798C = NULL;
}

// Group: defrag of the scratch chunk list and freeing chunks unused for 40 frames.
// Defragments the scratch blocks and relinks their neighbours.
void func_800ABA20(void)
{
    ScratchBlock *block;
    ScratchBlock *old_block;
    block = D_8012798C;
    while (block != 0) {
        old_block = block;
        block = defrag(block);
        if (block != old_block) {
            if (block->prev != 0)
                block->prev->next = block;
            else
                D_8012798C = block;
            if (block->next != 0)
                block->next->prev = block;
        }
        block = block->next;
    }
}

// Frees trailing blocks whose stamp is older than 0x28 frames.
void func_800ABA9C()
{
    ScratchBlock *block;
    ScratchBlock *next;
    s32 cutoff;
    s32 cutoff_copy;
    cutoff = func_8001211C() - 0x28;
    // Matching: the second copy of the cutoff is needed for the match.
    cutoff_copy = cutoff;
    block = D_8012798C->next;
    if ((block != 0) && (cutoff < block->stamp)) {
        do {
            block = block->next;
            if (block == 0) {
                break;
            }
        } while (cutoff_copy < block->stamp);
    }
    if (block != 0) {
        block->prev->next = NULL;
        if (block != 0) {
            do {
                next = block->next;
                heap_free(block);
                block = next;
            } while (next != 0);
        }
    }
}

// Advances the entry cursor; moves to the next block (allocating it) when the block is full.
void func_800ABB34(ScratchEntry **cursor, ScratchBlock **block)
{
    ScratchBlock *next_block;

    (*cursor)++;
    if (((s32) *cursor - (s32) *block - 0x10) / 0x4C >= (*block)->capacity) {
        next_block = (*block)->next;
        if (next_block == NULL) {
            (*block)->next = heap_alloc(sizeof(ScratchBlock) + 50 * sizeof(ScratchEntry));
            (*block)->next->prev = *block;
            (*block)->next->next = NULL;
            (*block)->next->capacity = 0x32;
            next_block = (*block)->next;
        }
        *block = next_block;
        (*block)->stamp = func_8001211C();
        *cursor = (*block)->entries;
    }
}

// Advances the entry cursor; moves to the next existing block when the block is exhausted.
void func_800ABC0C(ScratchEntry **cursor, ScratchBlock **block)
{
    (*cursor)++;
    if (((((s32) *cursor - (s32) *block) - 0x10) / 0x4C) >= (*block)->capacity) {
        *block = (*block)->next;
        *cursor = (ScratchEntry *) ((s32) *block + 0x10);
    }
}

// Bounding box of a segment inflated by radius.
func_800ABC58(f32 *start, f32 *end, f32 radius, f32 *bbox_min, f32 *bbox_max)
{
    s32 i;
    for (i = 0; i < 3; i++) {
        if (start[i] < end[i]) {
            bbox_min[i] = start[i];
            bbox_max[i] = end[i];
        } else {
            bbox_min[i] = end[i];
            bbox_max[i] = start[i];
        }
        bbox_min[i] -= radius;
        bbox_max[i] += radius;
    }
}

// Sphere sweep broad phase: collects the triangles near the swept segment that face against dir
// into the scratch list. out_end receives the end of the collected entries.
s32 func_800ABCE0(CollisionList *coll, VertexList *vtx_list, f32 *start, f32 *end, f32 *dir, f32 radius,
                  u32 skip_mask, ScratchEntry **out_end)
{
    CollisionGeo **cell_begin;
    CollisionGeo **cell;
    CollisionGeo **cell_end;
    f32 rel[3];
    s32 i;
    Vtx *vtx;
    f32 bbox_min[3];
    f32 bbox_max[3];
    s32 j;
    CollisionTri *tri_begin;
    CollisionTri *tri_end;
    CollisionTri *tri;
    Vtx *vertices;
    f32 tri_min[3];
    f32 tri_max[3];
    f32 extent;
    ScratchBlock *block;
    ScratchEntry *entry;
    func_800ABC58(start, end, radius, bbox_min, bbox_max);
    extent = vtx_list->global_norm;
    for (i = 0; i < 3; i++) {
        if (bbox_max[i] <= -extent || extent <= bbox_min[i])
            return 0;
    }
    func_800AA4D4(coll, bbox_min, bbox_max, &cell_begin, &cell_end);
    block = D_8012798C;
    entry = block->entries;
    for (cell = cell_begin; cell < cell_end; cell++) {
        tri_begin = (CollisionTri *) (coll->geos + coll->geo_count) +
                  (*cell)->start;
        tri_end = tri_begin + (*cell)->count;
        for (tri = tri_begin; tri < tri_end; tri++) {
            vertices = vtx_list->vertices;
            if (tri->flags & skip_mask)
                continue;
            for (i = 0; i < 3; i++) {
                vtx = vertices + tri->vertex[i];
                ml_vec3s_to_vec3f(entry->vertices[i], vtx->v.ob);
            }
            ml_vec3f_copy(tri_min, entry->vertices[0]);
            ml_vec3f_copy(tri_max, entry->vertices[0]);
            for (i = 1; i < 3; i++) {
                for (j = 0; j < 3; j++) {
                    if (entry->vertices[i][j] < tri_min[j])
                        tri_min[j] = entry->vertices[i][j];
                    if (tri_max[j] < entry->vertices[i][j])
                        tri_max[j] = entry->vertices[i][j];
                }
            }
            if (bbox_max[0] < tri_min[0] || tri_max[0] < bbox_min[0])
                continue;
            if (bbox_max[1] < tri_min[1] || tri_max[1] < bbox_min[1])
                continue;
            if (bbox_max[2] < tri_min[2] || tri_max[2] < bbox_min[2])
                continue;
            ml_getdiff_vec3f(entry->edgeAB, entry->vertices[1], entry->vertices[0]);
            ml_getdiff_vec3f(entry->edgeAC, entry->vertices[2], entry->vertices[0]);
            ml_vec3f_cross_product(entry->normal, entry->edgeAB, entry->edgeAC);
            ml_vec3f_normalizeMagnitude(entry->normal);
            if (tri->flags & 0x10000) {
                ml_getdiff_vec3f(rel, start, entry->vertices[0]);
                if (ml_vec3f_dot_product(rel, entry->normal) < 0.0f) {
                    entry->normal[0] = -entry->normal[0];
                    entry->normal[1] = -entry->normal[1];
                    entry->normal[2] = -entry->normal[2];
                }
            }
            if (ml_vec3f_dot_product(entry->normal, dir) > 0.0f)
                continue;
            entry->triangle = tri;
            func_800ABB34(&entry, &block);
        }
    }
    *out_end = entry;
    return entry != D_8012798C->entries;
}

// Tests a sphere against the collected triangles. Returns the last one touched and sums the
// normals of all touched triangles into out_normal. `end` marks the end of the entries.
ScratchEntry *func_800AC100(ScratchEntry *end, f32 *center, f32 radius, f32 *out_normal)
{
    s32 i;
    ScratchBlock *block;
    ScratchEntry *entry;
    f32 edges[3][3];
    f32 to_vert[3][3];
    f32 radius_sq;
    f32 along;
    f32 v;
    f32 u;
    f32 plane_dist;
    f32 edge_len_sq;
    f32 proj_a[3];
    f32 proj_b[3];
    u32 unk_0;
    s32 unk_1;
    s32 drop_axis;
    f32 proj_pt[3];
    ScratchEntry *hit;
    f32 inv_det;

    hit = NULL;
    radius_sq = radius * radius;
    ml_vec3f_clear(out_normal);
    block = D_8012798C;
    for (entry = block->entries; entry != end; func_800ABC0C(&entry, &block)) {
        ml_getdiff_vec3f(to_vert[0], center, entry->vertices[0]);
        plane_dist = ml_vec3f_dot_product(to_vert[0], entry->normal);
        if (radius - 0.5f <= mlAbsF(plane_dist))
            continue;

        proj_pt[0] = center[0] - entry->normal[0] * plane_dist;
        proj_pt[1] = center[1] - entry->normal[1] * plane_dist;
        proj_pt[2] = center[2] - entry->normal[2] * plane_dist;
        drop_axis = mlAbsF(entry->normal[0]) > mlAbsF(entry->normal[1]) ? 0 : 1;
        if (mlAbsF(entry->normal[2]) > mlAbsF(entry->normal[drop_axis]))
            drop_axis = 2;

        ml_vec3f_assign_value(proj_a,
                      proj_pt[(drop_axis + 1) % 3] - entry->vertices[0][(drop_axis + 1) % 3],
                      entry->edgeAB[(drop_axis + 1) % 3], entry->edgeAC[(drop_axis + 1) % 3]);
        ml_vec3f_assign_value(proj_b,
                      proj_pt[(drop_axis + 2) % 3] - entry->vertices[0][(drop_axis + 2) % 3],
                      entry->edgeAB[(drop_axis + 2) % 3], entry->edgeAC[(drop_axis + 2) % 3]);
        inv_det = proj_a[1] * proj_b[2] - proj_b[1] * proj_a[2];
        if (inv_det == 0.0f)
            continue;
        inv_det = 1.0f / inv_det;
        u = (proj_a[0] * proj_b[2] - proj_b[0] * proj_a[2]) * inv_det;
        v = (proj_a[1] * proj_b[0] - proj_b[1] * proj_a[0]) * inv_det;
        if (0.0f <= u && u <= 1.0f && 0.0f <= v && v <= 1.0f)
            if (u + v <= 1.0f) {
                hit = entry;
                ml_vec3f_add(out_normal, entry->normal);
                continue;
            }
        for (i = 0; i < 3; i++) {
            ml_getdiff_vec3f(to_vert[i], center, entry->vertices[i]);
            if (ml_vec3f_magnitude_sq(to_vert[i]) < radius_sq) {
                hit = entry;
                ml_vec3f_add(out_normal, entry->normal);
                break;
            }
        }
        if (i < 3)
            continue;
        for (i = 0; i < 3; i++) {
            ml_getdiff_vec3f(edges[i], entry->vertices[(i + 1) % 3],
                          entry->vertices[i]);
            edge_len_sq = ml_vec3f_magnitude_sq(edges[i]);
            ml_vec3f_normalizeMagnitude(edges[i]);
            along = ml_vec3f_dot_product(edges[i], to_vert[i]);
            if (0 <= along && along * along <= edge_len_sq) {
                proj_pt[0] = to_vert[i][0] - edges[i][0] * along;
                proj_pt[1] = to_vert[i][1] - edges[i][1] * along;
                proj_pt[2] = to_vert[i][2] - edges[i][2] * along;
                if (ml_vec3f_magnitude_sq(proj_pt) < radius_sq) {
                    hit = entry;
                    ml_vec3f_add(out_normal, entry->normal);
                    break;
                }
            }
        }
    }
    return hit;
}

// Sphere sweep from start to end: bisects the segment `steps` times to find the last free
// position (written to end) and the touched triangle's normal (out_normal).
CollisionTri *func_800AC638(CollisionList *coll, VertexList *vtx_list, f32 *start, f32 *end, f32 radius,
                    f32 *out_normal, s32 steps, u32 skip_mask)
{
    ScratchEntry *entries_end;
    f32 delta[3];
    f32 lo, hi, mid;
    s32 i;
    f32 mid_pos[3];
    f32 normal[3];
    ScratchEntry *hit;
    ScratchEntry *mid_hit;
    f32 dir[3];
    ml_getdiff_vec3f(dir, end, start);
    if (!func_800ABCE0(coll, vtx_list, start, end, dir, radius + 0.5f, skip_mask,
                       &entries_end))
        return 0;
    hit = func_800AC100(entries_end, end, radius, normal);
    if (!hit)
        return 0;
    ml_vec3f_copy(out_normal, normal);
    ml_getdiff_vec3f(delta, end, start);
    ml_vec3f_copy(end, start);
    lo = 0.0f;
    hi = 1.0f;
    for (i = 0; i < steps; i++) {
        mid = (lo + hi) * 0.5f;
        mid_pos[0] = start[0] + delta[0] * mid;
        mid_pos[1] = start[1] + delta[1] * mid;
        mid_pos[2] = start[2] + delta[2] * mid;
        mid_hit = func_800AC100(entries_end, mid_pos, radius, normal);
        if (mid_hit) {
            hi = mid;
            hit = mid_hit;
            ml_vec3f_copy(out_normal, normal);
        } else {
            lo = mid;
            ml_vec3f_copy(end, mid_pos);
        }
    }
    if (!hit)
        return 0;
    ml_vec3f_normalizeMagnitude(out_normal);
    func_800AA3B4(hit->triangle, vtx_list);
    return hit->triangle;
}

// Sphere sweep against a model placed with pos/rot/scale; works in the model's local space.
CollisionTri *func_800AC848(CollisionList *coll, VertexList *vtx_list, f32 *pos, f32 *rot, f32 scale, f32 *start,
                  f32 *end, f32 radius, f32 *out_normal, s32 steps, s32 skip_mask)
{
    f32 local_start[3];
    f32 local_end[3];
    s32 i;
    CollisionTri *hit;
    func_80019CD4();
    func_8001980C(pos, rot, scale, 0);
    func_80019224(local_start, start);
    func_80019224(local_end, end);
    hit = func_800AC638(coll, vtx_list, local_start, local_end, radius / scale, out_normal, steps,
                            skip_mask);
    if (!hit)
        return 0;
    func_80019CD4();
    func_80019750(pos, rot, scale, 0);
    func_80019224(end, local_end);
    for (i = 0; i < 3; i++)
        func_80019224(D_80127938.position[i], D_80127938.position[i]);
    func_80019CD4();
    func_80019750(0, rot, 1.0f, 0);
    func_80019224(out_normal, out_normal);
    return hit;
}

// Sphere overlap: returns the last touched triangle and sums the touched normals into
// out_normal.
CollisionTri *func_800AC978(CollisionList *coll, VertexList *vtx_list, f32 *center, f32 radius, f32 *out_normal, s32 skip_mask)
{
    CollisionGeo **cell_begin;
    CollisionGeo **cell;
    CollisionGeo **cell_end;
    s32 i;
    f32 bbox_min[3];
    f32 bbox_max[3];
    s32 j;
    f32 normal_sum[3];
    CollisionTri *hit;
    CollisionTri *tri_begin;
    Vtx *vertices;
    Vtx *vtx;
    CollisionTri *tri;
    CollisionTri *tri_end;
    f32(*unk_0)[3];
    f32 v;
    f32 plane_dist;
    f32 edges[3][3];
    f32 to_vert[3][3];
    f32 inv_det;
    f32 u;
    f32 unk_1;
    f32 normal[3];
    f32 proj_a[3];
    f32 proj_b[3];
    f32 edge_len_sq;
    f32 along;
    s32 drop_axis;
    f32 tri_min[3];
    f32 tri_max[3];
    f32 proj_pt[3];
    f32 verts[3][3];
    f32 radius_sq;

    // Broad phase: expand the sphere bounds, then reject the entire model.
    for (i = 0; i < 3; i++) {
        bbox_min[i] = center[i] - (radius + 0.5f);
        bbox_max[i] = center[i] + (radius + 0.5f);
    }
    v = vtx_list->global_norm;
    for (i = 0; i < 3; i++) {
        if (bbox_max[i] <= -v || v <= bbox_min[i])
            return 0;
    }
    hit = 0;
    ml_vec3f_clear(normal_sum);
    func_800AA4D4(coll, bbox_min, bbox_max, &cell_begin, &cell_end);
    for (cell = cell_begin; cell < cell_end; cell++) {
        tri_begin = (CollisionTri *) (coll->geos + coll->geo_count) + (*cell)->start;
        tri_end = tri_begin + (*cell)->count;
        for (tri = tri_begin; tri < tri_end; tri++) {
            if (tri->flags & skip_mask)
                continue;
            vertices = vtx_list->vertices;
            for (i = 0; i < 3; i++) {
                vtx = vertices + tri->vertex[i];
                ml_vec3s_to_vec3f(verts[i], vtx->v.ob);
            }
            ml_vec3f_copy(tri_min, verts[0]);
            ml_vec3f_copy(tri_max, verts[0]);
            for (i = 1; i < 3; i++) {
                for (j = 0; j < 3; j++) {
                    if (verts[i][j] < tri_min[j])
                        tri_min[j] = verts[i][j];
                    if (tri_max[j] < verts[i][j])
                        tri_max[j] = verts[i][j];
                }
            }
            if (bbox_max[0] < tri_min[0] || tri_max[0] < bbox_min[0])
                continue;
            if (bbox_max[1] < tri_min[1] || tri_max[1] < bbox_min[1])
                continue;
            if (bbox_max[2] < tri_min[2] || tri_max[2] < bbox_min[2])
                continue;
            ml_getdiff_vec3f(edges[0], verts[1], verts[0]);
            ml_getdiff_vec3f(edges[1], verts[2], verts[0]);
            ml_vec3f_cross_product(normal, edges[0], edges[1]);
            ml_vec3f_normalizeMagnitude(normal);
            // Reject degenerate triangles; orient two-sided faces toward the center.
            if (normal[0] == 0.0f && normal[1] == 0.0f && normal[2] == 0.0f)
                continue;
            ml_getdiff_vec3f(to_vert[0], center, verts[0]);
            if ((tri->flags & 0x10000) && ml_vec3f_dot_product(to_vert[0], normal) < 0) {
                normal[0] = -normal[0];
                normal[1] = -normal[1];
                normal[2] = -normal[2];
            }
            plane_dist = ml_vec3f_dot_product(to_vert[0], normal);
            if (radius - 0.5f <= mlAbsF(plane_dist))
                continue;
            proj_pt[0] = center[0] - normal[0] * plane_dist;
            proj_pt[1] = center[1] - normal[1] * plane_dist;
            proj_pt[2] = center[2] - normal[2] * plane_dist;
            drop_axis = mlAbsF(normal[0]) > mlAbsF(normal[1]) ? 0 : 1;
            if (mlAbsF(normal[2]) > mlAbsF(normal[drop_axis]))
                drop_axis = 2;
            i = (drop_axis + 1) % 3;
            ml_vec3f_assign_value(proj_a, proj_pt[i] - verts[0][i], edges[0][i],
                          edges[1][i]);
            i = (drop_axis + 2) % 3;
            ml_vec3f_assign_value(proj_b, proj_pt[i] - verts[0][i], edges[0][i],
                          edges[1][i]);
            inv_det = 1.0f / (proj_a[1] * proj_b[2] - proj_b[1] * proj_a[2]);
            u = (proj_a[0] * proj_b[2] - proj_b[0] * proj_a[2]) * inv_det;
            if (u >= 0 && u <= 1.0f) {
                // Matching: the copy through v is needed for the match.
                v = proj_b[0];
                v = (proj_a[1] * v - proj_b[1] * proj_a[0]) * inv_det;
                if (v >= 0 && v <= 1.0f && u + v <= 1.0f) {
                    hit = tri;
                    ml_vec3f_add(normal_sum, normal);
                    continue;
                }
            }
            // Outside the face: test the three vertices, then the edge segments.
            radius_sq = radius * radius;
            for (i = 0; i < 3; i++) {
                ml_getdiff_vec3f(to_vert[i], center, verts[i]);
                if (ml_vec3f_magnitude_sq(to_vert[i]) < radius_sq) {
                    hit = tri;
                    ml_vec3f_add(normal_sum, normal);
                    break;
                }
            }
            if (i < 3)
                continue;
            for (i = 0; i < 3; i++) {
                ml_getdiff_vec3f(edges[i], verts[(i + 1) % 3], verts[i]);
                edge_len_sq = ml_vec3f_magnitude_sq(edges[i]);
                ml_vec3f_normalizeMagnitude(edges[i]);
                along = ml_vec3f_dot_product(edges[i], to_vert[i]);
                if (along >= 0.0f && along * along <= edge_len_sq) {
                    proj_pt[0] = to_vert[i][0] - edges[i][0] * along;
                    proj_pt[1] = to_vert[i][1] - edges[i][1] * along;
                    proj_pt[2] = to_vert[i][2] - edges[i][2] * along;
                    if (ml_vec3f_magnitude_sq(proj_pt) < radius_sq) {
                        hit = tri;
                        ml_vec3f_add(normal_sum, normal);
                        break;
                    }
                }
            }
        }
    }
    if (hit != 0)
        ml_vec3f_getNormalized(out_normal, normal_sum);
    func_800AA3B4(hit, vtx_list);
    return hit;
}

// Sphere overlap against a model placed with pos/rot/scale; works in the model's local space.
CollisionTri *func_800AD1AC(CollisionList *coll, VertexList *vtx_list, f32 *pos, f32 *rot, f32 scale, f32 *center,
                  f32 radius, f32 *out_normal, s32 skip_mask)
{
    f32 local_center[3];
    s32 i;
    CollisionTri *hit;
    s32 unk_0;
    func_80019CD4();
    func_8001980C(pos, rot, scale, 0);
    func_80019224(local_center, center);
    hit = func_800AC978(coll, vtx_list, local_center, radius / scale, out_normal, skip_mask);
    if (!hit)
        return 0;
    func_80019CD4();
    func_80019750(pos, rot, scale, 0);
    func_80019224(center, local_center);
    for (i = 0; i < 3; i++)
        func_80019224(D_80127938.position[i], D_80127938.position[i]);
    func_80019CD4();
    func_80019750(0, rot, 1.0f, 0);
    func_80019224(out_normal, out_normal);
    return hit;
}

// Collects up-facing triangles inside the segment's bounds into out; returns how many were written.
s32 func_800AD2C8(CollisionList *col_list, void *model, f32 *seg_start, f32 *seg_end, f32 *origin,
                  LocalOutput **out, s32 max_count, f32 min_normal_y)
{
    s32 i;
    s32 j;
    s32 num_out = 0;
    CollisionGeo **group_begin;
    CollisionGeo **group_end;
    CollisionGeo **group_it;
    Vtx *vertices;
    CollisionTri *tri_end;
    CollisionTri *tri;
    s32 box_min[3];
    s32 box_max[3];
    s32 origin_i[3];
    s32 tri_min[3];
    s32 tri_max[3];
    s32 tri_pos[3][3];
    s32 edge_ab[3];
    s32 edge_ac[3];
    LocalCachedTri *cached;
    Vtx *vtx;
    CollisionTri *tri_start;
    f32 normal[3];

    for (i = 0; i < 3; i++) {
        box_min[i] = seg_start[i] - origin[i];
        box_max[i] = seg_end[i] - origin[i];
        origin_i[i] = origin[i];
    }
    func_800AA7FC(col_list, box_min, box_max, &group_begin, &group_end);
    vertices = func_800B2190(model);
    D_80127990.end = D_80127990.triangles;
    for (group_it = group_begin; group_it < group_end; group_it++) {
        tri_start = (CollisionTri *) (col_list->geos + col_list->geo_count) +
                   (*group_it)->start;
        tri_end = tri_start + (*group_it)->count;
        for (tri = tri_start; num_out < max_count && tri < tri_end; tri++) {
            if (tri->flags & 0x20020) // flags 0x20020 are skipped
                continue;
            vtx = vertices + tri->vertex[0];
            tri_min[0] = tri_max[0] = vtx->v.ob[0];
            tri_min[1] = tri_max[1] = vtx->v.ob[1];
            tri_min[2] = tri_max[2] = vtx->v.ob[2];
            ml_vec3s_to_vec3i(tri_pos[0], vtx->v.ob);
            for (i = 1; i < 3; i++) {
                vtx = vertices + tri->vertex[i];
                for (j = 0; j < 3; j++) {
                    if (vtx->v.ob[j] < tri_min[j])
                        tri_min[j] = vtx->v.ob[j];
                    if (tri_max[j] < vtx->v.ob[j])
                        tri_max[j] = vtx->v.ob[j];
                }
                ml_vec3s_to_vec3i(tri_pos[i], vtx->v.ob);
            }
            if (tri_max[0] < box_min[0] || box_max[0] < tri_min[0])
                continue;
            if (tri_max[1] < box_min[1] || box_max[1] < tri_min[1])
                continue;
            if (tri_max[2] < box_min[2] || box_max[2] < tri_min[2])
                continue;
            // Skip triangles already in the shared cache.
            for (cached = D_80127990.triangles; cached < D_80127990.end; cached++) {
                if (tri_pos[0][0] == cached->position[0][0] &&
                    tri_pos[0][1] == cached->position[0][1] &&
                    tri_pos[0][2] == cached->position[0][2] &&
                    tri_pos[1][0] == cached->position[1][0] &&
                    tri_pos[1][1] == cached->position[1][1] &&
                    tri_pos[1][2] == cached->position[1][2] &&
                    tri_pos[2][0] == cached->position[2][0] &&
                    tri_pos[2][1] == cached->position[2][1] &&
                    tri_pos[2][2] == cached->position[2][2])
                    break;
            }
            if (cached != D_80127990.end)
                continue;
            ml_getdiff_vec3i(edge_ab, tri_pos[1], tri_pos[0]);
            ml_getdiff_vec3i(edge_ac, tri_pos[2], tri_pos[0]);
            ml_vec3i_cross_product(normal, edge_ab, edge_ac);
            if (normal[1] <= 0.0f)
                continue;
            ml_vec3f_normalizeMagnitude(normal);
            if (normal[1] < min_normal_y) // too steep
                continue;
            if (D_80127990.end - D_80127990.triangles < 64) {
                D_80127990.end->position[0][0] = tri_pos[0][0];
                D_80127990.end->position[0][1] = tri_pos[0][1];
                D_80127990.end->position[0][2] = tri_pos[0][2];
                D_80127990.end->position[1][0] = tri_pos[1][0];
                D_80127990.end->position[1][1] = tri_pos[1][1];
                D_80127990.end->position[1][2] = tri_pos[1][2];
                D_80127990.end->position[2][0] = tri_pos[2][0];
                D_80127990.end->position[2][1] = tri_pos[2][1];
                D_80127990.end->position[2][2] = tri_pos[2][2];
                D_80127990.end++;
            }
            if (num_out < max_count) {
                for (i = 0; i < 3; i++) {
                    for (j = 0; j < 3; j++) {
                        (*out)->position[i][j] =
                            tri_pos[i][j] + origin_i[j];
                    }
                }
                (*out)++;
                num_out++;
            }
        }
    }
    return num_out;
}

// Returns 0 if a triangle edge blocks the segment, 1 if the path is clear.
s32 func_800AD894(CollisionList *col_list, void *model, f32 *seg_start, f32 *seg_end, f32 *dir,
                  f32 *origin, f32 normal_y_limit)
{
    s32 i;
    s32 j;
    CollisionGeo **group_begin;
    CollisionGeo **group_end;
    CollisionGeo **group_it;
    Vtx *vertices;
    CollisionTri *tri_end;
    CollisionTri *tri;
    s32 start_i[3];
    s32 end_i[3];
    s32 box_min[3];
    s32 box_max[3];
    s32 tri_min[3];
    s32 tri_max[3];
    s32 tri_pos[3][3];
    s32 edge_ab[3];
    s32 edge_ac[3];
    CollisionTri *tri_start;
    Vtx *vtx;
    f32 normal[3];
    for (i = 0; i < 3; i++) {
        start_i[i] = seg_start[i] - origin[i];
        end_i[i] = seg_end[i] - origin[i];
    }
    for (i = 0; i < 3; i++)
        box_min[i] =
            start_i[i] < end_i[i] ? start_i[i] : end_i[i];
    for (i = 0; i < 3; i++)
        box_max[i] =
            end_i[i] < start_i[i] ? start_i[i] : end_i[i];
    func_800AA7FC(col_list, box_min, box_max, &group_begin, &group_end);
    vertices = func_800B2190(model);
    for (group_it = group_begin; group_it < group_end; group_it++) {
        tri_start =
            (CollisionTri *) (col_list->geos + col_list->geo_count) + (*group_it)->start;
        tri_end = tri_start + (*group_it)->count;
        for (tri = tri_start; tri < tri_end; tri++) {
            vtx = tri->vertex[0] + vertices;
            tri_min[0] = tri_max[0] = vtx->v.ob[0];
            tri_min[1] = tri_max[1] = vtx->v.ob[1];
            tri_min[2] = tri_max[2] = vtx->v.ob[2];
            ml_vec3s_to_vec3i(tri_pos[0], vtx->v.ob);
            for (i = 1; i < 3; i++) {
                vtx = tri->vertex[i] + vertices;
                for (j = 0; j < 3; j++) {
                    if (vtx->v.ob[j] < tri_min[j])
                        tri_min[j] = vtx->v.ob[j];
                    if (tri_max[j] < vtx->v.ob[j])
                        tri_max[j] = vtx->v.ob[j];
                }
                ml_vec3s_to_vec3i(tri_pos[i], vtx->v.ob);
            }
            if (tri_max[0] < box_min[0] || box_max[0] < tri_min[0] || tri_max[1] < box_min[1] ||
                box_max[1] < tri_min[1] || tri_max[2] < box_min[2] || box_max[2] < tri_min[2])
                continue;
            ml_getdiff_vec3i(edge_ab, tri_pos[1], tri_pos[0]);
            ml_getdiff_vec3i(edge_ac, tri_pos[2], tri_pos[0]);
            ml_vec3i_cross_product(normal, edge_ab, edge_ac);
            ml_vec3f_normalizeMagnitude(normal);
            if (normal[1] <= normal_y_limit && ml_vec3f_dot_product(normal, dir) > 0.0f)
                continue;
            if (ml_vec3i_is_equal(end_i, tri_pos[0]) && ml_vec3i_is_equal(start_i, tri_pos[1]))
                return 0;
            if (ml_vec3i_is_equal(end_i, tri_pos[1]) && ml_vec3i_is_equal(start_i, tri_pos[2]))
                return 0;
            if (ml_vec3i_is_equal(end_i, tri_pos[2]) && ml_vec3i_is_equal(start_i, tri_pos[0]))
                return 0;
        }
    }
    return 1;
}
