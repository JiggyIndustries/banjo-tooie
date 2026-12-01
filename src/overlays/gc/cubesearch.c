#include "gc/cubesearch.h"

s32 gccubesearch_entrypoint_7(s32 *ids, Prop **out, s32 max);
s32 gccubesearch_entrypoint_8(s32 *ids, Prop **out, s32 max, f32 *pos);
Prop *gccubesearch_entrypoint_14(PropId id, s32 *pos);

Prop *gccubesearch_entrypoint_4(s32 *id, f32 *pos, s32 nearby);
s32 func_80800160_gccubesearch(s32 arg0, s32 arg1, s32 arg2);
Prop *gccubesearch_entrypoint_0(PropId id, Actor *pos);
Prop *gccubesearch_entrypoint_1(PropId id, f32 pos[3]);
int gccubesearch_entrypoint_2(PropId id, s32 *out);
s32 gccubesearch_entrypoint_3(PropId id, f32 out[3]);
Prop * gccubesearch_entrypoint_5(s32 *id, f32 *pos);
int gccubesearch_entrypoint_9(PropId id, Prop **out, s32 max);
int gccubesearch_entrypoint_10(PropId id, u32 limit);
s32 gccubesearch_entrypoint_11(PropId id, f32 (*out)[3], s32 max);
s32 func_80800590_gccubesearch(f32 *out, PropId id, f32 *ref, f32 (*dist_fn)(f32 *, f32 *));
s32 gccubesearch_entrypoint_12(f32 *out, PropId id, f32 *ref);
int gccubesearch_entrypoint_13(f32 *out, PropId id, f32 *ref);
Prop *gccubesearch_entrypoint_15(PropId id, s32 unk_0, f32 *pos);
s32 gccubesearch_entrypoint_16(s32 *param_0, Cube **param_1, Prop **param_2, s32 param_3, s32 param_4);
Prop *gccubesearch_entrypoint_17(s32 key, Cube **out_cube);
s32 gccubesearch_entrypoint_18(s32 next, s32 *pos, s32 *param_2, s32 *flag, s32 *cell, s32 *index, Prop **prop);

// TU-NOTE: this .bss object is defined before its first use; IDO puts .bss objects used before their definition
// first, the rest in definition order.
Prop *B_80800EB0_gccubesearch[40];

Prop *gccubesearch_entrypoint_0(PropId id, Actor *pos)
{
    s32 cell_pos[3];
    if (pos != NULL) {
        cell_pos[0] = pos->position[0];
        cell_pos[1] = pos->position[1];
        cell_pos[2] = pos->position[2];
    }
    return gccubesearch_entrypoint_14(id, (pos == NULL) ? NULL : cell_pos);
}

Prop *gccubesearch_entrypoint_1(PropId id, f32 pos[3])
{
    s32 cell_pos[3];

    cell_pos[0] = (s32) pos[0];
    cell_pos[1] = (s32) pos[1];
    cell_pos[2] = (s32) pos[2];
    return gccubesearch_entrypoint_14(id, cell_pos);
}

// Finds the first prop with this id anywhere and copies its position (as s32) to out.
int gccubesearch_entrypoint_2(PropId id, s32 *out)
{
    Prop *prop;
    if ((prop = gccubesearch_entrypoint_14(id, NULL)) != NULL) {
        out[0] = prop->position[0];
        out[1] = prop->position[1];
        out[2] = prop->position[2];
        return 1;
    }
    return 0;
}

s32 gccubesearch_entrypoint_3(PropId id, f32 out[3])
{
    s32 pos[3];

    if (!gccubesearch_entrypoint_2(id, pos)) {
        return 0;
    }
    ml_vec3i_to_vec3f(out, pos);
    return 1;
}

s32 func_80800160_gccubesearch(s32 arg0, s32 arg1, s32 arg2)
{
    return (arg0 * arg0) + (arg1 * arg1) + (arg2 * arg2);
}

// Nearest prop with this id to pos (squared distance); nearby = only the cubes around pos.
Prop *gccubesearch_entrypoint_4(s32 *id, f32 *pos, s32 nearby)
{
    s32 i;
    Prop *props[40];
    s32 best_dist = 0x7FFFFFFF;
    Prop *best = NULL;
    s32 count;
    s32 dist;
    s16 ipos[3];
    ipos[0] = (s32) pos[0];
    ipos[1] = (s32) pos[1];
    ipos[2] = (s32) pos[2];
    if (!nearby)
        count = gccubesearch_entrypoint_7(id, props, 40);
    else
        count = gccubesearch_entrypoint_8(id, props, 40, pos);
    if (!count)
        return NULL;
    for (i = 0; i < count; i++) {
        dist = func_80800160_gccubesearch(ipos[0] - props[i]->position[0],
                                          ipos[1] - props[i]->position[1],
                                          ipos[2] - props[i]->position[2]);
        if (dist < best_dist) {
            best_dist = dist;
            best = props[i];
        }
    }
    return best;
}

Prop * gccubesearch_entrypoint_5(s32 *id, f32 *pos)
{
    return gccubesearch_entrypoint_4(id, pos, 0);
}

Prop * gccubesearch_entrypoint_6(s32 *arg0, f32 *arg1)
{
    return gccubesearch_entrypoint_4(arg0,arg1,0x1);
}

// Collects props with the ids in the -1 terminated list over all cubes; returns the count.
s32 gccubesearch_entrypoint_7(s32 *ids, Prop **out, s32 max)
{
    s32 count;
    Cube *cube;
    Cube *cube_end;

    count = 0;
    func_800BE52C(&cube, &cube_end);

    if (cube < cube_end) {
        do {
            count +=
                _gspropmarker_entrypoint_1(cube, ids, count + out, max - count);
            cube++;
        } while (cube < cube_end);
    }

    return count;
}

// Same as above, but only over the cubes around pos.
s32 gccubesearch_entrypoint_8(s32 *ids, Prop **out, s32 max, f32 *pos)
{
    Cube **cube_ptr;
    s32 count;
    s32 cell_pos[3];

    count = 0;
    ml_vec3f_to_vec3i(cell_pos, pos);
    cube_ptr = func_800BDD24(cell_pos);
    for (; *cube_ptr; cube_ptr++) {
        count +=
            _gspropmarker_entrypoint_1(*cube_ptr, ids, out + count, max - count);
    }
    return count;
}

int gccubesearch_entrypoint_9(PropId id, Prop **out, s32 max)
{
    s32 ids[2];
    ids[0] = id;
    ids[1] = -1;
    return gccubesearch_entrypoint_7(ids, out, max);
}

// Counts props with this id whose value (word at 0x10, top 11 bits) is below limit.
int gccubesearch_entrypoint_10(PropId id, u32 limit)
{
    int count;
    int matches;
    int i;
    int limit_copy;
    count = gccubesearch_entrypoint_9(id, B_80800EB0_gccubesearch, 0x28);
    limit_copy = limit;
    matches = 0;
    for (i = count - 1; i >= 0; i--) {
        if (B_80800EB0_gccubesearch[i]->unk10_21 < limit_copy) {
            matches++;
        }
    }

    return matches;
}

s32 gccubesearch_entrypoint_11(PropId id, f32 (*out)[3], s32 max)
{
    s32 count = 0;
    Cube *cube;
    Cube *cube_end;

    func_800BE52C(&cube, &cube_end);
    for (; cube < cube_end; cube++) {
        count +=
            _gspropmarker_entrypoint_2(cube, id, out + count, max - count);
    }
    return count;
}

// Finds the prop position with the smallest dist_fn(ref, pos) and stores it in out.
s32 func_80800590_gccubesearch(f32 *out, PropId id, f32 *ref, f32 (*dist_fn)(f32 *, f32 *))
{
    f32 positions[40][3];
    s32 i;
    f32 best_dist;
    f32 dist;
    s32 count;

    ml_vec3f_clear(out);
    best_dist = 3.402823466e+38f;
    count = gccubesearch_entrypoint_11(id, positions, 40);
    if (count == 0) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        dist = dist_fn(ref, positions[i]);

        if (dist < best_dist) {
            best_dist = dist;
            ml_vec3f_copy(out, positions[i]);
        }
    }
    if (best_dist == 3.402823466e+38f) {
        return 0;
    }
    return 1;
}

s32 gccubesearch_entrypoint_12(f32 *out, PropId id, f32 *ref)
{
    return func_80800590_gccubesearch(out, id, ref, ml_vec3f_distance_sq);
}

int gccubesearch_entrypoint_13(f32 *out, PropId id, f32 *ref)
{
    return func_80800590_gccubesearch(out, id, ref, ml_vec3f_horizontal_distance_squared_zero_likely);
}

// Finds the first prop with this id: first in the cubes around pos (if given), then in all cubes.
Prop *gccubesearch_entrypoint_14(PropId id, s32 *pos)
{
    s32 cell[3];
    Prop *prop;
    s32 min[3];
    s32 max[3];
    f32 fpos[3];
    s32 lo[3];
    s32 hi[3];
    s32 i;

    func_800BE554(min, max);
    if (pos) {
        fpos[0] = (f32) pos[0];
        fpos[1] = (f32) pos[1];
        fpos[2] = (f32) pos[2];
        cube_positionToIndices(cell, fpos);
        for (i = 0; i < 3; i++) {
            lo[i] = cell[i] - 1;
            hi[i] = cell[i] + 1;
            if (lo[i] < min[i])
                lo[i] = min[i];
            if (max[i] < hi[i])
                hi[i] = max[i];
        }
        for (cell[0] = lo[0]; cell[0] <= hi[0]; cell[0]++) {
            for (cell[1] = lo[1]; cell[1] <= hi[1]; cell[1]++) {
                for (cell[2] = lo[2]; cell[2] <= hi[2]; cell[2]++) {
                    prop = _gspropmarker_entrypoint_0(cubeList_getCubeAtPosition(cell), id);
                    if (prop)
                        return prop;
                }
            }
        }
    }
    for (cell[1] = min[1]; cell[1] <= max[1]; cell[1]++) {
        if (func_800D2E90(cell[1] - min[1])) {
            for (cell[0] = min[0]; cell[0] <= max[0]; cell[0]++) {
                for (cell[2] = min[2]; cell[2] <= max[2]; cell[2]++) {
                    prop = _gspropmarker_entrypoint_0(cubeList_getCubeAtPosition(cell), id);
                    if (prop)
                        return prop;
                }
            }
        }
    }
    return 0;
}

// Finds a prop with this id in the cubes around pos; unk_0 != 0 also requires it to match the value
// in the top 11 bits of the word at 0x10.
Prop *gccubesearch_entrypoint_15(PropId id, s32 unk_0, f32 *pos)
{
    s32 cell[3];
    s32 i;
    s32 lo[3];
    s32 hi[3];
    s32 min[3];
    s32 max[3];
    Prop *prop;
    func_800BE554(min, max);
    cube_positionToIndices(cell, pos);
    for (i = 0; i < 3; i++) {
        lo[i] = cell[i] - 1;
        hi[i] = cell[i] + 1;
        if (lo[i] < min[i])
            lo[i] = min[i];
        if (max[i] < hi[i])
            hi[i] = max[i];
    }
    for (cell[0] = lo[0]; cell[0] <= hi[0]; cell[0]++)
        for (cell[1] = lo[1]; cell[1] <= hi[1]; cell[1]++)
            for (cell[2] = lo[2]; cell[2] <= hi[2]; cell[2]++) {
                prop = _gspropmarker_entrypoint_0(cubeList_getCubeAtPosition(cell), id);
                if (prop && (!unk_0 || unk_0 == prop->unk10_21))
                    return prop;
            }
    return 0;
}

s32 gccubesearch_entrypoint_16(s32 *param_0, Cube **param_1, Prop **param_2, s32 param_3, s32 param_4)
{
    Cube *cube;
    Cube *cube_end;
    func_800EB880(param_0, param_3, param_4);
    func_800BE52C(&cube, &cube_end);
    while (cube < cube_end) {
        func_800EB8C0(cube);
        cube++;
    }
    return func_800EBB30(param_1, param_2);
}

// Finds the first prop whose value (top 11 bits of the word at 0x10) equals key; the cube
// holding it is returned through out_cube.
Prop *gccubesearch_entrypoint_17(s32 key, Cube **out_cube)
{
    s32 cell[3];
    Prop *prop;
    s32 min[3];
    s32 max[3];
    Prop *prop_end;
    Cube *cube;
    func_800BE554(min, max);
    for (cell[1] = min[1]; cell[1] <= max[1]; cell[1]++) {
        if (func_800D2E90(cell[1] - min[1])) {
            for (cell[0] = min[0]; cell[0] <= max[0]; cell[0]++) {
                for (cell[2] = min[2]; cell[2] <= max[2]; cell[2]++) {
                    cube = cubeList_getCubeAtPosition(cell);

                    if (cube) {
                        prop = func_800E9D68(cube);
                        prop_end = func_800E9D90(cube);
                        for (; prop < prop_end; prop++) {
                            if (key == prop->unk10_21) {
                                if (out_cube)
                                    *out_cube = cube;
                                return prop;
                            }
                        }
                    }
                }
            }
        }
    }
    if (out_cube)
        *out_cube = NULL;
    return NULL;
}

// Iterator over all props in all cubes; next == 0 resets cell/index. Returns the value of the
// prop found, 0 at the start, -1 at the end.
s32 gccubesearch_entrypoint_18(s32 next, s32 *pos, s32 *param_2, s32 *flag, s32 *cell,
                               s32 *index, Prop **prop)
{
    s32 value;
    Cube *cube;
    s32 min[3];
    s32 max[3];

    value = 0;
    func_800BE554(min, max);
    if (!next) {
        cell[0] = min[0];
        cell[1] = min[1];
        cell[2] = min[2];
        *index = 0;
        return 0;
    }
    do {
        if (max[0] < cell[0]) {
            return -1;
        }
        cube = cubeList_getCubeAtPosition(cell);
        if (cube && func_800E9DC4(cube)) {
            *prop = func_800E9BF4(cube, *index);
            value = (*prop)->unk10_21;
            *param_2 = (*prop)->unk10_10;
            *flag = (*prop)->unk6_0;
            pos[0] = (*prop)->position[0];
            pos[1] = (*prop)->position[1];
            pos[2] = (*prop)->position[2];
            (*index)++;
        }
        if (!cube || *index >= func_800E9DC4(cube)) {
            *index = 0;
            cell[2]++;
            if (max[2] < cell[2]) {
                cell[2] = min[2];
                cell[1]++;
                if (max[1] < cell[1]) {
                    cell[1] = min[1];
                    cell[0]++;

                    if (max[0] < cell[0]) {
                        return value ? value : -1;
                    }
                }
            }
        }
    } while (value == 0);
    return value;
}
