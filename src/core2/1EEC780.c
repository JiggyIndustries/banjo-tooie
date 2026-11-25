#include "core2/1EEC090.h"

// The wall avoidance component of the camera (component 10, size 0x80, see func_80112E90).
typedef struct {
    /* 0x00 */ f32 last_pos[3];
    /* 0x0C */ s16 blocked_count;
    /* 0x0E */ s16 blocked_frames;
    /* 0x10 */ s32 search_mode;
    /* 0x14 */ u8 disabled;
    /* 0x15 */ u8 pad15[0x3];
    /* 0x18 */ s32 unk18[4];
    /* 0x28 */ u8 pad28[0xC];
    /* 0x34 */ u8 probe_id[4];
    /* 0x38 */ s8 probe_result[4];
    /* 0x3C */ s32 streak[4];
    /* 0x4C */ f32 unk4C[4][3];
    /* 0x7C */ s32 direction;
} DynCamAvoid;

// The header of the camera block; the components follow it. The headers call it PlayerState.
typedef struct {
    union {
        /* 0x00 */ void *components[25];
        struct {
            /* 0x00 */ void *unk0[10];
            /* 0x28 */ DynCamAvoid *avoid;
            /* 0x2C */ void *unk2C[14];
        };
    };
    /* 0x64 */ u8 *camera;
    /* 0x68 */ s32 player;
    /* 0x6C */ s32 mode;
    /* 0x70 */ u8 active;
    /* 0x71 */ u8 first_person;
    /* 0x72 */ u8 frozen;
    /* 0x73 */ u8 pad73;
    /* 0x74 */ f32 position[3];
    /* 0x80 */ f32 rotation[3];
    /* 0x8C */ f32 velocity[3];
} DynCam;

typedef struct {
    f32 *values;
    s32 count;
} Table112E98;
extern void func_801113B8(void *);
extern f32 func_800F5B64(s32, f32 *);
typedef struct {
    s32 pad[2];
    s32 unk_8;
} Hit113688;
extern s32 func_800F711C(s32);
void func_80113688();
void func_80114CF4();
void func_80112D90(DynCam *param_0, f32 param_1, f32 param_2, s32 param_3, s32 param_4);

s32 func_80112E98(PlayerState *camera, f32 *target, f32 *dir, f32 dist, s32 sweep, u32 flags);
int func_80113320(PlayerState *camera, f32 *pos);
void func_8011337C(DynCam *camera);
void func_80113410(DynCam *camera);
void func_8011347C(PlayerState *camera);
s32 func_8011349C(f32 *from, f32 *to);
void func_801134F0(f32 *pos, f32 radius);
void func_801135D0(f32 *old_start, f32 *old_end, f32 *start, f32 *end, f32 *normal);
void func_80113640(PlayerState *camera, f32 *from, f32 *to);
int func_801137E4(PlayerState *camera, f32 *target_pos, f32 *cam_pos, f32 *point, f32 *out_angle);
void func_8011396C(DynCam *camera, s32 value);
void func_80113D30(DynCam *camera);
f32 func_80112550_raw(PlayerState*, f32[3]);

// TU-NOTE: the .data of this file is defined here in C; values taken from the ROM.
f32 D_801249C0[1] = {0.0f};
f32 D_801249C4[11] = {0.0f, -25.0f, 25.0f, -50.0f, 50.0f, -80.0f, 80.0f, -120.0f, 120.0f, -140.0f, 140.0f};
f32 D_801249F0[18] = {
    0.0f, 20.0f, 40.0f, 60.0f, 80.0f, 100.0f, 120.0f, 140.0f, 160.0f, 180.0f, 200.0f, 220.0f,
    240.0f, 260.0f, 280.0f, 300.0f, 320.0f, 340.0f
};
Table112E98 D_80124A38 = {D_801249C0, 0x1};
Table112E98 D_80124A40 = {D_801249C4, 0xB};
Table112E98 D_80124A48 = {D_801249F0, 0x12};

s32 func_80112E90() 
{
    return 0x80;
}

// Sweeps an angle table for a camera position with a clear view of the target and applies it.
s32 func_80112E98(PlayerState *camera, f32 *target, f32 *dir, f32 dist, s32 sweep, u32 flags)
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
        func_800EF934(offset, offset, angle);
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

s32 func_8011309C(PlayerState* camera, s32 sweep)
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
    switch (((DynCam *) camera)->avoid->search_mode) {
        case 0:
            ml_vec3f_clear(side_offset);
            break;
        case 1:
            ml_getScaledVec3f(side_offset, dir, unk_0);
            func_800EF934(side_offset, side_offset, -90.0f);
            break;
        case 2:
            ml_getScaledVec3f(side_offset, dir, unk_0);
            func_800EF934(side_offset, side_offset, 90.0f);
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
        ((DynCam *) camera)->avoid->search_mode++;
        if (((DynCam *) camera)->avoid->search_mode >= 5) {
            ((DynCam *) camera)->avoid->search_mode = 0;
            return func_80112E98(camera, target_pos, dir, dist, sweep, 0x860020);
        }
    } else {
        ((DynCam *) camera)->avoid->search_mode = 0;
    }
    return 0;
}

s32 func_8011329C(PlayerState* camera)
{
    f32 prev_pos[3];
    f32 pos[3];
    s32 unk_0;
    unk_0 = func_8010FFD0(func_80110898(((s32)camera)));
    if (unk_0 != 0) {
        return 0;
    }
    func_801107F0(((s32)camera), pos);
    ml_vec3f_copy(prev_pos, pos);
    func_80113688(camera, ((DynCam *) camera)->avoid->last_pos, pos);
    func_80110770(((s32)camera), pos);
    return !ml_vec3f_is_equal(prev_pos, pos);
}

int func_80113320(PlayerState *camera, f32 *pos)
{
    s32 unk_0;
    f32 target_pos[3];
    f32 hit[3];
    f32 end[3];
    s32 result;
    ml_vec3f_copy(end, pos);
    unk_0 = func_800F5B64(func_80110840(camera), target_pos);
    // Matching: the dead reassignment and the extra temporary are needed for the match.
    unk_0 = 0;
    if (func_800C6A7C(target_pos, end, hit, 0x860020) != unk_0) {
        result = unk_0;
        return result;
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

    i = 0;
    do {
        probe_id = camera->avoid->probe_id[i];
        if (probe_id != 0) {
            func_800E87E0(probe_id);
            camera->avoid->probe_id[i] = 0;
        }
        i += 1;
    } while (i != 4);
}

void func_8011347C(PlayerState *camera)
{
    func_801107F0(camera, ((DynCam *) camera)->avoid->last_pos);
}

// Line-of-sight test: returns 1 if nothing blocks from -> to.
s32 func_8011349C(f32 *from, f32 *to)
{
    f32 end[3];
    f32 hit[3];

    ml_vec3f_copy(end, to);
    if (func_800FAB50(from, end, hit, 0x820020, 50.0f) != 0) {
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

void func_80113640(PlayerState *camera, f32 *from, f32 *to)
{
    f32 hit[3];
    func_800FAB50(from, to, hit, 0x820020, 45.0f);
}

// Moves end out of geometry hit by the start -> end segment.
// TU-NOTE: K&R definition, declared without prototype in the other units.
void func_80113688(camera, start, end) PlayerState *camera;
f32 *start;
f32 *end;
{
    f32 normal[3];
    f32 orig_start[3];
    f32 orig_end[3];
    Hit113688 *hit;
    Hit113688 *sweep_hit;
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
                      hit ? hit->unk_8 : sweep_hit->unk_8, normal);
        func_801135D0(orig_start, orig_end, start, end, normal);
        func_800FAB50(start, end, normal, 0x820020, 45.0f);
    }
}

// Returns 1 and writes an avoidance angle when a wall is hit along target_pos -> point.
int func_801137E4(PlayerState *camera, f32 *target_pos, f32 *cam_pos, f32 *point, f32 *out_angle)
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
        {
            out_angle[0] = 90.0f - func_80013A7C(dot) + 5.0f;
            return 1;
        }
    }

    return 0;
}

// True after 5 consecutive frames with the blocked-probe count at 4.
s32 func_801138A0(PlayerState* camera)
{
    DynCamAvoid *state;

    state = ((DynCam *) camera)->avoid;

    if (state->disabled != 0) {
        return 0;
    }

    if (state->blocked_count >= 4) {
        state->blocked_frames++;
    } else {
        state->blocked_frames = 0;
    }
    return ((DynCam *) camera)->avoid->blocked_frames >= 5;
}

s32 func_801138F4(PlayerState* camera)
{
    f32 target_pos[3];
    f32 cam_pos[3];
    f32 delta[3];
    f32 dir[3];

    func_80112550(((s32)camera), target_pos);
    func_801107F0(((s32)camera), cam_pos);
    ml_getdiff_vec3f(delta, target_pos, cam_pos);
    ml_vec3f_getNormalized(dir, delta);
    func_80112E98(camera, target_pos, dir, ml_vec3f_magnitude(delta), 0, 0x20020);
}

// Sets the disabled flag of the component.
void func_8011396C(DynCam *camera, s32 value)
{
    camera->avoid->disabled = value;
}

// Rotates the camera away from side walls; returns a pitch correction.
f32 func_80113978(PlayerState* camera, s32 do_yaw, s32 do_pitch)
{
    f32 target_pos[3];
    f32 cam_pos[3];
    s32 target_obj;
    f32 pitch;
    Unk800CA334 *cam_obj;
    target_obj = func_80110840(camera);
    pitch = 0.0f;
    cam_obj = func_8010FF80(func_80110898(camera));
    if (!func_800F711C(target_obj) || ((DynCam *) camera)->avoid->disabled)
        return 0.0f;
    func_80112550(camera, target_pos);
    func_800CA7E4(cam_obj, cam_pos);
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

        if (((DynCam *) camera)->avoid->streak[1] >= 4) {
            hits++;
            side--;
        }

        if (((DynCam *) camera)->avoid->streak[3] >= 4) {
            hits++;
            side++;
        }

        angle = 0.0f;

        if (hits) {
            if (!side)
                side = ((DynCam *) camera)->avoid->unk18[3] < ((DynCam *) camera)->avoid->unk18[1] ? 1 : -1;
            if (side < 0) {
                if (func_801137E4(camera, target_pos, cam_pos, ((DynCam *) camera)->avoid->unk4C[1], &angle))
                    found = 1;
            } else {
                if (func_801137E4(camera, target_pos, cam_pos, ((DynCam *) camera)->avoid->unk4C[3], &angle))
                    found = 1;
            }
        }

        if (found) {
            ml_getdiff_vec3f(to_cam, cam_pos, target_pos);
            func_800F1A88(to_cam, angles);
            turn = (side < 0 ? -1.0f : 1.0f) * angle;
            func_800EF934(new_pos, to_cam, turn * 0.2f);
            ml_vec3f_add(new_pos, target_pos);
            if (func_8011349C(cam_pos, new_pos)) {
                func_80112D90(camera, ml_normalizeAngle_f(angles[1] + turn), angle * 0.25f, 1, 1);
                ((DynCam *) camera)->avoid->direction = side;
            }
        } else if (((DynCam *) camera)->avoid->direction) {
            func_80112E50(camera, ((DynCam *) camera)->avoid->direction * 2.5f, 1);
            ((DynCam *) camera)->avoid->direction = 0;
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
        if (((DynCam *) camera)->avoid->streak[2] >= 4) {
            hits++;
            side--;
        }

        if (((DynCam *) camera)->avoid->streak[0] >= 4) {
            hits++;
            side++;
        }

        angle = 0.0f;

        if (hits) {
            if (!side)
                side = ((DynCam *) camera)->avoid->unk18[0] < ((DynCam *) camera)->avoid->unk18[2] ? 1 : -1;
            if (side < 0) {
                if (func_801137E4(camera, target_pos, cam_pos, ((DynCam *) camera)->avoid->unk4C[2], &angle))
                    found = 1;
            } else {
                if (func_801137E4(camera, target_pos, cam_pos, ((DynCam *) camera)->avoid->unk4C[0], &angle))
                    found = 1;
            }
        }

        if (found)
            pitch = func_800F0DC0(angle, 10.0f);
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
    Unk800CA334 *cam_obj;
    s32 unk_0;
    target_obj = func_80110840(camera);
    cam_obj = func_8010FF80(func_80110898(camera));
    unk_0 = func_800A940C(target_obj);
    dist = func_80112550_raw(camera, target_pos);
    func_800CA7E4(cam_obj, cam_pos);
    ml_getdiff_vec3f(delta, target_pos, cam_pos);
    ml_vec3f_getNormalized(dir, delta);
    ml_vec3f_copy(origin, target_pos);
    mlMtxSet(func_800CA7A4(cam_obj));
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

        func_80019224(offset, offset);
        ml_vec3f_sum(probe_pos, offset, origin);
        func_800E8830(camera->avoid->probe_id[i], probe_pos);
        camera->avoid->probe_result[i] = func_800E8918(
            camera->avoid->probe_id[i], unk_0, camera->avoid->unk4C[i], 0);

        if (camera->avoid->probe_result[i] == 0) {
            if (camera->avoid->unk18[i] == 0) {
                camera->avoid->unk18[i] = func_8001211C();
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
