#ifndef __NC_BA_DOLLY_H__
#define __NC_BA_DOLLY_H__

#include "ba/playerstate.h"
#include "nc/dyncam.h"
#include "ca/dbfunc.h"
#include "core2/nc/cameranodelist.h"
#include "core2/ml.h"
#include "core2/nc/dynamicCamera.h"
#include "core2/nc/camlookat.h"
#include "core2/nc/camyaw.h"

typedef struct nc_ba_dolly_s {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ f32 target[3];
    /* 0x18 */ f32 maxDist;
    /* 0x1C */ f32 minDist;
    /* 0x20 */ u8 unk20;
    /* 0x21 */ u8 inactive;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
} NcBaDolly;

void _ncbadolly_entrypoint_4(DynCam*, s32);

#endif
