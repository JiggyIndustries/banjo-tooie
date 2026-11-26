#ifndef __CH_ANEMONE_H__
#define __CH_ANEMONE_H__

#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1E8A670.h"
#include "core2/1EA5130.h"
#include "core2/1EB2840.h"
#include "core2/rand.h"
#include "core2/1EBA250.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDCA30.h"
#include "core2/1EDFED0.h"
#include "core2/1EE27C0.h"
#include "core2/1EE5DF0.h"
#include "su/baddieDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiecustomhits.h"
#include "su/baddiesect.h"
#include "su/deflect.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ f32 unk1C;
} AnemoneData;

struct Unk800CD6B4 *_chanemone_entrypoint_1(void);

#endif
