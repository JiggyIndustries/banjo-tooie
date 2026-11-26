#ifndef __VP_SCROLL_H__
#define __VP_SCROLL_H__

#include "common.h"
#include "core1/heap.h"
#include "core2/1EB2840.h"
#include "db/vpl.h"

typedef struct {
    /* 0x00 */ f32 offset;
    /* 0x04 */ s16 scrollT;
    /* 0x08 */ f32 speed;
    /* 0x0C */ s32 count;
    /* 0x10 */ s16 blockIds[1];
} VpScroll;

VpScroll *_vpscroll_entrypoint_0(DbVpl *, DbVplEntry *);
void _vpscroll_entrypoint_1(void *);
void _vpscroll_entrypoint_2(VpScroll *, DbVpl *);
void _vpscroll_entrypoint_3(VpScroll *, s32, Vtx *, s32);

#endif
