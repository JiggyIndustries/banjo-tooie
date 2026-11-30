#ifndef __BA_PACKCTRL_H__
#define __BA_PACKCTRL_H__

#include <ultra64.h>

#include "core2/climb.h"
#include "core2/bs/storedState.h"
#include "core2/ml.h"
#include "ba/playerstate.h"

typedef struct ba_packctrl_s {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ u8 unk1C;
} BaPackCtrl;

s32 bapackctrl_entrypoint_1(PlayerState* self);
void bapackctrl_entrypoint_5(PlayerState* self, s32);

s32 _bapackctrl_entrypoint_1(PlayerState* self);
void _bapackctrl_entrypoint_2(PlayerState*);
void _bapackctrl_entrypoint_3(PlayerState*);
void _bapackctrl_entrypoint_5(PlayerState *self, s32);

#endif 
