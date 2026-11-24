#ifndef __CH_FOG_H__
#define __CH_FOG_H__

#include "common.h"
#include "core2/1EA78C0.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/rand.h"
#include "core2/1EB5E70.h"
#include "core2/1EBCFC0.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDCA30.h"
#include "su/baddiefade.h"
#include "su/baddiefind.h"

typedef struct {
    /* 0x00 */ f32 dirX;
    /* 0x04 */ f32 dirY;
    /* 0x08 */ u8 pad8[4];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 velocity[3];
    /* 0x1C */ f32 timer;
} FogData;

#endif
