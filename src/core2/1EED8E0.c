#include "core2/1EEC090.h"

typedef struct {
    /* 0x0 */ u32 flags;
    /* 0x4 */ f32 dist;
    /* 0x8 */ u8 valid;
} ClipHit;
// The clip plane state of a camera.
typedef struct {
    /* 0x00 */ s16 ring_pos;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 has_hit;
    /* 0x04 */ u8 override_once;
    /* 0x08 */ f32 near_override;
    /* 0x0C */ f32 near_plane;
    /* 0x10 */ f32 far_plane;
    /* 0x14 */ f32 tri_verts[3][3];
    /* 0x38 */ u32 tri_flags;
    /* 0x3C */ f32 tri_normal[3];
    /* 0x48 */ ClipHit hits[7];
} ClipState;
typedef struct {
    u8 pad_0[8];
    u32 flags;
} Surface114184;
extern void func_800CA8F4(void *, f32 *, f32 *);
extern s32 func_800F6690(s32);
extern f32 func_800C9588(void);
extern s32 func_800E36D0(s32 *, s32 *, f32 *, f32 *);

s32 func_80113FF0(ClipState *state);
int func_8011413C(Unk800CA334 *cam, f32 *out, f32 length, s32 dir_index);
s32 func_80114184(ClipState *state, Unk800CA334 *cam, f32 length, s32 trace, u32 ray_mask);
s32 func_801143A4(PlayerState *cam, f32 *center, f32 radius, f32 *min_dist);
f32 func_80114444();
int func_8011447C(PlayerState *cam, f32 *min_dist);
s32 func_8011458C(PlayerState *cam, f32 *pos, f32 *min_dist);
f32 func_80114774(ClipState *state, PlayerState *cam, s32 camera, f32 *pos);
void func_80114CF4();
s32 character_getTransform_noarg();
f32 func_80112550_raw(PlayerState*, f32[3]);

// Returns the index of the nearest valid hit, or -1.
s32 func_80113FF0(ClipState *state)
{
    f32 best_dist;
    s32 best_idx;
    s32 i;
    f32 dist;
    best_dist = -1.0f;
    best_idx = -1;
    for (i = 0; i < 7; i++) {
        if (state->hits[i].valid) {
            dist = state->hits[i].dist;
            if (best_idx == -1 || dist < best_dist) {
                best_dist = dist;
                best_idx = i;
            }
        }
    }
    return best_idx;
}

int func_8011413C(Unk800CA334 *cam, f32 *out, f32 length, s32 dir_index)
{
    if (dir_index != 0) {
        func_800CB0E8(cam, out, dir_index - 1);
    } else {
        func_800CA740(cam, out);
    }
    ml_vec3f_apply_scale(out, length);
}

// Casts a probe ray from the camera and records the hit in the history ring.
s32 func_80114184(ClipState *state, Unk800CA334 *cam, f32 length, s32 trace, u32 ray_mask)
{
    f32 ray_end[3], cam_pos[3], cam_dir[3];
    f32 dist;
    f32 hit_pos[3];
    Surface114184 *surface;
    s32 i;
    f32 rel_pos[3];
    if (!trace) {
        func_80113FF0(state);
        return;
    }
    func_800CA8F4(cam, cam_pos, cam_dir);
    if (state->has_hit && ml_vec3f_dot_product(cam_dir, state->tri_normal) < 0.1f) {
        ml_getdiff_vec3f(rel_pos, cam_pos, state->tri_verts[0]);
        dist = ml_vec3f_dot_product(rel_pos, state->tri_normal);
        state->hits[6].flags = state->tri_flags;
        state->hits[6].valid = 1;
        state->hits[6].dist = dist;
    } else {
        state->hits[6].flags = 0;
        state->hits[6].dist = -1.0f;
        state->hits[6].valid = 0;
    }
    func_8011413C(cam, ray_end, length, state->ring_pos);
    ml_vec3f_add(ray_end, cam_pos);
    surface = func_800C6A7C(cam_pos, ray_end, hit_pos, ray_mask);
    if (surface) {
        dist = ml_vec3f_distance(cam_pos, ray_end);
        ml_vec3f_subtract(ray_end, cam_pos);
        state->hits[state->ring_pos].flags = surface->flags;
        state->hits[state->ring_pos].valid = 1;
    } else {
        state->hits[state->ring_pos].flags = 0;
        dist = -1.0f;
        state->hits[state->ring_pos].valid = 0;
    }
    state->hits[state->ring_pos].dist = dist;
    state->ring_pos++;
    if (state->ring_pos >= 6)
        state->ring_pos = 0;
    state->unk2 = 0;
    for (i = 0; i < 7; i++) {
        if (state->hits[i].flags) {
            if (state->hits[i].flags & 0x20020)
                state->unk2 = 1;
            else {
                state->unk2 = 0;
                break;
            }
        }
    }
    func_80113FF0(state);
}

// Lowers *min_dist to the sphere's distance along the camera direction; returns 1 if it did.
s32 func_801143A4(PlayerState *cam, f32 *center, f32 radius, f32 *min_dist)
{
    f32 pos[3];
    f32 dir[3];
    f32 to_center[3];
    f32 dist;
    func_800CA8F4(cam, pos, dir);
    ml_getdiff_vec3f(to_center, center, pos);
    dist = ml_vec3f_dot_product(to_center, dir) - radius;
    if (dist < *min_dist && func_800CACEC(cam, center, radius)) {
        *min_dist = dist;
        return 1;
    }
    return 0;
}

f32 func_80114444()
{
    if (character_getTransform_noarg() == 0xD) {
        return 1.1f;
    }
    return 0.8f;
}

// Lowers *min_dist for the other players' camera targets.
int func_8011447C(PlayerState *cam, f32 *min_dist)
{
    s32 i;
    s32 found;
    f32 pos[3];
    f32 radius;
    found = 0;
    for (i = 0; i < character_getMaxCharacters(); i++) {
        // Matching: the duplicated call is needed for the match.
        if ((((character_existsAtIndex(i) && character_existsAtIndex(i)) && func_800F6438(i)) &&
             func_800F6640(i)) &&
            func_800F6690(i)) {
            radius = func_80112550_raw(func_80110014(func_800F5EF8(i)), pos);
            found |= func_801143A4(cam, pos, radius * func_80114444(i), min_dist);
        }
    }
    return found;
}

// Lowers *min_dist for nearby marker actors (at least 25 if any).
s32 func_8011458C(PlayerState *cam, f32 *pos, f32 *min_dist)
{
    s32 found;
    f32 radius, radius_scale;
    Unk80132ED0 *mark;
    Actor *actor;
    f32 center[3];
    Unk80132ED0_2 *entry, *entries_end;
    void **cells;
    cells = func_800BE444(pos);
    found = 0;
    if (*cells) {
        // Matching: the scale is kept in a local for the match.
        radius_scale = 0.8f;
        do {
            entry = func_800E9E88(*cells);
            entries_end = func_800E9EB4(*cells);
            for (; entry < entries_end; entry++) {
                if (!entry->unkA_4 || !entry->unkA_0 || entry->unkA_3)
                    continue;
                mark = entry->unk0;
                if (!mark->unk18_16)
                    continue;
                if (mark->unk14 == 0 || mark->unk14 == 0xFFFF)
                    continue;
                actor = func_80106790(mark);
                if (!actor->unk94_14 || actor->unk64_17 || func_801072A8(actor))
                    continue;
                radius = func_800EC75C(mark, center) * radius_scale;
                if (func_801143A4(cam, center, radius, min_dist)) {
                    found = 1;
                    if (*min_dist < 0.0f) {
                        *min_dist = 0.0f;
                        break;
                    }
                }
            }
            if (entry < entries_end)
                break;
            cells++;
        } while (*cells);
    }
    if (found && *min_dist < 25.0f)
        *min_dist = 25.0f;
    return found;
}

// Near plane limited by wall hits, other players and nearby marker actors.
f32 func_80114774(ClipState *state, PlayerState *cam, s32 camera, f32 *pos)
{
    f32 dist;
    f32 near_plane;
    f32 min_near;
    s32 hit_idx;
    f32 ray_len;
    f32 wall_dist;
    ray_len = ml_max_f(350.0f, state->near_plane);
    hit_idx = func_80114184(state, cam, ray_len, 1, 0x820020);
    near_plane = state->near_plane;
    if (hit_idx != -1) {
        wall_dist = state->hits[hit_idx].dist * 0.8f - 15.0f;
        near_plane = ml_min_f(near_plane, wall_dist);
    }
    dist = near_plane;
    if (func_8011447C(cam, &dist)) {
        if (dist < 0.0f)
            dist = 0.0f;
        near_plane = ml_min_f(near_plane, dist);
    }
    dist = near_plane;
    if (near_plane > 25.0f && func_8011458C(cam, pos, &dist))
        near_plane = ml_min_f(near_plane, dist);
    if (func_800C954C())
        near_plane = ml_min_f(near_plane, func_800C9588() * 0.8f);
    min_near = state->unk2 ? 25.0f : 10.0f;
    if (near_plane < min_near)
        near_plane = min_near;
    return near_plane;
}

// Computes the far plane from the map bounds seen from the camera, then the near plane.
void func_8011490C_impl(ClipState *state, s32 camera, s32 unk_2)
{
    f32 cam_pos[3];
    f32 cam_dir[3];
    s32 bbox_min[3];
    s32 bbox_max[3];
    PlayerState *cam;
    s32 i;
    f32 corner_min[3];
    f32 corner_max[3];
    f32 scale;
    cam = func_8010FF80(camera);
    func_800BED18(bbox_min, bbox_max);
    func_800CA8F4(cam, cam_pos, cam_dir);
    if (func_800BCC58()) {
        ml_vec3i_to_vec3f(corner_min, bbox_min);
        ml_vec3i_to_vec3f(corner_max, bbox_max);
        func_800BCC28(corner_min, corner_min);
        func_800BCC28(corner_max, corner_max);
        for (i = 0; i < 3; i++) {
            if (corner_min[i] < bbox_min[i])
                bbox_min[i] = corner_min[i];
            if (bbox_max[i] < corner_max[i])
                bbox_max[i] = corner_max[i];
            if (bbox_max[i] < corner_min[i])
                bbox_max[i] = corner_min[i];
            if (corner_max[i] < bbox_min[i])
                bbox_min[i] = corner_max[i];
        }
    }
    state->far_plane = func_800E36D0(bbox_min, bbox_max, cam_pos, cam_dir) + 100.0f;
    if (state->far_plane < 1000.0f)
        state->far_plane = 1000.0f;
    else if (32000.0f < state->far_plane)
        state->far_plane = 32000.0f;
    state->near_plane = state->far_plane * 0.0078125f;
    if (state->near_override > 0.0f)
        state->near_plane = state->near_override;
    else if (state->near_plane < 10.0f)
        state->near_plane = 10.0f;
    else
        state->near_plane =
            ml_min_f(state->near_plane, func_80114774(state, cam, camera, cam_pos));
    scale = 1.0f / func_800C5190(func_800A940C(unk_2));
    if (scale != 1.0f) {
        state->near_plane *= scale;
        state->far_plane *= scale;
    }
    if (state->near_override > 0.0f && state->override_once) {
        state->override_once = 0;
        state->near_override = 0.0f;
    }
    state->has_hit = 0;
}

// Allocates and initializes the clip-plane state.
void* func_80114BD4(void)
{
    ClipState *state;
    s32 i;
    state = heap_alloc(sizeof(ClipState));
    state->unk2 = 0;
    state->ring_pos = 0;
    state->has_hit = 0;
    state->override_once = 0;
    state->near_override = 0.0f;
    for (i = 0; i < 7; i++) {
        state->hits[i].flags = 0;
        state->hits[i].dist = -1.0f;
        state->hits[i].valid = 0;
    }
}

void func_80114C7C(void* arg0) 
{
    heap_free(arg0);
}

// Returns the near and far plane.
int func_80114C9C_impl(ClipState *state, f32 *near_out, f32 *far_out)
{
    *near_out = state->near_plane;
    *far_out = state->far_plane;
}

// Sets the near-plane override.
func_80114CB0_impl(ClipState *state, f32 value)
{
    state->override_once = 0;
    state->near_override = value;
}

// Sets a one-shot near-plane override.
func_80114CC0_impl(ClipState *state, f32 value)
{
    state->override_once = 1;
    state->near_override = value;
}

void* func_80114CD4(void* arg0) 
{
    return defrag(arg0);
}

// Records a collision-triangle hit (vertices, flags, normal).
void func_80114CF4(state, verts, flags, normal) ClipState *state;
f32 (*verts)[3];
s32 flags;
f32 *normal;
{
    s32 i;
    if (!(flags & 0x40000)) {
        for (i = 0; i < 3; i++)
            ml_vec3f_copy(state->tri_verts[i], verts[i]);
        ml_vec3f_copy(state->tri_normal, normal);
        state->tri_flags = flags;
        state->has_hit = 1;
    }
}
