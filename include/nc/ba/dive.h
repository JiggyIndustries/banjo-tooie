#ifndef __NC_BA_DIVE_H__
#define __NC_BA_DIVE_H__

#include "common.h"
#include "nc/dyncam.h"
#include "player.h"

#include "core2/1EB2840.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1EE9AB0.h"
#include "core2/1EEBA50.h"
#include "core2/1EEC090.h"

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
