#ifndef __NC_BA_SPIRAL_H__
#define __NC_BA_SPIRAL_H__

#include "common.h"
#include "nc/dyncam.h"
#include "player.h"
#include "core2/nc/cameranodelist.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/nc/dynamicCamera.h"
#include "core2/nc/camlookat.h"
#include "core2/nc/camyaw.h"
#include "core2/nc/camdistance.h"
#include "core2/nc/campitch.h"
#include "ca/dbfunc.h"
#include "gc/cubesearch.h"
#include "gs/propctrl.h"

typedef struct nc_ba_spiral_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ f32 center[3];
} NcBaSpiral;

void _ncbaspiral_entrypoint_5(DynCam*, s32);

#endif
