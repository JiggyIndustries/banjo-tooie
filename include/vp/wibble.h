#ifndef __VP_WIBBLE_H__
#define __VP_WIBBLE_H__

#include "common.h"
#include "core1/1E2B200.h"
#include "core1/heap.h"
#include "core2/1EB2840.h"
#include "core2/1EC8070.h"
#include "db/vpl.h"

typedef struct {
    /* 0x00 */ f32 period;
    /* 0x04 */ f32 amplitude;
    /* 0x08 */ f32 speed;
    /* 0x0C */ u8 shade;
    /* 0x0D */ u8 scroll;
    /* 0x0E */ s16 id;
} VpWibbleConfig;

typedef struct {
    /* 0x00 */ f32 lo[3];
    /* 0x0C */ f32 hi[3];
    /* 0x18 */ s16 centerY;
    /* 0x1A */ s16 amplitude;
    /* 0x1C */ f32 scrollScale;
    /* 0x20 */ f32 shadeScale;
    /* 0x24 */ f32 phase;
    /* 0x28 */ f32 frequency;
    /* 0x2C */ f32 speed;
    /* 0x30 */ u8 shadeBase;
    /* 0x31 */ u8 mode;
    /* 0x32 */ u8 shade;
    /* 0x33 */ u8 scroll;
    /* 0x34 */ s32 count;
    /* 0x38 */ s16 blockIds[1];
} VpWibble;

VpWibble *_vpwibble_entrypoint_0(DbVpl *, DbVplEntry *);
void _vpwibble_entrypoint_1(void *);
void _vpwibble_entrypoint_2(VpWibble *, DbVpl *);
void _vpwibble_entrypoint_3(VpWibble *, s32, Vtx *, s32);

#endif
