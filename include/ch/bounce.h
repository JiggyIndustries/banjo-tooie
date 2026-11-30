#ifndef __CH_BOUNCE_H__
#define __CH_BOUNCE_H__

#include "common.h"
#include "props.h"
#include "core2/actor_array.h"

typedef struct {
    /* 0x00 */ f32 yaw;
    /* 0x04 */ f32 velocityScale;
    /* 0x08 */ f32 unk8;
} Unk80127188;

void _chbounce_entrypoint_0(void);
void _chbounce_entrypoint_1(void);
void _chbounce_entrypoint_2(f32);
void _chbounce_entrypoint_3(f32);
Actor* _chbounce_entrypoint_5(s32, Actor*);
void _chbounce_entrypoint_6(s32, f32*);
Actor* _chbounce_entrypoint_7(s32, f32*, PropId);
void _chbounce_entrypoint_8(Actor*);
f32* _chbounce_entrypoint_9(Actor*);
s32 _chbounce_entrypoint_10(Actor*);

#endif
