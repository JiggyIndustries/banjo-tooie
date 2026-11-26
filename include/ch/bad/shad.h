#ifndef __CH_BAD_SHAD_H__
#define __CH_BAD_SHAD_H__

#include "common.h"
#include "core1/1E29B60.h"
#include "core2/1EA0210.h"
#include "core2/1EB45C0.h"
#include "core2/1EB5E70.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDC070.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDCA30.h"
#include "core2/1EDDC40.h"
#include "core2/1EDED00.h"
#include "core2/1EDFED0.h"
#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4020.h"
#include "ch/baddiesetup.h"
#include "su/baddiefade.h"
#include "su/baddieskeleton.h"

typedef struct {
    /* 0x00 */ s32 time;
    /* 0x04 */ u32 flags;
    /* 0x08 */ u8 pad8[4];
    /* 0x0C */ f32 dist;
} ShadActorData;

typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ u32 flags;
} ShadCollisionTri;

void _chbadshad_entrypoint_1(Actor*, f32*, f32);
s32 _chbadshad_entrypoint_2(Actor*, s32, f32, f32*);
void _chbadshad_entrypoint_3(Actor*, f32*, s32, f32, s16*);
void _chbadshad_entrypoint_4(Unk80132ED0*, s32, f32, f32, f32);

#endif
