#ifndef __NC_BA_TARGET_H__
#define __NC_BA_TARGET_H__

#include "common.h"
#include "nc/dyncam.h"
#include "player.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1EE9AB0.h"
#include "core2/1EEBA50.h"
#include "core2/1EEC090.h"
#include "core2/1EEEC40.h"
#include "core2/1EEEF00.h"
#include "core2/1EEF790.h"

typedef struct nc_ba_target_s {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ f32 unkC;
} NcBaTarget;

void _ncbatarget_entrypoint_4(DynCam *, f32);
void _ncbatarget_entrypoint_5(DynCam *, f32 *);

#endif
