#ifndef __VP_GLOW_H__
#define __VP_GLOW_H__

#include "common.h"
#include "core1/heap.h"
#include "core2/1EB2840.h"
#include "db/vpl.h"

typedef struct {
    /* 0x00 */ f32 brightness;
    /* 0x04 */ f32 speed;
    /* 0x08 */ s32 count;
    /* 0x0C */ s16 blockIds[1];
} VpGlow;

VpGlow *_vpglow_entrypoint_0(DbVpl *, DbVplEntry *);
void _vpglow_entrypoint_1(void *);
void _vpglow_entrypoint_2(VpGlow *, DbVpl *);
void _vpglow_entrypoint_3(VpGlow *, s32, Vtx *, s32);

#endif
