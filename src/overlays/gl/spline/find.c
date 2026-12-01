#include "gl/splinefind.h"

s32 glsplinefind_entrypoint_0(PropId id, f32 pos[3])
{
    s32 ipos[3];

    if (!_gccubesearch_entrypoint_2(id, ipos)) {
        return -1;
    }
    ml_vec3i_to_vec3f(pos, ipos);
    return glsplinefind_entrypoint_2(ipos);
}

s32 glsplinefind_entrypoint_1(PropId id)
{
    s32 ipos[3];

    if (!_gccubesearch_entrypoint_2(id, ipos)) {
        return -1;
    }
    return glsplinefind_entrypoint_2(ipos);
}

s32 glsplinefind_entrypoint_2(s32 ipos[3])
{
    f32 pos[3];

    ml_vec3i_to_vec3f(pos, ipos);
    return glsplinefind_entrypoint_3(pos);
}

s32 glsplinefind_entrypoint_3(f32 pos[3])
{
    GlSplines* splines;
    GlSpline* spline;
    s32 i;
    s32 j;
    s32 count;

    splines = func_800D7400();
    for (i = 0; i < splines->path_count; i++) {
        spline = handle_getPointer(((s16*)handle_getPointer(splines->path_list))[i]);
        count = spline->count;
        for (j = 0; j < count; j++) {
            if (ml_vec3f_is_equal(pos, spline->points[j])) {
                return i;
            }
        }
    }
    return -1;
}

s32 glsplinefind_entrypoint_4(s32 ifrom[3], s32 ito[3])
{
    GlSplines* splines;
    GlSpline* spline;
    f32 (*point)[3];
    f32 from[3];
    f32 to[3];
    s32 i;
    s32 j;
    s32 count;

    splines = func_800D7400();
    ml_vec3i_to_vec3f(from, ifrom);
    ml_vec3i_to_vec3f(to, ito);
    for (i = 0; i < splines->path_count; i++) {
        spline = handle_getPointer(((s16*)handle_getPointer(splines->path_list))[i]);
        count = spline->count;
        point = spline->points;
        for (j = 0; j < count; j++) {
            if (ml_vec3f_is_equal(from, point[0]) && ml_vec3f_is_equal(to, point[1])) {
                return i;
            }
            point++;
        }
    }
    return -1;
}
