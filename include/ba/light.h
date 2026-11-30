#ifndef __BA_LIGHT_H__
#define __BA_LIGHT_H__

#include "common.h"

#include "ba/playerstate.h"
#include "ba/model.h"
#include "ba/playerposition.h"
#include "ba/tint.h"
#include "core2/lightset.h"
#include "core2/vtx/gclights.h"
#include "core2/model/modelRender.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"

struct LightSet;

typedef struct ba_unknown_B4_s {
    /* 0x00 */ s8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ struct LightSet *unk4;
    /* 0x08 */ s32 unk8[3];
} BaUnknownB4;

void func_800A21C8(PlayerState*);
void func_800A22A8(PlayerState*);
void func_800A22C8(s32[3], s32[3]);
void func_800A2314(PlayerState*, s32[3]);
void func_800A235C(PlayerState*);
void func_800A2534(PlayerState*);
void func_800A2540(PlayerState*, s32);
s32 func_800A25D0(PlayerState*);
void func_800A25DC(PlayerState*, s32);
void func_800A266C(PlayerState*);

#endif
