#ifndef __SU_COASTERPLAYER_H__
#define __SU_COASTERPLAYER_H__

#include "common.h"
#include "core1/1E2D890.h"
#include "core2/rand.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC070.h"
#include "core2/1EE06E0.h"
#include "core2/1EE4270.h"
#include "su/baddieDll.h"
#include "su/baddiefade.h"
#include "su/baddiejoy.h"
#include "su/coaster.h"
#include "su/coasterdata.h"
#include "su/coasterhit.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ u8 pad10[0x8];
    /* 0x18 */ u32 unk18_28 : 4;
    /* 0x18 */ u32 pad18_22 : 6;
    /* 0x18 */ u32 unk18_21 : 1;
    /* 0x18 */ u32 pad18_0 : 21;
} CoasterMem;

void _sucoasterplayer_entrypoint_0(Actor *);
void _sucoasterplayer_entrypoint_1(Actor *);
s32 sucoasterplayer_entrypoint_2(Actor*, f32);
s32 sucoasterplayer_entrypoint_3(Actor*);

#endif
