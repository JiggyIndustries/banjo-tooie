#ifndef __NC_BA_DIE_H__
#define __NC_BA_DIE_H__

#include "common.h"
#include "nc/dyncam.h"
#include "player.h"
#include "core1/1E2B200.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1EE9AB0.h"
#include "core2/1EEBA50.h"
#include "core2/1EEC090.h"
#include "core2/1EEEC40.h"
#include "core2/1EEEF00.h"

typedef struct nc_ba_die_s {
    /* 0x00 */ f32 height;
} NcBaDie;

void ncbadie_entrypoint_3(DynCam*, f32);
extern void _ncbadie_entrypoint_3(DynCam*, f32);

#endif // __NC_BA_DIE_H__
