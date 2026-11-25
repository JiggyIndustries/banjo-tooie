#ifndef __CORE2_1EB5E70_H__
#define __CORE2_1EB5E70_H__

#include "common.h"
#include "core1/mlmtx.h"
#include "core2/1E6B900.h"
#include "core2/1E80A70.h"
#include "core2/1EAF950.h"
#include "core2/1EB52C0.h"
#include "core2/1EB57A0.h"
#include "core2/1EB5E70.h"
#include "core2/1EBCFC0.h"
#include "core2/1EC8070.h"
#include "core2/1ECB9F0.h"
#include "core2/1EE8860.h"
#include "core1/1E2B7B0.h"
#include "core2/1EE7960.h"
#include "db/anim.h"
#include "AssetStructs.h"

typedef struct {
    /* 0x00 */ u32 cmd;
    /* 0x04 */ s32 next_offset;
} GeoCmd;

void func_800DE2A4(GraphicsBuffers*, GeoCmd*);
void func_800DE318(void);
void* func_800DE448(f32* position, f32* arg1, f32 scale, f32* arg3, void *arg4);
void* func_800DE498(GraphicsBuffers*, f32*, f32*, f32, f32*, ModelBin*);
s32 func_800DF324(void);
s32 func_800DF33C(s32);
s32 func_800DF350(void);
void func_800DF35C(void);
void func_800DF38C(void);
void func_800DF3E0();
void func_800DF410(s32 a0);
void func_800DF41C(s32);
f32 func_800DF428(f32);
void func_800DF440(s32);
void func_800DF464(f32);
void func_800DF470(s32);
void func_800DF47C(s32(*)(Actor*), Actor*);
void func_800DF490(s32(*)(Actor*), Actor*);
void func_800DF4B0(s32);
void func_800DF4CC(f32*);

void func_800DF500(f32, f32, f32);
void func_800DF540(MtxF*);
void func_800DF574(s32);
void func_800DF580(s32*, s32*);
void func_800DF5D8(s32, s32, s32, s32);
void func_800DF660(s32, s32, void*, s32);
void func_800DF6BC(s32, s32);
void func_800DF714(void*);
void func_800DF720(s32);
void func_800DF72C(s32);
void func_800DF738(void*);
void func_800DF744(s32, s32);
void func_800DF758(s32*);
void func_800DF7C4(s32, s32);
void func_800DF7DC(s32);
void func_800DF7E8(u8);
void func_800DF7F8(s32, f32, f32);
void func_800DF818(s32);
void func_800DF824(void*);
void func_800DF830(s32);
void func_800DF83C(void*);
void func_800DF848(void*, void*);
void func_800DF874(void);
void* func_800DF8B4(void*);
s32 func_800DF8BC(void*);
f32 func_800DF8C4(void*);
void *func_800DF8CC(void*);
int func_800DF8D4(void*);
f32* func_800DF8F8(void*);
void func_800DF900(void*);
void* func_800DF944(GraphicsBuffers* a0, f32* coords, f32 a2, f32 a3, f32* a4, s32 a5, void *a6);

#endif // __CORE2_1EB5E60_H__
