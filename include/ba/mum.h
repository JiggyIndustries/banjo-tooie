#ifndef __BA_MUM_H__
#define __BA_MUM_H__

#include <ultra64.h>
#include "core2/1E6B900.h"
#include "core2/1E75920.h"
#include "core2/1E8F430.h"
#include "core2/1E93440.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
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
