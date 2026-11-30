#ifndef __BA_SHAKE__
#define __BA_SHAKE__


#include <ultra64.h>
#include "common.h"
#include "ba/playerposition.h"
#include "core2/nc/camera_motor2.h"
#include "ba/motor.h"
#include "ba/playerstate.h"

typedef struct {
    /* 0x0 */ f32 unk0;
    /* 0x4 */ f32 unk4;
    /* 0x8 */ f32 unk8;
} BaShakeInfo;

typedef struct {
    /* 0x0 */ f32 unk0;
    /* 0x4 */ f32 unk4;
} BaShakeScale;

void _bashake_entrypoint_0(PlayerState*, s32, s32);
void _bashake_entrypoint_1(PlayerState*, s32, s32);

#endif // __BA_SHAKE__
