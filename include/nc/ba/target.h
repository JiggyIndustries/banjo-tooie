#ifndef __NC_BA_TARGET_H__
#define __NC_BA_TARGET_H__

#include "common.h"
#include "nc/dyncam.h"
#include "player.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/nc/dynamicCamera.h"
#include "core2/nc/camlookat.h"
#include "core2/nc/camyaw.h"
#include "core2/nc/camdistance.h"
#include "core2/nc/campitch.h"
#include "core2/nc/camaim.h"

typedef struct nc_ba_target_s {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ f32 unkC;
} NcBaTarget;

void _ncbatarget_entrypoint_4(DynCam *, f32);
void _ncbatarget_entrypoint_5(DynCam *, f32 *);

#endif
