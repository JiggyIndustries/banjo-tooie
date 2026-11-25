#include "nc/pod.h"
#include "nc/pod/fixpos.h"
#include "nc/pod/ucam.h"

typedef struct PodDialog PodDialog; // nc/pod/dialog.c

// The pod camera object.
typedef struct {
    /* 0x00 */ s16 sub_cam[3]; // dialog, ucam, fixpos handles
    /* 0x06 */ u8 pad6[2];
    /* 0x08 */ Unk80132ED0 *target;
    /* 0x0C */ s32 target_id;
    /* 0x10 */ s32 flags;
    /* 0x14 */ s32 saved_mode; // dynamic camera restored on release
    /* 0x18 */ f32 pos[3];
    /* 0x24 */ f32 rot[3];
    /* 0x30 */ f32 fov;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ s32 player;
    /* 0x3C */ s16 kind;
    /* 0x3E */ u32 letterbox : 8;
    /* 0x3F */ u8 pad3F;
    /* 0x40 */ u8 view_set;
    /* 0x41 */ u8 type; // of the sub-camera
    /* 0x42 */ u8 frozen;
    /* 0x43 */ u8 cut_hooked;
    /* 0x44 */ f32 saved_fov;
    /* 0x48 */ f32 unk48;
} NcPod;
extern f32 func_800C517C(s32);
extern void func_800C5148(s32, f32);
extern void _ncpoddialog_entrypoint_4(PodDialog *, s32, f32 *);
extern void _ncpoddialog_entrypoint_9(PodDialog *, s32, s32, s32);
extern s32 _ncpoducam_entrypoint_2(void *, s32, s32);
extern s32 _ncpoducam_entrypoint_8(void *, f32);
NcPod *ncpod_entrypoint_2(s16 handle);
void ncpod_entrypoint_12(NcPod *pod, s32 type);
void ncpod_entrypoint_15(NcPod *pod, s32 enable, s32 unk_0);
int ncpod_entrypoint_17(s32 controller, s32 unk_0);
void ncpod_entrypoint_19(NcPod *pod, s32 flags);

void func_80800000_ncpod(NcPod *pod);
void func_80800038_ncpod(NcPod *pod);
void func_8080006C_ncpod(NcPod *pod);
int func_808000AC_ncpod(NcPod *pod);
s16 ncpod_entrypoint_0(s32 player);
void ncpod_entrypoint_1(s16 handle);
void ncpod_entrypoint_3(NcPod *pod, s32 kind);
int ncpod_entrypoint_4(NcPod *pod);
int func_808002E8_ncpod(Unk80132ED0 *target, s32 target_id);
s32 func_80800314_ncpod(s32 controller, NcPod *pod, s32 event, s32 unk_0, s32 unk_1);
s32 ncpod_entrypoint_5(s32 controller, NcPod *pod, s32 event, s32 unk_0, s32 unk_1);
s32 ncpod_entrypoint_6(s32 controller, NcPod *pod, s32 event, s32 unk_0, Unk80132ED0 *unk_1);
void ncpod_entrypoint_7(NcPod *pod, Unk80132ED0 *target);
void ncpod_entrypoint_8(NcPod *pod, f32 *pos, f32 *rot);
void ncpod_entrypoint_9(NcPod *pod, f32 fov);
f32 ncpod_entrypoint_10(NcPod *pod);
int ncpod_entrypoint_11(NcPod *pod, f32 value);
int ncpod_entrypoint_13(NcPod *pod);
void ncpod_entrypoint_14(s16 handle, s32 controller);
void func_808007D8_ncpod(NcPod *pod, s32 flags);
int ncpod_entrypoint_16(s32 controller, Unk80132ED0 *target, s32 kind, s32 flags);
s16 ncpod_entrypoint_18(s32 controller);
s32 ncpod_entrypoint_20(s32 controller, Unk80132ED0 *unk_0, s32 unk_1, s32 flags);
void ncpod_entrypoint_21(s32 unk_0, s32 unk_1, s32 unk_2);
int ncpod_entrypoint_22(NcPod *pod, s32 unk_0, f32 *unk_1);
int ncpod_entrypoint_23(NcPod *pod, s32 unk_0, f32 *unk_1);
int ncpod_entrypoint_24(NcPod *pod, s32 unk_0, f32 *unk_1);
int ncpod_entrypoint_25(NcPod *pod, s32 unk_0);
s32 ncpod_entrypoint_26(s32 controller, Unk80132ED0 *unk_0, Unk80132ED0 *target, s32 unk_1, s32 flags);
int ncpod_entrypoint_27(s32 controller, s32 unk_0);
int ncpod_entrypoint_28(s32 controller, f32 unk_0);
int ncpod_entrypoint_29(s32 controller, f32 unk_0);
f32 ncpod_entrypoint_30(s32 controller);
int ncpod_entrypoint_31(s32 controller, f32 *unk_0);
s32 ncpod_entrypoint_32(s32 controller, Unk80132ED0 *unk_0, s32 unk_1, s32 flags);
s32 ncpod_entrypoint_33(s32 controller, Unk80132ED0 *unk_0, Unk80132ED0 *target, s32 unk_1, s32 flags);

// Freeze the player (once).
void func_80800000_ncpod(NcPod *pod)
{

if (pod->frozen == 0) {
    pod->frozen = 1;
    func_800F82D4(pod->player, 2);
}

}

// Unfreeze the player.
void func_80800038_ncpod(NcPod *pod)
{
    if (pod->frozen != 0) {
        pod->frozen = 0;
        func_800F82D4(pod->player, 0);
    }

}

// Hook the cutscene skip.
void func_8080006C_ncpod(NcPod *pod)
{
    if (!(pod->flags & 0x800)) {
        pod->cut_hooked = 1;
        // Matching: `| 0` is needed for the match.
        _glcutDll_entrypoint_6(map_getCurrent() | 0, 0x79);
    }

}

// Unhook the cutscene skip.
int func_808000AC_ncpod(NcPod *pod)
{
    if (pod->cut_hooked) {
        _glcutDll_entrypoint_17(pod);
        pod->cut_hooked = 0;
    }

}

s16 ncpod_entrypoint_0(s32 player)
{
    s16 handle;
    NcPod *pod;
    s32 camera;
    handle = func_8001B668(0, sizeof(NcPod));
    pod = ncpod_entrypoint_2(handle);
    camera = func_800A940C(player);
    pod->sub_cam[0] = 0;
    pod->sub_cam[1] = 0;
    pod->sub_cam[2] = 0;
    pod->target = NULL;
    pod->target_id = -1;
    ml_vec3f_clear(pod->pos);
    ml_vec3f_clear(pod->rot);
    pod->unk34 = 1.0f;
    pod->fov = 40.0f;
    pod->saved_mode = func_80015184();
    pod->letterbox = 0;
    pod->frozen = 0;
    pod->view_set = 0;
    pod->cut_hooked = 0;
    pod->kind = 0;
    pod->player = player;
    pod->flags = 0;
    pod->type = 0;
    pod->saved_fov = func_800C517C(camera);
    pod->unk48 = func_800C5190(camera);
    return handle;
}

// Free the pod: release the sub-camera, restore letterbox, FOV and dynamic camera.
void ncpod_entrypoint_1(s16 handle)
{
    NcPod *pod;
    s32 camera;

    pod = ncpod_entrypoint_2(handle);
    camera = func_800A940C(pod->player);
    ncpod_entrypoint_12(pod, 0);

if (pod->letterbox) {
    ncpod_entrypoint_15(pod, 0, (pod->flags & 0x4000) ? 0 : 1);
}

if (!(pod->flags & 0x8000)) {
    func_800C5148(camera,
                  (pod->flags & 0x80000) ? 40.0f : pod->saved_fov);
    func_800C51A4(camera,
                  (pod->flags & 0x80000) ? 1.0f : pod->unk48);
}

func_80015178(pod->saved_mode);
func_808000AC_ncpod(pod);
func_8001B754(handle);
}

// Get the pod object for a handle.
NcPod *ncpod_entrypoint_2(s16 handle)
{
    return func_8001B798(handle);
}

void ncpod_entrypoint_3(NcPod *pod, s32 kind)
{
    pod->kind = kind;
}

// Get the player.
int ncpod_entrypoint_4(NcPod *pod)
{
    return pod->player;
}

// Whether target_id is the id of target; -1 never matches.
int func_808002E8_ncpod(Unk80132ED0 *target, s32 target_id)
{
    s32 ret;

if (target_id == -1) {
    ret = 0;
} else {

ret = (target_id == target->unk12_1);
}
return ret;
}

// Forward an event to the active sub-camera.
s32 func_80800314_ncpod(s32 controller, NcPod *pod, s32 event, s32 unk_0, s32 unk_1)
{
    s32 status;

    switch (pod->kind) {
        case 0:
            break;
        case 1:
            status = _ncpoducam_entrypoint_5(_ncpoducam_entrypoint_1(pod->sub_cam[1]));

if (event == 11) {
    if (status & 0x100)
        _glcutDll_entrypoint_17();
    if (!(status & 0x20))
        return ncpod_entrypoint_17(controller, 0);
    return 3;
}

break;
case 6:
    return _gcdialogcamera_entrypoint_1(event, unk_0, unk_1);
case 11:
    break;

}
return -1;
}

s32 ncpod_entrypoint_5(s32 controller, NcPod *pod, s32 event, s32 unk_0,
                       s32 unk_1)
{
    s32 result;

    if (func_808002E8_ncpod(pod->target, pod->target_id)) {
        if (pod->target->unk18_16) {
            func_80101074(unk_1);
            result = func_8010114C(pod->target, event, unk_0);
            switch (result) {
                case 4:
                    return 4;
                case 5:
                    return result;
            }
            result = func_80800314_ncpod(controller, pod, event, unk_0, unk_1);
            if (result == 4) {
                return 4;
            }
            return result;
        }

}
else
{
    return func_80800314_ncpod(controller, pod, event, unk_0, unk_1);
}
return -1;
}

s32 ncpod_entrypoint_6(s32 controller, NcPod *pod, s32 event, s32 unk_0, Unk80132ED0 *unk_1)
{
    if ((func_808002E8_ncpod(pod->target, pod->target_id) != 0) &&
        pod->target->unk18_16) {
        func_80101074(unk_1);
        return func_8010114C(pod->target, event, unk_0);
    }
    return -1;
}

void ncpod_entrypoint_7(NcPod *pod, Unk80132ED0 *target)
{
    pod->target = target;
    pod->target_id = target->unk12_1;
}

// Set the position and rotation applied to the view by the update.
void ncpod_entrypoint_8(NcPod *pod, f32 *pos, f32 *rot)
{
    ml_vec3f_copy(pod->pos, pos);
    ml_vec3f_copy(pod->rot, rot);
    pod->view_set = 1;
}

void ncpod_entrypoint_9(NcPod *pod, f32 fov)
{
    pod->fov = fov;
}

f32 ncpod_entrypoint_10(NcPod *pod)
{
    return pod->fov;
}

int ncpod_entrypoint_11(NcPod *pod, f32 value)
{
    pod->unk34 = value;
}

// Free the current sub-camera and create one of the given type (1 dialog, 2 ucam, 3 fixpos).
void ncpod_entrypoint_12(NcPod *pod, s32 type)
{
    s32 new_type;
    u8 old_type;
    s32 *type_ref;
    old_type = pod->type;
    switch (old_type) {
        case 1:
            _ncpoddialog_entrypoint_3(pod->sub_cam[0]);
            pod->sub_cam[0] = 0;
            break;

        case 2:
            _ncpoducam_entrypoint_6(pod->sub_cam[1]);
            pod->sub_cam[1] = 0;
            break;

        case 3:
            _ncpodfixpos_entrypoint_1(pod->sub_cam[2]);
            pod->sub_cam[2] = 0;
    }

    // Matching: the mask temporary and the pointer to the parameter are needed for the match.
    new_type = 0xFF;
    new_type = type & new_type;
    type_ref = &type;
    pod->type = (u8) (*type_ref);
    switch (new_type) {
        case 1:
            pod->sub_cam[0] = _ncpoddialog_entrypoint_2();
            return;

        case 2:
            pod->sub_cam[1] = _ncpoducam_entrypoint_0();
            return;

        case 3:
            pod->sub_cam[2] = _ncpodfixpos_entrypoint_0();
    }
}

// Get the active sub-camera type.
int ncpod_entrypoint_13(NcPod *pod)
{
    return pod->type;
}

// Per-frame update: run the sub-camera and apply its position, rotation and FOV.
void ncpod_entrypoint_14(s16 handle, s32 controller)
{
    NcPod *pod;
    s32 status;
    s32 camera;

    pod = ncpod_entrypoint_2(handle);
    status = 2;
    switch (pod->type) {
        case 0:
            break;
        case 1:
            status = _ncpoddialog_entrypoint_1(pod->sub_cam[0], controller);
            break;
        case 2:
            status = _ncpoducam_entrypoint_7(pod->sub_cam[1], controller);
            break;
        case 3:
            status = _ncpodfixpos_entrypoint_6(pod->sub_cam[2], controller);
            break;
    }
    if (status != 4 && pod->view_set) {
        camera = func_800A940C(pod->player);
        func_8010FE14(controller, pod->pos, pod->rot);
        func_800C5148(camera, pod->fov);

if (pod->fov == 40.0f && pod->unk34 != 1.0f) {
    func_800C51A4(camera, pod->unk34);
} else {

func_800C51A4(camera, 1.0f);
}
}
}

// Apply the pod flags: player freeze, camera mode and letterbox.
void func_808007D8_ncpod(NcPod *pod, s32 flags)
{
    s32 mode;
    s32 unk_0;
    s32 unk_1;

    if (flags & 0x10) {
        func_80800000_ncpod(pod);
    } else {
        func_80800038_ncpod(pod);
    }
    if (flags & 0x60000) {
        if (flags & 0x40000) {
            mode = 4;
        } else if (flags & 0x20000) {
            mode = 3;
        } else {
            mode = pod->saved_mode;
        }
        func_80015178(mode);
    }
    if (flags & 4) {
        if (flags & 0x4000) {
            unk_0 = 0;
        } else {
            unk_0 = 1;
        }
        ncpod_entrypoint_15(pod, 0, unk_0);
        return;
    }
    if (flags & 0x2000) {
        unk_1 = 0;
    } else {
        unk_1 = 1;
    }
    ncpod_entrypoint_15(pod, 1, unk_1);
}

// Switch the letterbox on or off.
void ncpod_entrypoint_15(NcPod *pod, s32 enable, s32 unk_0)
{
    s32 camera;

    if (enable != pod->letterbox) {
        if (enable) {
            camera = func_800A940C(pod->player);
            func_800C52F4(camera, unk_0 ? 2 : 0);
        } else {
            camera = func_800A940C(pod->player);
            func_800C53EC(camera, unk_0 ? 2 : 0);
        }
        pod->letterbox = enable;
    }
}

// Switch the controller to pod mode (8); returns 0 if it already is.
int ncpod_entrypoint_16(s32 controller, Unk80132ED0 *target, s32 kind, s32 flags)
{
    NcPod *pod;
    if (func_8010FAE4(controller) == 8) {
        return 0;
    }
    func_8010F9C0(controller, 8);
    pod = func_80110024(controller);
    ncpod_entrypoint_3(pod, kind);
    if (target != NULL) {
        ncpod_entrypoint_7(pod, target);
    }
    ncpod_entrypoint_19(pod, flags);
    func_8080006C_ncpod(pod);
    return 1;
}

// Release the pod and switch the controller back to its normal mode.
int ncpod_entrypoint_17(s32 controller, s32 unk_0)
{
    NcPod *pod;
    s32 camera;
    s32 flag;
    pod = func_80110024(controller);
    camera = func_800A940C(pod->player);
    ncpod_entrypoint_12(pod, 0);
    if (!unk_0 && !(pod->flags & 0x8000)) {
        ncpod_entrypoint_15(pod, 0, (pod->flags & 0x4000) ? 0 : 1);
        func_800C5148(camera,
                      (pod->flags & 0x80000) ? 40.0f : pod->saved_fov);
        func_800C51A4(camera,
                      (pod->flags & 0x80000) ? 1.0f : pod->unk48);
    }
    if (pod->flags & 0x10) {
        func_80800038_ncpod(pod);
    }
    func_808000AC_ncpod(pod);
    if (unk_0) {
        pod->flags |= 0x8000;
    }
    func_80015178(pod->saved_mode);
    if (pod->flags & 0x200) {
        flag = 0x200;
    } else if (pod->flags & 0x10000) {
        flag = 0x10000;
    } else {
        flag = 0;
    }
    func_8010F9C0(controller, 2);
    if (flag == 0x200) {
        func_801108A0(func_80110014(controller));
    } else if (flag == 0x10000) {
        func_80110928(func_80110014(controller));
    }
    if (!unk_0) {
        func_8010FD88(controller);
    }
    return 4;
}

// Get the pod's kind, or -1 if there is no pod.
s16 ncpod_entrypoint_18(s32 controller)
{
    NcPod *pod;

    pod = func_80110024(controller);
    if (pod == NULL) {
        return -1;
    }
    return pod->kind;
}

void ncpod_entrypoint_19(NcPod *pod, s32 flags)
{
    func_808007D8_ncpod(pod, flags);
    pod->flags = flags;
}

// Start the ucam camera on the current pod.
s32 ncpod_entrypoint_20(s32 controller, Unk80132ED0 *unk_0, s32 unk_1, s32 flags)
{
    NcPod *pod;
    void *ucam;
    pod = func_80110024(controller);
    ncpod_entrypoint_12(pod, 2);
    ucam = _ncpoducam_entrypoint_1(pod->sub_cam[1]);
    _ncpoducam_entrypoint_4(ucam, flags);
    ncpod_entrypoint_19(pod, flags);
    if (unk_0 != NULL) {
        _ncpoducam_entrypoint_3(ucam, unk_0);
    }
    _ncpoducam_entrypoint_2(ucam, controller, unk_1);
    func_8010FD88(controller);
    return 4;
}

void ncpod_entrypoint_21(s32 unk_0, s32 unk_1, s32 unk_2)
{
    _ncpoddialog_entrypoint_9(_ncpoddialog_entrypoint_0(((NcPod *) func_80110024(unk_0))->sub_cam[0]), unk_0, unk_1,
                              unk_2);
}

int ncpod_entrypoint_22(NcPod *pod, s32 unk_0, f32 *unk_1)
{
    // Matching: `| 0` is needed for the match.
    _ncpoddialog_entrypoint_4(_ncpoddialog_entrypoint_0(pod->sub_cam[0]) | 0, unk_0, unk_1);
}

int ncpod_entrypoint_23(NcPod *pod, s32 unk_0, f32 *unk_1)
{
    s32 dialog;
    dialog = _ncpoddialog_entrypoint_0(pod->sub_cam[0]);
    // Matching: `| 0` is needed for the match.
    _ncpoddialog_entrypoint_5(dialog | 0, unk_0, unk_1);
}

int ncpod_entrypoint_24(NcPod *pod, s32 unk_0, f32 *unk_1)
{
    u32 dialog;
    dialog = _ncpoddialog_entrypoint_0(pod->sub_cam[0]);
    // Matching: `| 0` is needed for the match.
    _ncpoddialog_entrypoint_6(dialog | 0, unk_0, unk_1);
}

int ncpod_entrypoint_25(NcPod *pod, s32 unk_0)
{
    // Matching: `| 0` is needed for the match.
    _ncpoddialog_entrypoint_7(_ncpoddialog_entrypoint_0(pod->sub_cam[0]) | 0, unk_0);
}

// Enter pod mode with a ucam camera.
s32 ncpod_entrypoint_26(s32 controller, Unk80132ED0 *unk_0, Unk80132ED0 *target, s32 unk_1, s32 flags)
{
    NcPod *pod;
    void *ucam;

    if (!ncpod_entrypoint_16(controller, NULL, 1, flags))
        return 0;
    pod = func_80110024(controller);
    ncpod_entrypoint_12(pod, 2);
    if (target)
        ncpod_entrypoint_7(pod, target);
    else if (unk_0)
        ncpod_entrypoint_7(pod, unk_0);
    ucam = _ncpoducam_entrypoint_1(pod->sub_cam[1]);
    if (unk_0)
        _ncpoducam_entrypoint_3(ucam, unk_0);
    _ncpoducam_entrypoint_4(ucam, flags);
    _ncpoducam_entrypoint_2(ucam, controller, unk_1);
    func_8010FD88(controller);
    return 1;
}

int ncpod_entrypoint_27(s32 controller, s32 unk_0)
{
    NcPod *pod;
    s32 result;
    // Matching: the unused pod lookup is needed for the match.
    pod = func_80110024(controller);
    result = ncpod_entrypoint_17(controller, unk_0);
    func_8010F9C0(controller, 2);
    return result;
}

int ncpod_entrypoint_28(s32 controller, f32 unk_0)
{
    NcPod *pod;
    pod = func_80110024(controller);
    return _ncpoducam_entrypoint_8(_ncpoducam_entrypoint_1(pod->sub_cam[1]), unk_0);
}

int ncpod_entrypoint_29(s32 controller, f32 unk_0)
{
    NcPod *pod;
    pod = func_80110024(controller);
    return _ncpoducam_entrypoint_9(_ncpoducam_entrypoint_1(pod->sub_cam[1]), unk_0);
}

f32 ncpod_entrypoint_30(s32 controller)
{
    NcPod *pod;
    pod = func_80110024(controller);
    return _ncpoducam_entrypoint_10(_ncpoducam_entrypoint_1(pod->sub_cam[1]));
}

int ncpod_entrypoint_31(s32 controller, f32 *unk_0)
{
    NcPod *pod;
    pod = func_80110024(controller);
    _ncpoducam_entrypoint_11(_ncpoducam_entrypoint_1(pod->sub_cam[1]), unk_0);
}

// Start the fixed-position camera on the current pod.
s32 ncpod_entrypoint_32(s32 controller, Unk80132ED0 *unk_0, s32 unk_1, s32 flags)
{
    NcPod *pod;
    NcPodFixpos *fixpos;

    pod = func_80110024(controller);
    ncpod_entrypoint_12(pod, 3);
    fixpos = _ncpodfixpos_entrypoint_2(pod->sub_cam[2]);
    _ncpodfixpos_entrypoint_5(fixpos, flags);
    if (unk_0 != NULL) {
        _ncpodfixpos_entrypoint_4(fixpos, unk_0);
    }
    _ncpodfixpos_entrypoint_3(fixpos, controller, unk_1);
    return 4;
}

// Enter pod mode with a fixed-position camera.
s32 ncpod_entrypoint_33(s32 controller, Unk80132ED0 *unk_0, Unk80132ED0 *target, s32 unk_1, s32 flags)
{
    NcPod *pod;
    NcPodFixpos *fixpos;

    if (!ncpod_entrypoint_16(controller, NULL, 0xB, flags))
        return 0;
    pod = func_80110024(controller);
    ncpod_entrypoint_12(pod, 3);
    if (target)
        ncpod_entrypoint_7(pod, target);
    else if (unk_0)
        ncpod_entrypoint_7(pod, unk_0);
    fixpos = _ncpodfixpos_entrypoint_2(pod->sub_cam[2]);
    _ncpodfixpos_entrypoint_5(fixpos, flags);
    if (unk_0)
        _ncpodfixpos_entrypoint_4(fixpos, unk_0);
    _ncpodfixpos_entrypoint_3(fixpos, controller, unk_1);
    func_8010FD88(controller);
    return 1;
}
