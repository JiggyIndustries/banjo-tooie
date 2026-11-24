#ifndef __BA_SNOWBALL_H__
#define __BA_SNOWBALL_H__

#include "common.h"
#include "ba/playerstate.h"
#include "transformations.h"
#include "core1/1E2B200.h"
#include "core2/1E66990.h"
#include "core2/1E6B900.h"
#include "core2/1E6F080.h"
#include "core2/1E72180.h"
#include "core2/1E75920.h"
#include "core2/1E76CC0.h"
#include "core2/1E77A20.h"
#include "core2/1E7AB30.h"
#include "core2/1E7D460.h"
#include "core2/1E8F430.h"
#include "core2/1E93440.h"
#include "core2/1EB2840.h"
#include "core2/1EBA250.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ED4E30.h"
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
