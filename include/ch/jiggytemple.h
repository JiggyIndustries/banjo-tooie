#ifndef __CH_JIGGYTEMPLE_H__
#define __CH_JIGGYTEMPLE_H__

#include "common.h"
#include "core1/1E2F380.h"
#include "core2/1E8DFA0.h"
#include "core2/1E93440.h"
#include "core2/1E99980.h"
#include "core2/1E9A960.h"
#include "core2/1EA9160.h"
#include "core2/1EABAC0.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB45C0.h"
#include "core2/1EBAA10.h"
#include "core2/1EBCFC0.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECB9F0.h"
#include "core2/1ECD170.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDCA30.h"
#include "core2/1EE5DF0.h"
#include "ca/pod.h"
#include "ch/door.h"
#include "ch/doormake.h"
#include "gc/dialogcamera.h"
#include "gl/cutDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddiedialog.h"
#include "su/fade.h"
#include "su/jiggy.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x4];
    /* 0x04 */ f32 fade;
    /* 0x08 */ f32 progress;
    /* 0x0C */ u8 sfx;
    /* 0x10 */ f32 rate;
    /* 0x14 */ Emitter *particles;
    /* 0x18 */ s32 unk18;
} JiggyTempleData;

#endif
