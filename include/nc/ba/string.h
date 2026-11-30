#ifndef __NC_BA_STRING_H__
#define __NC_BA_STRING_H__

#include "common.h"
#include "player.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/nc/dynamicCamera.h"
#include "core2/nc/camlookat.h"
#include "core2/nc/camyaw.h"
#include "core2/nc/camdistance.h"
#include "core2/nc/campitch.h"
#include "nc/ba/waypoint.h"

typedef struct nc_ba_string_s {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ u8 unk8;
} NcBaString;

#endif
