#include "core2/1EA1270.h"

void (*func_800C7980(Unk800C7A68* arg0))(f32, s32, f32[][3], f32[3]) {
    s32 count = arg0->unk2;
    s32 mode = arg0->unk3;

    if (count < 2) {
        return NULL;
    }
    if (count == 2) {
        return _mlspline_entrypoint_6;
    }
    if (count == 3) {
        return _mlspline_entrypoint_7;
    }
    if (mode == 1) {
        return _mlspline_entrypoint_10;
    }
    return _mlspline_entrypoint_8;
}

void (*func_800C79EC(Unk800C7A68* arg0))(f32, s32, f32[][3], f32[3]) {
    s32 count = arg0->unk2;
    s32 mode = arg0->unk3;

    if (count < 2) {
        return NULL;
    }
    if (count == 2) {
        return _mlspline_entrypoint_0;
    }
    if (count == 3) {
        return _mlspline_entrypoint_2;
    }
    if (mode == 1) {
        return _mlspline_entrypoint_5;
    }
    return _mlspline_entrypoint_4;
}

void func_800C7A58(void) {
}

void func_800C7A60(void) {
}

void func_800C7A68(Unk800C7A68* arg0, f32 arg1, f32 arg2[3]) {
    if (arg1 < 0.0f) {
        arg1 = 0.0f;
    } else if (arg1 > 1.0f) {
        arg1 = 1.0f;
    }

    func_800C79EC(arg0)(arg1, arg0->unk2, arg0->unk14, arg2);
}

f32 func_800C7AE4(Unk800C7A68* arg0, f32 arg1, f32 arg2) {
    return _mlspline_entrypoint_11(arg0->unk2, arg0->unk14, arg1, arg2, func_800C7980(arg0));
}

f32 func_800C7B28(Unk800C7A68* arg0, f32 arg1, f32 arg2, s32 arg3) {
    return _mlspline_entrypoint_12(arg0->unk2, arg0->unk14, arg1, arg2, arg3 * 2, func_800C7980(arg0));
}

f32 func_800C7B7C(Unk800C7A68* arg0, f32 arg1, f32 arg2, f32 arg3) {
    return _mlspline_entrypoint_13(arg0->unk2, arg0->unk14, arg1, arg2, 0.0f, func_800C7980(arg0));
}

f32 func_800C7BCC(Unk800C7A68* arg0, f32 arg1[3]) {
    s32 count;
    f32 (*point)[3];
    f32 (*end)[3];
    s32 i;

    count = arg0->unk2;
    point = arg0->unk14;
    end = count + arg0->unk14;
    for (i = 0; point != end; point++, i++) {
        if ((*point)[0] == arg1[0] && (*point)[1] == arg1[1] && (*point)[2] == arg1[2]) {
            return (f32)i / (count - 1);
        }
    }
    return -1.0f;
}

f32 func_800C7E28(Unk800C7A68* arg0) {
    s32 count;
    f32 (*point)[3];
    f32 (*last)[3];
    s32 i;

    count = arg0->unk2;
    point = arg0->unk14;
    last = count - 1 + arg0->unk14;
    for (i = 0; point != last; point++, i++) {
        if ((*point)[0] == (*last)[0] && (*point)[1] == (*last)[1] && (*point)[2] == (*last)[2]) {
            return arg0->unkC = (f32)i / (count - 1);
        }
    }
    return arg0->unkC = 1.0f;
}

f32 func_800C7FD4(Unk800C7A68* arg0, f32 arg1, f32 arg2) {
    s32 pad;
    f32 end;
    f32 dt;

    if (arg0->unk4) {
        dt = _glintrosyncDll_entrypoint_5();
    } else {
        dt = time_getDelta();
    }
    end = func_800C7E28(arg0);
    return _mlspline_entrypoint_13(arg0->unk2, arg0->unk14, arg1, dt * arg2, end, func_800C7980(arg0));
}

f32 func_800C8070(Unk800C7A68* arg0, f32 arg1, f32 arg2, s32* arg3) {
    f32 t;

    t = func_800C7FD4(arg0, arg1, arg2);
    *arg3 = 0;
    if (arg2 > 0.0f) {
        if (t < arg1) {
            *arg3 = 1;
        }
    } else if (arg2 < 0.0f) {
        if (arg1 < t) {
            *arg3 = 1;
        }
    }
    return t;
}

void func_800C810C(Unk800C7A68* arg0, f32 arg1, f32 arg2[3], f32 arg3[3]) {
    func_800C7980(arg0)(arg1, arg0->unk2, arg0->unk14, arg2);
    func_800F1A88(arg2, arg3);
    arg3[0] = ml_normalizeAngle_f(arg3[0]);
    arg3[1] = ml_normalizeAngle_f(arg3[1] + 180.0f);
    arg3[2] = 0.0f;
    ml_vec3f_normalizeMagnitude(arg2);
}

f32 func_800C8198(Unk800C7A68* arg0, f32 arg1[3], f32 min, f32 max, f32 step) {
    f32 diff[3];
    f32 pos[3];
    f32 t;
    f32 bestT;
    f32 bestDist;
    f32 dist;

    min = ml_max_f(0.0f, min);
    max = ml_min_f(1.0f, max);
    bestDist = 1e+08f;
    bestT = min;
    t = min;
    while (TRUE) {
        func_800C7A68(arg0, t, pos);
        ml_getdiff_vec3f(diff, arg1, pos);
        dist = diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2];
        if (dist < bestDist) {
            bestDist = dist;
            bestT = t;
        }
        if (t == max) {
            break;
        }
        t += step;
        if (max < t) {
            t = max;
        }
    }
    return bestT;
}

// Parameter t of `point` on the path: exact match first, otherwise a coarse 0.01 search
// followed by five refinement passes.
f32 func_800C82CC(Unk800C7A68 *path, f32 *point)
{
    f32 t;
    f32 step;
    f32 lo;
    f32 hi;
    f32 best_pos[3];
    f32 end_pos[3];
    t = func_800C7BCC(path, point);
    if (0 <= t)
        return t;
    step = 0.01f;
    t = func_800C8198(path, point, 0.0f, 1.0f, step);
    lo = t - step;
    hi = t + step;
    step = step / 10.0f + step / 10.0f;
    t = func_800C8198(path, point, lo, hi, step);
    lo = t - step;
    hi = t + step;
    step = step / 10.0f + step / 10.0f;
    t = func_800C8198(path, point, lo, hi, step);
    lo = t - step;
    hi = t + step;
    step = step / 10.0f + step / 10.0f;
    t = func_800C8198(path, point, lo, hi, step);
    lo = t - step;
    hi = t + step;
    step = step / 10.0f + step / 10.0f;
    t = func_800C8198(path, point, lo, hi, step);
    lo = t - step;
    hi = t + step;
    step = step / 10.0f + step / 10.0f;
    t = func_800C8198(path, point, lo, hi, step);
    func_800C7A68(path, t, best_pos);
    func_800C7A68(path, 1.0f, end_pos);
    // Keep t only if it is closer to `point` than the path end.
    if (ml_vec3f_distance_sq(point, best_pos) < ml_vec3f_distance_sq(point, end_pos))
        return t;
    return 1.0f;
}

void func_800C84A4(Unk800C7A68* arg0, s32 arg1) {
    arg0->unk3 = arg1;
}
