#ifndef __NC_BA_FIXPOS_H__
#define __NC_BA_FIXPOS_H__

#include "ba/playerstate.h"
#include "nc/dyncam.h"
#include "core2/1E7EE40.h"
#include "core2/1EC8070.h"
#include "core2/1ECE0B0.h"
#include "core2/1EE9AB0.h"
#include "core2/1EEBA50.h"
#include "core2/1EEC090.h"
#include "core2/1EEEC40.h"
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
