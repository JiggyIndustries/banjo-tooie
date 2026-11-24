#ifndef __CH_ARMOUREDCAVEMAN_H__
#define __CH_ARMOUREDCAVEMAN_H__

#include "common.h"
#include "jiggies.h"
#include "core1/1E2F380.h"
#include "core2/1E93440.h"
#include "core2/1E9A960.h"
#include "core2/1EA9160.h"
#include "core2/1EB3750.h"
#include "core2/rand.h"
#include "core2/1EBAA10.h"
#include "core2/1EC4CC0.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC070.h"
#include "core2/1EDCA30.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4270.h"
#include "core2/1EE5DF0.h"
#include "ch/baddiesetup.h"
#include "gc/dialogcamera.h"
#include "gl/cutDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddieDll.h"
#include "su/baddiefade.h"
#include "su/deflect.h"
#include "su/eggmisc.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 flag;
    /* 0x14 */ s32 index;
} ArmouredCavemanData;

#endif
