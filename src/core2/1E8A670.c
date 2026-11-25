#include "core2/1E8A670.h"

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
    /* 0x00 */ s16 unk0[3];
    /* 0x06 */ s16 unk6[3];
    /* 0x0C */ s16 unkC[3];
    /* 0x12 */ u8 unk12[3];
    /* 0x15 */ u8 unk15;
    /* 0x16 */ s8 unk16;
    /* 0x17 */ u8 pad17[1];
} ModelUnk14_0;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4[3];
    /* 0x0A */ u8 unkA[3];
    /* 0x0D */ u8 unkD;
    /* 0x0E */ s8 unkE;
    /* 0x0F */ u8 padF[1];
} ModelUnk14_1;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2[3];
    /* 0x08 */ u8 unk8;
    /* 0x09 */ s8 unk9;
    /* 0x0A */ u8 padA[2];
} ModelUnk14_2;

typedef struct {
    /* 0x00 */ s16 cnt0;
    /* 0x02 */ s16 cnt2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ u8 pad6[2];
} ModelUnk14List;

extern MtxF D_80127EA0;
extern s16 D_80127EE0;

typedef struct {
    s16 bounds_min[3], bounds_max[3], unk_C[3];
    u8 unk_12[3], hit_id;
    s8 bone;
    u8 pad_17;
} LocalBox_800B1508;
typedef struct {
    s16 box_count;
    u8 pad_2[6];
    LocalBox_800B1508 boxes[1];
} LocalModel_800B1508;
typedef struct {
    s16 box_count, cyl_count;
    s32 pad;
} MeshB196C;
typedef struct {
    s16 radius, height, center[3];
    u8 unk_A[3], hit_id;
    s8 bone;
    u8 pad;
} CylinderB196C;
typedef struct {
    u8 pos[6];
    u16 unk_6;
    u8 unk_8[4];
    u8 color[4];
} local_entry;
typedef struct {
    u8 header[0x16];
    u16 count_x2;
    local_entry vtx[1];
} local_type;

s32 func_800B1508(LocalModel_800B1508 *model, f32 *pos, f32 *rot, f32 scale, s32 unk_0, AnimMtxList *anim_list, f32 *query_pos, f32 query_radius, u32 hit_mask);
s32 func_800B196C(MeshB196C *model, f32 *pos, f32 *rot, f32 scale, f32 *unk_0, AnimMtxList *anim_list, f32 *query_pos, f32 query_radius, u32 hit_mask);

s32 func_800B0D80(ModelUnk14List* this, s32 arg1, f32 position[3], f32 rotation[3], f32 scale, f32 arg5[3], AnimMtxList* mtxs, f32 arg7[3], f32* arg8)
{
    ModelUnk14_0* t0_ptr;
    ModelUnk14_1* t1_ptr;
    ModelUnk14_2* end_ptr;
    ModelUnk14_2* i_ptr;
    f32 sp24[3];

    t0_ptr = (ModelUnk14_0*)(this + 1);
    t1_ptr = (ModelUnk14_1*)(t0_ptr + this->cnt0);
    i_ptr = (ModelUnk14_2*)(t1_ptr + this->cnt2);
    end_ptr = i_ptr + this->unk4;
    for (i_ptr = i_ptr; i_ptr < end_ptr; i_ptr++) {
        if (arg1 == i_ptr->unk8) {
            break;
        }
    }
    if (i_ptr == end_ptr) {
        return FALSE;
    }
    ml_vec3s_to_vec3f(arg7, i_ptr->unk2);
    ml_vec3f_assign_value(sp24, arg7[0], arg7[1] + i_ptr->unk0, arg7[2]);
    func_80019CD4();
    func_80019750(position, rotation, scale, arg5);
    mlMtxGet(&D_80127EA0);
    func_80019AA0(&D_80127EA0, func_800ADE2C(mtxs, i_ptr->unk9));
    func_80019224(arg7, arg7);
    func_80019224(sp24, sp24);
    if (arg8 != NULL) {
        *arg8 = ml_vec3f_distance(arg7, sp24);
    }
    return TRUE;
}

s32 func_800B0ECC(ModelUnk14List* this, f32 position[3], f32 rotation[3], f32 scale, f32 arg4[3], f32 arg5[3], f32 arg6, s32 flags)
{
    s32 bit;
    f32 spB8[3];
    f32 spAC[3];
    f32 spA0[3];
    f32 sp94[3];
    ModelUnk14_0* end_ptr;
    ModelUnk14_0* i_ptr;
    f32 sp80[3];
    s32 j;
    f32 temp_f20;

    i_ptr = (ModelUnk14_0*)(this + 1);
    end_ptr = i_ptr + this->cnt0;
    for (i_ptr = i_ptr; i_ptr < end_ptr; i_ptr++) {
        bit = i_ptr->unk15 - 1;
        if ((1 << bit) & flags) {
            continue;
        }
        temp_f20 = arg6 / scale;
        ml_vec3s_to_vec3f(spB8, i_ptr->unkC);
        ml_vec3s_to_vec3f(spAC, i_ptr->unk0);
        ml_vec3s_to_vec3f(spA0, i_ptr->unk6);
        sp94[0] = i_ptr->unk12[0];
        sp94[1] = i_ptr->unk12[1];
        sp94[2] = i_ptr->unk12[2];
        ml_vec3f_apply_scale(sp94, 2.0f);
        func_80019CD4();
        func_80019A10(spB8, sp94);
        func_8001980C(position, rotation, scale, arg4);
        func_800193C4(sp80, arg5);
        for (j = 0; j < 3; j++) {
            if ((sp80[j] + temp_f20 <= spAC[j]) || (spA0[j] <= sp80[j] - temp_f20)) {
                break;
            }
        }
        if (j == 3) {
            return i_ptr->unk15;
        }
    }
    return 0;
}

s32 func_800B1110(ModelUnk14List* this, f32 position[3], f32 rotation[3], f32 scale, f32 arg4[3], f32 arg5[3], f32 arg6, s32 flags)
{
    ModelUnk14_1* i_ptr;
    f32 spB0[3];
    f32 spA4[3];
    ModelUnk14_0* t0_ptr;
    s32 bit;
    ModelUnk14_1* end_ptr;
    f32 temp_f20;
    f32 sp88[3];
    f32 temp_f22;
    f32 temp_f24;
    s32 pad;

    t0_ptr = (ModelUnk14_0*)(this + 1);
    i_ptr = (ModelUnk14_1*)(t0_ptr + this->cnt0);
    end_ptr = i_ptr + this->cnt2;
    for (i_ptr = i_ptr; i_ptr < end_ptr; i_ptr++) {
        bit = i_ptr->unkD - 1;
        if ((1 << bit) & flags) {
            continue;
        }
        temp_f20 = arg6 / scale;
        ml_vec3s_to_vec3f(spB0, i_ptr->unk4);
        spA4[0] = i_ptr->unkA[0] * 2;
        spA4[1] = i_ptr->unkA[1] * 2;
        spA4[2] = i_ptr->unkA[2] * 2;
        temp_f24 = i_ptr->unk0;
        temp_f22 = i_ptr->unk2;
        func_80019CD4();
        func_80019924(spB0, spA4);
        func_8001980C(position, rotation, scale, arg4);
        func_800193C4(sp88, arg5);
        if (temp_f22 * 0.5f <= sp88[2] - temp_f20) {
            continue;
        }
        if (sp88[2] + temp_f20 <= -(temp_f22 * 0.5f)) {
            continue;
        }
        if ((temp_f20 + temp_f24) * (temp_f20 + temp_f24) <= sp88[0] * sp88[0] + sp88[1] * sp88[1]) {
            continue;
        }
        return i_ptr->unkD;
    }
    return 0;
}

s32 func_800B1328(ModelUnk14List* this, f32 position[3], f32 rotation[3], f32 scale, f32 arg4[3], f32 arg5[3], f32 arg6, s32 flags)
{
    ModelUnk14_0* t0_ptr;
    ModelUnk14_1* t1_ptr;
    f32 sp7C[3];
    f32 temp_f20;
    f32 sp6C[3];
    ModelUnk14_2* end_ptr;
    ModelUnk14_2* i_ptr;
    f32 temp_f22;
    f32 sp54[3];
    s32 bit;

    func_80019CD4();
    func_8001980C(position, rotation, scale, arg4);
    func_800193C4(sp7C, arg5);
    t0_ptr = (ModelUnk14_0*)(this + 1);
    t1_ptr = (ModelUnk14_1*)(t0_ptr + this->cnt0);
    i_ptr = (ModelUnk14_2*)(t1_ptr + this->cnt2);
    end_ptr = i_ptr + this->unk4;
    for (i_ptr = i_ptr; i_ptr < end_ptr; i_ptr++) {
        bit = i_ptr->unk8 - 1;
        if ((1 << bit) & flags) {
            continue;
        }
        temp_f20 = arg6 / scale;
        sp6C[0] = i_ptr->unk2[0];
        sp6C[1] = i_ptr->unk2[1];
        sp6C[2] = i_ptr->unk2[2];
        temp_f22 = i_ptr->unk0;
        sp54[0] = sp6C[0] - sp7C[0];
        sp54[1] = sp6C[1] - sp7C[1];
        sp54[2] = sp6C[2] - sp7C[2];
        if (!(sqrtf(sp54[0] * sp54[0] + sp54[1] * sp54[1] + sp54[2] * sp54[2]) >= temp_f20 + temp_f22)) {
            D_80127EE0 = i_ptr - (ModelUnk14_2*)(t1_ptr + this->cnt2);
            return i_ptr->unk8;
        }
    }
    return 0;
}

// Sphere vs. boxes in bone space; returns the hit id or 0.
s32 func_800B1508(LocalModel_800B1508 *model, f32 *pos, f32 *rot, f32 scale,
                  s32 unk_0, AnimMtxList *anim_list, f32 *query_pos, f32 query_radius, u32 hit_mask)
{
    f32 box_origin[3];
    f32 lo[3];
    f32 hi[3];
    f32 size[3];
    LocalBox_800B1508 *box;
    LocalBox_800B1508 *box_end;
    f32 normal[3];
    f32 corner_lo[3];
    f32 rel_lo[3];
    f32 corner_z[3];
    f32 rel_z[3];
    f32 corner_x[3];
    f32 rel_x[3];
    f32 corner_y[3];
    f32 rel_y[3];
    s32 bit;
    box_end = model->box_count + model->boxes;
    for (box = model->boxes; box < box_end; box++) {
        bit = box->hit_id - 1;
        if ((1 << bit) & hit_mask)
            continue;
        ml_vec3s_to_vec3f(box_origin, box->unk_C);
        ml_vec3s_to_vec3f(lo, box->bounds_min);
        ml_vec3s_to_vec3f(hi, box->bounds_max);
        size[0] = (u32) box->unk_12[0];
        size[1] = (u32) box->unk_12[1];
        size[2] = (u32) box->unk_12[2];
        ml_vec3f_apply_scale(size, 2.0f);
        func_80019AA0(((f32 (*)[4])&D_80127EA0), func_800ADE2C(anim_list, box->bone));
        func_80019994(box_origin, size);
        func_80019480(corner_lo, lo[0], lo[1], lo[2]);
        func_80019480(corner_z, lo[0], lo[1], hi[2]);
        ml_getdiff_vec3f(normal, corner_lo, corner_z);
        ml_vec3f_normalizeMagnitude(normal);
        ml_getdiff_vec3f(rel_lo, query_pos, corner_lo);
        if (query_radius <= rel_lo[0] * normal[0] + rel_lo[1] * normal[1] + rel_lo[2] * normal[2])
            goto next_box;
        ml_getdiff_vec3f(rel_z, query_pos, corner_z);
        if (query_radius <=
            -(rel_z[0] * normal[0] + rel_z[1] * normal[1] + rel_z[2] * normal[2]))
            goto next_box;
        func_80019480(corner_x, hi[0], lo[1], lo[2]);
        ml_getdiff_vec3f(normal, corner_lo, corner_x);
        ml_vec3f_normalizeMagnitude(normal);
        if (query_radius <= rel_lo[0] * normal[0] + rel_lo[1] * normal[1] + rel_lo[2] * normal[2])
            goto next_box;
        rel_x[0] = query_pos[0] - corner_x[0];
        rel_x[1] = query_pos[1] - corner_x[1];
        rel_x[2] = query_pos[2] - corner_x[2];
        if (query_radius <=
            -(rel_x[0] * normal[0] + rel_x[1] * normal[1] + rel_x[2] * normal[2]))
            goto next_box;
        func_80019480(corner_y, lo[0], hi[1], lo[2]);
        normal[0] = corner_lo[0] - corner_y[0];
        normal[1] = corner_lo[1] - corner_y[1];
        normal[2] = corner_lo[2] - corner_y[2];
        ml_vec3f_normalizeMagnitude(normal);
        if (query_radius <= rel_lo[0] * normal[0] + rel_lo[1] * normal[1] + rel_lo[2] * normal[2])
            goto next_box;
        rel_y[0] = query_pos[0] - corner_y[0];
        rel_y[1] = query_pos[1] - corner_y[1];
        rel_y[2] = query_pos[2] - corner_y[2];
        if (query_radius <=
            -(rel_y[0] * normal[0] + rel_y[1] * normal[1] + rel_y[2] * normal[2]))
            goto next_box;
        return box->hit_id;
    next_box:
        mlMtxPop();
    }
    return 0;
}

// Sphere vs. cylinders in bone space; returns the hit id or 0.
s32 func_800B196C(MeshB196C *model, f32 *pos, f32 *rot, f32 scale, f32 *unk_0,
                  AnimMtxList *anim_list, f32 *query_pos, f32 query_radius, u32 hit_mask)
{
    s32 unk_1;
    f32 cyl_center[3];
    f32 cyl_size[3];
    s32 bit;
    f32 proj;
    f32 bottom[3];
    f32 top[3];
    f32 axis[3];
    f32 rel[3];
    f32 radius_vec[3];
    CylinderB196C *cyl, *cyl_end;
    cyl = (CylinderB196C *) (model->box_count * 24 + (u8 *) model + 8);
    cyl_end = cyl + model->cyl_count;
    for (; cyl < cyl_end; cyl++) {
        bit = cyl->hit_id - 1;
        if ((1 << bit) & hit_mask)
            continue;
        cyl_center[0] = cyl->center[0];
        cyl_center[1] = cyl->center[1];
        cyl_center[2] = cyl->center[2];
        cyl_size[0] = cyl->unk_A[0] * 2;
        cyl_size[1] = cyl->unk_A[1] * 2;
        cyl_size[2] = cyl->unk_A[2] * 2;
        func_80019AA0((f32 *) ((f32 (*)[4])&D_80127EA0), func_800ADE2C(anim_list, cyl->bone));
        func_800198D4(cyl_center, cyl_size);
        func_80019480(bottom, 0.0f, 0.0f, -cyl->height * 0.5f);
        func_80019480(top, 0.0f, 0.0f, cyl->height * 0.5f);
        func_80019480(radius_vec, cyl->radius, 0.0f, -cyl->height * 0.5f);
        ml_vec3f_subtract(radius_vec, bottom);
        ml_getdiff_vec3f(axis, bottom, top);
        ml_vec3f_normalizeMagnitude(axis);
        ml_getdiff_vec3f(rel, query_pos, bottom);
        proj = axis[0] * rel[0] + axis[1] * rel[1] + axis[2] * rel[2];
        if (query_radius < proj)
            goto next;
        ml_getdiff_vec3f(rel, query_pos, top);
        if (query_radius <
            -(axis[0] * rel[0] + axis[1] * rel[1] + axis[2] * rel[2]))
            goto next;
        rel[0] = query_pos[0] - (bottom[0] + axis[0] * proj);
        rel[1] = query_pos[1] - (bottom[1] + axis[1] * proj);
        rel[2] = query_pos[2] - (bottom[2] + axis[2] * proj);
        proj =
            sqrtf(rel[0] * rel[0] + rel[1] * rel[1] + rel[2] * rel[2]);
        if (sqrtf(radius_vec[0] * radius_vec[0] + radius_vec[1] * radius_vec[1] + radius_vec[2] * radius_vec[2]) <
            proj - query_radius)
            goto next;
        return cyl->hit_id;
    next:
        mlMtxPop();
    }
    return 0;
}

s32 func_800B1D3C(ModelUnk14List* this, f32 position[3], f32 rotation[3], f32 scale, f32 arg4[3], AnimMtxList* mtxs, f32 arg6[3], f32 arg7, s32 flags)
{
    ModelUnk14_0* t0_ptr;
    ModelUnk14_1* t1_ptr;
    f32 sp9C[3];
    f32 sp90[3];
    f32 sp84[3];
    ModelUnk14_2* end_ptr;
    ModelUnk14_2* i_ptr;
    f32 distSq;
    f32 sp6C[3];
    f32 magSq;
    f32 mag;
    s32 bit;

    func_80019CD4();
    func_8001980C(position, rotation, scale, arg4);
    func_800193C4(sp9C, arg6);
    t0_ptr = (ModelUnk14_0*)(this + 1);
    t1_ptr = (ModelUnk14_1*)(t0_ptr + this->cnt0);
    i_ptr = (ModelUnk14_2*)(t1_ptr + this->cnt2);
    end_ptr = i_ptr + this->unk4;
    arg7 /= scale;
    for (i_ptr = i_ptr; i_ptr < end_ptr; i_ptr++) {
        bit = i_ptr->unk8 - 1;
        if ((1 << bit) & flags) {
            continue;
        }
        ml_vec3s_to_vec3f(sp90, i_ptr->unk2);
        ml_vec3f_assign_value(sp84, sp90[0] + i_ptr->unk0, sp90[1], sp90[2]);
        mlMtxSet(func_800ADE2C(mtxs, i_ptr->unk9));
        func_80019224(sp90, sp90);
        func_80019224(sp84, sp84);
        sp6C[0] = sp84[0] - sp90[0];
        sp6C[1] = sp84[1] - sp90[1];
        sp6C[2] = sp84[2] - sp90[2];
        magSq = ml_vec3f_magnitude_sq(sp6C);
        mag = sqrtf(magSq);
        distSq = ml_vec3f_distance_sq(sp90, sp9C);
        if (distSq <= arg7 * arg7 + magSq + (mag + mag) * arg7) {
            D_80127EE0 = i_ptr - (ModelUnk14_2*)(t1_ptr + this->cnt2);
            return i_ptr->unk8;
        }
    }
    return 0;
}

s32 func_800B1F8C(void* arg0, f32* position, f32* rotation, f32 scale, s32 arg4, s32 arg5, f32* arg6, f32 arg7, f32* arg8, s32 arg9)
{
    s32 result;
    // Matching: needed for the match.
    f32** pos_ref = &position;
    f32** rot_ref = &rotation;

    if (arg5 != 0) {
        func_80019CD4();
        func_80019750(*pos_ref, *rot_ref, scale, (f32*)arg4);
        mlMtxGet(&D_80127EA0);
        result = func_800B1D3C(arg0, position, rotation, scale, (f32*)arg4, (AnimMtxList*)arg5, arg6, arg7, arg9);
        if (result == 0) {
            result = func_800B1508(arg0, position, rotation, scale, arg4, (AnimMtxList*)arg5, arg6, arg7, arg9);
        }
        if (result == 0) {
            result = func_800B196C(arg0, position, rotation, scale, (f32*)arg4, (AnimMtxList*)arg5, arg6, arg7, arg9);
        }
    } else {
        result = func_800B1328(arg0, position, rotation, scale, (f32*)arg4, arg6, arg7, arg9);
        if (result == 0) {
            result = func_800B0ECC(arg0, position, rotation, scale, (f32*)arg4, arg6, arg7, arg9);
        }
        if (result == 0) {
            result = func_800B1110(arg0, position, rotation, scale, (f32*)arg4, arg6, arg7, arg9);
        }
    }
    if (result != 0) {
        ml_vec3f_assign_value(arg8, 0.0f, 1.0f, 0.0f);
    }
    return result;
}

Vtx* func_800B2190(void* arg0)
{
    VertexList* list = arg0;

    return list->vertices;
}

void func_800B2198(void* arg0, s32 min[3], s32 max[3])
{
    VertexList* list = arg0;

    min[0] = list->minCoord[0];
    min[1] = list->minCoord[1];
    min[2] = list->minCoord[2];

    max[0] = list->maxCoord[0];
    max[1] = list->maxCoord[1];
    max[2] = list->maxCoord[2];
}

void func_800B21CC(void* arg0, f32 min[3], f32 max[3])
{
    VertexList* list = arg0;

    min[0] = list->minCoord[0];
    min[1] = list->minCoord[1];
    min[2] = list->minCoord[2];

    max[0] = list->maxCoord[0];
    max[1] = list->maxCoord[1];
    max[2] = list->maxCoord[2];
}

s32 func_800B2248(void* arg0)
{
    s32 max;
    s32 val;
    VertexList* list = arg0;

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

void func_800B2324(void* arg0, Vtx** begin, Vtx** end)
{
    VertexList* list = arg0;

    *begin = list->vertices;
    *end = &(*begin)[list->count];
}

s32 func_800B2344(void* arg0)
{
    VertexList* list = arg0;

    return list->count;
}

f32 func_800B2354(void* arg0)
{
    VertexList* list = arg0;

    return list->global_norm;
}

void func_800B237C(void* arg0, f32* center, f32* norm)
{
    VertexList* list = arg0;

    center[0] = list->centerCoord[0];
    center[1] = list->centerCoord[1];
    center[2] = list->centerCoord[2];
    *norm = list->local_norm;
}

void func_800B23E0(void* arg0) 
{
    heap_free(arg0);
}

void* func_800B2400(void* arg0, s32 arg1)
{
    void* new;
    s32 size;
    VertexList* list = arg0;

    size = sizeof(VertexList) + list->count * sizeof(Vtx);
    new = heap_alloc_sided(size, arg1 ? 1 : 2);
    aligned4_memcpy(new, list, size);
    return new;
}

void func_800B2464(VertexList* this, s32 color[3], VertexList* src)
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
void func_800B25D8_impl(local_type *dst_list, local_type *src_list, s32 unk_0)
{
    u8 unk_1[8];
    s32 rgb[3];
    local_entry *dst_verts;
    local_entry *dst_end;
    local_entry *dst;
    local_entry *src;
    s32 i;
    dst_verts = dst_list->vtx;
    dst_end = ((u32) dst_list->count_x2 >> 1) + dst_list->vtx;
    dst = dst_verts;
    src = src_list->vtx;
    for (; dst < dst_end; dst++, src++) {
        _dbpalette_entrypoint_0(unk_0, src->unk_6 & 0x1FF, rgb);
        for (i = 0; i < 3; i++) {
            dst->color[i] = (src->color[i] * rgb[i]) >> 8;
        }
    }
    osWritebackDCache(dst_verts, (dst_end - dst_verts) * sizeof(local_entry));
}

void func_800B26C8(void* arg0)
{
    defrag(arg0);
}
