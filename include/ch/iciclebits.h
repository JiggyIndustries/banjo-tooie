#ifndef __CH_ICICLEBITS_H__
#define __CH_ICICLEBITS_H__

#include "common.h"
#include "core1/1E2F380.h"
#include "core2/1E93440.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EC8070.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDCA30.h"
#include "core2/1EE27C0.h"
#include "ca/pod.h"
#include "su/baddieDll.h"
#include "su/baddieaudioquick.h"

typedef struct {
    /* 0x00 */ s16 position[3];
    /* 0x06 */ u16 flag;
    /* 0x08 */ u16 sfx;
} IcicleBitsInfo;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 index;
    /* 0x14 */ f32 baseY;
    /* 0x18 */ u8 pad18[0x4];
    /* 0x1C */ f32 speed;
} IcicleBitsData;

#endif
