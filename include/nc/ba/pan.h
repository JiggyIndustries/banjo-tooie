#ifndef __NC_BA_PAN_H__
#define __NC_BA_PAN_H__

#include "common.h"
#include "player.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/nc/dynamicCamera.h"
#include "core2/nc/camlookat.h"
#include "core2/nc/camyaw.h"
#include "core2/nc/camdistance.h"
#include "core2/nc/campitch.h"

typedef struct nc_ba_pan_s {
    /* 0x00 */ f32 yaw;
} NcBaPan;

#endif
