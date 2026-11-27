#include "core2/1ECBCC0.h"

void func_800F23D0(MtxF* mtx, f32 dst[3], f32 src[3]) {
    s32 i;
    f32 vec[3];

    ml_vec3f_copy(vec, src);
    for (i = 0; i < 3; i++) {
        dst[i] = vec[0] * mtx->m[0][i] + vec[1] * mtx->m[1][i] + vec[2] * mtx->m[2][i] + mtx->m[3][i];
    }
}

void func_800F2454(MtxF* mtx, f32 dst[3], f32 src[3]) {
    s32 i;
    f32 vec[3];

    ml_vec3f_copy(vec, src);
    for (i = 0; i < 3; i++) {
        dst[i] = vec[0] * mtx->m[0][i] + vec[1] * mtx->m[1][i] + vec[2] * mtx->m[2][i];
    }
}

void func_800F24D0(MtxF* mtx, f32 dst[3], f32 src[3]) {
    s32 i;
    f32 vec[3];

    ml_vec3f_copy(vec, src);
    for (i = 0; i < 3; i++) {
        dst[i] = vec[0] * mtx->m[i][0] + vec[1] * mtx->m[i][1] + vec[2] * mtx->m[i][2];
    }
}

void func_800F254C(MtxF* mtx, f32 axis[3], f32 angle) {
    f32 sine;
    f32 cosine;
    f32 ab;
    f32 bc;
    f32 ca;
    f32 t;

    ml_vec3f_normalizeMagnitude(axis);
    sine = ml_sin2f_deg(angle);
    cosine = ml_cachedCos2f();
    t = 1.0f - cosine;
    ab = axis[0] * axis[1] * t;
    bc = axis[1] * axis[2] * t;
    ca = axis[2] * axis[0] * t;
    func_800F274C(mtx);
    t = axis[0] * axis[0];
    mtx->m[0][0] = t + cosine * (1.0f - t);
    mtx->m[2][1] = bc - axis[0] * sine;
    mtx->m[1][2] = bc + axis[0] * sine;
    t = axis[1] * axis[1];
    mtx->m[1][1] = t + cosine * (1.0f - t);
    mtx->m[2][0] = ca + axis[1] * sine;
    mtx->m[0][2] = ca - axis[1] * sine;
    t = axis[2] * axis[2];
    mtx->m[2][2] = t + cosine * (1.0f - t);
    mtx->m[1][0] = ab - axis[2] * sine;
    mtx->m[0][1] = ab + axis[2] * sine;
}

void func_800F26B0(MtxF* arg0, f32 arg1, f32 arg2, f32 arg3) {
    func_800F274C(arg0);
    arg0->m[0][0] = arg1;
    arg0->m[1][1] = arg2;
    arg0->m[2][2] = arg3;
    arg0->m[3][3] = 1.0f;
}

void func_800F2704(MtxF* mtx, f32 x, f32 y, f32 z) {
    func_800F274C(mtx);
    mtx->m[3][0] = x;
    mtx->m[3][1] = y;
    mtx->m[3][2] = z;
}

void func_800F274C(MtxF* mtx) {
    s32 i, j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (i == j) {
                mtx->m[i][j] = 1.0f;
            } else {
                mtx->m[i][j] = 0.0f;
            }
        }
    }
}

//guMtxCatF
void func_800F27D4(f32 lmf[4][4], f32 rmf[4][4], f32 dst[4][4]) {
    s32 i, j, k;
    f32 sp1C[4][4];

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            sp1C[i][j] = 0.0f;
            for (k = 0; k < 4; k++) {
                sp1C[i][j] += lmf[i][k] * rmf[k][j];
            }
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            dst[i][j] = sp1C[i][j];
        }
    }
}

void func_800F293C(MtxF* dst, MtxF* src) {
    s32 i, j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            dst->m[i][j] = src->m[i][j];
        }
    }
}

// guLookAtReflectF on vectors.
void func_800F2984(f32 mf[4][4], LookAt* l, f32 eye[3], f32 at[3], f32 up[3]) {
    s32 i;
    f32 look[3];
    f32 right[3];

    ml_getdiff_vec3f(look, at, eye);
    ml_vec3f_set_length(look, -1.0f);
    ml_vec3f_cross_product(right, up, look);
    ml_vec3f_normalizeMagnitude(right);
    ml_vec3f_cross_product(up, look, right);
    ml_vec3f_normalizeMagnitude(up);
    func_800F274C((MtxF*)mf);
    for (i = 0; i < 3; i++) {
        mf[i][0] = right[i];
        mf[i][1] = up[i];
        mf[i][2] = look[i];
    }
    mf[3][0] = -ml_vec3f_dot_product(eye, right);
    mf[3][1] = -ml_vec3f_dot_product(eye, up);
    mf[3][2] = -ml_vec3f_dot_product(eye, look);
    l->l[0].l.dir[0] = FTOFRAC8(right[0]);
    l->l[0].l.dir[1] = FTOFRAC8(right[1]);
    l->l[0].l.dir[2] = FTOFRAC8(right[2]);
    l->l[1].l.dir[0] = FTOFRAC8(up[0]);
    l->l[1].l.dir[1] = FTOFRAC8(up[1]);
    l->l[1].l.dir[2] = FTOFRAC8(up[2]);
    l->l[0].l.col[0] = 0x00;
    l->l[0].l.col[1] = 0x00;
    l->l[0].l.col[2] = 0x00;
    l->l[0].l.pad1 = 0x00;
    l->l[0].l.colc[0] = 0x00;
    l->l[0].l.colc[1] = 0x00;
    l->l[0].l.colc[2] = 0x00;
    l->l[0].l.pad2 = 0x00;
    l->l[1].l.col[0] = 0x00;
    l->l[1].l.col[1] = 0x80;
    l->l[1].l.col[2] = 0x00;
    l->l[1].l.pad1 = 0x00;
    l->l[1].l.colc[0] = 0x00;
    l->l[1].l.colc[1] = 0x80;
    l->l[1].l.colc[2] = 0x00;
    l->l[1].l.pad2 = 0x00;
}

void func_800F2C1C(MtxF* mtx, f32 rot[3]) {
    f32 c;

    if (1.0f - mlAbsF(mtx->m[2][1]) > 1e-5f) {
        rot[0] = ml_asinf_deg(-mtx->m[2][1]);
        c = ml_cos_deg(rot[0]);
    } else {
        c = 0.0f;
        if (mtx->m[2][1] < 0.0f) {
            rot[0] = 90.0f;
        } else {
            rot[0] = -90.0f;
        }
    }
    if (c != 0.0f) {
        c = 1.0f / c;
        rot[1] = ml_asinf_deg(mtx->m[2][0] * c);
        rot[2] = ml_asinf_deg(mtx->m[0][1] * c);
    } else {
        rot[1] = ml_acosf_deg(mtx->m[0][0]);
        rot[2] = 0.0f;
    }
}

// Transforms a Vec4f by a MtxF.
void func_800F2D34(MtxF* mat, f32 out[4], f32 in[4]) {
    s32 pad;
    f32 in_copy[4];

    in_copy[0] = in[0];
    in_copy[1] = in[1];
    in_copy[2] = in[2];
    in_copy[3] = in[3];
    out[0] = in_copy[0] * mat->m[0][0] + in_copy[1] * mat->m[1][0] + in_copy[2] * mat->m[2][0] + in_copy[3] * mat->m[3][0];
    out[1] = in_copy[0] * mat->m[0][1] + in_copy[1] * mat->m[1][1] + in_copy[2] * mat->m[2][1] + in_copy[3] * mat->m[3][1];
    out[2] = in_copy[0] * mat->m[0][2] + in_copy[1] * mat->m[1][2] + in_copy[2] * mat->m[2][2] + in_copy[3] * mat->m[3][2];
    out[3] = in_copy[0] * mat->m[0][3] + in_copy[1] * mat->m[1][3] + in_copy[2] * mat->m[2][3] + in_copy[3] * mat->m[3][3];
}

void ml_vec3i_copy_dupe(s32 dst[3], s32 src[3]) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

void ml_vec4i_copy(s32 dst[4], s32 src[4]) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

void func_800F2EA0(u8 dst[3], u8 src[3]) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

void func_800F2EBC(u8 dst[4], u8 src[4]) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

void func_800F2EE0(s32 dst[3], u8 src[3]) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

void func_800F2EFC(s32 dst[4], u8 src[4]) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

void func_800F2F20(u8 dst[3], s32 src[3]) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

void func_800F2F3C(u8 dst[4], s32 src[4]) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

void func_800F2F60(s32 dst[3], s32 src[3], f32 scale) {
    dst[0] = src[0] * scale;
    dst[1] = src[1] * scale;
    dst[2] = src[2] * scale;
}

void func_800F2FD0(u8 dst[3], u8 src[3], f32 scale) {
    dst[0] = src[0] * scale;
    dst[1] = src[1] * scale;
    dst[2] = src[2] * scale;
}

void func_800F31DC(s32 dst[3], s32 x, s32 y, s32 z) {
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
}

void func_800F31EC(u8 dst[3], s32 r, s32 g, s32 b) {
    dst[0] = r;
    dst[1] = g;
    dst[2] = b;
}

void func_800F31FC(u8 dst[4], s32 r, s32 g, s32 b, s32 a) {
    dst[0] = r;
    dst[1] = g;
    dst[2] = b;
    dst[3] = a;
}

s32 func_800F3214(s32 dst[3], s32 a[3], s32 b[3], f32 t) {
    dst[0] = a[0] + (b[0] - a[0]) * t;
    dst[1] = a[1] + (b[1] - a[1]) * t;
    dst[2] = a[2] + (b[2] - a[2]) * t;
    return t == 1.0f;
}

s32 func_800F32D4(s32 dst[3], s32 a[3], s32 b[3], f32 arg3, f32 arg4) {
    f32 t;

    t = arg3 / arg4;
    if (t > 1.0f) {
        t = 1.0f;
    }
    return func_800F3214(dst, a, b, t);
}

s32 func_800F3320(u8 dst[3], u8 a[3], u8 b[3], f32 t) {
    if (t > 1.0f) {
        t = 1.0f;
    }
    dst[0] = a[0] + (b[0] - a[0]) * t;
    dst[1] = a[1] + (b[1] - a[1]) * t;
    dst[2] = a[2] + (b[2] - a[2]) * t;
    return t == 1.0f;
}

void func_800F35AC(u8 dst[3], s32 src[3]) {
    dst[0] = (src[0] < 0) ? 0 : (src[0] > 0xFF) ? 0xFF : src[0];
    dst[1] = (src[1] < 0) ? 0 : (src[1] > 0xFF) ? 0xFF : src[1];
    dst[2] = (src[2] < 0) ? 0 : (src[2] > 0xFF) ? 0xFF : src[2];
}

void func_800F362C(u8 dst[4], s32 src[4]) {
    dst[0] = (src[0] < 0) ? 0 : (src[0] > 0xFF) ? 0xFF : src[0];
    dst[1] = (src[1] < 0) ? 0 : (src[1] > 0xFF) ? 0xFF : src[1];
    dst[2] = (src[2] < 0) ? 0 : (src[2] > 0xFF) ? 0xFF : src[2];
    dst[3] = (src[3] < 0) ? 0 : (src[3] > 0xFF) ? 0xFF : src[3];
}

int func_800F36D4(s32 a[3], s32 b[3]) {
    return a[0] == b[0] && a[1] == b[1] && a[2] == b[2];
}

int ml_vec4i_isEqual(s32 arg0[4], s32 arg1[4]) {
    return arg0[0] == arg1[0] && arg0[1] == arg1[1] && arg0[2] == arg1[2] && arg0[3] == arg1[3];
}
