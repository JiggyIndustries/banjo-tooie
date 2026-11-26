#ifndef __VP_FLICKER_H__
#define __VP_FLICKER_H__

#include "common.h"
#include "core1/heap.h"
#include "core2/rand.h"
#include "db/vpl.h"

typedef struct {
    /* 0x00 */ f32 brightness;
    /* 0x04 */ s32 count;
    /* 0x08 */ s16 blockIds[1];
} VpFlicker;

VpFlicker *_vpflicker_entrypoint_0(DbVpl *, DbVplEntry *);
void _vpflicker_entrypoint_1(void *);
void _vpflicker_entrypoint_2(VpFlicker *, DbVpl *);
void _vpflicker_entrypoint_3(VpFlicker *, s32, Vtx *, s32);

#endif
