#ifndef __VP_LIGHT_H__
#define __VP_LIGHT_H__

#include "common.h"
#include "memory.h"
#include "core1/heap.h"
#include "core2/vtx/gclights.h"
#include "db/vpl.h"

typedef struct {
    /* 0x00 */ u8 active;
    /* 0x01 */ u8 count;
    /* 0x02 */ u8 ids[14];
} VpLight;

VpLight *_vplight_entrypoint_0(DbVpl *, DbVplEntry *);
void _vplight_entrypoint_1(void *);
void _vplight_entrypoint_2(VpLight *, DbVpl *);
void _vplight_entrypoint_3(VpLight *, s32, Vtx *, s32);
void _vplight_entrypoint_4(Vtx *, s32);

#endif
