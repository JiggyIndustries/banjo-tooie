#ifndef __NC_BA_FIXPOS_H__
#define __NC_BA_FIXPOS_H__

#include "ba/playerstate.h"
#include "nc/dyncam.h"
#include "core2/nc/cameranodelist.h"
#include "core2/ml.h"
#include "core2/character.h"
#include "core2/nc/dynamicCamera.h"
#include "core2/nc/camlookat.h"
#include "core2/nc/camyaw.h"
#include "core2/nc/camdistance.h"
#include "ca/dbfunc.h"

typedef struct nc_ba_fixpos_s {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ f32 target[3];
    /* 0x18 */ u8 unk18;
    /* 0x19 */ u8 unk19;
    /* 0x1A */ u8 inactive;
} NcBaFixpos;

void _ncbafixpos_entrypoint_4(DynCam*, s32);

#endif
