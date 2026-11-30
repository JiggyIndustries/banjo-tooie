#ifndef __BA_TINT_H__
#define __BA_TINT_H__

#include <ultra64.h>

#include "common.h"
#include "ba/playerstate.h"
#include "core2/1E6B700.h"
#include "ba/groundprobe.h"
#include "ba/playerposition.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlmtxf.h"
#include "ba/playerapi.h"
#include "core2/actorlist.h"
#include "su/baddiefade.h"

typedef struct ba_unknown_108_s {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x04 */ f32 unk4[3];
} BaUnknown108;

void func_800A1968(PlayerState*, f32[3]);
void func_800A1F0C(PlayerState*, s32[3]);
void func_800A1F78(PlayerState*);
extern void func_800A2018(PlayerState *, s32);
void func_800A2058(PlayerState*);
void func_800A2060(PlayerState*);

#endif // __BA_TINT_H__
