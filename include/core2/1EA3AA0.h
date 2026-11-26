#ifndef __CORE2_1EA3AA0_H__
#define __CORE2_1EA3AA0_H__

#include <ultra64.h>
#include "core1/mlmtx.h"
#include "core1/1E2B200.h"
#include "core1/heap.h"
#include "core1/mlmtx.h"
#include "core2/1EB2C90.h"
#include "core2/1EC8070.h"
#include "core2/1EB2EF0.h"
#include "core2/1ECBCC0.h"

typedef struct Unk800CA334 {
    /* 0x000 */ f32 position[3];
    /* 0x00C */ f32 unkC[3];
    /* 0x018 */ f32 rotation[3];
    /* 0x024 */ f32 unk24[4][4];
    /* 0x064 */ MtxF unk64;
    /* 0x0A4 */ MtxF unkA4;
    /* 0x0E4 */ f32 fovy;
    /* 0x0E8 */ f32 aspect;
    /* 0x0EC */ f32 near;
    /* 0x0F0 */ f32 far;
    /* 0x0F4 */ f32 unkF4;
    /* 0x0F8 */ f32 unkF8[3];
    /* 0x104 */ f32 unk104[3];
    /* 0x110 */ f32 unk110[3];
    /* 0x11C */ f32 unk11C[3];
    /* 0x128 */ f32 unk128[5][3];
    /* 0x164 */ f32 unk164;
} Unk800CA334;

// func_800CA1B0
// func_800CA218
// func_800CA2A8
void func_800CA314(Unk800CA334 *, Unk800CA334 *);
Unk800CA334* func_800CA334(void);
void func_800CA364(Unk800CA334 *);
Unk800CA334 *func_800CA384(Unk800CA334 *);
void func_800CA3A4(Unk800CA334*, f32);
void func_800CA3F4(Unk800CA334*, f32[3], f32);
void func_800CA440(Unk800CA334*);
void func_800CA510(Unk800CA334*, f32);
void func_800CA558(Unk800CA334*, f32);
void func_800CA5B8(Unk800CA334 *, f32*);
void func_800CA5D8(Unk800CA334 *, s32*);
void func_800CA5F8(Unk800CA334*, f32, f32, f32);
void func_800CA628(Unk800CA334*, f32[3], f32[3]);
void func_800CA668(Unk800CA334*, f32[3]);
void func_800CA688(Unk800CA334*, f32, f32, f32);
void func_800CA6C0(Unk800CA334*, f32, f32);
void func_800CA6D4(Unk800CA334*, f32*, f32*);
f32 func_800CA6E8(Unk800CA334*);
void func_800CA6F0(Unk800CA334*, f32);
f32 func_800CA6FC(Unk800CA334*);
f32 func_800CA704(Unk800CA334*, f32[3], f32[3]);
void func_800CA740(Unk800CA334*, f32[3]);
// func_800CA768
// func_800CA794
f32 func_800CA79C(Unk800CA334*);
MtxF* func_800CA7A4(Unk800CA334*);
MtxF* func_800CA7AC(Unk800CA334*);
f32 func_800CA7B4(Unk800CA334*);
// func_800CA7BC
void func_800CA7E4(Unk800CA334*, f32[3]);
void func_800CA810(Unk800CA334*, s32[3]);
void func_800CA8B4(Unk800CA334*, f32[3], f32[3]);
// func_800CA8F4
void func_800CA934(Unk800CA334*, s16[3]);
void func_800CA9D8(Unk800CA334*, f32[3]);
void func_800CAA00(Unk800CA334*, f32*, f32*, f32*);
f32 func_800CAA1C(Unk800CA334*);
s32 func_800CAA24(Unk800CA334*, f32[3], f32[3]);
s32 func_800CAB70(Unk800CA334*, s16[3], s16[3]);
s32 func_800CACEC(Unk800CA334*, f32[3], f32);
s32 func_800CAD9C(Unk800CA334*, f32, f32, f32);
s32 func_800CAEA4(Unk800CA334*, f32, f32, f32);
f32 func_800CAF00(Unk800CA334*, f32);
void func_800CAF34(Unk800CA334*);
void func_800CB0E8(Unk800CA334*, f32[3], s32);
u16 func_800CB124(Unk800CA334*, MtxF*);

#endif // __CORE2_1EA3AA0_H__
