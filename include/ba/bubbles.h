#ifndef __BA_BUBBLES_H__
#define __BA_BUBBLES_H__

#include "common.h"
#include <ultra64.h>

#include "ba/playerstate.h"
#include "ba/activeplayer.h"
#include "ba/model.h"
#include "ba/sfx.h"
#include "core2/bs/player_spawn.h"
#include "core2/particle/particle.h"
#include "core2/time.h"
#include "core2/rand.h"
#include "core2/mlscalar.h"
#include "ba/playerapi.h"

typedef struct ba_unknown_30_s {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 unkF;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
} BaUnknown30;

void func_80091054(PlayerState*);
void func_8009105C(PlayerState*);
void func_800910BC(PlayerState *, s32);
void func_80091104(PlayerState*, s32);
void func_80091110(PlayerState*);
void func_80091290(PlayerState *, f32, s32, s32);
void func_800914FC(PlayerState*, f32, s32);
#endif // __BA_BUBBLES_H__
