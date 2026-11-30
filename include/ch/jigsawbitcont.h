#ifndef __CH_JIGSAWBITCONT_H__
#define __CH_JIGSAWBITCONT_H__

#include "common.h"
#include "core1/init.h"
#include "core2/particle/particle.h"
#include "core2/collectable.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/rand.h"
#include "core2/viewport.h"
#include "core2/ml.h"
#include "core2/musicplayer.h"
#include "core2/actor_array.h"
#include "core2/actoranim.h"
#include "core2/actorlist.h"
#include "core2/actorspawn.h"
#include "core2/actorplayer.h"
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
