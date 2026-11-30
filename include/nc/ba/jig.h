#ifndef __NC_BA_JIG_H__
#define __NC_BA_JIG_H__

#include "common.h"
#include "player.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/nc/dynamicCamera.h"
#include "core2/nc/camlookat.h"
#include "core2/nc/camyaw.h"
#include "core2/nc/camdistance.h"
#include "core2/nc/campitch.h"

typedef struct nc_ba_jig_s {
    /* 0x00 */ f32 maxDist;
    /* 0x04 */ f32 pitch;
    /* 0x08 */ u8 pad8[0x4];
} NcBaJig;

#endif
