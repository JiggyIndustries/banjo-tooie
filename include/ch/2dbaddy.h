#ifndef __CH_2DBADDY_H__
#define __CH_2DBADDY_H__

#include "common.h"
#include "core2/1EB2840.h"
#include "core2/rand.h"
#include "core2/1EC8070.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC070.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDCA30.h"
#include "core2/1EE27C0.h"
#include "core2/1EE5DF0.h"
#include "su/baddieaudioquick.h"
#include "su/baddieDll.h"
#include "su/baddiejoy.h"
#include "su/baddierouteDll.h"
#include "su/coaster.h"

typedef struct {
    /* 0x00 */ s16 position[3];
    /* 0x06 */ s16 unk6;
} Ch2dBaddyCoaster;

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
} Ch2dBaddyData;

#endif
