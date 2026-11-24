#ifndef __CH_BKCART_H__
#define __CH_BKCART_H__

#include "common.h"
#include "core2/1E9A960.h"
#include "core2/1EAAD80.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1ECA640.h"
#include "core2/1ECD170.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDCA30.h"
#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4270.h"
#include "core2/1EE5DF0.h"
#include "ch/bounce.h"
#include "gc/dialogcamera.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/baddierouteDll.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 routeIndex;
    /* 0x14 */ f32 targetSpeed;
} BkCartData;

#define BKCART_DATA(a) ((BkCartData*)((a)->actorData))

typedef struct {
    /* 0x00 */ u8 pad0[6];
    /* 0x06 */ u16 unk6;
} BkCartRoute;

#endif
