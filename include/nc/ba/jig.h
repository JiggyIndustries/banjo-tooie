#ifndef __NC_BA_JIG_H__
#define __NC_BA_JIG_H__

#include "common.h"
#include "player.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1EE9AB0.h"
#include "core2/1EEBA50.h"
#include "core2/1EEC090.h"
#include "core2/1EEEC40.h"
#include "core2/1EEEF00.h"

typedef struct nc_ba_jig_s {
    /* 0x00 */ f32 maxDist;
    /* 0x04 */ f32 pitch;
    /* 0x08 */ u8 pad8[0x4];
} NcBaJig;

#endif
