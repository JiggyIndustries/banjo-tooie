#ifndef __NC_BA_SPLINE_H__
#define __NC_BA_SPLINE_H__

#include "common.h"
#include "nc/dyncam.h"
#include "player.h"
#include "core2/spline.h"
#include "core2/map/warp_dispatch.h"
#include "core2/asset.h"
#include "core2/time.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "core2/float_asm.h"
#include "core2/character.h"
#include "core2/collision.h"
#include "core2/nc/dynamicCamera.h"
#include "core2/nc/camlookat.h"
#include "gc/cubesearch.h"
#include "gl/splinefind.h"
#include "gs/propctrl.h"

typedef struct nc_ba_spline_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC[3];
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C[3];
    /* 0x28 */ PropId unk28;
    /* 0x2C */ u8 unk2C;
    /* 0x2D */ u8 unk2D;
    /* 0x2E */ u8 unk2E;
    /* 0x2F */ u8 unk2F;
} NcBaSpline;

void _ncbaspline_entrypoint_5(DynCam*, Prop *, Unk80132ED0 *);
void _ncbaspline_entrypoint_6(DynCam*, Prop *, Unk80132ED0 *);
void ncbaspline_entrypoint_7(DynCam*, s32);
s32 _ncbaspline_entrypoint_8(DynCam*);

#endif
