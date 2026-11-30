#ifndef __NC_BA_DIE_H__
#define __NC_BA_DIE_H__

#include "common.h"
#include "nc/dyncam.h"
#include "player.h"
#include "core1/trig.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/nc/dynamicCamera.h"
#include "core2/nc/camlookat.h"
#include "core2/nc/camyaw.h"
#include "core2/nc/camdistance.h"
#include "core2/nc/campitch.h"

typedef struct nc_ba_die_s {
    /* 0x00 */ f32 height;
} NcBaDie;

void ncbadie_entrypoint_3(DynCam*, f32);
extern void _ncbadie_entrypoint_3(DynCam*, f32);

#endif // __NC_BA_DIE_H__
