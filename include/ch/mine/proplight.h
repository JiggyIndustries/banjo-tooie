#ifndef __CH_MINE_PROPLIGHT_H__
#define __CH_MINE_PROPLIGHT_H__

#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1EAF950.h"
#include "core2/1EB5E70.h"
#include "core2/1EC4CC0.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDCA30.h"
#include "core2/1EE1510.h"
#include "core2/1EE4020.h"
#include "gc/cubesearch.h"
#include "gs/proplookup.h"

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u32 unk2 : 8;
    /* 0x03 */ u32 unk3 : 8;
    /* 0x04 */ s16 position[3];
    /* 0x0A */ u32 unkA : 8;
    /* 0x0B */ u32 unkB_6 : 2;
    /* 0x0B */ u32 unkB_5 : 1;
    /* 0x0B */ u32 unkB_4 : 1;
    /* 0x0B */ u32 unkB_0 : 4;
} PropLightRecord;

#endif
