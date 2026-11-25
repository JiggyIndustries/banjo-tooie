#ifndef __NC_BA_SPLINE_H__
#define __NC_BA_SPLINE_H__

#include "common.h"
#include "player.h"
#include "core2/1EA1270.h"
#include "core2/1EAEB40.h"
#include "core2/1EAF950.h"
#include "core2/1EB2840.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1ECA640.h"
#include "core2/1ECB9F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED4440.h"
#include "core2/1EE9AB0.h"
#include "core2/1EEBA50.h"
#include "gc/cubesearch.h"
#include "gl/splinefind.h"
#include "gs/propctrl.h"

typedef struct nc_ba_spline_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC[3];
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C[3];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ u8 unk2C;
    /* 0x2D */ u8 unk2D;
    /* 0x2E */ u8 unk2E;
    /* 0x2F */ u8 unk2F;
} NcBaSpline;

typedef struct {
    u8 pad0[0x8];
    u16 unk8;
} UNKncbaspline_entrypoint_6_ARG1;

void _ncbaspline_entrypoint_5(PlayerState*, void*, void*);
void _ncbaspline_entrypoint_6(PlayerState*, UNKncbaspline_entrypoint_6_ARG1 *, void*);
void ncbaspline_entrypoint_7(PlayerState*, s32);
s32 _ncbaspline_entrypoint_8(PlayerState*);


#endif
