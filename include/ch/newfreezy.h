#ifndef __CH_NEWFREEZY_H__
#define __CH_NEWFREEZY_H__

#include "common.h"

// How one bone of an actor freezes. On event 0x38 an actor hands over its table of these and returns the count.
typedef struct {
    /* 0x0 */ s32 bone;
    /* 0x4 */ f32 scale_mul;
    /* 0x8 */ s8 model;
    /* 0x9 */ s8 parent;
} FreezyConfig;

Actor* _chnewfreezy_entrypoint_0(Unk80132ED0*, s32, s32, s32);

#endif
