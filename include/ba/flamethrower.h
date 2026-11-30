#ifndef __BA_FLAMETHROWER_H__
#define __BA_FLAMETHROWER_H__

#include "common.h"

#include "core2/mlscalar.h"
#include "ba/flameline.h"
#include "ba/playerstate.h"

typedef struct ba_flamethrower_s {
    /* 0x0 */ void (*unk0)(PlayerState*, f32*, f32*);
    /* 0x4 */ f32 unk4;
    /* 0x8 */ f32 unk8;
    /* 0xC */ u8 unkC;
} BaFlamethrower;

s32 baflamethrower_entrypoint_0(void);
// func_80800008_baflamethrower
// func_80800088_baflamethrower
void _baflamethrower_entrypoint_1(PlayerState*);
void _baflamethrower_entrypoint_2(PlayerState*, void (*)(PlayerState*, f32*, f32*));
void _baflamethrower_entrypoint_3(PlayerState*);
void _baflamethrower_entrypoint_4(PlayerState*);
void _baflamethrower_entrypoint_5(PlayerState*);

#endif // __BA_BKFLAMETHROWER_H__
