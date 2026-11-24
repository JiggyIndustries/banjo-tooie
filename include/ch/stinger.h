#ifndef __CH_STINGER_H__
#define __CH_STINGER_H__

#include <ultra64.h>
#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1E8F430.h"
#include "core2/1E93440.h"
#include "core2/1EA0210.h"
#include "core2/1EA5130.h"
#include "core2/1EA6B20.h"
#include "core2/1EB2840.h"
#include "core2/rand.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4270.h"
#include "su/missilehome.h"

typedef struct {
    /* 0x00 */ MissileHome missile;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18[3];
    /* 0x24 */ f32 unk24;
    /* 0x28 */ u8 unk28;
} StingerMem;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 velocity[3];
    /* 0x1C */ f32 unk1C;
} StingerData;

Unk80132ED0* _chstinger_entrypoint_0(f32[3], f32[3], f32[3], f32, s32);

#endif // __Ch_STINGER_H__
