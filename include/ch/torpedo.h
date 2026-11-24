#ifndef __CH_TORPEDO_H__
#define __CH_TORPEDO_H__

#include "common.h"
#include "core2/1E93440.h"
#include "core2/1EA0210.h"
#include "core2/1EA1DA0.h"
#include "core2/1EA5130.h"
#include "core2/1EA6B20.h"
#include "core2/1EB2840.h"
#include "core2/1EBAA10.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4270.h"
#include "core2/1EE5DF0.h"
#include "ch/light/fader.h"
#include "fx/airbub.h"
#include "fx/dlsmoke.h"
#include "su/missilehome.h"

typedef void (*TorpedoCallback)(Unk80132ED0* marker, s32 msg, s32 arg);

typedef struct {
    /* 0x00 */ MissileHome missile;
    /* 0x14 */ f32 prevPos[3];
    /* 0x20 */ f32 timer;
    /* 0x24 */ f32 waterY;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ TorpedoCallback callback;
    /* 0x30 */ s32 callbackArg;
} TorpedoMem;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 velocity[3];
    /* 0x1C */ f32 unk1C;
} TorpedoData;

Unk80132ED0* _chtorpedo_entrypoint_0(f32 position[3], f32 arg1[3], f32 velocity[3], TorpedoCallback callback, s32 arg4, f32 waterY);

#endif
