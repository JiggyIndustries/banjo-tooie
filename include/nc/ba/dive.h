#ifndef __NC_BA_DIVE_H__
#define __NC_BA_DIVE_H__

#include "common.h"
#include "nc/dyncam.h"
#include "player.h"

#include "core2/time.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/nc/dynamicCamera.h"
#include "core2/nc/camlookat.h"
#include "core2/nc/camyaw.h"

typedef struct nc_ba_dive_s {
    /* 0x00 */ f32 direction[3];
    /* 0x0C */ f32 time;
} NcBaDive;

// ncbadive_entrypoint_1
// ncbadive_entrypoint_2
void func_80800080_ncbadive(DynCam*, f32*);
// ncbadive_entrypoint_3
void _ncbadive_entrypoint_4(DynCam*, f32*);

#endif // __NC_BA_DIVE_H__
