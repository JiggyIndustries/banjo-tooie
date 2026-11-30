#ifndef __CORE2_NC_CAMYAW_H__
#define __CORE2_NC_CAMYAW_H__

#include "common.h"
#include "ba/playerstate.h"
#include "nc/dyncam.h"
#include "core1/trig.h"
#include "core2/time.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/float_asm.h"
#include "core2/nc/camlookat.h"

typedef struct {
    /* 0x0 */ u32 flags;
    /* 0x4 */ f32 dist;
    /* 0x8 */ u8 valid;
} ClipHit;

typedef struct ClipState {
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

// Camera component 24 (size 0x24, see func_801127A0).
typedef struct DynCamYaw {
    /* 0x00 */ f32 limit_yaw;
    /* 0x04 */ f32 limit_target;
    /* 0x08 */ s32 limit_mode;
    /* 0x0C */ s16 mode;
    /* 0x0E */ s16 priority;
    /* 0x10 */ f32 target_yaw;
    /* 0x14 */ f32 yaw;
    /* 0x18 */ f32 speed;
    /* 0x1C */ f32 elapsed;
    /* 0x20 */ f32 duration;
} DynCamYaw;

f32 func_80112C3C(DynCam*, f32);
void func_80112D08(DynCam*, s32, f32, f32);
void func_80112E50(DynCam*, f32, s32);
s32 func_8011309C(DynCam*, s32);
s32 func_8011329C(DynCam*);
s32 func_801138A0(DynCam*);
s32 func_801138F4(DynCam*);
f32 func_80113978(DynCam*, s32, s32);
void func_8011490C(ClipState *, Unk8010FB34 *, s32);
ClipState *func_80114BD4(void);
void func_80114C7C(ClipState *);
void func_80114C9C(ClipState *, f32*, f32*);
void func_80114CB0(ClipState *, f32);
void func_80114CC0(ClipState *, f32);
ClipState *func_80114CD4(ClipState *);

#endif
