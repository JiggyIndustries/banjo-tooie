#include "common.h"
#include "core2/1EB2840.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ED8C80.h"
#include "ml/spline.h"
#include "su/splinet.h"
#include "su/spline.h"

extern void _mlspline_entrypoint_1(f32, s32, f32 *, f32 *);
extern void _mlspline_entrypoint_3(f32, s32, f32 *, f32 *);
extern void _mlspline_entrypoint_9(f32, s32, f32 *, f32 *);

// Sets or clears a bit in the bitset at +0x7E.
void suspline_entrypoint_0(SplineMem *spline, s32 bit, s32 set)
{
    if (set) {
        *(u8 *) ((s32) spline->key_bits + (bit / 8)) |= 1 << (bit & 7);
    } else {
        *(u8 *) ((s32) spline->key_bits + (bit / 8)) &= ~(1 << (bit & 7));
    }
}

// Tests a bit in the bitset at +0x7E.
int func_80800074_suspline(SplineMem *spline, s32 bit)
{
    return (spline->key_bits[bit / 8] & (1 << (bit & 7))) ? 1 : 0;
}

// Tests a bit in the bitset at +0x87 (per-channel angle flag).
int func_808000B4_suspline(SplineMem *spline, s32 bit)
{
    return (spline->angle_bits[bit / 8] & (1 << (bit & 7))) ? 1 : 0;
}

// Progress has reached the end.
s32 suspline_entrypoint_1(spline)
SplineMem *spline;
{
    return spline->progress >= 0.99f;
}

int suspline_entrypoint_2(SplineMem *spline, f32 value)
{
    if (spline->last_progress <= value && value < spline->progress)
        return 1;
    return 0;
}

void suspline_entrypoint_3(SplineMem *spline, s32 idx, f32 *out)
{
    ml_vec3f_copy(out, spline->vecs[idx]);
}

float suspline_entrypoint_4(SplineMem *spline, int idx)
{
    return spline->scalars[idx];
}

s32 suspline_entrypoint_5(SplineMem *spline, f32 *src)
{
    ml_vec3f_copy(spline->position, src);
}

f32 suspline_entrypoint_6(SplineMem *spline)
{
    return spline->progress;
}

suspline_entrypoint_7(SplineMem *spline)
{
    return spline->at_key;
}

s32 suspline_entrypoint_8(SplineMem *this, f32 progress)
{
    this->progress = progress;
}

int suspline_entrypoint_9(SplineMem *spline, f32 value)
{
    f32 tmp; // Matching: extra temporary needed for the match.
    spline->last_progress = (tmp = value);
}

// The points of vec3 channel idx.
f32 (*suspline_entrypoint_10(SplineMem *spline, s32 idx))[3]
{
    return (f32 (*)[3]) ((u8 *) spline + spline->vec_offsets[idx]);
}

// The points of scalar channel idx.
f32 *suspline_entrypoint_11(SplineMem *spline, s32 idx)
{
    return (f32 *) ((u8 *) spline + spline->scalar_offsets[idx]);
}

// Sets the flags byte at +0x8A (1 = paused, 2 = loop).
void suspline_entrypoint_12(SplineMem *spline, s32 flags)
{
    // Matching: the pointer round trip through `flags` is needed for the match.
    s32 flags_value;
    s32 *flags_ptr;
    flags_ptr = &flags;
    spline->flags = (flags_value = *flags_ptr);
}

// Picks the four control point indices around progress (wrapping when looping).
// Returns the segment-local parameter.
f32 func_80800224_suspline(SplineMem *spline, f32 *progress, s16 *keys)
{
    if (spline->count >= 4) {
        if (spline->flags & 2) {
            keys[1] = (f32) spline->count * *progress;
        } else {
            keys[1] = (f32) (spline->count - 1) * *progress;
        }
        keys[0] = keys[1] - 1;
        keys[2] = keys[1] + 1;
        if (keys[2] >= spline->count) {
            if (spline->flags & 2) {
                keys[2] -= spline->count;
            } else {
                keys[2] = spline->count - 1;
            }
        }
        keys[3] = keys[2] + 1;
        if (keys[3] >= spline->count) {
            if (spline->flags & 2) {
                keys[3] -= spline->count;
            } else {
                keys[3] = spline->count - 1;
            }
        }
        if (keys[0] < 0) {
            if (spline->flags & 2) {
                keys[0] += spline->count;
            } else {
                keys[0] = 0;
            }
        }
        if (func_80800074_suspline(spline, keys[1])) {
            if (spline->flags & 2) {
                *progress = (keys[1] + 1) / (f32) spline->count;
            } else {
                *progress = (keys[1] + 1) / (f32) (spline->count - 1);
            }
            spline->at_key = 1;
        } else {
            spline->at_key = 0;
        }
        if (func_80800074_suspline(spline, keys[2])) {
            keys[3] = keys[2];
        }
        if (func_80800074_suspline(spline, keys[0])) {
            keys[0] = keys[1];
        }
        if (spline->flags & 2) {
            return ml_map_f(*progress, keys[1] / (f32) spline->count,
                                 (keys[1] + 1) / (f32) spline->count, 0.333f,
                                 0.666f);
        }
        return ml_map_f(*progress, keys[1] / (f32) (spline->count - 1),
                             keys[2] / (f32) (spline->count - 1), 0.333f, 0.666f);
    }
    return 0.0f;
}

// Samples the current scalar channel into +0x60 and scales it by the time step into +0x64.
void suspline_entrypoint_13(SplineMem *spline)
{
    f32 t;
    s16 keys[4];
    f32 samples[4];
    f32 *points;

    if (!(spline->flags & 1)) {
        points = (f32 *) ((u8 *) spline + spline->scalar_offsets[spline->current]);
        if (spline->count >= 4) {
            t = func_80800224_suspline(spline, &spline->progress, keys);
            samples[0] = points[keys[0]];
            samples[1] = points[keys[1]];
            samples[2] = points[keys[2]];
            samples[3] = points[keys[3]];
            _mlspline_entrypoint_9(t, 4, samples, &spline->speed);
        } else if (spline->count == 3) {
            _mlspline_entrypoint_3(spline->progress, spline->count, points,
                                   &spline->speed);
        } else {
            _mlspline_entrypoint_1(spline->progress, spline->count, points,
                                   &spline->speed);
        }
        if (spline->speed_scale < 0.05f) {
            spline->speed_scale = 0.05f;
        }
        spline->step = spline->speed * time_getDelta();
    }
}

// Advances progress along the spline at speed * step (+0x54, +0x64).
void suspline_entrypoint_14(SplineMem *spline)
{
    f32 progress;
    s32 count;
    f32 (*points)[3];

    if ((progress = spline->progress) < 0.9999f && !(spline->flags & 1)) {
        points = (f32 (*)[3]) ((u8 *) spline + spline->vec_offsets[spline->index]);
        count = spline->count;
        if (count >= 4) {
            spline->progress = _mlspline_entrypoint_13(count, points, progress,
                                                        spline->step *
                                                            spline->speed_scale,
                                                        1.0f, _mlspline_entrypoint_8);
        } else if (count >= 3) {
            spline->progress = _mlspline_entrypoint_13(count, points, progress,
                                                        spline->step *
                                                            spline->speed_scale,
                                                        1.0f, _mlspline_entrypoint_7);
        } else {
            spline->progress = _mlspline_entrypoint_13(count, points, progress,
                                                        spline->step *
                                                            spline->speed_scale,
                                                        1.0f, _mlspline_entrypoint_6);
        }
    }
}

// Same as entrypoint_14 with the step passed in.
void suspline_entrypoint_15(SplineMem *spline, f32 step)
{
    s32 num_points;
    f32 (*points)[3];

    if (spline->progress < 0.9999f && !(spline->flags & 1)) {
        points = (f32 (*)[3]) ((u8 *) spline + spline->vec_offsets[spline->index]);
        num_points = spline->count;
        if (num_points >= 4) {
            spline->progress = _mlspline_entrypoint_13(num_points, points, spline->progress, step,
                                                       1.0f, _mlspline_entrypoint_8);
        } else if (num_points >= 3) {
            spline->progress = _mlspline_entrypoint_13(num_points, points, spline->progress, step,
                                                       1.0f, _mlspline_entrypoint_7);
        } else {
            spline->progress = _mlspline_entrypoint_13(num_points, points, spline->progress, step,
                                                       1.0f, _mlspline_entrypoint_6);
        }
    }
}

// Constant-speed correction of the speed scale.
void suspline_entrypoint_16(SplineMem *spline)
{
    if (!suspline_entrypoint_1(spline) && 0.0f != spline->step &&
        !ml_vec3f_is_equal(spline->last_position, spline->position)) {
        spline->speed_scale *=
            spline->step /
            ml_vec3f_distance(spline->last_position, spline->position);
    }
}

// Samples all vec3 and scalar channels at the current progress.
void suspline_entrypoint_17(SplineMem *spline)
{
    f32 progress;
    f32 (*vec_channels[4])[3];
    f32 *scalar_channels[4];
    s32 i;
    f32 t;
    s16 keys[4];
    f32 scalar_pts[4];
    f32 pts[4][3];
    progress = spline->progress;
    ml_vec3f_copy(spline->last_position, spline->position);
    for (i = 0; i < spline->vec_count; i++) {
        vec_channels[i] = (f32 (*)[3]) ((u8 *) spline + spline->vec_offsets[i]);
    }
    for (i = 0; i < spline->scalar_count; i++) {
        scalar_channels[i] = (f32 *) ((u8 *) spline + spline->scalar_offsets[i]);
    }
    if (spline->count >= 4) {
        t = func_80800224_suspline(spline, &progress, keys);
        for (i = 0; i < spline->vec_count; i++) {
            ml_vec3f_copy(pts[0], vec_channels[i][0] + 3 * keys[0]);
            ml_vec3f_copy(pts[1], vec_channels[i][0] + 3 * keys[1]);
            ml_vec3f_copy(pts[2], vec_channels[i][0] + 3 * keys[2]);
            ml_vec3f_copy(pts[3], vec_channels[i][0] + 3 * keys[3]);
            if (func_808000B4_suspline(spline, i)) {
                func_800F0EF0(4, pts[0]);
            }
            _mlspline_entrypoint_4(t, 4, pts, spline->vecs[i]);
        }
        for (i = 0; i < spline->scalar_count; i++) {
            scalar_pts[0] = scalar_channels[i][keys[0]];
            scalar_pts[1] = scalar_channels[i][keys[1]];
            scalar_pts[2] = scalar_channels[i][keys[2]];
            scalar_pts[3] = scalar_channels[i][keys[3]];
            _mlspline_entrypoint_9(t, 4, scalar_pts, &spline->scalars[i]);
        }
    } else {
        if (spline->count == 3) {
            for (i = 0; i < spline->vec_count; i++) {
                _mlspline_entrypoint_2(progress, spline->count, vec_channels[i],
                                       spline->vecs[i]);
            }
            for (i = 0; i < spline->scalar_count; i++) {
                _mlspline_entrypoint_3(progress, spline->count, scalar_channels[i],
                                       &spline->scalars[i]);
            }
        } else {
            for (i = 0; i < spline->vec_count; i++) {
                _mlspline_entrypoint_0(progress, spline->count, vec_channels[i],
                                       spline->vecs[i]);
            }
            for (i = 0; i < spline->scalar_count; i++) {
                _mlspline_entrypoint_1(progress, spline->count, scalar_channels[i],
                                       &spline->scalars[i]);
            }
        }
    }
    if (progress > 0.9998999834f) {
        progress = 0.9998999834f;
    }
    spline->progress = progress;
}

// Fills the channel offset tables: vec3 channels first, then scalar channels.
void func_80800C8C_suspline(SplineMem *spline)
{
    s32 offset;
    s32 i;
    offset = 0x8C;
    for (i = 0; i < spline->vec_count; i++) {
        spline->vec_offsets[i] = offset;
        offset += spline->count * 0xC;
    }
    for (i = 0; i < spline->scalar_count; i++) {
        spline->scalar_offsets[i] = offset;
        offset += spline->count * 4;
    }
}

// Total byte size for count points (0x8C header + channel data).
s32 suspline_entrypoint_18(unsigned int count, s32 vec_channels, s32 scalar_channels)
{
    return (count * ((vec_channels * 0xC) + (scalar_channels * 4))) + 0x8C;
}

// Initializes a spline block.
void suspline_entrypoint_19(SplineMem *spline, void *count, s32 vec_channels, s32 scalar_channels, s32 unk_4, s32 current)
{
    s32 i;

    ml_vec3f_clear(spline->position);
    ml_vec3f_clear(spline->last_position);
    spline->key_bits[0] = 0;
    spline->speed = 0.0f;
    spline->step = 0.0f;
    for (i = 1; i < 9; i++) {
        spline->key_bits[i] = 0;
    }
    spline->index = unk_4;
    spline->current = current;
    spline->count = count;
    spline->vec_count = vec_channels;
    spline->scalar_count = scalar_channels;
    spline->angle_bits[0] = 0;
    spline->speed_scale = 1.0f;
    ml_vec3f_clear(spline->last_position);
    spline->progress = 0.0f;
    spline->last_progress = -0.01f;
    spline->at_key = 0;
    spline->flags = 0;
    func_80800C8C_suspline(spline);
}

int suspline_entrypoint_20(Actor *block, s32 count, s32 vec_channels, s32 scalar_channels, s32 unk_4,
                           s32 current)
{
    s32 size;
    s32 scalar_count; // Matching: extra copy needed for the match.
    scalar_count = scalar_channels;
    size = suspline_entrypoint_18(count, vec_channels, scalar_count);
    func_80100074(block, 1, size);
    suspline_entrypoint_19(actor_getAdditionalMem(block, 1), count, vec_channels, scalar_channels, unk_4, current);
}
