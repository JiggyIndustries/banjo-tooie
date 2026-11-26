#ifndef __NC_BA_SPIRAL_H__
#define __NC_BA_SPIRAL_H__

#include "common.h"
#include "nc/dyncam.h"
#include "player.h"
#include "core2/1E7EE40.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1EE9AB0.h"
#include "core2/1EEBA50.h"
#include "core2/1EEC090.h"
#include "core2/1EEEC40.h"
#include "core2/1EEEF00.h"
#include "ca/dbfunc.h"
#include "gc/cubesearch.h"
#include "gs/propctrl.h"

typedef struct nc_ba_spiral_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ f32 center[3];
} NcBaSpiral;

void _ncbaspiral_entrypoint_5(DynCam*, s32);

#endif
