#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1EDFED0.h"
#include "ca/dbfunc.h"
#include "core1/1E32FE0.h"
#include "core2/1E7EE40.h"
#include "core2/1EB2840.h"
#include "core2/1EBE020.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDCA30.h"
#include "core2/1EE92B0.h"
#include "gl/introsyncDll.h"
#include "nc/pod.h"
#include "su/baddiefind.h"
#include "su/splinet.h"
#include "su/spline.h"

s32 func_8001B668_raw();
s32 func_800A5800_raw();
s32 ml_vec3f_copy_raw();

extern s32 func_8001B754_raw(s16);
// A pod user camera.
typedef struct {
    /* 0x00 */ s16 spline_handle;
    /* 0x02 */ s16 splinet_handle;
    /* 0x04 */ f32 cam_pos[3];
    /* 0x10 */ f32 cam_rot[3];
    /* 0x1C */ Unk80132ED0 *unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ f32 unk24[3];
    /* 0x30 */ f32 unk30[3];
    /* 0x3C */ f32 target_pos[3];
    /* 0x48 */ s16 unk48;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ f32 fov;
    /* 0x54 */ f32 unk54;
    /* 0x58 */ s16 node_id;
    /* 0x5C */ s32 state;
    /* 0x60 */ u8 kind;
    /* 0x61 */ u8 pad61[1];
    /* 0x62 */ s8 unk62;
    /* 0x63 */ u8 unk63;
    /* 0x64 */ u8 unk64;
    /* 0x65 */ u8 use_intro_sync;
} PodUCam;
extern f32 _suspline_entrypoint_4(void *, s32);
extern void _suspline_entrypoint_9(s32, f32);
extern void *func_8001B798_raw();
extern void _susplinet_entrypoint_16(void *, f32, f32);
extern void _susplinet_entrypoint_0_raw(void *, s32, s32, f32);
extern void *_suspline_entrypoint_10(void *, s32);
extern void *_suspline_entrypoint_11(void *, s32);
extern s32 _susplinet_entrypoint_4(void *, s32);
extern s32 _suspline_entrypoint_2(void *, f32);
extern s32 _susplinet_entrypoint_5(void *, f32);
extern f32 _suspline_entrypoint_6(void *);
s32 ncpoducam_entrypoint_1();
// State change; state 1 picks the node kind and builds the spline.
void func_8080145C_ncpoducam();

// Resets the vectors and sets the default FOV (40).
void func_80800000_ncpoducam(PodUCam *cam)
{
    ml_vec3f_clear(cam->cam_pos);
    ml_vec3f_clear(cam->cam_rot);
    ml_vec3f_clear(cam->unk24);
    ml_vec3f_clear(cam->unk30);
    cam->unk63 = 0;
    cam->fov = 40.0f;
    cam->unk54 = 1.0f;
}

s16 ncpoducam_entrypoint_0(void)
{
    s16 handle;
    PodUCam *cam;

    handle = func_8001B668_raw(0, 0x68);
    cam = ncpoducam_entrypoint_1(handle);
    cam->state = 0;
    cam->unk1C = 0;
    cam->spline_handle = 0;
    cam->splinet_handle = 0;
    ml_vec3f_clear(cam->target_pos);
    ml_vec3f_clear(cam->cam_pos);
    ml_vec3f_clear(cam->cam_rot);
    cam->unk48 = 0;
    cam->unk4C = 0;
    cam->node_id = -1;
    cam->kind = 0xFF;
    cam->unk62 = 0;
    cam->use_intro_sync = func_800E6A00();
    return handle;
}

s32 ncpoducam_entrypoint_1(handle)
s16 handle;
{
    s32 handle_s32 = handle;
    func_8001B798_raw(handle_s32);
}

s32 ncpoducam_entrypoint_2(PodUCam *cam, s32 pod, s32 node_id)
{
    cam->node_id = node_id;
    func_8080145C_ncpoducam(cam, pod, 1);
}

void ncpoducam_entrypoint_3(PodUCam *cam, Unk80132ED0 *actor)
{
    cam->unk1C = actor;
    cam->unk20 = actor->unk12_1;
}

void ncpoducam_entrypoint_4(PodUCam *cam, int flags)
{
    PodUCam *cam_alias;
    cam_alias = cam;
    cam_alias->unk48 = flags;
}

int ncpoducam_entrypoint_5(PodUCam *cam)
{
    return cam->unk48;

}

// Frees the spline objects of the camera.
void func_80800160_ncpoducam(s16 *handles)
{
    if (handles[0] != 0) {
        func_8001B754(handles[0]);
        handles[0] = 0;
    }

if (handles[1] != 0) {
    func_8001B754(handles[1]);
    handles[1] = 0;
}

}

s32 ncpoducam_entrypoint_6(handle)
s16 handle;
{
    s32 cam;

    cam = ncpoducam_entrypoint_1(handle);
    func_80800160_ncpoducam(cam | 0); // Matching: "| 0" is needed for the match.
    return func_8001B754_raw(handle);
}

int func_808001F0_ncpoducam(u16 *actor, u32 actor_id)
{
    s32 ret;

if (actor_id == -1) {
    ret = 0;
} else {

ret = (actor_id == ((u32) actor[9] >> 1));

}
return ret;
}

// Updates the look-at target from the tracked actor (flag 1) or the player (flag 0x40), with optional smoothing (0x400).
int func_8080021C_ncpoducam(PodUCam *cam)
{
    f32 pos[3];
    s16 flags;
    f32 delta_actor[3];
    f32 unk_0[3];
    f32 delta_player[3];
    flags = cam->unk48;
    if (flags & 1) {
        if (func_808001F0_ncpoducam(cam->unk1C, cam->unk20)) {
            func_80103DFC(func_80106790(cam->unk1C), pos);
            if ((cam->unk48 & 0x400) && cam->unk63) {
                ml_getdiff_vec3f(delta_actor, pos, cam->target_pos);
                ml_vec3f_apply_scale(delta_actor, 0.3f);
                ml_vec3f_add(cam->target_pos, delta_actor);
                return 1;
            }
            ml_vec3f_copy(cam->target_pos, pos);
            cam->unk63 = 1;
        }

return 1;
}
if (flags & 0x40) {
    func_800F5BC4(character_getActiveIndex(), unk_0);
    character_getCoords(character_getActiveIndex(), pos);
    ml_vec3f_add(pos, unk_0);

if ((cam->unk48 & 0x400) && cam->unk63) {
    ml_getdiff_vec3f(delta_player, pos, cam->target_pos);
    ml_vec3f_apply_scale(delta_player, 0.3f);
    ml_vec3f_add(cam->target_pos, delta_player);
    return 1;
}

cam->unk63 = 1;
ml_vec3f_copy(cam->target_pos, pos);
return 1;
}
if (flags & 0x80) {
    return 1;
}
return 0;
}

// Kind 6: spline relative to an actor.
void func_808003A8_ncpoducam(cam, unk_arg) PodUCam *cam;
s32 unk_arg;
{
    f32 unk_0[3];
    f32 unk_1[3];
    f32 unk_2[3];
    f32 unk_3[3];
    f32 unk_4[3];
    f32 unk_5[3];
    Actor *actor;
    SplineMemory *spline;
    s32 actor_id;

    spline = func_8001B798(cam->spline_handle);
    _suspline_entrypoint_3(spline, 0, unk_3);
    _suspline_entrypoint_3(spline, 2, unk_4);
    _suspline_entrypoint_3(spline, 1, unk_5);

if (cam->unk48 & 8) {
    if (func_808001F0_ncpoducam(cam->unk1C, cam->unk20)) {
        actor = (Actor *) func_80106790(cam->unk1C);
    } else {
        actor = NULL;
    }
} else {

func_800A5800_raw(cam->node_id);
_cadbfunc_entrypoint_24(&actor_id);
actor = _subaddiefind_entrypoint_12(actor_id);

}
if (actor) {
    if (!(cam->unk48 & 0x400) || !cam->unk63) {
        ml_vec3f_copy(cam->unk30, actor->rotation);
        ml_vec3f_copy(cam->unk24, actor->position);
        cam->unk63 = 1;
    } else {

cam->unk30[0] += func_800F1DCC(actor->rotation[0], cam->unk30[0]) * 0.1f;
cam->unk30[1] += func_800F1DCC(actor->rotation[1], cam->unk30[1]) * 0.1f;
cam->unk30[2] += func_800F1DCC(actor->rotation[2], cam->unk30[2]) * 0.1f;
cam->unk24[0] += (actor->position[0] - cam->unk24[0]) * 0.1f;
cam->unk24[1] += (actor->position[1] - cam->unk24[1]) * 0.1f;
cam->unk24[2] += (actor->position[2] - cam->unk24[2]) * 0.1f;
}
}
ml_vec3f_copy(cam->cam_pos, unk_4);
func_800EF6A8(cam->cam_pos, cam->unk30, cam->cam_pos[0],
              cam->cam_pos[1], cam->cam_pos[2]);
ml_vec3f_add(cam->cam_pos, cam->unk24);
if (!(cam->unk48 & 1)) {
    ml_vec3f_copy(unk_0, unk_3);
    func_800EF6A8(unk_0, cam->unk30, unk_0[0], unk_0[1], unk_0[2]);
    ml_vec3f_add(unk_0, cam->unk24);
    ml_vec3f_copy(unk_1, unk_3);
    func_800EF5A0(unk_2, unk_5, 100.0f, 0.0f, 0.0f);
    ml_vec3f_add(unk_1, unk_2);
    func_800EF6A8(unk_1, cam->unk30, unk_1[0], unk_1[1], unk_1[2]);
    ml_vec3f_add(unk_1, cam->unk24);
    cam->cam_rot[2] = ml_normalizeAngle_f(-func_800F1828(unk_0, unk_1));
    cam->cam_rot[0] = -ml_normalizeAngle_f(func_800F1828(unk_0, cam->cam_pos));
    cam->cam_rot[1] = ml_normalizeAngle_f(func_800F1DF4(unk_0, cam->cam_pos));
}
if (func_8080021C_ncpoducam(cam)) {
    func_800F18FC(cam->target_pos, cam->cam_pos, cam->cam_rot);
    cam->cam_rot[0] = -cam->cam_rot[0];
    cam->cam_rot[2] = 0.0f;
}
cam->fov = _suspline_entrypoint_4(spline, 0);
if (!unk_arg) {
    _suspline_entrypoint_5(spline, unk_4);
}
}

// Kind 5: position spline.
void func_80800704_ncpoducam(PodUCam *view, s32 unk_arg)
{
    SplineMemory *spline;

    spline = func_8001B798(view->spline_handle);
    _suspline_entrypoint_3(spline, 0, view->cam_pos);
    if (!func_8080021C_ncpoducam(view)) {
        _suspline_entrypoint_3(spline, 1, view->cam_rot);
    } else {
        func_800F18FC(view->target_pos, view->cam_pos, view->cam_rot);
        view->cam_rot[0] = -view->cam_rot[0];
        view->cam_rot[2] = 0.0f;
    }
    view->fov = _suspline_entrypoint_4(spline, 0);
    view->unk54 = _suspline_entrypoint_4(spline, 1);
    if (!unk_arg)
        _suspline_entrypoint_5(spline, view->cam_pos);
}

int func_808007D0_ncpoducam(PodUCam *cam)
{
    s32 spline;
    switch (cam->kind) {
        case 5:
        case 6:
            spline = func_8001B798_raw(cam->spline_handle, cam);
            _suspline_entrypoint_13(spline);
            _suspline_entrypoint_9(spline, _suspline_entrypoint_6(spline));
            _suspline_entrypoint_14(spline);
            _suspline_entrypoint_17(spline);
        case 8:
            return;
    }
}

// Reports progress (14) and end (12) events to the pod owner.
s32 func_80800854_ncpoducam(PodUCam *cam, s32 pod)
{
    s32 ended = 0;
    s32 result;

    result =
        _ncpod_entrypoint_5(pod, func_80110024(pod), 14, cam->node_id, 0);
    if (result == 4) {
        return result;
    }
    cam->unk4C = result;
    switch (cam->kind) {
        case 5:
        case 6:
            ended = _suspline_entrypoint_7(func_8001B798(cam->spline_handle));
        case 8:
            break;
    }
    if (ended) {
        result =
            _ncpod_entrypoint_5(pod, func_80110024(pod), 12, cam->node_id, 0);
        if (result == 4) {
            return result;
        }
        cam->unk4C = result;
    }
    return result;
}

// Advances the spline time by intro-sync or game time.
void func_80800944_ncpoducam(PodUCam *state)
{
    f32 dt;
    SplineMemory *splinet;
    f32 current;

    if (state->use_intro_sync)
        dt = _glintrosyncDll_entrypoint_5();
    else
        dt = time_getDelta();
    switch (state->kind) {
        case 8:
            splinet = func_8001B798(state->splinet_handle);
            current = _susplinet_entrypoint_9(splinet);
            _susplinet_entrypoint_11(splinet, current);
            _susplinet_entrypoint_16(splinet, current, 100.0f * dt + current);
            break;
        case 5:
        case 6:
            _suspline_entrypoint_16(func_8001B798(state->spline_handle));
    }
}

void func_80800A18_ncpoducam(PodUCam *cam)
{
    SplineMemory *splinet;
    splinet = func_8001B798(cam->splinet_handle);
    _susplinet_entrypoint_17(splinet);
    _susplinet_entrypoint_7(splinet, 0, cam->cam_pos);
    _susplinet_entrypoint_7(splinet, 1, cam->cam_rot);
    cam->fov = _susplinet_entrypoint_8(splinet, 0);
    cam->unk54 = _susplinet_entrypoint_8(splinet, 1);
}

void func_80800A94_ncpoducam(PodUCam *cam, s32 pod)
{
    s32 out_cam;

    switch (cam->kind) {
        case 8:
            func_80800A18_ncpoducam(cam);
            break;
        case 5:
            func_80800704_ncpoducam(cam, 0);
            break;
        case 6:
            func_808003A8_ncpoducam(cam, 0);
            break;
    }
    out_cam = func_80110024(pod);
    _ncpod_entrypoint_8(out_cam, cam->cam_pos, cam->cam_rot);
    _ncpod_entrypoint_9(out_cam, cam->fov);
    if (cam->fov == 40.0f && (cam->kind == 5 || cam->kind == 8)) {
        _ncpod_entrypoint_11(out_cam, cam->unk54);
    }
}

s32 func_80800B74_ncpoducam(PodUCam *cam, s32 pod)
{
    s32 ended = 0;
    s32 result = 3;

    switch (cam->kind) {
        case 8:
            ended = _susplinet_entrypoint_2(func_8001B798(cam->splinet_handle));
            break;
        case 5:
        case 6:
            ended = _suspline_entrypoint_1(func_8001B798(cam->spline_handle));
    }
    if (ended) {
        if (cam->unk48 & 0x20) {
            func_8080145C_ncpoducam(cam, pod, 2);
            result = _ncpod_entrypoint_5(pod, func_80110024(pod), 11,
                                          cam->node_id, 0);
            if (result == 4)
                return result;
            cam->unk4C = result;
        } else {
            result = _ncpod_entrypoint_5(pod, func_80110024(pod), 11,
                                          cam->node_id, 0);
            if (result == 4)
                return result;
            cam->unk4C = result;
            func_8080145C_ncpoducam(cam, pod, 3);
        }
    }
    return result;
}

// Counts the nodes in the chain starting at node_id.
int func_80800CB8_ncpoducam(node_id, kind)
s16 node_id;
s32 kind;
{
    u32 count = 0;
    while (node_id != -1) {
        func_800A5800(node_id);
        _cadbfunc_entrypoint_16(&node_id);
        count++;
    }

    return count;
}

// Kind 8: builds the timed spline from the node chain.
void func_80800D28_ncpoducam(PodUCam *cam)
{
    f32 *vec_out[2];
    s32 *int_out[2];
    s16 *actor_ids;
    SplineMemory *splinet;
    s32 count;
    s16 node;
    s16 i;
    s32 node_val[2];
    s32 unk_0;
    s16 *unk_1;
    f32 value;
    count = func_80800CB8_ncpoducam(cam->node_id, cam->kind);
    splinet = (SplineMemory *) _susplinet_entrypoint_18(count, 2, 2);
    cam->splinet_handle = func_8001B668(0, splinet);
    splinet = func_8001B798(cam->splinet_handle);
    _susplinet_entrypoint_19(splinet, count, 2, 2);
    _susplinet_entrypoint_1(splinet, 1, 1);
    for (count = 0; count < 2; count++) {
        vec_out[count] = _susplinet_entrypoint_14(splinet, count);
    }
    for (count = 0; count != 2; count++) {
        int_out[count] = _susplinet_entrypoint_15(splinet, count);
    }
    actor_ids = _susplinet_entrypoint_12(splinet);
    unk_1 = _susplinet_entrypoint_13(splinet);
    node = cam->node_id;
    i = 0;
    while (node != -1) {
        func_800A5800(node);
        _cadbfunc_entrypoint_0(vec_out[0]);
        _cadbfunc_entrypoint_2(vec_out[1]);
        *unk_1 = -1;
        _cadbfunc_entrypoint_12(int_out[0]);
        _cadbfunc_entrypoint_24(node_val);
        *actor_ids = node_val[0];
        _cadbfunc_entrypoint_14(int_out[1]);
        _cadbfunc_entrypoint_29(0x100, &value);
        _susplinet_entrypoint_0_raw(splinet, i, 2, value);
        _cadbfunc_entrypoint_29(0x200, &value);
        _susplinet_entrypoint_0_raw(splinet, i, 4, value);
        _cadbfunc_entrypoint_29(0x400, &value);
        _susplinet_entrypoint_0_raw(splinet, i, 1, value);
        actor_ids++;
        unk_1++;
        vec_out[0] += 3;
        vec_out[1] += 3;
        int_out[0]++;
        int_out[1]++;
        i++;
        _cadbfunc_entrypoint_16(&node);
    }
}

// Kind 6: builds the spline from the node chain.
void func_80800F64_ncpoducam(PodUCam *cam)
{
    f32 *vec_out[3];
    f32 *val_out[4];
    s32 count;
    s16 node;
    s16 i;
    f32 prev;
    s32 node_time[2];
    SplineMemory *spline;

    count = func_80800CB8_ncpoducam(cam->node_id, cam->kind);
    cam->spline_handle = func_8001B668(0, _suspline_entrypoint_18(count, 3, 4));
    spline = func_8001B798(cam->spline_handle);
    _suspline_entrypoint_19(spline, count, 3, 4, 2, 2);
    for (i = 0; i < 3; i++) {
        vec_out[i] = _suspline_entrypoint_10(spline, i);
    }
    for (i = 0; i < 4; i++) {
        val_out[i] = _suspline_entrypoint_11(spline, i);
    }
    i = 0;
    node = cam->node_id;
    while (node != -1) {
        func_800A5800(node);
        _cadbfunc_entrypoint_0(vec_out[0]);
        _cadbfunc_entrypoint_2(vec_out[1]);
        _cadbfunc_entrypoint_10(val_out[2]);
        _cadbfunc_entrypoint_12(val_out[0]);
        *val_out[1] = 1.0f;
        _cadbfunc_entrypoint_18(val_out[3]);
        _cadbfunc_entrypoint_29(8, node_time);
        _suspline_entrypoint_0(spline, i, node_time[0]);
        vec_out[0] += 3;
        vec_out[1] += 3;
        val_out[2]++;
        val_out[0]++;
        val_out[1]++;
        val_out[3]++;
        i++;
        _cadbfunc_entrypoint_16(&node);
    }
    for (i = 0; i < 3; i++) {
        vec_out[i] = _suspline_entrypoint_10(spline, i);
    }
    for (i = 0; i < 4; i++) {
        val_out[i] = _suspline_entrypoint_11(spline, i);
    }
    func_800F0EF0(count, vec_out[1]);
    for (i = 0; i < count; i++) {
        prev = *val_out[3];
        *val_out[3] = vec_out[1][2];
        ml_vec3f_copy(vec_out[2], vec_out[1]);
        func_800EF4E4(vec_out[2], vec_out[2][0], vec_out[2][1], 0.0f, 0.0f, -prev);
        ml_vec3f_add(vec_out[2], vec_out[0]);
        vec_out[0] += 3;
        vec_out[1] += 3;
        vec_out[2] += 3;
        val_out[3]++;
    }
}

// Kind 5: builds the spline from the node chain.
void func_80801274_ncpoducam(PodUCam *cam)
{
    u8 *vec_out[2];
    u8 *val_out[3];
    void *count;
    s16 node;
    SplineMemory *spline;
    s16 i;
    s32 node_time;

    count = func_80800CB8_ncpoducam(cam->node_id, cam->kind);
    cam->spline_handle = func_8001B668(0, _suspline_entrypoint_18(count, 2, 3));
    spline = func_8001B798(cam->spline_handle);
    _suspline_entrypoint_19(spline, count, 2, 3, 0, 2);
    for (i = 0; i < 2; i++) {
        vec_out[i] = _suspline_entrypoint_10(spline, i);
    }
    for (i = 0; i < 3; i++) {
        val_out[i] = _suspline_entrypoint_11(spline, i);
    }
    i = 0;
    node = cam->node_id;
    while (node != -1) {
        func_800A5800(node);
        _cadbfunc_entrypoint_0(vec_out[0]);
        _cadbfunc_entrypoint_2(vec_out[1]);
        _cadbfunc_entrypoint_10(val_out[2]);
        _cadbfunc_entrypoint_12(val_out[0]);
        _cadbfunc_entrypoint_14(val_out[1]);
        _cadbfunc_entrypoint_29(8, &node_time);
        _suspline_entrypoint_0(spline, i, node_time);
        vec_out[0] += 12;
        vec_out[1] += 12;
        val_out[2] += 4;
        val_out[0] += 4;
        val_out[1] += 4;
        i++;
        _cadbfunc_entrypoint_16(&node);
    }
    func_800F0EF0(count, _suspline_entrypoint_10(spline, 1));
}

// State change; state 1 picks the node kind and builds the spline.
void func_8080145C_ncpoducam(cam, pod, state) PodUCam *cam;
s32 pod;
s32 state;
{
    ((PodUCam *) cam)->state = state;
    switch (state) {
        case 1:
            func_80800160_ncpoducam(cam);
            func_80800000_ncpoducam(cam);
            switch (((PodUCam *) cam)->kind =
                        func_800A5854(((PodUCam *) cam)->node_id)) {
                case 8:
                    func_80800D28_ncpoducam(cam);
                    return;
                case 5:
                    func_80801274_ncpoducam(cam);
                    return;
                case 6:
                    func_80800F64_ncpoducam(cam);
            }
            break;
        case 3:
            _ncpod_entrypoint_12(func_80110024(pod), 0);
    }
}

s32 ncpoducam_entrypoint_7(s16 handle, void *pod)
{
    PodUCam *cam;
    s32 result;

    cam = (PodUCam *) ncpoducam_entrypoint_1(handle);
    result = 3;
    switch (cam->state) {
        case 0:
            break;
        case 1:
            func_808007D0_ncpoducam(cam);
            result = func_80800854_ncpoducam(cam, pod);
            if (result == 4) {
                return result;

}
if (cam->unk48 & 2) {
    if (cam->unk64) {
        func_80800944_ncpoducam(cam);
    } else {

cam->unk64 = 1;
}
}
func_80800A94_ncpoducam(cam, pod);
if (!(cam->unk48 & 2)) {
    func_80800944_ncpoducam(cam);
}
result = func_80800B74_ncpoducam(cam, pod);
break;
case 2:
    result = func_80800854_ncpoducam(cam, pod);
    if (result == 4) {
        return result;
    }
    func_80800A94_ncpoducam(cam, pod);
case 3:
    break;
    }
    return result;
    }

s32 ncpoducam_entrypoint_8(PodUCam *cam, s32 arg)
    {
        switch ((*(PodUCam **) &cam)->kind) { // Matching: the cast through &cam is needed for the match.
            case 8:
                return _susplinet_entrypoint_4(func_8001B798(cam->splinet_handle), arg);
            case 5:
            case 6:
                break;
        }
        return 0;
    }

s32 ncpoducam_entrypoint_9(PodUCam *cam, f32 t)
    {
        SplineMemory *spline;

        switch (cam->kind) {
            case 8:
                spline = func_8001B798(cam->splinet_handle);
                return _susplinet_entrypoint_5(spline, t);
            case 5:
            case 6:
                spline = func_8001B798(cam->spline_handle);
                return _suspline_entrypoint_2(spline, t);
        }
        return 0;
    }

f32 ncpoducam_entrypoint_10(PodUCam *cam)
    {
        switch (cam->kind) {
            case 8:
                return _susplinet_entrypoint_9(func_8001B798(cam->splinet_handle));
            case 5:
            case 6:
                return _suspline_entrypoint_6(func_8001B798(cam->spline_handle));
            default:
                return 0.0f;
        }
    }

int ncpoducam_entrypoint_11(PodUCam *cam)
    {
        ml_vec3f_copy_raw(cam->target_pos);
    }
