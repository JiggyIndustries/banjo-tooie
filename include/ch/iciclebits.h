#ifndef __CH_ICICLEBITS_H__
#define __CH_ICICLEBITS_H__

#include "common.h"
#include "core1/bamotor.h"
#include "core2/particle/particle.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/actorevent.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"
#include "core2/actormodel.h"
#include "core2/actorcollision.h"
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
