#ifndef __CH_ANGLERBOSS_BUBBLE_H__
#define __CH_ANGLERBOSS_BUBBLE_H__

#include "common.h"
#include "core1/1E2B200.h"
#include "core1/1E2D890.h"
#include "core2/1E8DFA0.h"
#include "core2/1E93440.h"
#include "core2/1EB2840.h"
#include "core2/rand.h"
#include "core2/1EBCFC0.h"
#include "core2/1EC4CC0.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4270.h"
#include "ch/bubble.h"
#include "su/baddieaudioquick.h"

typedef struct {
    /* 0x00 */ f32 timer;
    /* 0x04 */ s32 presses;
    /* 0x08 */ u8 pad8[0x14];
    /* 0x1C */ f32 period;
} AnglerBossBubbleData;

#endif
