#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1EB2840.h"
#include "core2/1EB2C90.h"
#include "core2/1EB2EF0.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECBCC0.h"
#include "ml/spline.h"
#include "ca/dbfunc.h"
#include "core1/1E32FE0.h"
#include "core2/1E691A0.h"
#include "core2/1E7EE40.h"
#include "core2/1E80A70.h"
#include "core2/1ECE0B0.h"
#include "core2/1EE92B0.h"
#include "nc/pod.h"
#include "pl/camera.h"

// The dialog camera object.
typedef struct PodDialog {
    /* 0x000 */ f32 range[2][4];    // bounding box of each participant: top, two widths, bottom
    /* 0x020 */ f32 radius[2];
    /* 0x028 */ f32 position[2][3]; // of each participant
    /* 0x040 */ f32 rotation[2][3];
    /* 0x058 */ f32 path[10][3];
    /* 0x0D0 */ f32 path_rot[10][3];
    /* 0x148 */ f32 center[3];
    /* 0x154 */ f32 speed;
    /* 0x158 */ f32 start_pos[3];
    /* 0x164 */ f32 start_rot[3];
    /* 0x170 */ f32 cam_pos[3];
    /* 0x17C */ f32 cam_rot[3];
    /* 0x188 */ f32 look_at[10][3];
    /* 0x200 */ f32 unk200[3];
    /* 0x20C */ f32 progress;
    /* 0x210 */ u8 state;
    /* 0x211 */ s8 shot;
    /* 0x212 */ u8 unk212;
    /* 0x213 */ u8 mode;
    /* 0x214 */ u8 side;
    /* 0x215 */ u8 side_forced;
    /* 0x216 */ u8 moved;
    /* 0x217 */ u8 unk217;
    /* 0x218 */ u8 node;
    /* 0x219 */ u8 pad219[3];
} PodDialog;
extern s32 _ncpod_entrypoint_5(s32, void *, s32, s32, PodDialog *);
typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} PodDialogEntry;
extern s32 func_8009055C_raw(s32, s32);
extern s32 _ncpod_entrypoint_4(void *param_0);
extern s32 func_800BF340(f32 *, f32 *, f32 *, u32, f32);
extern s32 func_800F05F8(f32 *, f32 *, f32 *, f32, f32 *);
void func_80800D10_ncpoddialog(PodDialog *dialog, f32 *cam_pos, f32 *cam_rot);
s32 func_808013C0_ncpoddialog(PodDialog *dialog);
s32 func_80801504_ncpoddialog(PodDialog *dialog);
void func_808017F4_ncpoddialog(PodDialog *dialog, s32 pod);
void func_80801B98_ncpoddialog(PodDialog *dialog);
s32 ncpoddialog_entrypoint_11(s32 shot, s32 mode, s32 query);
s32 func_808015CC_ncpoddialog();
extern void func_8080189C_ncpoddialog(f32 *);
void func_808023B4_ncpoddialog(PodDialog *dialog, s32 pod);

// TU-NOTE: this overlay's .data is defined here in C; values are taken from the ROM.
// Camera offsets (x, y, z) per framing step: 1/2 shift x, 3/4 shift y, 5/6 zoom z.
PodDialogEntry D_80802A40_ncpoddialog[8] ={0.0f, 0.0f,    0.0f, 5.0f, 0.0f,   0.0f,  -5.0f, 0.0f,
                                            0.0f, 0.0f,    5.0f, 0.0f, 0.0f,   -5.0f, 0.0f,  0.0f,
                                            0.0f, -2e+01f, 0.0f, 0.0f, 2e+01f, 0.0f,  0.0f,  0.0f};

// Writes the aim point of participant idx (position plus a height offset) to out.
void func_80800000_ncpoddialog(PodDialog *dialog, s32 idx, f32 *out)
{
    ml_vec3f_copy(out, dialog->position[idx]);
    out[1] += dialog->range[idx][3];
    out[1] += 0.5f * (dialog->range[idx][0] - dialog->range[idx][3]);
}

void func_8080008C_ncpoddialog(PodDialog *dialog)
{
    f32 angle;
    angle = func_800F1DCC(func_800F1DF4(dialog->position[0], dialog->position[1]), dialog->rotation[0][1]);
    if (angle < -90.0f || angle > 90.0f)
        angle = -angle;
    if (angle > 0.0f)
        dialog->side = 1;
    else
        dialog->side = 0;
}

// Projects a world point to screen coordinates (20 degree FOV) within the screen rect.
s32 func_80800128_ncpoddialog(f32 *point, f32 *out, f32 *cam_pos, f32 *cam_rot, s32 *rect)
{
    f32 view[3];
    f32 focal;
    f32 inv_depth;
    f32 unk_0[4];
    f32 unk_1[4];
    f32 unk_2[4][4];
    f32 fov_scale;
    f32 unk_3[4][4];

    fov_scale = 1.0f / func_800139F8(20.0f);
    func_800D93A0(unk_0, cam_rot);
    func_800D965C(unk_0, unk_2);
    func_800D9624(unk_1, unk_0);
    func_800D965C(unk_1, unk_3);
    ml_getdiff_vec3f(view, point, cam_pos);
    func_800F23D0(unk_3, view, view);
    focal = (f32) (rect[3] - rect[1]) * fov_scale * 0.5f;
    inv_depth = 1.0f / view[2];
    out[0] = (f32) (rect[2] - rect[0]) * 0.5f - view[0] * focal * inv_depth;
    out[1] = (f32) (rect[3] - rect[1]) * 0.5f + view[1] * focal * inv_depth;
    out[0] += (f32) rect[0];
    out[1] += (f32) rect[1];
    if (view[2] > 0.0f || out[0] < (f32) rect[0] || (f32) rect[0] < out[0] ||
        out[1] < (f32) rect[1] || (f32) rect[3] < out[1]) {
        return 0;
    }
    return 1;
}

// Sets the state and (for state 2) rebuilds the shot: positions, framing and validity checks.
s32 func_80800338_ncpoddialog(PodDialog *dialog, s32 pod, s32 state)
{
    s32 los_ok;
    s32 path_ok;

    dialog->state = state;
    if (dialog->state == 2) {
        if (dialog->side_forced == 0) {
            func_8080008C_ncpoddialog(dialog);
        }
        dialog->speed = 0;
        switch (dialog->mode) {
            case 1:
                dialog->progress = 1.0f;
                break;
            case 0:
            case 2:
                dialog->progress = 0.0f;
        }
        func_808017F4_ncpoddialog(dialog, pod);
        if (dialog->shot != 0 && dialog->shot != 1) {
            func_80800D10_ncpoddialog(dialog, dialog->path[9], dialog->path_rot[9]);
        }
        func_80801B98_ncpoddialog(dialog);
        los_ok = func_808013C0_ncpoddialog(dialog);
        path_ok = func_80801504_ncpoddialog(dialog);
        if (dialog->shot == 9) {
        } else if (dialog->unk212 && dialog->shot == 8 && los_ok == 0) {
            if (_ncpod_entrypoint_5(pod, func_80110024(pod), 0xAC, dialog->shot, dialog) != 5) {
                path_ok = _ncpod_entrypoint_5(pod, func_80110024(pod), 0x58, dialog->shot, NULL);
                if (path_ok == 4) {
                    return path_ok;
                }
                dialog->unk212 = 0;
                func_80800338_ncpoddialog(dialog, pod, 1);
                return 3;
            }
            dialog->shot = 9;
            dialog->unk212 = 1;
            func_80800338_ncpoddialog(dialog, pod, 2);
        } else {
            switch (dialog->mode) {
                case 0:
                case 2:
                    if (path_ok == 0) {
                        dialog->mode = 1;
                        func_80800338_ncpoddialog(dialog, pod, 2);
                        return 3;
                    }
                case 1:
                    if (los_ok == 0) {
                        if (dialog->shot != 2 && dialog->shot != 6) {
                            dialog->shot = 8;
                        } else {
                            dialog->shot = 4;
                        }
                        dialog->unk212 = 1;
                        func_80800338_ncpoddialog(dialog, pod, 2);
                        return 3;
                    }
                    ml_vec3f_copy(dialog->unk200, dialog->look_at[9]);
            }
        }
    }
    return 3;
}

// Projects a point and grows the screen bounds; returns 2 if first point, 1 if grown, else 0.
s32 func_80800584_ncpoddialog(f32 *point, f32 *bounds_min, f32 *bounds_max, f32 *cam_pos, f32 *cam_rot,
                              s32 unused, s32 *has_bounds, s32 *rect)
{
    f32 screen[2];
    s32 changed = 0;
    func_80800128_ncpoddialog(point, screen, cam_pos, cam_rot, rect);
    if (!*has_bounds) {
        bounds_min[0] = screen[0];
        bounds_min[1] = screen[1];
        bounds_max[0] = screen[0];
        bounds_max[1] = screen[1];
        *has_bounds = 1;
        changed = 2;
    } else {
        if (screen[0] < bounds_min[0]) {
            bounds_min[0] = screen[0];
            changed = 1;
        }
        if (bounds_max[0] < screen[0]) {
            bounds_max[0] = screen[0];
            changed = 1;
        }
        if (screen[1] < bounds_min[1]) {
            bounds_min[1] = screen[1];
            changed = 1;
        }
        if (bounds_max[1] < screen[1]) {
            bounds_max[1] = screen[1];
            changed = 1;
        }
    }
    return changed;
}

// Returns 1 if the current shot frames participant B.
s32 func_80800698_ncpoddialog(dialog)
PodDialog *dialog;
{

switch (dialog->shot - 2) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 6:
    case 7:
        return 1;
}

return 0;

}

// Returns 1 if the current shot frames participant A.
int func_808006D4_ncpoddialog(dialog)
PodDialog *dialog;
{
    switch (dialog->shot - 2) {
        case 0:
        case 1:
        case 2:
        case 4:
        case 6:
        case 7:
            return 1;
    }

return 0;
}

// Projects the 8 corners of each framed participant's bounding box and accumulates the
// screen-space min/max.
void func_80800710_ncpoddialog(PodDialog *dialog, f32 *bounds_min, f32 *bounds_max, f32 *cam_pos, f32 *cam_rot,
                               s32 unused, s32 *rect)
{
    f32 center[3];
    f32 corner[3];
    s32 sx;
    s32 sy;
    s32 sz;
    s32 has_bounds;
    f32 half_a[3];
    f32 rot_b[3];
    f32 pos_b[3];
    f32 half_b[3];

    has_bounds = 0;

if (func_808006D4_ncpoddialog(dialog)) {
    half_a[1] = (dialog->range[0][0] - dialog->range[0][3]) * 0.5f;
    half_a[0] = dialog->range[0][1] * 0.5f;
    half_a[2] = dialog->range[0][2] * 0.5f;
    center[0] = 0.0f;
    center[1] = dialog->range[0][3] + half_a[1];
    center[2] = 0.0f;
    func_800EF5A0(center, dialog->rotation[0], center[0], center[1], center[2]);
    ml_vec3f_add(center, dialog->position[0]);
    for (sx = -1; sx < 2; sx += 2) {
        for (sy = -1; sy < 2; sy += 2) {
            for (sz = -1; sz < 2; sz += 2) {
                func_800EF5A0(corner, dialog->rotation[0], half_a[0] * sx, half_a[1] * sy,
                              half_a[2] * sz);
                ml_vec3f_add(corner, center);
                func_80800584_ncpoddialog(corner, bounds_min, bounds_max, cam_pos, cam_rot, unused,
                                          &has_bounds, rect);
            }
        }
    }
}

if (func_80800698_ncpoddialog(dialog)) {
    half_b[1] = (dialog->range[1][0] - dialog->range[1][3]) * 0.5f;
    half_b[0] = dialog->range[1][1] * 0.5f;
    half_b[2] = dialog->range[1][2] * 0.5f;
    center[0] = 0.0f;
    center[1] = dialog->range[1][3] + half_b[1];
    center[2] = 0.0f;
    ml_vec3f_copy(rot_b, dialog->rotation[1]);
    rot_b[0] = 0.0f;
    func_800EF5A0(center, rot_b, center[0], center[1], center[2]);
    ml_vec3f_copy(pos_b, dialog->position[1]);
    ml_vec3f_add(center, pos_b);
    for (sx = -1; sx < 2; sx += 2) {
        for (sy = -1; sy < 2; sy += 2) {
            for (sz = -1; sz < 2; sz += 2) {
                func_800EF5A0(corner, rot_b, half_b[0] * sx, half_b[1] * sy,
                              half_b[2] * sz);
                ml_vec3f_add(corner, center);
                func_80800584_ncpoddialog(corner, bounds_min, bounds_max, cam_pos, cam_rot, unused,
                                          &has_bounds, rect);
            }
        }
    }
}

}

// Rotates the offset (dx, dy, dz) by rot and adds it to cam_pos.
void func_80800A98_ncpoddialog(f32 *cam_pos, f32 *rot, f32 dx, f32 dy, f32 dz)
{
    f32 offset[3];
    ml_vec3f_assign_value(offset, dx, dy, dz);
    func_800EF9A8(offset, offset, rot[2]);
    func_800EF8BC(offset, offset, rot[0]);
    func_800EF934(offset, offset, rot[1]);
    ml_vec3f_add(cam_pos, offset);
}

// Moves the camera by offset idx (D_80802A40) and measures the projected boxes.
// For idx 5/6 returns 0 if the bounds come within 20 px of the rect edge.
s32 func_80800B28_ncpoddialog(PodDialog *dialog, f32 *cam_pos, f32 *cam_rot, s32 *rect, s32 idx, f32 *center,
                              f32 *size)
{
    f32 max[2];
    f32 min[2];

    func_80800A98_ncpoddialog(cam_pos, cam_rot, D_80802A40_ncpoddialog[idx].unk0,
                              D_80802A40_ncpoddialog[idx].unk4, D_80802A40_ncpoddialog[idx].unk8);
    func_80800710_ncpoddialog(dialog, max, min, cam_pos, cam_rot, 0, rect);
    size[0] = max[0] - min[0];
    size[1] = max[1] - min[1];
    center[0] = min[0] + size[0] * 0.5f;
    center[1] = min[1] + size[1] * 0.5f;

switch (idx) {
    case 5:
    case 6:
        if (min[0] < rect[0] + 20 || rect[2] - 20 < min[0] || min[1] < rect[1] + 20 ||
            rect[3] - 20 < min[1]) {
            return 0;
        }
        if (max[0] < rect[0] + 20 || rect[2] - 20 < max[0] || max[1] < rect[1] + 20 ||
            rect[3] - 20 < max[1]) {
            return 0;
        }
        break;
}

return 1;
}

// Refines the framing: centre horizontally (offsets 1/2), centre vertically (3/4), then
// zoom (5/6), each in at most 10 steps.
void func_80800D10_ncpoddialog(PodDialog *dialog, f32 *cam_pos, f32 *cam_rot)
{
    f32 size[2];
    f32 center[2];
    s32 rect[4];
    f32 target;
    s32 rect_cx;
    s32 steps = 0;

    func_800A8A04(0, &rect[0], &rect[1], &rect[2], &rect[3]);
    rect[1] = 28;
    rect[3] = 200;
    rect_cx = (f32) rect[0] + (f32) rect[2] * 0.5f;
    func_80800B28_ncpoddialog(dialog, cam_pos, cam_rot, rect, 0, center, size);

if (dialog->shot != 8 && dialog->shot != 9) {
    target = rect_cx;
    while (target < center[0] && steps != 10) {
        steps++;
        func_80800B28_ncpoddialog(dialog, cam_pos, cam_rot, rect, 1, center, size);
    }
    steps = 0;
    while (center[0] < target && steps != 10) {
        steps++;
        func_80800B28_ncpoddialog(dialog, cam_pos, cam_rot, rect, 2, center, size);
    }
    steps = 0;
    // Matching: steps + 0x72 (not the literal) makes IDO convert int to float at runtime.
    target = steps + 0x72;
    while (center[1] < target && steps != 10) {
        steps++;
        func_80800B28_ncpoddialog(dialog, cam_pos, cam_rot, rect, 3, center, size);
    }
    steps = 0;
    while (target < center[1] && steps != 10) {
        steps++;
        func_80800B28_ncpoddialog(dialog, cam_pos, cam_rot, rect, 4, center, size);
    }
    steps = 0;
}

if (!dialog->unk217) {
    while (func_80800B28_ncpoddialog(dialog, cam_pos, cam_rot, rect, 5, center, size) &&
           steps < 10) {
        steps++;
    }
    steps = 0;
}

while (!func_80800B28_ncpoddialog(dialog, cam_pos, cam_rot, rect, 6, center, size) &&
       steps < 10) {
    steps++;
}

}

s32 func_80801058_ncpoddialog(PodDialog *dialog, s32 pod)
{
    if (dialog->unk212) {
        dialog->unk212 = 0;
        return func_80800338_ncpoddialog(dialog, pod, 2);
    }

return 3;
}

PodDialog *ncpoddialog_entrypoint_0(s16 handle)
{
    return func_8001B798(handle);
}

// Matching: '| 0', '& 0xFFFFFFFFu' and the pod_copy temporary are needed for the match.
int ncpoddialog_entrypoint_1(handle, pod)
s16 handle;
s32 pod;
{
    PodDialog *dialog;
    s32 pod_copy;
    u32 result;
    dialog = ncpoddialog_entrypoint_0(handle);
    result = func_80801058_ncpoddialog((u32) dialog | 0, pod);

if (4 == result) {
    return result;
}

if ((dialog->state != 1) && (dialog->state == 2)) {
    pod_copy = pod;
    result = func_808015CC_ncpoddialog((u32) dialog & 0xFFFFFFFFu, pod_copy, dialog);
    if (4 == result) {
        return result;
    }
}

return result;
}

// Creates and resets the dialog camera state; returns its handle.
int ncpoddialog_entrypoint_2(void)
{
    s16 handle;
    PodDialog *dialog;
    s32 i;
    s32 j;
    f32 *radius;

    handle = func_8001B668(0, sizeof(PodDialog));
    dialog = ncpoddialog_entrypoint_0(handle);
    dialog->state = 1;
    for (i = 0; i != 10; i++) {
        ml_vec3f_clear(dialog->path[i]);
        ml_vec3f_clear(dialog->path_rot[i]);
        ml_vec3f_clear(dialog->look_at[i]);
    }
    dialog->progress = 0.0f;
    ml_vec3f_clear(dialog->center);
    dialog->speed = 0.0f;
    dialog->shot = -1;
    dialog->unk212 = 0;
    dialog->mode = 0;
    dialog->side = 0;
    dialog->side_forced = 0;
    dialog->unk217 = 0;
    ml_vec3f_clear(dialog->cam_pos);
    ml_vec3f_clear(dialog->cam_rot);
    ml_vec3f_clear(dialog->unk200);
    for (j = 0; j != 2; j++) {
        ml_vec3f_clear(dialog->position[j]);
        ml_vec3f_clear(dialog->rotation[j]);
        radius = &dialog->radius[j];
        dialog->range[j][1] = 0.0f;
        dialog->range[j][2] = 0.0f;
        dialog->range[j][3] = 0.0f;
        dialog->range[j][0] = 0.0f;
        *radius = 0.0f;
    }
    return handle;
}

// Reads the current camera position and rotation.
// Matching: no return statement here (needed for the match).
int func_808012A0_ncpoddialog(s32 camera, f32 *pos, f32 *rot)
{
    if (func_800F690C(camera) || func_800F693C(camera)) {
        _plcamera_entrypoint_14(camera, pos, rot);
    } else {
        func_8010FFB0(func_800F5EF8(camera), pos, rot);
    }
}

void func_80801310_ncpoddialog(PodDialog *dialog, s32 pod)
{
    f32 cam_rot[3];
    func_808012A0_ncpoddialog(_ncpod_entrypoint_4(func_80110024(pod)), dialog->start_pos,
                              dialog->start_rot);
    ml_vec3f_copy(dialog->unk200, dialog->start_pos);
    ml_vec3f_copy(cam_rot, dialog->start_rot);
    ml_translateAngleDist_3D(dialog->unk200, -cam_rot[0], cam_rot[1], -5e+02f);
}

// Matching: no return statement here; the result stays in v0.
s32 ncpoddialog_entrypoint_3(handle)
s16 handle;
{
    func_8001B754(handle);
}

// Returns 1 if the line from the camera to each framed participant is clear of map geometry.
s32 func_808013C0_ncpoddialog(PodDialog *dialog)
{
    Vec3f hit;
    Vec3f target_pos;
    Vec3f cam_pos;
    s32 clear = 1;

    if (func_808006D4_ncpoddialog(dialog)) {
        func_80800000_ncpoddialog(dialog, 0, target_pos.f);
        ml_vec3f_copy(cam_pos.f, dialog->path[9]);
        if (func_800BF340(cam_pos.f, target_pos.f, hit.f, 0x860020, 30.0f))
            clear = 0;
        else if (func_800BF340(target_pos.f, cam_pos.f, hit.f, 0x860020, 30.0f))
            clear = 0;
    }
    if (func_80800698_ncpoddialog(dialog)) {
        func_80800000_ncpoddialog(dialog, 1, target_pos.f);
        ml_vec3f_copy(cam_pos.f, dialog->path[9]);
        if (func_800BF340(cam_pos.f, target_pos.f, hit.f, 0x860020, 30.0f))
            clear = 0;
        else if (func_800BF340(target_pos.f, cam_pos.f, hit.f, 0x860020, 30.0f))
            clear = 0;
    }
    return clear;
}

// Returns 1 if every segment of the 10-point camera path is clear of map geometry.
s32 func_80801504_ncpoddialog(PodDialog *dialog)
{
    f32 hit[3];
    f32 next[3];
    s32 i;
    s32 clear;

    clear = 1;
    for (i = 0; i < 9; i++) {
        ml_vec3f_copy(next, dialog->path[i + 1]);
        if (func_800BF340(dialog->path[i], next, hit, 0x860020, 30.0f))
            clear = 0;
    }
    return clear;
}

// Advances the camera along the 10-point path with eased speed (slow at both ends).
s32 func_808015CC_ncpoddialog(dialog, pod)
PodDialog *dialog;
s32 pod;
{
    f32 edge_speed;
    f32 cruise_speed;
    f32 (*path)[3];

    switch (dialog->mode) {
        case 2:
            edge_speed = 10.0f;
            cruise_speed = 20.0f;
            break;
        case 0:
            edge_speed = 125.0f;
            cruise_speed = 500.0f;
            break;
        case 1:
            cruise_speed = edge_speed = 5000.0f;
    }
    if (dialog->progress < 0.15f) {
        dialog->speed =
            ml_map_f(dialog->progress, 0.0f, 0.15f, edge_speed, cruise_speed);
    } else if (dialog->progress > 0.85f) {
        dialog->speed =
            ml_map_f(dialog->progress, 0.85f, 1.0, cruise_speed, edge_speed);

}
if (dialog->progress < 1.0f) {
    if (dialog->mode == 1) {
        dialog->progress = 1.0f;
        path = dialog->path;
    } else {

path = dialog->path;
dialog->progress = _mlspline_entrypoint_13(10, path, dialog->progress,
                                                     dialog->speed * time_getDelta(),
                                                     1.0f, _mlspline_entrypoint_8);
}
}
else
{
    dialog->progress = 1.0f;
    if (_ncpod_entrypoint_5(pod, func_80110024(pod), 0x58, dialog->shot, NULL) ==
        4) {
        return 4;
    }
    func_80800338_ncpoddialog(dialog, pod, 1);
    path = dialog->path;
}
_mlspline_entrypoint_4(dialog->progress, 10, path, dialog->cam_pos);
_mlspline_entrypoint_4(dialog->progress, 10, dialog->path_rot,
                       dialog->cam_rot);
_ncpod_entrypoint_8(func_80110024(pod), dialog->cam_pos, dialog->cam_rot);
_ncpod_entrypoint_9(func_80110024(pod), 40.0f);
return 0;
}

// Builds the shot targets, stores the current camera pose as the path start and sets yaw/pitch.
void func_808017F4_ncpoddialog(PodDialog *dialog, s32 pod)
{
    s32 camera;
    camera = _ncpod_entrypoint_4(func_80110024(pod));
    func_808023B4_ncpoddialog(dialog, pod);
    func_808012A0_ncpoddialog(camera, dialog->path[0], dialog->path_rot[0]);
    dialog->path_rot[0][0] = ml_normalizeAngle_f(dialog->path_rot[0][0]);
    dialog->path_rot[0][1] = ml_normalizeAngle_f(dialog->path_rot[0][1]);
    dialog->path_rot[9][1] = ml_normalizeAngle_f(func_800F1DF4(dialog->center, dialog->path[9]));
    dialog->path_rot[9][0] = ml_normalizeAngle_f(-func_800F1828(dialog->center, dialog->path[9]));
}

// Fills entries 1..8 by linear interpolation between the end angles, taking the short way round.
void func_8080189C_ncpoddialog(angles) f32 *angles;
{
    s32 i;
    if (angles[9] + 178.0f <= angles[0]) {
        angles[0] -= 360.0f;
    }
    if (angles[0] + 178.0f <= angles[9]) {
        angles[9] -= 360.0f;
    }
    for (i = 1; i < 9; i++) {
        angles[i] = angles[0] * ((f32) (9 - i) * 0.11111111f) +
                           angles[9] * ((f32) i * 0.11111111f);
    }
}

// Fills entries 1..8 by interpolating between the first and last value.
void func_80801A30_ncpoddialog(f32 *values)
{
    s32 i;
    for (i = 1; i < 9; i++) {
        values[i] = ml_map_f(i, 0.0f, 9.0f, values[0], values[9]);
    }
}

// Places path points 1..8 on an arc around center from interpolated angle and distance.
void func_80801AC0_ncpoddialog(f32 (*path)[3], f32 *angles, f32 *dists, f32 *center)
{
    s32 i;
    for (i = 1; i < 9; i++) {
        ml_vec3f_getVecFromYaw(path[i], angles[i], dists[i]);
        ml_vec3f_add(path[i], center);
        path[i][1] = ml_map_f(
            (f32) i, 0.0f, 9.0f, path[0][1], path[9][1]);
    }
}

// Fills in the 10-point path, the look-at points and the rotations between first and last entry.
void func_80801B98_ncpoddialog(PodDialog *dialog)
{
    f32 angs[10];
    f32 dists[10];
    f32 pts[10][3];
    f32 end_dist;
    s32 i;
    s32 j;

    angs[0] = ml_normalizeAngle_f(func_800F1DF4(dialog->center, dialog->path[0]));
    angs[9] = ml_normalizeAngle_f(func_800F1DF4(dialog->center, dialog->path[9]));
    func_8080189C_ncpoddialog(angs);
    dists[0] = func_800EFB8C(dialog->path[0], dialog->center);
    dists[9] = func_800EFB8C(dialog->path[9], dialog->center);
    func_80801A30_ncpoddialog(dists);
    func_80801AC0_ncpoddialog(dialog->path, angs, dists, dialog->center);
    end_dist = ml_vec3f_distance(dialog->path[9], dialog->center);
    ml_vec3f_copy(pts[0], dialog->unk200);
    ml_vec3f_copy(pts[9], dialog->path[9]);
    ml_translateAngleDist_3D(pts[9], -dialog->path_rot[9][0], dialog->path_rot[9][1], -end_dist);
    for (i = 1; i < 9; i++) {
        for (j = 0; j < 3; j++) {
            pts[i][j] = ml_map_f(i, 0.0f, 9.0f, pts[0][j], pts[9][j]);
        }
    }
    for (i = 0; i < 10; i++) {
        ml_vec3f_copy(dialog->look_at[i], pts[i]);
    }
    for (i = 1; i < 9; i++) {
        dialog->path_rot[i][1] = ml_normalizeAngle_f(func_800F1DF4(pts[i], dialog->path[i]));
        dialog->path_rot[i][0] = ml_normalizeAngle_f(-func_800F1828(pts[i], dialog->path[i]));
        dialog->path_rot[i][2] = 0.0f;
    }
    func_800F0EF0(10, dialog->path_rot[0]);
}

// Close-up shot of participant idx (shots 3 and 5).
void func_80801DB8_ncpoddialog(PodDialog *dialog, s32 idx, f32 angle)
{
    f32 dist;
    func_80800000_ncpoddialog(dialog, idx, dialog->center);
    angle += dialog->rotation[idx][1];
    dist = dialog->range[idx][0] - dialog->range[idx][3];
    if (dist < dialog->range[idx][1]) {
        dist = dialog->range[idx][1];
    }
    if (dist < dialog->range[idx][2]) {
        dist = dialog->range[idx][2];
    }
    ml_vec3f_getVecFromYaw(dialog->path[9], angle, dist);
    ml_vec3f_add(dialog->path[9], dialog->center);
    dialog->path[9][1] = dialog->center[1];
}

// Side two-shot (shots 2 and 6).
void func_80801E78_ncpoddialog(PodDialog *dialog, s32 idx, s32 flip)
{
    f32 offset[3];
    f32 *cam_pos;
    f32 angle;
    cam_pos = dialog->path[9];
    func_80800000_ncpoddialog(dialog, 1 - idx, cam_pos);
    func_80800000_ncpoddialog(dialog, idx, dialog->center);
    dialog->path[9][1] += dialog->center[1];
    dialog->path[9][1] *= 0.5f;
    dialog->center[1] = dialog->path[9][1];
    angle = func_800F1DF4(dialog->center, cam_pos);
    if (flip)
        angle += 90.0f;
    else
        angle -= 90.0f;
    ml_vec3f_getVecFromYaw(offset, angle, dialog->radius[1 - idx]);
    ml_vec3f_add(cam_pos, offset);
    ml_getdiff_vec3f(offset, cam_pos, dialog->center);
    ml_vec3f_apply_scale(offset, 0.5f);
    ml_vec3f_add(cam_pos, offset);
}

// Over-the-shoulder shot (shot 4).
void func_80801F88_ncpoddialog(PodDialog *dialog, f32 angle_offset)
{
    f32 angle;
    f32 *cam_pos;
    f32 pos_b[3];
    f32 unk_0[3];

    func_80800000_ncpoddialog(dialog, 1, pos_b);
    ml_vec3f_sum(unk_0, dialog->position[0], pos_b);
    ml_vec3f_apply_scale(unk_0, 0.5f);
    angle = func_800F1DF4(dialog->position[0], pos_b);
    func_800F1828(dialog->position[0], pos_b);
    angle += angle_offset;
    cam_pos = dialog->path[9];
    func_800EEC30(cam_pos, 0.0f, angle, 500.0f);
    ml_vec3f_scaled_sum(dialog->center, unk_0, cam_pos, -0.1f);
    ml_vec3f_add(cam_pos, unk_0);
}

// Swings the camera around a participant's sphere when it would block the line to the focus point.
void func_80802048_ncpoddialog(PodDialog *dialog, f32 *focus, f32 *cam_pos, f32 *sphere_pos, f32 radius)
{
    f32 saved_y;
    f32 cam_dist;
    f32 sphere_dist;
    f32 sphere_angle;
    f32 cam_angle;
    f32 half_angle;
    s32 in_cone;
    Vec3f edge_b;
    Vec3f edge_a;
    s32 plus_side;
    s32 iter;
    s32 turn;
    f32 min_dist;
    f32 unk_0;
    f32 hit_t;
    s32 hit;
    Vec3f ray_end;

    saved_y = cam_pos[1];
    radius *= 0.75f;
    if (radius < 5.0f) {
        return;
    }
    cam_dist = func_800EFB8C(focus, cam_pos);
    if (cam_dist < func_800EFB8C(focus, sphere_pos) - radius) {
        return;
    }
    sphere_dist = func_800EFB8C(focus, sphere_pos);
    sphere_angle = func_800F1DF4(focus, sphere_pos);
    cam_angle = func_800F1DF4(focus, cam_pos);
    ml_vec3f_getVecFromYaw(edge_a.f, sphere_angle + 90.0f, radius);
    ml_vec3f_copy(edge_b.f, edge_a.f);
    ml_vec3f_add(edge_a.f, sphere_pos);
    ml_getdiff_vec3f(edge_b.f, sphere_pos, edge_b.f);
    half_angle = func_800F2094(func_800F1DF4(focus, edge_a.f), sphere_angle);
    in_cone = func_800F20BC(cam_angle, sphere_angle, half_angle);
    if (in_cone) {
        min_dist = radius * 0.5f + sphere_dist;
        if (cam_dist < min_dist) {
            cam_dist = min_dist;
        }
        unk_0 = half_angle * 0.5f;
        plus_side = func_800F20BC(cam_angle, unk_0 + sphere_angle, unk_0);
        if (plus_side) {
            cam_angle = sphere_angle + half_angle;
        } else {
            cam_angle = sphere_angle - half_angle;
        }
        ml_vec3f_getVecFromYaw(cam_pos, cam_angle, cam_dist);
        ml_vec3f_add(cam_pos, focus);
        ml_getdiff_vec3f(ray_end.f, cam_pos, focus);
        hit = 1;
        iter = 0;
        while (hit && iter++ < 5) {
            hit = func_800F05F8(focus, ray_end.f, sphere_pos, radius, &hit_t);

if (hit && hit_t < 1.0f) {
    turn = half_angle < 0.0f ? -5 : 5;
    cam_angle += turn;
    ml_vec3f_getVecFromYaw(ray_end.f, cam_angle, cam_dist);
}

}
ml_vec3f_getVecFromYaw(cam_pos, cam_angle, cam_dist);
ml_vec3f_add(cam_pos, focus);
}
cam_pos[1] = saved_y;
}

// Applies the sphere clearance for each participant, depending on the shot type.
void func_8080230C_ncpoddialog(PodDialog *dialog, f32 *focus, f32 *cam_pos)
{
    s8 shot;

    shot = dialog->shot;
    if (shot == 4 || shot == 5 || shot == 6 || shot == 8) {
        func_80802048_ncpoddialog(dialog, focus, cam_pos, dialog->position[0],
                                  dialog->radius[0]);
        shot = dialog->shot;
    }
    if (shot == 2 || shot == 3 || shot == 4 || shot == 8) {
        func_80802048_ncpoddialog(dialog, focus, cam_pos, dialog->position[1],
                                  dialog->radius[1]);
    }
}

// Computes the camera position and look-at point for the current shot type.
void func_808023B4_ncpoddialog(PodDialog *dialog, s32 pod)
{
    s32 mirror;
    Vec3f cam_pos;
    Vec3f cam_rot;
    Vec3f pos_a;
    Vec3f fixed_pos_a;
    Vec3f unk_0;

    mirror = 0;
    if (dialog->side == 1) {
        mirror = 1;
    }
    switch (dialog->shot) {
        case 0:
        case 1:
            ml_vec3f_copy(dialog->path[9], dialog->start_pos);
            func_800EEC30(dialog->center, -dialog->start_rot[0],
                          dialog->start_rot[1], 500.0f);
            ml_vec3f_add(dialog->center, dialog->start_pos);
            break;
        case 4:
            func_80801F88_ncpoddialog(dialog, (f32) (mirror ? -90 : 90));
            break;
        case 2:
            func_80801E78_ncpoddialog(dialog, 0, 1 - mirror);
            break;
        case 6:
            func_80801E78_ncpoddialog(dialog, 1, mirror);
            break;
        case 5:
            func_80801DB8_ncpoddialog(dialog, 1, (f32) (mirror ? 10 : -10));
            break;
        case 3:
            func_80801DB8_ncpoddialog(dialog, 0, (f32) (mirror ? -10 : 10));
            break;
        case 8:
            ml_vec3f_copy(cam_pos.f, dialog->start_pos);
            ml_vec3f_copy(cam_rot.f, dialog->start_rot);
            func_80800000_ncpoddialog(dialog, 0, pos_a.f);
            func_80800000_ncpoddialog(dialog, 1, dialog->center);
            ml_vec3f_add(dialog->center, pos_a.f);
            ml_vec3f_apply_scale(dialog->center, 0.5f);
            ml_getdiff_vec3f(dialog->path[9], dialog->center, cam_pos.f);
            ml_vec3f_set_length(dialog->path[9], 250.0f);
            ml_vec3f_add(dialog->path[9], cam_pos.f);
            func_800EEC30(dialog->look_at[0], -dialog->path_rot[0][0],
                          dialog->path_rot[0][1], -200.0f);
            ml_vec3f_add(dialog->look_at[0], dialog->path[0]);
            ml_vec3f_copy(dialog->unk200, dialog->look_at[0]);
            break;
        case 9:
            func_80800000_ncpoddialog(dialog, 0, fixed_pos_a.f);
            func_80800000_ncpoddialog(dialog, 1, dialog->center);
            ml_vec3f_add(dialog->center, fixed_pos_a.f);
            ml_vec3f_apply_scale(dialog->center, 0.5f);
            func_800A5800(dialog->node);
            _cadbfunc_entrypoint_0(dialog->path[9]);
            _cadbfunc_entrypoint_2(unk_0.f);
            break;
        default:
            break;
    }
    func_8080230C_ncpoddialog(dialog, dialog->center, dialog->path[9]);
}

// Stores the new bounding box of participant idx if a value changed by more than 10.
void ncpoddialog_entrypoint_4(PodDialog *dialog, s32 idx, f32 *new_range)
{
    s32 i;
    s32 changed = 0;

    for (i = 0; i < 4; i++) {
        if (new_range[i] + 10.0f < dialog->range[idx][i] ||
            dialog->range[idx][i] < new_range[i] - 10.0f) {
            dialog->range[idx][i] = new_range[i];
            changed = 1;
        }
    }
    if (changed) {
        dialog->radius[idx] = dialog->range[idx][2] < dialog->range[idx][1]
                                        ? dialog->range[idx][1]
                                        : dialog->range[idx][2];
        dialog->moved = 1;
    }
}

// Stores the position of participant idx if it moved by more than 10.
void ncpoddialog_entrypoint_5(PodDialog *dialog, s32 idx, f32 *pos)
{
    if (!ml_vec3f_is_within_range(dialog->position[idx], pos, 10.0f)) {
        ml_vec3f_copy(dialog->position[idx], pos);
        dialog->moved = 1;
    }
}

// Stores the rotation of participant idx.
void ncpoddialog_entrypoint_6(PodDialog *dialog, s32 idx, f32 *rot)
{
    ml_vec3f_copy(dialog->rotation[idx], rot);
}

// side < 0: choose the side automatically; otherwise force it (0 or 1).
void ncpoddialog_entrypoint_7(PodDialog *dialog, s32 side)
{
    if (side >= 0) {
        dialog->side_forced = 1;
        if (side == 0) {
            dialog->side = 0;
            return;
        }
        dialog->side = 1;
        return;
    }
    dialog->side_forced = 0;
}

// Sets the camera-database node used by shot 9.
int ncpoddialog_entrypoint_8(PodDialog *dialog, s32 node)
{
    dialog->node = node;
    return 5;
}

// Switches to a new shot type and tells the player; mode selects the speed profile.
void ncpoddialog_entrypoint_9(PodDialog *dialog, s32 pod, s32 shot, s32 mode)
{
    if (dialog->shot == -1) {
        func_80801310_ncpoddialog(dialog, pod);
    }
    if (shot == dialog->shot && dialog->moved == 0) {
        return;
    }
    dialog->moved = 0;
    dialog->shot = shot;
    dialog->mode = mode;
    func_8009055C_raw(100, (mode << 16) | shot);
    if ((dialog->shot == 0 && dialog->mode == 1) || dialog->shot == 7) {
        if (_ncpod_entrypoint_5(pod, func_80110024(pod), 0x58, dialog->shot, NULL) != 4) {
            func_80800338_ncpoddialog(dialog, pod, 1);
        }
    } else {
        dialog->unk212 = 1;
    }
}

// The argument packs the shot (low 16 bits) and the mode (high 16 bits).
s32 ncpoddialog_entrypoint_10(u32 packed_arg)
{
    u32 packed_copy = packed_arg;
    u32 high_masked = packed_copy & 0xFFFF0000;
    u32 high = high_masked >> 16;
    u32 low = packed_arg & 0xFFFF;
    return ncpoddialog_entrypoint_11(low, high, 1);
}

// query 0: shot is 0 or 7. query 1: mode is 1 and shot is 0 or 1. Returns 1 on a match.
s32 ncpoddialog_entrypoint_11(s32 shot, s32 mode, s32 query)
{
    switch (query) {
        case 0:
            if (shot == 0 || shot == 7) {
                return 1;
            }
            break;
        case 1:
            if (mode == 1 && (shot == 0 || shot == 1)) {
                return 1;
            }
            break;
        default:
            return 0;
    }
    return 0;
}
