#include "core2/model/envmap.h"

typedef struct {
    /* 0x00 */ ModelRenderState* unk0;
    /* 0x04 */ f32 unk4[3];
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C[3];
    /* 0x28 */ u8 unk28;
} UnkD_80137210;

static UnkD_80137210 D_80137210;


void func_8010EF70(ModelRenderState *arg0, s32 arg1, void *arg2, f32 arg3[3]) {
    D_80137210.unk0 = arg0;
    D_80137210.unk28 = func_800DF8D4(arg0);
    ml_getdiff_vec3f(D_80137210.unk4, func_800DF8F8(arg0), arg3);
    ml_vec3f_set_length(D_80137210.unk4, -1.0f);
    ml_vec3f_assign_value(D_80137210.unk1C, 0.0f, 1.0f, 0.0f);
    ml_vec3f_cross_product(D_80137210.unk10, D_80137210.unk1C, D_80137210.unk4);
    ml_vec3f_normalizeMagnitude(D_80137210.unk10);
    ml_vec3f_cross_product(D_80137210.unk1C, D_80137210.unk4, D_80137210.unk10);
    ml_vec3f_normalizeMagnitude(D_80137210.unk1C);
    if (!D_80137210.unk28) {
        func_800192FC(D_80137210.unk1C, D_80137210.unk1C);
        func_800192FC(D_80137210.unk10, D_80137210.unk10);
    }
}

// Transforms vertex normals and writes S/T = dot * 992 + 992 (sphere-map look).
void func_8010F070(MtxF* param_0, s32* offset, s32 count)
{
    s8 *normals;
    Vtx *vertex;
    f32(*t_buf)[3];
    f32 *s_buf;
    ModelRenderState **model_ptr;
    f32 right[3];
    f32 up[3];
    Vtx *vertex_end;
    model_ptr = &D_80137210.unk0;
    normals = func_800DF8CC(*model_ptr);
    normals = *offset * 4 + normals;
    vertex = (Vtx *) func_800DF8B4(*model_ptr);
    vertex = *offset + ((VertexList *) vertex)->vertices;
    vertex_end = count + vertex;
    *offset += count;
    t_buf = func_80100480(2, count);
    s_buf = func_80100480(1, count);
    if (D_80137210.unk28) {
        func_800F24D0(param_0, right, D_80137210.unk10);
        ml_vec3f_normalizeMagnitude(right);
        func_800F24D0(param_0, up, D_80137210.unk1C);
        ml_vec3f_normalizeMagnitude(up);
    } else {
        ml_vec3f_copy(right, D_80137210.unk10);
        ml_vec3f_copy(up, D_80137210.unk1C);
    }
    func_801164E0(right, normals, *t_buf, s_buf, count);
    func_8011649C(up, *t_buf, count);
    for (; vertex < vertex_end; vertex++, t_buf++, s_buf++) {
        vertex->v.tc[0] = *s_buf * 992.0f + 992.0f;
        vertex->v.tc[1] = *t_buf[0] * 992.0f + 992.0f;
    }
}

void func_8010F270(void) {
    D_80137210.unk0 = NULL;
}
