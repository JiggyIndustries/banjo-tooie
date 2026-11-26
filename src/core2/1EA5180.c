// Probably the map zone-volume system: point-in-zone queries over groups of cylinder volumes with a
// cache, per-group accessors, enable table and defrag; load/free/update go through gc/boundDll.
#include "core2/1EA5180.h"
#include "memory.h"
#include "core2/1E8D2C0.h"
#include "core2/1EC8070.h"
#include "core2/rand.h"
#include "gc/boundDll.h"

typedef struct {
    f32 pos[3];
    s16 unk_C, half_height;
    f32 radius;
    union {
        struct {
            u32 pad_14 : 12;
            u32 type_bits : 3;
            u32 pad_14b : 17;
        };
        u16 unk_14;
    };
} VolumeCB;
typedef struct {
    s32 group_count_0;
    BoundGroup *groups_0;
    s32 group_count_1;
    BoundGroup *groups_1;
    s32 group_count_2;
    BoundGroup *groups_2;
    u8 set_enabled[200];
    Unk800B42FC *pool;
} StateCB;

StateCB D_8012AE80;

VolumeCB *func_800CB910(BoundGroup *group);
s32 func_800CC4D4(f32 *pos, s32 group_idx);

VolumeCB *func_800CB890(BoundGroup *group)
{
    return func_800B42A0(D_8012AE80.pool, &group->run);
}

VolumeCB *func_800CB8BC(BoundGroup *group)
{
    return func_800CB890(group) + group->run.unk2;
}

VolumeCB *func_800CB8F0(BoundGroup *group)
{
    return func_800CB890(group);
}

VolumeCB *func_800CB910(BoundGroup *group)
{
    return func_800CB8F0(group) + group->unflagged_count;
}

VolumeCB *func_800CB948(BoundGroup *group)
{
    return func_800CB910(group);
}

VolumeCB *func_800CB968(BoundGroup *group)
{
    return func_800CB8BC(group);
}

void func_800CB988(void)
{
    _gcboundDll_entrypoint_0((Bound *) &D_8012AE80);
}

void func_800CB9AC(void)
{
}

void func_800CB9B4(void)
{
    _gcboundDll_entrypoint_1((Bound *) &D_8012AE80);
}

void func_800CB9D8(void)
{
    _gcboundDll_entrypoint_2((Bound *) &D_8012AE80);
}

void func_800CB9FC(void)
{
    _gcboundDll_entrypoint_6((Bound *) &D_8012AE80);
}

void func_800CBA20(void)
{
    _gcboundDll_entrypoint_7((Bound *) &D_8012AE80);
}

void func_800CBA44(void)
{
    _gcboundDll_entrypoint_8((Bound *) &D_8012AE80);
}

void func_800CBA68(s32 param_0, Prop *param_1, s32 param_2, s32 param_3, s32 param_4, s32 param_5,
                   s32 param_6)
{
    _gcboundDll_entrypoint_3((Bound *) &D_8012AE80, param_0, param_1, param_2, param_3, param_4,
                             param_5, param_6);
}

void func_800CBAC8(s32 param_0, Prop *param_1, s32 param_2, s32 param_3, s32 param_4)
{
    _gcboundDll_entrypoint_4((Bound *) &D_8012AE80, param_0, param_1, param_2, param_3, param_4);
}

void func_800CBB18(s32 param_0, Prop *param_1, s32 param_2, s32 param_3, s32 param_4, s32 param_5)
{
    _gcboundDll_entrypoint_5((Bound *) &D_8012AE80, param_0, param_1, param_2, param_3, param_4,
                             param_5);
}

void func_800CBB70(s32 set_idx, s32 enabled)
{
    D_8012AE80.set_enabled[set_idx] = enabled;
}

void func_800CBB80(s32 group_idx, s32 enable)
{
    BoundGroup *group;
    group = &D_8012AE80.groups_1[group_idx];
    if (enable != 0) {
        group->unk2_0 = TRUE;
        return;
    }
    group->unk2_0 = FALSE;
}

s32 func_800CBBC0(s32 group_idx)
{
    BoundGroup *group;
    group = &D_8012AE80.groups_1[group_idx];
    return group->key;
}

s32 func_800CBBE0(s32 group_idx)
{
    BoundGroup *group;
    group = &D_8012AE80.groups_2[group_idx];
    return group->key;
}

s32 func_800CBC00(s32 group_idx)
{
    return func_800CB8F0(&D_8012AE80.groups_2[group_idx])->unk_14 & 1;
}

// Returns the index of the first list 0 group with a volume containing pos, or -1.
s32 func_800CBC3C(f32 *pos)
{
    BoundGroup *group;
    VolumeCB *volume, *volume_end;
    for (group = D_8012AE80.groups_0; group < D_8012AE80.group_count_0 + D_8012AE80.groups_0; group++) {
        volume_end = func_800CB910(group);
        for (volume = func_800CB8F0(group); volume < volume_end; volume++) {
            if (volume->pos[1] - volume->half_height < pos[1] &&
                pos[1] < volume->pos[1] + volume->half_height &&
                ml_vec3f_horizontal_distance_squared_zero_likely(volume->pos, pos) < volume->radius)
                return group - D_8012AE80.groups_0;
        }
    }
    return -1;
}

s32 func_800CBD84(f32 *pos)
{
    s32 group_idx;
    s32 volume_idx;
    group_idx = func_800CBC3C(pos);
    if (group_idx != -1) {
        volume_idx = func_800CC4D4(pos, group_idx);
        if (volume_idx != -1) {
            return -1;
        }
    }
    return group_idx;
}

// List 1: index of the group with a volume matching type_mask that contains pos, or -1.
s32 func_800CBDD4(f32 *pos, s32 height, s32 type_mask)
{
    BoundGroup *group;
    VolumeCB *volume;
    VolumeCB *volume_end;
    f32 top;
    f32 bottom;
    BoundGroup *group_end;
    top = pos[1] + height * 0.5f;
    bottom = pos[1] - height * 0.5f;
    for (group = D_8012AE80.groups_1;
         group < (group_end = D_8012AE80.groups_1 + D_8012AE80.group_count_1); group++) {
        if (!group->unk2_0)
            continue;
        if (ml_vec3f_horizontal_distance_squared_zero_likely(&group->cx, pos) < group->radius_sq) {
            volume_end = func_800CB910(group);
            if (!D_8012AE80.set_enabled[group->key])
                continue;
            if (type_mask & 1) {
                for (volume = func_800CB8F0(group); volume < volume_end; volume++) {
                    if ((volume->type_bits & type_mask) && volume->pos[1] <= top &&
                        bottom < volume->pos[1] &&
                        ml_vec3f_horizontal_distance_squared_zero_likely(volume->pos, pos) < volume->radius) {
                        return group - D_8012AE80.groups_1;
                    }
                }
            } else {
                for (volume = func_800CB8F0(group); volume < volume_end; volume++) {
                    if ((volume->type_bits & type_mask) &&
                        ((volume->type_bits & 2) ||
                         (volume->pos[1] - volume->half_height <= pos[1] &&
                          pos[1] < volume->pos[1] + volume->half_height)) &&
                        ml_vec3f_horizontal_distance_squared_zero_likely(volume->pos, pos) < volume->radius) {
                        return group - D_8012AE80.groups_1;
                    }
                }
            }
        }
    }
    return -1;
}

// List 2: index of the group with a volume containing pos, or -1. The volume type selects the height bounds.
s32 func_800CC078(f32 *pos)
{
    BoundGroup *group;
    VolumeCB *volume;
    VolumeCB *volume_end;
    for (group = D_8012AE80.groups_2; group < D_8012AE80.groups_2 + D_8012AE80.group_count_2;
         group++) {
        if (ml_vec3f_horizontal_distance_squared_zero_likely(&group->cx, pos) < group->radius_sq) {
            volume_end = func_800CB910(group);
            for (volume = func_800CB8F0(group); volume < volume_end; volume++) {
                switch (volume->type_bits) {
                    case 0:
                        if (ml_vec3f_horizontal_distance_squared_zero_likely(volume->pos, pos) < volume->radius)
                            return group - D_8012AE80.groups_2;
                        break;
                    case 1:
                        if (volume->pos[1] - volume->half_height < pos[1] &&
                            pos[1] < volume->pos[1] + volume->half_height &&
                            ml_vec3f_horizontal_distance_squared_zero_likely(volume->pos, pos) < volume->radius)
                            return group - D_8012AE80.groups_2;
                        break;
                    case 2:
                        if (volume->pos[1] - volume->half_height < pos[1] &&
                            ml_vec3f_horizontal_distance_squared_zero_likely(volume->pos, pos) < volume->radius)
                            return group - D_8012AE80.groups_2;
                        break;
                    case 3:
                        if (pos[1] < volume->pos[1] + volume->half_height &&
                            ml_vec3f_horizontal_distance_squared_zero_likely(volume->pos, pos) < volume->radius)
                            return group - D_8012AE80.groups_2;
                }
            }
        }
    }
    return -1;
}

// List 0: volume index in the group containing pos, trying volume_idx first; -1 if none.
s32 func_800CC338(f32 *pos, s32 group_idx, s32 volume_idx)
{
    // Matching: unused local, needed for the match.
    s32 unk_0[1];
    BoundGroup *group;
    VolumeCB *volumes, *volume, *volume_end;
    group = &D_8012AE80.groups_0[group_idx];
    if (func_800CC4D4(pos, group_idx) != -1)
        return -1;
    volumes = func_800CB8F0(group);
    volume = &volumes[volume_idx];
    if (volume->pos[1] - volume->half_height < pos[1] &&
        pos[1] < volume->pos[1] + volume->half_height &&
        ml_vec3f_horizontal_distance_squared_zero_likely(volume->pos, pos) < volume->radius)
        return volume_idx;
    volume_end = func_800CB910(group);
    for (volume = volumes; volume < volume_end; volume++) {
        if (volume->pos[1] - volume->half_height < pos[1] &&
            pos[1] < volume->pos[1] + volume->half_height &&
            ml_vec3f_horizontal_distance_squared_zero_likely(volume->pos, pos) < volume->radius)
            return volume - volumes;
    }
    return -1;
}

// Returns the index of the group volume containing pos, or -1.
s32 func_800CC4D4(f32 *pos, s32 group_idx)
{
    f32 centre_y;
    f32 pos_y;
    // Matching: the -1 result lives in a temporary.
    int not_found;
    VolumeCB *range_start;
    f32 half_height;
    VolumeCB *range_end;
    VolumeCB *volume;
    BoundGroup *group;
    group = &D_8012AE80.groups_0[group_idx];
    not_found = -1;
    if (group->flagged_count == 0) {
        return not_found;
    }
    range_start = func_800CB948(group);
    range_end = func_800CB968(group);
    volume = range_start;
    while (volume < range_end) {
        centre_y = volume->pos[1];
        half_height = volume->half_height;
        pos_y = pos[1];
        if ((((centre_y - half_height) < pos_y) && (pos_y < (centre_y + half_height))) &&
            (ml_vec3f_horizontal_distance_squared_zero_likely(volume->pos, pos) < volume->radius)) {
            return volume - range_start;
        }
        volume++;
    }

    return not_found;
}

s32 func_800CC5E8(void)
{
    return D_8012AE80.group_count_0;
}

s32 func_800CC5F4(s32 group_idx)
{
    return (group_idx + D_8012AE80.groups_0)->unflagged_count;
}

u8 func_800CC61C(s32 group_idx)
{
    return (group_idx + D_8012AE80.groups_0)->flagged_count;
}

void *func_800CC63C(s32 group_idx, s32 volume_idx)
{
    return func_800CB8F0(&D_8012AE80.groups_0[group_idx])[volume_idx].pos;
}

void *func_800CC684(s32 group_idx, s32 volume_idx)
{
    return func_800CB948(&D_8012AE80.groups_0[group_idx])[volume_idx].pos;
}

s32 func_800CC6CC(s32 group_idx, s32 volume_idx)
{
    VolumeCB *volume;
    volume = func_800CC63C(group_idx, volume_idx);
    return volume->unk_14 & 1;
}

// List 2: volume index in the group containing pos, trying volume_idx first; -1 if none.
s32 func_800CC6F4(f32 *pos, s32 group_idx, s32 volume_idx)
{
    BoundGroup *group;
    // Matching: unused local, needed for the match.
    s32 unk_0;
    VolumeCB *volumes;
    VolumeCB *volume_end;
    VolumeCB *volume;
    group = &D_8012AE80.groups_2[group_idx];
    volumes = func_800CB8F0(group);
    volume = &volumes[volume_idx];
    switch (volume->type_bits) {
        case 0:
            if (ml_vec3f_horizontal_distance_squared_zero_likely(volume->pos, pos) < volume->radius)
                return volume_idx;
            break;
        case 1:
            if (volume->pos[1] - volume->half_height < pos[1] &&
                pos[1] < volume->pos[1] + volume->half_height &&
                ml_vec3f_horizontal_distance_squared_zero_likely(volume->pos, pos) < volume->radius)
                return volume_idx;
            break;
        case 2:
            if (volume->pos[1] - volume->half_height < pos[1] &&
                ml_vec3f_horizontal_distance_squared_zero_likely(volume->pos, pos) < volume->radius)
                return volume_idx;
            break;
        case 3:
            if (pos[1] < volume->pos[1] + volume->half_height &&
                ml_vec3f_horizontal_distance_squared_zero_likely(volume->pos, pos) < volume->radius)
                return volume_idx;
    }
    volume_end = func_800CB910(group);
    for (volume = volumes; volume < volume_end; volume++) {
        switch (volume->type_bits) {
            case 0:
                if (ml_vec3f_horizontal_distance_squared_zero_likely(volume->pos, pos) < volume->radius)
                    return volume - volumes;
                break;
            case 1:
                if (volume->pos[1] - volume->half_height < pos[1] &&
                    pos[1] < volume->pos[1] + volume->half_height &&
                    ml_vec3f_horizontal_distance_squared_zero_likely(volume->pos, pos) < volume->radius)
                    return volume - volumes;
                break;
            case 2:
                if (volume->pos[1] - volume->half_height < pos[1] &&
                    ml_vec3f_horizontal_distance_squared_zero_likely(volume->pos, pos) < volume->radius)
                    return volume - volumes;
                break;
            case 3:
                if (pos[1] < volume->pos[1] + volume->half_height &&
                    ml_vec3f_horizontal_distance_squared_zero_likely(volume->pos, pos) < volume->radius)
                    return volume - volumes;
        }
    }
    return -1;
}

// List 1: volume index in the group matching type_mask that contains pos, trying volume_idx first; -1 if none.
s32 func_800CCAB0(f32 *pos, s32 group_idx, s32 volume_idx, s32 height, s32 type_mask)
{
    BoundGroup *group;
    VolumeCB *volume;
    VolumeCB *volumes;
    VolumeCB *volume_end;
    f32 top;
    f32 bottom;
    group = &D_8012AE80.groups_1[group_idx];
    if (!group->unk2_0)
        return -1;
    if (!D_8012AE80.set_enabled[group->key])
        return -1;
    volumes = func_800CB8F0(group);
    volume = &volumes[volume_idx];
    top = pos[1] + height * 0.5f;
    bottom = pos[1] - height * 0.5f;
    if (type_mask & 1) {
        if ((volume->type_bits & type_mask) && volume->pos[1] <= top &&
            bottom < volume->pos[1] &&
            ml_vec3f_horizontal_distance_squared_zero_likely(volume->pos, pos) < volume->radius)
            return volume_idx;
    } else {
        if ((volume->type_bits & type_mask) &&
            ((volume->type_bits & 2) || (volume->pos[1] - volume->half_height <= pos[1] &&
                                        pos[1] < volume->pos[1] + volume->half_height)) &&
            ml_vec3f_horizontal_distance_squared_zero_likely(volume->pos, pos) < volume->radius)
            return volume_idx;
    }
    volume_end = func_800CB910(group);
    if (type_mask & 1) {
        for (volume = volumes; volume < volume_end; volume++) {
            if ((volume->type_bits & type_mask) && volume->pos[1] <= top &&
                bottom < volume->pos[1] &&
                ml_vec3f_horizontal_distance_squared_zero_likely(volume->pos, pos) < volume->radius)
                return volume - volumes;
        }
    } else {
        for (volume = volumes; volume < volume_end; volume++) {
            if ((volume->type_bits & type_mask) &&
                ((volume->type_bits & 2) || (volume->pos[1] - volume->half_height <= pos[1] &&
                                            pos[1] < volume->pos[1] + volume->half_height)) &&
                ml_vec3f_horizontal_distance_squared_zero_likely(volume->pos, pos) < volume->radius)
                return volume - volumes;
        }
    }
    return -1;
}

// List 1 point query using a cached group/volume pair, refreshed on a miss. Returns 1 if pos is inside.
s32 func_800CCDF4(f32 *pos, s32 *cached_group, s32 *cached_volume, s32 height, s32 type_mask)
{
    s32 group;
    s32 volume;
    s32 group_retry;
    s32 volume_retry;
    s32 start_volume;

    if (-1 == *cached_group) {
        group = func_800CBDD4(pos, height, type_mask);
        *cached_group = group;
        if (group == -1) {
            *cached_volume = -1;
            return 0;
        }
    }
    if (-1 == *cached_volume) {
        start_volume = 0;
    } else {
        start_volume = *cached_volume;
    }
    volume = func_800CCAB0(pos, *cached_group, start_volume, height, type_mask);
    *cached_volume = volume;
    if (volume >= 0) {
        return 1;
    }
    group_retry = func_800CBDD4(pos, height, type_mask);
    *cached_group = group_retry;
    if (group_retry == -1) {
        *cached_volume = -1;
        return 0;
    }
    volume_retry = func_800CCAB0(pos, *cached_group, 0, height, type_mask);
    *cached_volume = volume_retry;
    if (volume_retry >= 0) {
        return 1;
    }
    *cached_group = -1;
    return 0;
}

// List 2 point query using a cached group/volume pair, refreshed on a miss. Returns 1 if pos is inside.
s32 func_800CCEF4(f32 *pos, s32 *cached_group, s32 *cached_volume, s32 param_3, s32 param_4)
{
    if (*cached_group == -1) {
        *cached_group = func_800CC078(pos);
        if (*cached_group == -1) {
            *cached_volume = -1;
            return 0;
        }
    }
    *cached_volume = func_800CC6F4(pos, *cached_group, *cached_volume == -1 ? 0 : *cached_volume);
    if (*cached_volume >= 0)
        return 1;
    *cached_group = func_800CC078(pos);
    if (*cached_group == -1) {
        *cached_volume = -1;
        return 0;
    }
    *cached_volume = func_800CC6F4(pos, *cached_group, 0);
    if (*cached_volume >= 0)
        return 1;
    *cached_group = -1;
    return 0;
}

// Defrags the zone arrays.
void func_800CCFEC(void)
{
    if (D_8012AE80.groups_0) {
        D_8012AE80.groups_0 = defrag(D_8012AE80.groups_0);
    }
    if (D_8012AE80.groups_1) {
        D_8012AE80.groups_1 = defrag(D_8012AE80.groups_1);
    }
    if (D_8012AE80.groups_2) {
        D_8012AE80.groups_2 = defrag(D_8012AE80.groups_2);
    }
    if (D_8012AE80.pool) {
        D_8012AE80.pool = defrag(D_8012AE80.pool);
    }
}

// Picks a random point inside a random volume of the group and writes it to out_pos.
void func_800CD08C(s32 group_idx, f32 *out_pos)
{
    f32 angle;
    f32 max_angle;
    s16 half_height;
    VolumeCB *volumes;
    BoundGroup *group;
    u32 volume_count;
    VolumeCB *volume;

    group = &D_8012AE80.groups_0[group_idx];
    volume_count = group->unflagged_count;
    volumes = func_800CB8F0(group);
    max_angle = 359.0f;
    do {
        volume = volumes + rand_iBounded(0, volume_count);
        ml_vec3f_copy(out_pos, volume->pos);
        angle = rand_fBounded(0.0f, max_angle);
        ml_translateAngleDist(out_pos, angle,
                      rand_fBounded(0.0f, (f32) (volume->unk_C - 5)));
        half_height = volume->half_height;
        out_pos[1] = rand_fBounded((f32) (5 - half_height), (f32) (half_height - 5)) + out_pos[1];
    } while (func_800CC4D4(out_pos, group_idx) != -1);
}

void func_800CD1E0(s32 group_idx, f32 *pos, f32 min_y)
{
    func_800CD08C(group_idx, pos);
    if (pos[1] < min_y) {
        pos[1] = min_y;
    }
}
