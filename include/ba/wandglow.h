#ifndef __BA_WANDGLOW_H__
#define __BA_WANDGLOW_H__

#include <ultra64.h>

#include "common.h"
#include "ba/playerstate.h"
#include "ba/hitbox.h"
#include "core2/ml.h"
#include "core2/character.h"

typedef struct ba_wandglow_s {
    f32 unk0[3];
    Unk80132ED0 *unkC;
    u8 unk10;
} BaWandGlow;

void _bawandglow_entrypoint_1(Unk80132ED0 *arg0, s32 arg1);
void _bawandglow_entrypoint_2(s32 arg0);
void _bawandglow_entrypoint_3(PlayerState *self, f32);
void _bawandglow_entrypoint_4(PlayerState *self, s32);
void _bawandglow_entrypoint_5(PlayerState *self);
void _bawandglow_entrypoint_6(PlayerState *self);
void _bawandglow_entrypoint_7(PlayerState *self);

#endif 
