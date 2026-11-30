#ifndef __SU_EXPRESSMORPH_H__
#define __SU_EXPRESSMORPH_H__

#include "common.h"
#include "core2/anim/anim_defrag.h"
#include "core2/model/modelbin.h"
#include "core2/map/warp_dispatch.h"
#include "core2/time.h"
#include "core2/actormodel.h"
#include "db/morph.h"

typedef struct {
    /* 0x00 */ s16 id;
    /* 0x04 */ f32 target[4];
    /* 0x14 */ f32 delay[4];
} ExpressMorphFrame;

typedef struct {
    /* 0x00 */ ExpressMorphFrame* frames;
    /* 0x04 */ s16 id;
    /* 0x06 */ u8 frameCount;
    /* 0x07 */ u8 valueCount;
    /* 0x08 */ u8 flags;
} ExpressMorphInfo;

typedef struct {
    /* 0x00 */ s16 id;
    /* 0x02 */ s16 index;
    /* 0x04 */ u8 pad4;
    /* 0x05 */ u8 frame;
    /* 0x06 */ u8 morphEntryId;
    /* 0x08 */ f32 values[1];
} ExpressMorph;

s32 _suexpressmorph_entrypoint_0(s16);
void _suexpressmorph_entrypoint_1(ExpressMorph*);
void _suexpressmorph_entrypoint_2(ExpressMorph*, Actor*);
void _suexpressmorph_entrypoint_3(ExpressMorph*, s16);
void _suexpressmorph_entrypoint_4(ExpressMorph*, s32);
void _suexpressmorph_entrypoint_5(ExpressMorph*, s16);

#endif
