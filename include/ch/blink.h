#ifndef __CH_BLINK_H__
#define __CH_BLINK_H__

#include "common.h"
#include "core1/handle.h"
#include "core2/time.h"
#include "core2/rand.h"
#include "core2/model/modelRender.h"
#include "core2/mlscalar.h"
#include "core2/float_asm.h"

typedef struct {
    /* 0x00 */ f32 value[2];
    /* 0x08 */ f32 target[2];
    /* 0x10 */ f32 speed[2];
    /* 0x18 */ f32 timer;
    /* 0x1C */ s32 step;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 type;
    /* 0x28 */ s32 unk28;
} Blink;

s16 _chblink_entrypoint_1(s32);
void _chblink_entrypoint_2(s16);
void _chblink_entrypoint_3(s16);
void _chblink_entrypoint_4(s16);
void chblink_entrypoint_0(Blink* arg0, s32 arg1);
s16 chblink_entrypoint_1(s32 type);
void chblink_entrypoint_2(s16 arg0);
void chblink_entrypoint_3(s16 arg0);
void chblink_entrypoint_4(s16 arg0);

#endif
