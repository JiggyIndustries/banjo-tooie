#ifndef __SU_BADDIE_PALLETTE_H__
#define __SU_BADDIE_PALLETTE_H__

#include "common.h"
#include "memory.h"
#include "core2/model/volumelist.h"
#include "core2/model/modelbin.h"
#include "core2/asset.h"
#include "core2/time.h"
#include "core2/model/modelRender.h"
#include "core2/mlscalar.h"
#include "core2/mlmtxf.h"
#include "core2/vtxcache.h"
#include "core2/actormodel.h"
#include "db/palette.h"

typedef struct {
    u16 asset;
    u16 prevAsset;
    s16 state;
    s16 dirty;
    f32 timer;
    f32 duration;
    u8 colors[0x800];
} BaddiePalette;

void _subaddiepalette_entrypoint_0(Actor*, BaddiePalette *, s32);
void _subaddiepalette_entrypoint_1(Actor*, BaddiePalette *);
s32 _subaddiepalette_entrypoint_2(Actor*, BaddiePalette *, u16, f32);
void _subaddiepalette_entrypoint_3(Actor*, BaddiePalette *, ModelBin *);
void _subaddiepalette_entrypoint_4(Actor*, BaddiePalette *);

#endif
