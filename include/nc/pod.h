#ifndef __NC_POD_H__
#define __NC_POD_H__

#include "common.h"
#include "core1/vimgr.h"
#include "core1/handle.h"
#include "core2/1E82660.h"
#include "core2/viewsettings.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/character.h"
#include "core2/actorevent.h"
#include "core2/nc/camera_nodemanager.h"
#include "core2/nc/dynamicCamera.h"
#include "gl/cutDll.h"

struct PodDialog;
struct Unk8010FB34;

typedef struct NcPod {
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

s16 _ncpod_entrypoint_0(s32);
void _ncpod_entrypoint_1(s16);
NcPod *_ncpod_entrypoint_2(s16);
s32 _ncpod_entrypoint_5(Unk8010FB34 *, NcPod *, s32, s32, struct PodDialog *);
s32 _ncpod_entrypoint_6(struct Unk8010FB34 *, NcPod *, s32, s32, Unk80132ED0*);
void _ncpod_entrypoint_8(NcPod *, f32[3], f32[3]);
void _ncpod_entrypoint_9(NcPod *, f32);
void _ncpod_entrypoint_11(NcPod *, f32);
void _ncpod_entrypoint_12(NcPod *, s32);
int _ncpod_entrypoint_13(NcPod *);
void _ncpod_entrypoint_14(s16, struct Unk8010FB34 *);
s32 _ncpod_entrypoint_16(struct Unk8010FB34 *, Unk80132ED0 *, s32, s32);
s32 _ncpod_entrypoint_17(Unk8010FB34 *, s32);
s16 _ncpod_entrypoint_18(Unk8010FB34 *);
void _ncpod_entrypoint_19(NcPod *, s32);
s32 _ncpod_entrypoint_20(struct Unk8010FB34 *, Unk80132ED0 *, s32, s32);
void _ncpod_entrypoint_21(struct Unk8010FB34 *, s32, s32);
void _ncpod_entrypoint_22(NcPod *, s32, f32*);
void _ncpod_entrypoint_23(NcPod *, s32, f32*);
void _ncpod_entrypoint_24(NcPod *, s32, f32*);
void _ncpod_entrypoint_25(NcPod *, s32);
s32 _ncpod_entrypoint_26(Unk8010FB34 *, Unk80132ED0*, Unk80132ED0*, s32, s32);
s32 _ncpod_entrypoint_27(struct Unk8010FB34 *, s32);
s32 _ncpod_entrypoint_28(struct Unk8010FB34 *, f32);
s32 _ncpod_entrypoint_29(struct Unk8010FB34 *, f32);
f32 _ncpod_entrypoint_30(struct Unk8010FB34 *);
void _ncpod_entrypoint_31(struct Unk8010FB34 *, f32*);
s32 _ncpod_entrypoint_32(struct Unk8010FB34 *, Unk80132ED0 *, s32, s32);
s32 _ncpod_entrypoint_33(struct Unk8010FB34 *, Unk80132ED0*, Unk80132ED0 *, s32, s32);

#endif
