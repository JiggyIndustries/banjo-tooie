#ifndef __SU_COASTERPLAYER_H__
#define __SU_COASTERPLAYER_H__

#include "common.h"
#include "core1/joy.h"
#include "core2/rand.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/actor_array.h"
#include "core2/actoranim.h"
#include "core2/actorrotation.h"
#include "core2/actorrespawn.h"
#include "core2/actormove.h"
#include "su/baddieDll.h"
#include "su/baddiefade.h"
#include "su/baddiejoy.h"
#include "su/coaster.h"
#include "su/coasterdata.h"
#include "su/coasterhit.h"
#include "su/baddierouteDll.h"

typedef struct {
    /* 0x00 */ RouteResult route;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 unk16;
    /* 0x17 */ s8 unk17;
    /* 0x18 */ u32 unk18_28 : 4;
    /* 0x18 */ u32 unk18_27 : 1;
    /* 0x18 */ u32 unk18_26 : 1;
    /* 0x18 */ u32 unk18_25 : 1;
    /* 0x18 */ u32 unk18_24 : 1;
    /* 0x18 */ u32 unk18_23 : 1;
    /* 0x18 */ u32 unk18_22 : 1;
    /* 0x18 */ u32 unk18_21 : 1;
    /* 0x18 */ u32 unk18_20 : 1;
    /* 0x18 */ u32 unk18_19 : 1;
    /* 0x18 */ u32 pad18_0 : 19;
} CoasterMem;

void _sucoasterplayer_entrypoint_0(Actor *);
void _sucoasterplayer_entrypoint_1(Actor *);
s32 sucoasterplayer_entrypoint_2(Actor*, f32);
s32 sucoasterplayer_entrypoint_3(Actor*);

#endif
