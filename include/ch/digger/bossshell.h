#ifndef __CH_DIGGER_BOSSSHELL_H__
#define __CH_DIGGER_BOSSSHELL_H__

#include "common.h"
#include "core1/1E2B200.h"
#include "core1/1E2F380.h"
#include "core2/1E93440.h"
#include "core2/1EA1DA0.h"
#include "core2/1EB2840.h"
#include "core2/1EBAA10.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC070.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDCA30.h"
#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4270.h"
#include "core2/1EE5DF0.h"
#include "ch/light/fader.h"
#include "fx/egg.h"
#include "fx/genlist.h"
#include "su/baddieaudioquick.h"
#include "su/baddiefade.h"

typedef struct {
    /* 0x00 */ f32 target[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 velocity[3];
} DiggerBossShellActorData;

#endif
