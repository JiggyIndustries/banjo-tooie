#include "common.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "ml/spline.h"
#include "su/splinet.h"

// What SplineMemory really is; the tables the offsets lead to follow it.
typedef struct {
    /* 0x00 */ f32 vecs[2][3];
    /* 0x18 */ f32 tangents[1][3];
    /* 0x24 */ f32 scalars[3];
    /* 0x30 */ s16 times_offset;
    /* 0x32 */ s16 flags_offset;
    /* 0x34 */ s16 speeds_offset;
    /* 0x36 */ s16 vec_offsets[4];
    /* 0x3E */ s16 scalar_offsets[3];
    /* 0x44 */ f32 cur_time;
    /* 0x48 */ f32 prev_time;
    /* 0x4C */ s16 index;
    /* 0x4E */ s16 count;
    /* 0x50 */ u8 bits[1];
    /* 0x51 */ u8 vec_count;
    /* 0x52 */ u8 scalar_count;
    /* 0x53 */ u8 at_key;
    /* 0x54 */ u32 flags;
    /* 0x58 */ u8 unk58;
    /* 0x59 */ u8 pad59[0x3];
} SplinetMem;

extern void _mlspline_entrypoint_9(f32, s32, f32 *, f32 *);
// Sets or clears flag bits of a key.
void susplinet_entrypoint_0(SplinetMem *track, s32 key, s32 mask, s32 set)
{
    s16 *flags = (s16 *) ((u8 *) track + track->flags_offset);
    if (set) {
        flags[key] |= mask;
    } else if (flags[key] & mask) {
        flags[key] -= mask;
    }
}

// Key flag 4.
s32 func_80800048_susplinet(SplinetMem *track, s32 key)
{
    s16 *flags = (s16 *) ((u8 *) track + track->flags_offset);
    return flags[key] & 4;
}

// Key flag 2.
s32 func_80800068_susplinet(SplinetMem *track, s32 key)
{
    s16 *flags = (s16 *) ((u8 *) track + track->flags_offset);
    return flags[key] & 2;
}

// Sets or clears a bit in the bitset at +0x50.
void susplinet_entrypoint_1(SplinetMem *track, s32 bit, s32 set)
{
    if (set) {
        *(u8 *) ((s32) track->bits + (bit / 8)) |= 1 << (bit & 7);
    } else {
        *(u8 *) ((s32) track->bits + (bit / 8)) &= ~(1 << (bit & 7));
    }
}

// Tests a bit in the bitset at +0x50.
s32 func_808000FC_susplinet(SplinetMem *track, s32 bit)
{
    return (track->bits[(bit / 8)] & (1 << (bit & 7))) ? 1 : 0;
}

// The current time has reached the last key.
s32 susplinet_entrypoint_2(SplinetMem *track)
{
    s16 *times = (s16 *) ((u8 *) track + track->times_offset);
    return times[track->count - 1] <= track->cur_time;
}

// Time of the last key.
s32 susplinet_entrypoint_3(SplinetMem *track)
{
    s16 *times = (s16 *) ((u8 *) track + track->times_offset);
    return times[track->count - 1];
}

s32 susplinet_entrypoint_4(SplinetMem *track, f32 frame)
{
    if (track->prev_time <= frame && frame < time_getDelta() * 100.0f + track->cur_time) {
        return 1;
    }
    return 0;
}

int susplinet_entrypoint_5(SplinetMem *track, f32 frame)
{
    if (track->prev_time <= frame && frame < track->cur_time)
        return 1;
    return 0;
}

susplinet_entrypoint_6(SplinetMem *track)
{
    return track->at_key;
}

void susplinet_entrypoint_7(SplinetMem *track, s32 idx, f32 *out)
{
    ml_vec3f_copy(out, track->vecs[idx]);
}

float susplinet_entrypoint_8(SplinetMem *track, int idx)
{
    return track->scalars[idx];
}

f32 susplinet_entrypoint_9(SplinetMem *track)
{
    return track->cur_time;
}

// Sets the current time, clamped at 0 and wrapped by the last key time when looping.
void susplinet_entrypoint_10(SplinetMem *track, f32 frame)
{
    s32 length;
    length = susplinet_entrypoint_3(track);
    if (frame < 0.0f)
        frame = 0.0f;
    if (track->flags & 2) {
        while ((f32) length < frame)
            frame -= (f32) length;
    }
    track->cur_time = frame;
}

void susplinet_entrypoint_11(SplinetMem *track, f32 frame)
{
    track->prev_time = frame;
}

// Offset of the key time table (+0x30).
int susplinet_entrypoint_12(SplinetMem *track)
{
    // Matching: the temporary pointer and `(0, track)` are needed for the match.
    s16 *field;
    field = &track->times_offset;
    return *field + (0, ((s32) track));
}

// Offset of the speed table (+0x34).
int susplinet_entrypoint_13(SplinetMem *track)
{
    // Matching: the temporary pointer and `(0, track)` are needed for the match.
    s16 *field;
    field = &track->speeds_offset;
    return *field + (0, ((s32) track));
}

// Offset of vec3 channel idx.
s32 susplinet_entrypoint_14(SplinetMem *track, s32 idx)
{
    return track->vec_offsets[idx] + (s32) track;
}

// Offset of scalar channel idx.
s32 susplinet_entrypoint_15(SplinetMem *track, s32 idx)
{
    return track->scalar_offsets[idx] + (s32) track;
}

// Finds the segment containing frame, searching from the cached index.
s16 func_80800384_susplinet(SplinetMem *track, s16 frame)
{
    s16 *times;
    s16 *seg;
    s16 idx;
    s32 last;

    times = (s16 *) ((s32) track + track->times_offset);
    idx = track->index;
    seg = (s16 *) ((u32) times + idx * sizeof(s16));
    if (frame < *seg && idx > 0) {
        do {
            idx--;
            seg = (s16 *) ((u32) times + idx * sizeof(s16));
        } while (frame < *seg && idx > 0);
    }
    if (seg[1] < frame) {
        last = track->count - 1;
        if (idx < last) {
            do {
                idx++;
            } while (times[idx + 1] < frame && idx < last);
        }
    }
    track->index = idx;
    return idx;
}

// Sets the time; at a branch key (flag 1) jumps depending on game flag 0x644.
void susplinet_entrypoint_16(SplinetMem *this, f32 frame, f32 new_frame)
{
    s16 *times;
    s16 *key_flags;
    s16 k;
    s16 i;
    s16 j;

    times = (s16 *) ((s32) this + this->times_offset);
    key_flags = (s16 *) ((s32) this + this->flags_offset);
    k = func_80800384_susplinet(this, frame);
    i = k + 1;
    j = i + 1;
    if (j >= this->count) {
        susplinet_entrypoint_10(this, new_frame);
        return;
    }
    if (times[i] != times[j]) {
        susplinet_entrypoint_10(this, new_frame);
        return;
    }
    if (new_frame < times[i]) {
        susplinet_entrypoint_10(this, new_frame);
        return;
    }
    if (key_flags[i] & 1) {
        if (func_800DA9E4(0x644, 0) == 0) {
            susplinet_entrypoint_10(this, times[i]);
        } else {
            susplinet_entrypoint_10(this, times[j] + 1);
        }
        return;
    }
    susplinet_entrypoint_10(this, new_frame);
}

// Picks the four key indices around frame (wrapping when looping).
// Returns the segment-local parameter.
f32 func_80800620_susplinet(SplinetMem *track, s16 *keys, f32 frame)
{
    f32 frame_copy; // Matching: extra copy needed for the match.
    s16 *times;
    times = (s16 *) ((s32) track + track->times_offset);
    frame_copy = frame;
    keys[1] = func_80800384_susplinet(track, (s16) (s32) frame_copy);
    keys[0] = keys[1] - 1;
    keys[2] = keys[1] + 1;
    if (!(track->flags & 2)) {
        if (keys[2] >= track->count)
            keys[2] = track->count - 1;
        keys[3] = keys[2] + 1;
        if (keys[3] >= track->count)
            keys[3] = track->count - 1;
        if (keys[0] < 0)
            keys[0] = 0;
    } else {
        if (keys[2] >= track->count)
            keys[2] = keys[2] - track->count + 1;
        keys[3] = keys[2] + 1;
        if (keys[3] >= track->count)
            keys[3] = keys[3] - track->count + 1;
        if (keys[0] < 0)
            keys[0] = track->count + keys[0] - 1;
    }
    if (func_80800048_susplinet(track, keys[1]))
        keys[0] = keys[1];
    if (func_80800068_susplinet(track, keys[2]))
        keys[3] = keys[2];
    return ml_map_f(frame, times[keys[1]], times[keys[2]], 0.333f, 0.666f);
}

// Maps frame to a segment parameter through the arc-length table (30 samples) and a
// trapezoid speed profile from the key speed percentages.
f32 func_808007D0_susplinet(SplinetMem *track, f32 frame, s16 *keys, f32 (*pts)[3])
{
    s16 *knots;
    s16 *lens;
    s32 pad1;
    f32 arc_len[30];
    s32 pad2;
    f32 cur_pt[3];
    f32 prev_pt[3];
    s32 i;
    f32 mid_speed;
    f32 end_speed;
    f32 start_speed;
    f32 duration;
    f32 pad80;
    f32 frac;
    f32 speed;
    f32 edge_speed;
    f32 half_frac;
    f32 dist;
    s32 k;

    knots = (s16 *) ((s32) track + track->times_offset);
    lens = (s16 *) ((s32) track + track->speeds_offset);
    if ((f32) knots[keys[2]] <= frame) {
        return 0.666f;
    }
    if (frame <= (f32) knots[keys[1]]) {
        return 0.333f;
    }
    if (ml_vec3f_is_within_range(pts[1], pts[2], 25.0f) != 0) {
        return ml_map_f(frame, (f32) knots[keys[1]], (f32) knots[keys[2]], 0.333f,
                             0.666f);
    }
    for (i = 0; i != 30; i++) {
        _mlspline_entrypoint_4(ml_map_f((f32) i, 0.0f, 29.0f, 0.333f, 0.666f), 4, pts,
                               cur_pt);
        if (i > 0) {
            arc_len[i] = arc_len[i - 1] + ml_vec3f_distance(prev_pt, cur_pt);
        } else {
            arc_len[i] = 0.0f;
        }
        ml_vec3f_copy(prev_pt, cur_pt);
    }
    start_speed = (f32) lens[keys[1]] * 0.01f;
    end_speed = (f32) lens[keys[2]] * 0.01f;
    duration = (f32) knots[keys[2]] - (f32) knots[keys[1]];
    mid_speed = ((((arc_len[29] * 4.0f) / duration) - start_speed) - end_speed) * 0.5f;
    frac = ml_map_f(frame, (f32) knots[keys[1]], (f32) knots[keys[2]], 0.0f, 1.0f);
    if (frac < 0.5f) {
        speed = ml_map_f(frame, (f32) knots[keys[1]],
                             (f32) knots[keys[1]] + (0.5f * duration), start_speed, mid_speed);
        half_frac = ml_map_f(frame, (f32) knots[keys[1]], (f32) knots[keys[1]] + (0.5f * duration),
                          0.0f, 1.0f);
        edge_speed = start_speed;
    } else {
        speed = ml_map_f(frame, (f32) knots[keys[1]] + (0.5f * duration),
                             (f32) knots[keys[2]], mid_speed, end_speed);
        half_frac = ml_map_f(frame, (f32) knots[keys[1]] + (0.5f * duration), (f32) knots[keys[2]],
                          0.0f, 1.0f);
        edge_speed = mid_speed;
    }

    if (speed < edge_speed) {
        dist = (edge_speed + speed) * 0.25f * duration * half_frac;
    } else {
        dist = (speed + edge_speed) * 0.25f * duration * half_frac;
    }
    if (0.5f <= frac) {
        dist += (0.25f * duration) * (start_speed + mid_speed);
    }
    k = 0;
    while (k < 28 && arc_len[k + 1] < dist) {
        k++;
    }
    dist = ml_map_f(dist, arc_len[k], arc_len[k + 1], (f32) k * 0.03448275849f,
                      (f32) (k + 1) * 0.03448275849f);
    return ml_map_f(dist, 0.0f, 1.0f, 0.333f, 0.666f);
}

void func_80800D3C_susplinet(SplinetMem *track, f32 frame)
{
    s16 *speeds;
    s16 *times;
    f32 *vec_channels[4];
    f32 *scalar_channels[3];
    s32 i;
    s16 keys[4];
    f32 t;
    f32 scalar_pts[4];
    f32 pts[4][3];
    s32 off0;
    s32 off1;
    s32 off2;
    s32 off3;

    speeds = (s16 *) ((s32) track + track->speeds_offset);
    times = (s16 *) ((s32) track + track->times_offset);
    if ((f32) times[track->count - 1] < frame) {
        frame = times[track->count - 1];
    } else if (frame < (f32) times[0]) {
        frame = times[0];
    }
    for (i = 0; i < track->vec_count; i++) {
        vec_channels[i] = (f32 *) ((u8 *) track + track->vec_offsets[i]);
    }
    for (i = 0; i < track->scalar_count; i++) {
        scalar_channels[i] = (f32 *) ((u8 *) track + track->scalar_offsets[i]);
    }
    if (track->count >= 4) {
        t = func_80800620_susplinet(track, keys, frame);
        if (keys[0] != keys[1] && times[keys[0]] == times[keys[1]] &&
            susplinet_entrypoint_5(track, times[keys[1]])) {
            track->at_key = 1;
        } else {
            track->at_key = 0;
        }
        off0 = keys[0] * 3;
        off1 = keys[1] * 3;
        off2 = keys[2] * 3;
        off3 = keys[3] * 3;
        for (i = 0; i < track->vec_count; i++) {
            ml_vec3f_copy(pts[0], vec_channels[i] + off0);
            ml_vec3f_copy(pts[1], vec_channels[i] + off1);
            ml_vec3f_copy(pts[2], vec_channels[i] + off2);
            ml_vec3f_copy(pts[3], vec_channels[i] + off3);
            if (i == 0 && *speeds != -1) {
                t = func_808007D0_susplinet(track, frame, keys, pts);
            }
            if (func_808000FC_susplinet(track, i)) {
                func_800F0EF0(4, pts);
            }
            _mlspline_entrypoint_4(t, 4, pts, track->vecs[i]);
            if (i == 0) {
                _mlspline_entrypoint_8(t, 4, pts, track->tangents[i]);
            }
        }
        for (i = 0; i < track->scalar_count; i++) {
            scalar_pts[0] = scalar_channels[i][keys[0]];
            scalar_pts[1] = scalar_channels[i][keys[1]];
            scalar_pts[2] = scalar_channels[i][keys[2]];
            scalar_pts[3] = scalar_channels[i][keys[3]];
            _mlspline_entrypoint_9(t, 4, scalar_pts, &track->scalars[i]);
        }
    }
}

// Evaluates the track at its current time.
void susplinet_entrypoint_17(track) SplinetMem *track;
{
    track->unk58 = 1;
    func_80800D3C_susplinet(track, track->cur_time);
    track->unk58 = 0;
}

// Fills the offset tables: key times, key flags, vec3 channels, scalar channels.
void func_8080111C_susplinet(SplinetMem *track)
{
    s32 offset;
    s32 i;

    track->times_offset = 0x5C;
    offset = 0x5C + track->count * 2;
    track->flags_offset = offset;
    offset += track->count * 2;
    for (i = 0; i < track->vec_count; i++) {
        track->vec_offsets[i] = offset;
        offset += track->count * 12;
    }
    for (i = 0; i < track->scalar_count; i++) {
        track->scalar_offsets[i] = offset;
        offset += track->count * 4;
    }
    track->speeds_offset = offset;
}

s32 func_808011B8_susplinet(s32 vec_channels, s32 scalar_channels)
{
    return (vec_channels * 0xC) + (scalar_channels * 4) + 6;
}

// Total byte size for count keys (0x5C header + per-key data).
s32 susplinet_entrypoint_18(s32 count, s32 vec_channels, s32 scalar_channels)
{
    int size;
    s32 key_size;
    // Matching: the `| 0` operands and the `if (1)` are needed for the match.
    key_size = func_808011B8_susplinet(vec_channels | 0, scalar_channels | 0);
    size = count * key_size;
    if (1) {
        return size + 0x5C;
    }
}

// Initializes a track: no flags, speeds = -1 (none), clears flag 0x644.
void susplinet_entrypoint_19(SplinetMem *track, s32 count, s32 vec_channels, s32 scalar_channels)
{
    s16 *key_flags;
    s16 *speeds;
    s32 i;

    track->count = count;
    track->vec_count = vec_channels;
    track->scalar_count = scalar_channels;
    track->bits[0] = 0;
    track->index = 0;
    track->unk58 = 0;
    track->cur_time = 0.0f;
    track->prev_time = 0.0f;
    func_8080111C_susplinet(track);
    key_flags = (s16 *) ((s32) track + track->flags_offset);
    speeds = (s16 *) ((s32) track + track->speeds_offset);
    for (i = 0; i < count; i++) {
        key_flags[i] = 0;
        speeds[i] = -1;
    }
    flag_setValueFalse(0x644);
}
