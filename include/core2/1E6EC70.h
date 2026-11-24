#ifndef __CORE2_1E6EC70_H__
#define __CORE2_1E6EC70_H__

#include <ultra64.h>

#include "common.h"
#include "ba/playerstate.h"
#include "bs/state.h"
#include "core2/1E75920.h"
#include "core2/1E77A20.h"
#include "core2/1EAD6C0.h"
#include "core2/1ECD170.h"
#include "player.h"

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
} unkStruct80095388;

// Code
s32 func_80095380(void);
s32 func_80095388(s32*, s32, unkStruct80095388*, s32);
s32 func_800953E0(PlayerState*, s32*, s32);
void func_80095490(PlayerState*);
s32 func_800954E8(PlayerState*, s32*);
f32 func_80095534(PlayerState*);
s32 func_8009557C(PlayerState *);
void func_80095588(PlayerState*, s32);
void func_800955CC(PlayerState*);
void func_8009561C(PlayerState*);
void func_800956B8(PlayerState *);

#endif // __CORE2_1E6EC70_H__
