#ifndef __BA_SQUASH__
#define __BA_SQUASH__


#include <ultra64.h>
#include "common.h"
#include "core1/trig.h"
#include "ba/model.h"
#include "ba/sfx.h"
#include "core2/time.h"
#include "core2/anim/boneoverride.h"
#include "core2/mlscalar.h"
#include "ba/physics.h"
#include "ba/playerstate.h"

typedef struct ba_squash_s {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 state;
    /* 0x02 */ u8 unk2;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
} BaSquash;

s32 basquash_entrypoint_0(void);
// func_80800008_basquash
void _basquash_entrypoint_1(PlayerState *);
void _basquash_entrypoint_2(PlayerState*);
void _basquash_entrypoint_3(PlayerState *, s32);
// basquash_entrypoint_3
// func_80800140_basquash
// func_80800260_basquash
void _basquash_entrypoint_4(PlayerState*);

#endif // __BA_SQUASH__
