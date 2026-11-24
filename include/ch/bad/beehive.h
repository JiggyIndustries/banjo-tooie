#ifndef __CH_BAD_BEEHIVE_H__
#define __CH_BAD_BEEHIVE_H__

#include "common.h"
#include "core2/1E93440.h"
#include "core2/1E9A960.h"
#include "core2/1EB2840.h"
#include "core2/rand.h"
#include "core2/1EB5E70.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1ECA640.h"
#include "core2/1ECD170.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC070.h"
#include "core2/1EDFED0.h"
#include "core2/1EE06E0.h"
#include "core2/1EE4270.h"
#include "core2/1EE5DF0.h"
#include "ch/exploder.h"
#include "su/baddieaudioquick.h"
#include "su/baddieDll.h"
#include "su/baddiefade.h"
#include "su/baddiejoy.h"
#include "su/baddierouteDll.h"
#include "su/chase.h"

typedef struct {
    /* 0x00 */ f32 target[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ u8 pad10[4];
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
} BadBeehiveActorData;

typedef struct {
    /* 0x00 */ u8 pad0[6];
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u8 pad8[4];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ f32 home[3];
} BadBeehiveRoute;

#endif
