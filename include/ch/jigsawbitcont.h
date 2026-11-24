#ifndef __CH_JIGSAWBITCONT_H__
#define __CH_JIGSAWBITCONT_H__

#include "common.h"
#include "core1/1E29B60.h"
#include "core2/1E93440.h"
#include "core2/1EA9160.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/rand.h"
#include "core2/1EBCFC0.h"
#include "core2/1EC8070.h"
#include "core2/1ED4E30.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDFED0.h"
#include "core2/1EE1510.h"
#include "core2/1EE5DF0.h"
#include "ch/jigsawcollect.h"
#include "gc/cubesearch.h"
#include "su/baddieaudioquick.h"
#include "su/baddiebounce.h"
#include "su/baddieDll.h"

typedef struct {
    /* 0x00 */ s16 jiggyId;
    /* 0x02 */ s16 count;
    /* 0x04 */ f32 minDelay;
    /* 0x08 */ f32 maxDelay;
    /* 0x0C */ s16 flag;
    /* 0x0E */ s16 firstFlag;
} JigsawBitContEntry;

typedef struct {
    /* 0x00 */ f32 positions[3][3];
    /* 0x24 */ s16 collected;
} JigsawBitContMem;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 timer;
} JigsawBitContData;

typedef struct {
    /* 0x00 */ f32 home[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ u8 pad10[0xC];
    /* 0x1C */ f32 unk1C;
} JigsawBitData;

#endif
