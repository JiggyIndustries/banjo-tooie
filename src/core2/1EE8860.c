#include "core2/1EE8860.h"

extern void* D_80137210;
extern f32 D_80137214[3];
extern f32 D_80137220[3];
extern f32 D_8013722C[3];
extern u8 D_80137238;

typedef struct {
    s16 pos[4];
    s16 st[2];
    u8 pad[4];
} Vertex10F070;

void func_8010EF70(void* arg0, s32 arg1, s32 arg2, f32 arg3[3]) {
    D_80137210 = arg0;
    D_80137238 = func_800DF8D4(arg0);
    ml_getdiff_vec3f(D_80137214, func_800DF8F8(arg0), arg3);
    ml_vec3f_set_length(D_80137214, -1.0f);
    ml_vec3f_assign_value(D_8013722C, 0.0f, 1.0f, 0.0f);
    ml_vec3f_cross_product(D_80137220, D_8013722C, D_80137214);
    ml_vec3f_normalizeMagnitude(D_80137220);
    ml_vec3f_cross_product(D_8013722C, D_80137214, D_80137220);
    ml_vec3f_normalizeMagnitude(D_8013722C);
    if (!D_80137238) {
        func_800192FC(D_8013722C, D_8013722C);
        func_800192FC(D_80137220, D_80137220);
    }
}

// Transforms vertex normals and writes S/T = dot * 992 + 992 (sphere-map look).
void func_8010F070(MtxF* param_0, s32* offset, s32 count)
{
    u32 *normals;
    Vertex10F070 *vertex;
    f32(*t_buf)[3];
    f32 *s_buf;
    void **model_ptr;
    f32 right[3];
    f32 up[3];
    Vertex10F070 *vertex_end;
    model_ptr = (void **) &D_80137210;
    normals = func_800DF8CC(*model_ptr);
    normals = *offset + normals;
    vertex = (Vertex10F070 *) func_800DF8B4(*model_ptr);
    vertex = (Vertex10F070 *) (*offset * 16 + (u8 *) vertex + 0x18);
    vertex_end = count + vertex;
    *offset += count;
    t_buf = func_80100480(2, count);
    s_buf = func_80100480(1, count);
    if (D_80137238) {
        func_800F24D0(((void *)param_0), right, D_80137220);
        ml_vec3f_normalizeMagnitude(right);
        func_800F24D0(((void *)param_0), up, D_8013722C);
        ml_vec3f_normalizeMagnitude(up);
    } else {
        ml_vec3f_copy(right, D_80137220);
        ml_vec3f_copy(up, D_8013722C);
    }
    func_801164E0(right, normals, t_buf, s_buf, count);
    func_8011649C(up, t_buf, count);
    for (; vertex < vertex_end; vertex++, t_buf++, s_buf++) {
        vertex->st[0] = *s_buf * 992.0f + 992.0f;
        vertex->st[1] = *t_buf[0] * 992.0f + 992.0f;
    }
}

void func_8010F270(void) {
    D_80137210 = NULL;
}
