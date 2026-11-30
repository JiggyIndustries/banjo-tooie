#include "core1/gu_matrix.h"

// guLookAtReflect.
void func_80013C80(Mtx* m, LookAt* arg1, f32 eyeX, f32 eyeY, f32 eyeZ, f32 atX, f32 atY, f32 atZ, f32 upX, f32 upY, f32 upZ) {
    f32 mf[4][4];
    f32 eye[3];
    f32 at[3];
    f32 up[3];

    ml_vec3f_assign_value(eye, eyeX, eyeY, eyeZ);
    ml_vec3f_assign_value(at, atX, atY, atZ);
    ml_vec3f_assign_value(up, upX, upY, upZ);
    func_800F2984(mf, arg1, eye, at, up);
    guMtxF2L(mf, m);
}
