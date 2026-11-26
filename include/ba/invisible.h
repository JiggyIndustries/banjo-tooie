#ifndef __BA_INVISIBLE_H__
#define __BA_INVISIBLE_H__

#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1E76CC0.h"
#include "core2/1EB2840.h"
#include "core2/1EC8070.h"
#include "core2/1ECB9F0.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/statetimer.h"
#include "ba/yaw.h"

typedef struct {
    /* 0x00 */ u8 state;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ u8 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
} BaInvisibleFade;

typedef struct ba_invisible_s {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ BaInvisibleFade fade[2];
} BaInvisible;

void bainvisible_entrypoint_1(PlayerState*, f32, f32);
f32 _bainvisible_entrypoint_2(PlayerState*, s32);
void _bainvisible_entrypoint_3(PlayerState*);
void _bainvisible_entrypoint_4(PlayerState*);
void _bainvisible_entrypoint_6(PlayerState*);
void _bainvisible_entrypoint_9(PlayerState * *, s32, f32*);

#endif
