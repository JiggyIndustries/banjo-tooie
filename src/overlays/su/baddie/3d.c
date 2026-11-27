#include "su/baddie3d.h"

s32 subaddie3d_entrypoint_0(f32 position[3], f32 top, f32 bottom, f32* hitY) {
    f32 normal[3];
    f32 from[3];
    f32 to[3];

    ml_vec3f_copy(from, position);
    from[1] += top;
    ml_vec3f_copy(to, position);
    to[1] += bottom;
    if (mapModel_intersectLine(from, to, normal, 0x20020)) {
        *hitY = to[1];
        return 1;
    }
    return 0;
}

s32 subaddie3d_entrypoint_1(f32 position[3], f32 top, f32 bottom, f32* hitY) {
    f32 normal[3];
    f32 from[3];
    f32 to[3];

    ml_vec3f_copy(from, position);
    from[1] += top;
    ml_vec3f_copy(to, position);
    to[1] += bottom;
    if (mapModel_intersectLine(from, to, normal, 0x1F00)) {
        *hitY = to[1];
        return 1;
    }
    return 0;
}
