#ifndef __CH_MINE_PROPLIGHT_H__
#define __CH_MINE_PROPLIGHT_H__

#include "common.h"
#include "core1/trig.h"
#include "core2/asset.h"
#include "core2/model/modelRender.h"
#include "core2/actor_cubepropsystem.h"
#include "core2/ml.h"
#include "core2/actor_array.h"
#include "core2/actordraw.h"
#include "core2/1EDC7B0.h"
#include "core2/actormodel.h"
#include "core2/actorspawn.h"
#include "core2/actorlayer.h"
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
