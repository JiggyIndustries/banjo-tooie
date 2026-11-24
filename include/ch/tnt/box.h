#ifndef __CH_TNT_BOX_H__
#define __CH_TNT_BOX_H__

#include "common.h"
#include "core1/1E29B60.h"
#include "core1/1E2F380.h"
#include "core2/1E691A0.h"
#include "core2/1E8DFA0.h"
#include "core2/1E93440.h"
#include "core2/1E97EF0.h"
#include "core2/1EA1DA0.h"
#include "core2/1EAF950.h"
#include "core2/1EB2840.h"
#include "core2/rand.h"
#include "core2/1EB5E70.h"
#include "core2/1EBAA10.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC070.h"
#include "core2/1EDCA30.h"
#include "core2/1EE06E0.h"
#include "core2/1EE1510.h"
#include "core2/1EE4270.h"
#include "core2/1EE5DF0.h"
#include "ch/light/fader.h"
#include "su/baddieaudioquick.h"
#include "su/baddiefade.h"
#include "su/baddiejoy.h"

typedef struct {
    /* 0x00 */ f32 target[3];
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ f32 velocity[3];
} TntBoxData;

#endif
