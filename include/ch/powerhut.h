#ifndef __CH_POWERHUT_H__
#define __CH_POWERHUT_H__

#include "common.h"
#include "core1/1E29B60.h"
#include "core1/1E2F380.h"
#include "core2/1E93440.h"
#include "core2/1EA1DA0.h"
#include "core2/1EAF950.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/rand.h"
#include "core2/1EB5E70.h"
#include "core2/1EBAA10.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "ca/pod.h"
#include "ch/glowbo.h"
#include "ch/mumbo/pad.h"
#include "gc/cubesearch.h"
#include "gl/cutDll.h"
#include "su/baddieDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/mumbofx.h"

typedef struct {
    /* 0x00 */ u16 flag;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
} PowerHutConfig;

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ s16 state;
    /* 0x0E */ u8 unkE;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
} PowerHutMem;

s32 _chpowerhut_entrypoint_0(Actor*, PowerHutConfig*);
s32 _chpowerhut_entrypoint_1(Actor*, PowerHutConfig*);
s32 _chpowerhut_entrypoint_3(Actor*, s32, s32, PowerHutConfig*);
int _chpowerhut_entrypoint_4(Actor*, f32, PowerHutConfig*);

#endif
