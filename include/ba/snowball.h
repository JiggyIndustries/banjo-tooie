#ifndef __BA_SNOWBALL_H__
#define __BA_SNOWBALL_H__

#include "common.h"
#include "ba/playerstate.h"
#include "transformations.h"
#include "core1/trig.h"
#include "core2/playerutils.h"
#include "ba/model.h"
#include "ba/groundprobe.h"
#include "ba/bounds.h"
#include "ba/playerposition.h"
#include "ba/sfx.h"
#include "core2/bs/statemachine.h"
#include "core2/health.h"
#include "ba/camera.h"
#include "core2/font/print.h"
#include "core2/particle/particle.h"
#include "core2/time.h"
#include "core2/anim/boneoverride.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/musicplayer.h"
#include "core2/rand.h"
#include "ba/flag.h"
#include "ba/wobble.h"
#include "ba/yaw.h"

typedef struct ba_snowball_s {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ u8 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ u8 unk28;
    /* 0x29 */ u8 pad29[0x3];
    /* 0x2C */ u8 unk2C;
    /* 0x2D */ u8 unk2D;
} BaSnowball;

void func_808001B8_basnowball(PlayerState*, s32);
void _basnowball_entrypoint_1(PlayerState*);
void _basnowball_entrypoint_2(PlayerState*);
f32 _basnowball_entrypoint_3(PlayerState*);
f32 _basnowball_entrypoint_4(PlayerState*);
void _basnowball_entrypoint_7(PlayerState*);
void _basnowball_entrypoint_8(PlayerState*, s32);
void _basnowball_entrypoint_9(PlayerState*, f32);
void _basnowball_entrypoint_10(PlayerState*);
void _basnowball_entrypoint_11(s32);
void _basnowball_entrypoint_12(PlayerState*);

#endif
