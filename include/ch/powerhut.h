#ifndef __CH_POWERHUT_H__
#define __CH_POWERHUT_H__

#include "common.h"
#include "core1/init.h"
#include "core1/bamotor.h"
#include "core2/particle/particle.h"
#include "core2/vtx/gclights.h"
#include "core2/asset.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/rand.h"
#include "core2/model/modelRender.h"
#include "core2/nc/camera_motor2.h"
#include "core2/ml.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actoranim.h"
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
