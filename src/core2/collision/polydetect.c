#include "core2/collision/polydetect.h"


typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8[3];
    /* 0x14 */ s16 unk14[3];
    /* 0x1A */ u8 unk1A;
} Unk8012C020Entry;

Unk8012C020Entry* func_800D8988(s16 arg0, s32 arg1);

FreeList* D_8012C020;
u8 D_8012C024[0x4];
u8 D_8012C028[0x8];
s16 D_8012C030[0x398];

FreeList* D_8012C020;
u8 D_8012C024[0x4];
u8 D_8012C028[0x8];
s16 D_8012C030[0x398];

typedef struct {
    /* 0x0 */ u8 unk0;
    /* 0x1 */ u8 unk1;
    /* 0x4 */ f32 unk4;
} UnkD_8011B960;

UnkD_8011B960 D_8011B960[6] = {{0, 0, 0.0f}, {1, 0, 0.07f}, {2, 1, 0.29f}, {3, 2, 0.15f}, {4, 1, 0.05f}, {0, 0, 0.0f}};

// Static per-index default float / flag table lookup.
// Accessors into a static table with an 8-byte stride.
f32 func_800D8840(s32 index)
{
    return D_8011B960[index].unk4;
}

s32 func_800D8854(s32 arg0) {
    return D_8011B960[arg0].unk1 & 1;
}

void func_800D8870(void) {
    D_8012C020 = freelist_new(0x70, 0);
}

void func_800D8898(void) {
    freelist_free(D_8012C020);
    D_8012C020 = NULL;
}

void func_800D88C0(void) {
    if (D_8012C020 != 0) {
        D_8012C020 = freelist_defrag(D_8012C020);
    }
}

s16 func_800D88F8(void) {
    s32 index = 0;
    s32 i;

    freelist_next(&D_8012C020, &index);
    for (i = 0; i < 4; i++) {
        func_800D8988(index, i)->unk1A = FALSE;
    }
    return index;
}

void func_800D8954(s16 arg0) {
    freelist_erase(D_8012C020, arg0);
}

Unk8012C020Entry* func_800D8988(s16 arg0, s32 arg1) {
    return (Unk8012C020Entry*)freelist_at(D_8012C020, arg0) + arg1;
}

s32 func_800D89C8(s16 arg0, s32 arg1, f32 arg2[3], f32 arg3[3], f32 arg4, f32 arg5[3], Unk800D89C8VtxList* arg6, f32 arg7[3], f32 arg8[3]) {
    f32 sp6C[3];
    f32 sp60[3];
    s32 i;
    s32 j;
    f32 sp34[3][3];
    Vtx* vtx;
    Unk8012C020Entry* entry;

    entry = func_800D8988(arg0, arg1);
    if (!entry->unk1A) {
        return FALSE;
    }
    entry->unk1A = FALSE;
    if (0.1f < ml_vec3f_distance(arg7, entry->unk8)) {
        return FALSE;
    }
    for (i = 0; i < 3; i++) {
        vtx = arg6->vtx + entry->unk14[i];
        for (j = 0; j < 3; j++) {
            sp34[i][j] = vtx->v.ob[j];
        }
    }
    ml_getdiff_vec3f(sp6C, sp34[1], sp34[0]);
    ml_getdiff_vec3f(sp60, sp34[2], sp34[0]);
    ml_vec3f_assign_value(arg8,
        sp34[0][0] + entry->unk0 * sp6C[0] + entry->unk4 * sp60[0],
        sp34[0][1] + entry->unk0 * sp6C[1] + entry->unk4 * sp60[1],
        sp34[0][2] + entry->unk0 * sp6C[2] + entry->unk4 * sp60[2]);
    mlMtxIdent();
    func_80019750(arg2, arg3, arg4, arg5);
    mlMtx_apply_vec3f(arg8, arg8);
    return TRUE;
}

void func_800D8B80(s16 arg0, s32 arg1, f32 arg2[3], f32 arg3[3], f32 arg4, f32 arg5[3], u16 arg6[3], Unk800D89C8VtxList* arg7, f32 arg8[3]) {
    f32 spAC[3];
    f32 spA0[3];
    f32 sp94[3];
    f32 sp88[3];
    f32 sp7C[3];
    s32 j;
    s32 i;
    Vtx* vtx;
    s32 axis;
    s32 temp_hi;
    s32 temp_hi_2;
    f32 sp58[3];
    f32 sp34[3][3];
    f32 temp_f0;
    Unk8012C020Entry* entry;
    f32 var_f12;

    entry = func_800D8988(arg0, arg1);
    ml_vec3f_copy(entry->unk8, arg8);
    mlMtxIdent();
    mlMtxInverseTranslateRotatePYRScaleRevTranslate(arg2, arg3, arg4, arg5);
    mlMtx_apply_vec3f(sp94, arg8);
    for (j = 0; j < 3; j++) {
        entry->unk14[j] = arg6[j];
    }
    for (j = 0; j < 3; j++) {
        vtx = arg7->vtx + entry->unk14[j];
        for (i = 0; i < 3; i++) {
            sp34[j][i] = vtx->v.ob[i];
        }
    }
    ml_getdiff_vec3f(spAC, sp34[1], sp34[0]);
    ml_getdiff_vec3f(spA0, sp34[2], sp34[0]);
    ml_vec3f_cross_product(sp58, spAC, spA0);
    if ((100000.0f < sp58[0]) || (100000.0f < sp58[1]) || (100000.0f < sp58[2])
        || (sp58[0] < -100000.0f) || (sp58[1] < -100000.0f) || (sp58[2] < -100000.0f)) {
        sp58[0] *= 1e-05f;
        sp58[1] *= 1e-05f;
        sp58[2] *= 1e-05f;
    }
    if (ml_vec3f_magnitude(sp58) < 0.001f) {
        entry->unk1A = FALSE;
        return;
    }
    var_f12 = mlAbsF(sp58[0]);
    axis = (mlAbsF(sp58[1]) < var_f12) ? 0 : 1;
    var_f12 = mlAbsF(sp58[2]);
    axis = (mlAbsF(sp58[axis]) < var_f12) ? 2 : axis;
    temp_hi = (axis + 1) % 3;
    ml_vec3f_assign_value(sp88, sp94[temp_hi] - sp34[0][temp_hi], spAC[temp_hi], spA0[temp_hi]);
    temp_hi_2 = (axis + 2) % 3;
    ml_vec3f_assign_value(sp7C, sp94[temp_hi_2] - sp34[0][temp_hi_2], spAC[temp_hi_2], spA0[temp_hi_2]);
    temp_f0 = (sp88[1] * sp7C[2]) - (sp7C[1] * sp88[2]);
    entry->unk0 = ((sp88[0] * sp7C[2]) - (sp7C[0] * sp88[2])) / temp_f0;
    entry->unk4 = ((sp88[1] * sp7C[0]) - (sp7C[1] * sp88[0])) / temp_f0;
    entry->unk1A = TRUE;
}

s16* func_800D8F40(void) {
    return D_8012C030;
}
