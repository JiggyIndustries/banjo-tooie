#ifndef __NC_BA_1P_H__
#define __NC_BA_1P_H__

#include "common.h"
#include "nc/dyncam.h"
#include "player.h"
#include "core1/trig.h"
#include "core2/time.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/character.h"
#include "core2/nc/dynamicCamera.h"
#include "core2/nc/camaim.h"
#include "pl/camera.h"

typedef struct nc_ba_1p_s {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ f32 rotation[3];
    /* 0x18 */ f32 zoomedInPosition[3];
    /* 0x24 */ f32 zoomedInRotation[3];
    /* 0x30 */ f32 zoomedOutPosition[3];
    /* 0x3C */ f32 zoomedOutRotation[3];
    /* 0x48 */ f32 transitionTimer;
    /* 0x4C */ s32 state;
    /* 0x50 */ u8 unk50;
    /* 0x51 */ u8 unk51;
} NcBa1p;

void _ncba1p_entrypoint_2(DynCam *);
void _ncba1p_entrypoint_3(DynCam *, f32[3], f32[3]);
void ncba1p_entrypoint_3(DynCam*, f32[3], f32[3]);
void _ncba1p_entrypoint_4(DynCam*, s32);
void _ncba1p_entrypoint_5(DynCam *, s32);
void ncba1p_entrypoint_5(DynCam*, s32);
extern void _ncba1p_entrypoint_6(DynCam *self, f32[3]);
extern void _ncba1p_entrypoint_7(DynCam *self, f32[3]);
void _ncba1p_entrypoint_8(DynCam*, f32*);
extern s32 _ncba1p_entrypoint_10(DynCam* self);
f32 _ncba1p_entrypoint_11(DynCam*);
void _ncba1p_entrypoint_12(DynCam*, f32);
void _ncba1p_entrypoint_13(DynCam *, f32[3], f32[3]);

#endif // __NC_BA_1P_H__
