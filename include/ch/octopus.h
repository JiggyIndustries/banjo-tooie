#ifndef __CH_OCTOPUS_H__
#define __CH_OCTOPUS_H__

#include "common.h"
#include "core2/1E8A670.h"
#include "core2/1EA5130.h"
#include "core2/1EB2840.h"
#include "core2/1EB5E70.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECB9F0.h"
#include "core2/1ECBCC0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDCA30.h"
#include "core2/1EDFED0.h"
#include "su/baddieDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiecustomhits.h"
#include "su/baddiesect.h"
#include "su/expression.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ s32 unk18;
} OctopusData;

struct Unk800CD6B4 *_choctopus_entrypoint_1(void);

#endif
