#ifndef __CORE2_COLLISION_DISPATCH_H__
#define __CORE2_COLLISION_DISPATCH_H__
#include "common.h"
#include "core2/ml.h"

struct CollisionTri;

typedef struct CollisionTri *(*Unk8012AA40Func0)(f32*, f32*, f32*, s32);
typedef struct CollisionTri *(*Unk8012AA40Func4)(f32 *, f32 *, f32, f32 *, s32, s32);
typedef struct CollisionTri *(*Unk8012AA40Func8)(f32*, f32, f32*, s32);
typedef struct ModelBin *(*Unk8012AA40FuncC)(void);

typedef struct {
    /* 0x00 */ Unk8012AA40Func0 unk0;
    /* 0x04 */ Unk8012AA40Func4 unk4;
    /* 0x08 */ Unk8012AA40Func8 unk8;
    /* 0x0C */ Unk8012AA40FuncC unkC;
} Unk8012AA40Entry;

typedef struct {
    /* 0x00 */ Unk8012AA40Entry entries[8];
    /* 0x80 */ Unk8012AA40Entry* end;
    /* 0x84 */ struct ModelBin *unk84;
} Unk8012AA40;

f32 func_800C6920(f32*, f32, f32, s32);
s32 func_800C696C(f32*, f32, f32, s32, f32*);
struct ModelBin *func_800C69FC(void);
void func_800C6A08(Unk8012AA40Func0, Unk8012AA40Func4, Unk8012AA40Func8);
void func_800C6A28(Unk8012AA40Func0, Unk8012AA40Func4, Unk8012AA40Func8, Unk8012AA40FuncC);
void func_800C6A60(void);
void func_800C6A68(void);
struct CollisionTri *func_800C6A7C(f32*, f32*, f32*, s32);
struct CollisionTri *func_800C6B78(f32*, f32*, f32, f32 *, s32, s32);
struct CollisionTri *func_800C6C94(f32*, f32, f32*, s32);

#endif
