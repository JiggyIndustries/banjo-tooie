#ifndef __CORE2_1E7BAB0_H__
#define __CORE2_1E7BAB0_H__

#include "common.h"

#include "ba/playerstate.h"
#include "core2/1E6B900.h"
#include "core2/1E75920.h"
#include "core2/1E7B250.h"
#include "core2/1E8CC00.h"
#include "core2/1EA1DA0.h"
#include "core2/1EB5E70.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"

struct Unk800B3310;

typedef struct ba_unknown_B4_s {
    /* 0x00 */ s8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ struct Unk800B3310 *unk4;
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
