#ifndef __CH_BEEHIVE_H__
#define __CH_BEEHIVE_H__

#include "common.h"
#include "core2/1E93440.h"
#include "core2/1E9A960.h"
#include "core2/1EB5E70.h"
#include "core2/1EC8070.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "ch/exploder.h"
#include "su/baddieaudioquick.h"
#include "su/baddiesect.h"

typedef struct {
    /* 0x00 */ s32 sect;
    /* 0x04 */ u8 pad4[0xC];
    /* 0x10 */ f32 home[3];
} BeehiveActorData;

#endif
