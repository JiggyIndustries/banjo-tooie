#ifndef __BA_REACT_H__
#define __BA_REACT_H__

#include <ultra64.h>
#include "ba/playerstate.h"

typedef struct {
    /* 0x0 */ u8 unk0;
    /* 0x1 */ u8 unk1;
    /* 0x4 */ f32 unk4;
    /* 0x8 */ f32 unk8;
    /* 0xC */ f32 unkC;
} BaReactInfo;

typedef struct ba_react_s {
    /* 0x0 */ BaReactInfo *info;
} BaReact;

void _bareact_entrypoint_1(PlayerState *self, s32);
s32 _bareact_entrypoint_2(PlayerState*);
f32 _bareact_entrypoint_3(PlayerState *self);
f32 _bareact_entrypoint_4(PlayerState *self);
f32 _bareact_entrypoint_5(PlayerState *self);

#endif // __BA_REACT_H__
