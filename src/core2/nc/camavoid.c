#include "core2/nc/camyaw.h"
#include "core2/nc/camavoid.h"
#include "core2/vtx/listutils.h"

typedef struct {
    f32 *values;
    s32 count;
} Table112E98;
extern void func_801113B8(DynCam *);
extern f32 func_800F5B64(s32, f32 *);
extern s32 func_800F711C(s32);
void func_80113688(DynCam *camera, f32 *start, f32 *end);
void func_80114CF4(ClipState *, f32 (*)[3], s32, f32 *);
void func_80112D90(DynCam *param_0, f32 param_1, f32 param_2, s32 param_3, s32 param_4);

s32 func_80112E98(DynCam *camera, f32 *target, f32 *dir, f32 dist, s32 sweep, u32 flags);
int func_80113320(DynCam *camera, f32 *pos);
void func_8011337C(DynCam *camera);
void func_80113410(DynCam *camera);
void func_8011347C(DynCam *camera);
s32 func_8011349C(f32 *from, f32 *to);
void func_801134F0(f32 *pos, f32 radius);
void func_801135D0(f32 *old_start, f32 *old_end, f32 *start, f32 *end, f32 *normal);
void func_80113640(DynCam *camera, f32 *from, f32 *to);
int func_801137E4(DynCam *camera, f32 *target_pos, f32 *cam_pos, f32 *point, f32 *out_angle);
void func_8011396C(DynCam *camera, s32 value);
void func_80113D30(DynCam *camera);

f32 D_801249C0[1] = {0.0f};
f32 D_801249C4[11] = {0.0f, -25.0f, 25.0f, -50.0f, 50.0f, -80.0f, 80.0f, -120.0f, 120.0f, -140.0f, 140.0f};
f32 D_801249F0[18] = {
    0.0f, 20.0f, 40.0f, 60.0f, 80.0f, 100.0f, 120.0f, 140.0f, 160.0f, 180.0f, 200.0f, 220.0f,
    240.0f, 260.0f, 280.0f, 300.0f, 320.0f, 340.0f
};
Table112E98 D_80124A38 = {D_801249C0, 0x1};
Table112E98 D_80124A40 = {D_801249C4, 0xB};
Table112E98 D_80124A48 = {D_801249F0, 0x12};

s32 func_80112E90(void) 
{
    return 0x80;
}

// Sweeps an angle table for a camera position with a clear view of the target and applies it.
s32 func_80112E98(DynCam *camera, f32 *target, f32 *dir, f32 dist, s32 sweep, u32 flags)
{
    f32 offset[3];
    f32 min_dist, angle;
    f32 hit[3];
    s32 unk_0; // Matching: unused local, needed for the match.
    f32 candidate[3];
    f32 *entry;
    Table112E98 *table;
    min_dist = ml_max_f(150.0f, dist - 100.0f);
    switch (sweep) {
        case 1:
            table = &D_80124A40;
            break;
        case 2:
        case 3:
            table = &D_80124A48;
            break;
        case 0:
        default:
            table = &D_80124A38;
            min_dist = 150.0f;
            break;
    }
    for (entry = table->values; entry < table->values + table->count; entry++) {
        angle = *entry;
        if (sweep == 3)
            angle = -angle;
        ml_getScaledVec3f(offset, dir, -dist);
        ml_vec3f_yaw_rotate_copy(offset, offset, angle);
        ml_vec3f_sum(candidate, target, offset);
        func_800FAB50(target, candidate, hit, flags, 50.0f);
        func_800FB3C0(target, candidate, 50.0f, hit, 4, flags);
        if (ml_vec3f_distance(target, candidate) > min_dist) {
            func_80110770(camera, candidate);
            func_801113B8(camera);
            return 1;
        }
    }
    return 0;
}

s32 func_8011309C(DynCam* camera, s32 sweep)
{
    f32 hit[3];
    f32 dir[3];
    f32 delta[3];
    f32 target_pos[3];
    f32 anchor[3];
    f32 cam_pos[3];
    f32 side_offset[3];
    f32 ray_end[3];
    f32 dist;
    f32 unk_0;
    unk_0 = func_800F5B64(func_80110840(camera), target_pos);
    func_801107F0(camera, cam_pos);
    ml_getdiff_vec3f(delta, target_pos, cam_pos);
    ml_vec3f_getNormalized(dir, delta);
    ml_vec3f_copy(anchor, target_pos);
    dist = ml_vec3f_magnitude(delta);
    if (1.5e+03f < dist) {
        ml_getScaledVec3f(delta, dir, 1.5e+03f);
        ml_vec3f_sum(anchor, cam_pos, delta);
    }
    switch (camera->avoid->search_mode) {
        case 0:
            ml_vec3f_clear(side_offset);
            break;
        case 1:
            ml_getScaledVec3f(side_offset, dir, unk_0);
            ml_vec3f_yaw_rotate_copy(side_offset, side_offset, -90.0f);
            break;
        case 2:
            ml_getScaledVec3f(side_offset, dir, unk_0);
            ml_vec3f_yaw_rotate_copy(side_offset, side_offset, 90.0f);
            break;
        case 3:
            ml_vec3f_assign_value(side_offset, 0.0f, unk_0, 0.0f);
            break;
        case 4:
            ml_vec3f_clear(side_offset);
            break;
    }
    ml_vec3f_sum(ray_end, side_offset, anchor);
    if (func_800C6A7C(cam_pos, ray_end, hit, 0x860020)) {
        camera->avoid->search_mode++;
        if (camera->avoid->search_mode >= 5) {
            camera->avoid->search_mode = 0;
            return func_80112E98(camera, target_pos, dir, dist, sweep, 0x860020);
        }
    } else {
        camera->avoid->search_mode = 0;
    }
    return 0;
}

s32 func_8011329C(DynCam* camera)
{
    f32 prev_pos[3];
    f32 pos[3];
    s32 unk_0;
    unk_0 = func_8010FFD0(func_80110898((camera)));
    if (unk_0 != 0) {
        return 0;
    }
    func_801107F0((camera), pos);
    ml_vec3f_copy(prev_pos, pos);
    func_80113688(camera, camera->avoid->last_pos, pos);
    func_80110770((camera), pos);
    return !ml_vec3f_is_equal(prev_pos, pos);
}

int func_80113320(DynCam *camera, f32 *pos)
{
    s32 unk_0;
    f32 target_pos[3];
    f32 hit[3];
    f32 end[3];
    ml_vec3f_copy(end, pos);
    unk_0 = func_800F5B64(func_80110840(camera), target_pos);
    // Matching: the dead reassignment is needed for the match.
    unk_0 = 0;
    if ((intptr_t) func_800C6A7C(target_pos, end, hit, 0x860020) != unk_0) {
        return unk_0;
    }
    return 1;
}

// Resets the state and creates the four side probes.
void func_8011337C(DynCam *camera)
{
    s32 i;

    func_801107F0(camera, camera->avoid->last_pos);
    camera->avoid->search_mode = 0;
    i = 0;
    camera->avoid->disabled = 0;
    do {
        camera->avoid->probe_id[i] = func_800E8714(1);
        func_800E8870(camera->avoid->probe_id[i], 10.0f);
        i += 1;
    } while (i != 4);
}

// Releases the four side probes.
void func_80113410(DynCam *camera)
{
    s32 i;
    u8 probe_id;

    for (i = 0; i < 4; i++) {
        probe_id = camera->avoid->probe_id[i];
        if (probe_id != 0) {
            func_800E87E0(probe_id);
            camera->avoid->probe_id[i] = 0;
        }
    }
}

void func_8011347C(DynCam *camera)
{
    func_801107F0(camera, camera->avoid->last_pos);
}

// Line-of-sight test: returns 1 if nothing blocks from -> to.
s32 func_8011349C(f32 *from, f32 *to)
{
    f32 end[3];
    f32 hit[3];

    ml_vec3f_copy(end, to);
    if (func_800FAB50(from, end, hit, 0x820020, 50.0f) != NULL) {
        return 0;
    }
    return 1;
}

// Pushes pos out of geometry within radius.
void func_801134F0(f32 *pos, f32 radius)
{
    f32 push[3];
    s32 iter = 0;
    f32 min_len;
    if (func_800C6C94(pos, radius, push, 0x820020)) {
        min_len = 0.01f;
        for (;;) {
            if (ml_vec3f_magnitude_sq(push) < min_len)
                return;
            ml_vec3f_translate_scale(pos, push, 1.5f);
            iter++;
            if (!func_800C6C94(pos, radius, push, 0x820020))
                break;
            if (iter == 1)
                break;
        }
    }
}

void func_801135D0(f32 *old_start, f32 *old_end, f32 *start, f32 *end, f32 *normal)
{
    f32 cur_delta[3];
    f32 old_delta[3];
    f32 diff[3];
    f32 neg_val;

    ml_getdiff_vec3f(cur_delta, end, start);
    ml_getdiff_vec3f(old_delta, old_end, old_start);
    ml_getdiff_vec3f(diff, cur_delta, old_delta);
    neg_val = -ml_vec3f_dot_product(normal, diff);
    ml_vec3f_translate_scale(end, normal, neg_val);
}

void func_80113640(DynCam *camera, f32 *from, f32 *to)
{
    f32 hit[3];
    func_800FAB50(from, to, hit, 0x820020, 45.0f);
}

// Moves end out of geometry hit by the start -> end segment.
void func_80113688(DynCam *camera, f32 *start, f32 *end)
{
    f32 normal[3];
    f32 orig_start[3];
    f32 orig_end[3];
    CollisionTri *hit;
    CollisionTri *sweep_hit;
    f32 mtx[3][3];
    func_801134F0(start, 45.0f);
    if (ml_vec3f_distance_sq(start, end) < 0.0001f)
        return;
    ml_vec3f_copy(orig_start, start);
    ml_vec3f_copy(orig_end, end);
    hit = func_800FAB50(orig_start, orig_end, normal, 0x820020, 45.0f);
    if (!hit)
        sweep_hit = func_800FB3C0(orig_start, orig_end, 45.0f, normal, 3, 0x820020);

    if (hit || sweep_hit) {
        func_800AAD28(mtx);
        func_80114CF4(func_80110060(func_80110898(camera)), mtx,
                      hit ? hit->flags : sweep_hit->flags, normal);
        func_801135D0(orig_start, orig_end, start, end, normal);
        func_800FAB50(start, end, normal, 0x820020, 45.0f);
    }
}

// Returns 1 and writes an avoidance angle when a wall is hit along target_pos -> point.
int func_801137E4(DynCam *camera, f32 *target_pos, f32 *cam_pos, f32 *point, f32 *out_angle)
{
    f32 hit[3];
    f32 dir[3];
    f32 dot;

    if (func_800C6A7C(target_pos, point, hit, 0x860020)) {
        ml_getdiff_vec3f(dir, point, cam_pos);
        ml_vec3f_normalizeMagnitude(dir);
        dot = ml_vec3f_dot_product(dir, hit);
        if (dot < 0.0f) {
            return 0;
        }
        out_angle[0] = 90.0f - ml_acosf_deg(dot) + 5.0f;
        return 1;
    }

    return 0;
}

// True after 5 consecutive frames with the blocked-probe count at 4.
s32 func_801138A0(DynCam* camera)
{
    DynCamAvoid *state;

    state = camera->avoid;

    if (state->disabled != 0) {
        return 0;
    }

    if (state->blocked_count >= 4) {
        state->blocked_frames++;
    } else {
        state->blocked_frames = 0;
    }
    return camera->avoid->blocked_frames >= 5;
}

s32 func_801138F4(DynCam* camera)
{
    f32 target_pos[3];
    f32 cam_pos[3];
    f32 delta[3];
    f32 dir[3];

    func_80112550((camera), target_pos);
    func_801107F0((camera), cam_pos);
    ml_getdiff_vec3f(delta, target_pos, cam_pos);
    ml_vec3f_getNormalized(dir, delta);
    return func_80112E98(camera, target_pos, dir, ml_vec3f_magnitude(delta), 0, 0x20020);
}

// Sets the disabled flag of the component.
void func_8011396C(DynCam *camera, s32 value)
{
    camera->avoid->disabled = value;
}

// Rotates the camera away from side walls; returns a pitch correction.
f32 func_80113978(DynCam* camera, s32 do_yaw, s32 do_pitch)
{
    f32 target_pos[3];
    f32 cam_pos[3];
    s32 target_obj;
    f32 pitch;
    View *cam_obj;
    target_obj = func_80110840(camera);
    pitch = 0.0f;
    cam_obj = func_8010FF80(func_80110898(camera));
    if (!func_800F711C(target_obj) || camera->avoid->disabled)
        return 0.0f;
    func_80112550(camera, target_pos);
    view_getPosition_vec3f(cam_obj, cam_pos);
    if (do_yaw) {
        s32 side;
        s32 hits;
        s32 found;
        f32 angle;
        f32 turn;
        f32 angles[2];
        f32 new_pos[3];
        f32 to_cam[3];
        hits = 0;
        side = 0;
        found = 0;

        if (camera->avoid->streak[1] >= 4) {
            hits++;
            side--;
        }

        if (camera->avoid->streak[3] >= 4) {
            hits++;
            side++;
        }

        angle = 0.0f;

        if (hits) {
            if (!side)
                side = camera->avoid->unk18[3] < camera->avoid->unk18[1] ? 1 : -1;
            if (side < 0) {
                if (func_801137E4(camera, target_pos, cam_pos, camera->avoid->unk4C[1], &angle))
                    found = 1;
            } else {
                if (func_801137E4(camera, target_pos, cam_pos, camera->avoid->unk4C[3], &angle))
                    found = 1;
            }
        }

        if (found) {
            ml_getdiff_vec3f(to_cam, cam_pos, target_pos);
            func_800F1A88(to_cam, angles);
            turn = (side < 0 ? -1.0f : 1.0f) * angle;
            ml_vec3f_yaw_rotate_copy(new_pos, to_cam, turn * 0.2f);
            ml_vec3f_add(new_pos, target_pos);
            if (func_8011349C(cam_pos, new_pos)) {
                func_80112D90(camera, ml_normalizeAngle_f(angles[1] + turn), angle * 0.25f, 1, 1);
                camera->avoid->direction = side;
            }
        } else if (camera->avoid->direction) {
            func_80112E50(camera, camera->avoid->direction * 2.5f, 1);
            camera->avoid->direction = 0;
        }
    }
    if (do_pitch) {
        s32 side;
        s32 hits;
        s32 found;
        f32 angle;
        hits = 0;
        side = 0;
        found = 0;
        if (camera->avoid->streak[2] >= 4) {
            hits++;
            side--;
        }

        if (camera->avoid->streak[0] >= 4) {
            hits++;
            side++;
        }

        angle = 0.0f;

        if (hits) {
            if (!side)
                side = camera->avoid->unk18[0] < camera->avoid->unk18[2] ? 1 : -1;
            if (side < 0) {
                if (func_801137E4(camera, target_pos, cam_pos, camera->avoid->unk4C[2], &angle))
                    found = 1;
            } else {
                if (func_801137E4(camera, target_pos, cam_pos, camera->avoid->unk4C[0], &angle))
                    found = 1;
            }
        }

        if (found)
            pitch = ml_clamp_abs_f(angle, 10.0f);
    }
    return pitch;
}

// Places the four side probes around the target and counts how many stay blocked.
void func_80113D30(DynCam *camera)
{
    f32 dir[3];
    f32 delta[3];
    f32 target_pos[3];
    f32 origin[3];
    f32 cam_pos[3];
    f32 offset[3];
    f32 probe_pos[3];
    s32 i;
    f32 dist;
    s32 target_obj;
    View *cam_obj;
    s32 unk_0;
    target_obj = func_80110840(camera);
    cam_obj = func_8010FF80(func_80110898(camera));
    unk_0 = func_800A940C(target_obj);
    dist = func_80112550(camera, target_pos);
    view_getPosition_vec3f(cam_obj, cam_pos);
    ml_getdiff_vec3f(delta, target_pos, cam_pos);
    ml_vec3f_getNormalized(dir, delta);
    ml_vec3f_copy(origin, target_pos);
    mlMtxSet(view_getMatrix(cam_obj));
    for (i = 0; i < 4; i++) {
        switch (i) {
            case 0:
                ml_vec3f_assign_value(offset, 0.0f, -dist, 0.0f);
                break;
            case 1:
                ml_vec3f_assign_value(offset, dist, 0.0f, 0.0f);
                break;
            case 2:
                ml_vec3f_assign_value(offset, 0.0f, dist, 0.0f);
                break;
            case 3:
                ml_vec3f_assign_value(offset, -dist, 0.0f, 0.0f);
        }

        mlMtx_apply_vec3f(offset, offset);
        ml_vec3f_sum(probe_pos, offset, origin);
        func_800E8830(camera->avoid->probe_id[i], probe_pos);
        camera->avoid->probe_result[i] = func_800E8918(
            camera->avoid->probe_id[i], unk_0, camera->avoid->unk4C[i], 0);

        if (camera->avoid->probe_result[i] == 0) {
            if (camera->avoid->unk18[i] == 0) {
                camera->avoid->unk18[i] = globalTimer_getTime();
            }
            camera->avoid->streak[i]++;
        } else {
            camera->avoid->unk18[i] = 0;
            // Matching: copying the zero just stored is needed for the match.
            camera->avoid->streak[i] = camera->avoid->unk18[i];
        }
    }
    camera->avoid->blocked_count = 0;
    // Matching: the start value is read back from memory, needed for the match.
    for (i = camera->avoid->blocked_count; i < 4; i++) {
        if (camera->avoid->streak[i] >= 4) {
            camera->avoid->blocked_count++;
        }
    }
}
