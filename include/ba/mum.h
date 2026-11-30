#ifndef __BA_MUM_H__
#define __BA_MUM_H__

#include <ultra64.h>
#include "ba/model.h"
#include "ba/playerposition.h"
#include "core2/font/print.h"
#include "core2/particle/particle.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "ba/physics.h"
#include "ba/playerstate.h"

typedef struct ba_mum_s {
    /* 0x0 */ u8 pad0[0x4];
    /* 0x4 */ f32 unk4;
} BaMum;

void _bamum_entrypoint_1(PlayerState *);
void _bamum_entrypoint_2(PlayerState*);
void _bamum_entrypoint_3(PlayerState*);
extern void _bamum_entrypoint_4(PlayerState *self, s32 idx);
extern void _bamum_entrypoint_5(PlayerState *self, f32);

#endif // __BA_MUM_H__
