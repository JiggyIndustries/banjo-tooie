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

struct DbTexList;
struct DbZone;
struct AnimMtxList;
struct VertexList;
struct BoneTransformList;
struct DbAnim;
struct GlPackVtx;
struct UNKfunc_800DBEB0_ARG0;
struct Unk800B3310;

typedef struct {
    /* 0x00 */ u8 pad0[0x8];
    /* 0x08 */ Gfx list[];
} GfxList;

typedef struct {
    /* 0x00 */ u8 pad0[0x4];
    /* 0x04 */ s16 count;
    /* 0x06 */ u8 pad6[0x2];
    /* 0x08 */ u8 entries[][8];
} ModelRenderTexList;

typedef struct ModelRenderState {
    /* 0x00 */ f32 scale;
    /* 0x04 */ f32* unk4;
    /* 0x08 */ f32* unk8;
    /* 0x0C */ f32* unkC;
    /* 0x10 */ f32* unk10;
    /* 0x14 */ ModelRenderTexList* unk14;
    /* 0x18 */ GfxList* gfx_list;
    /* 0x1C */ struct VertexList* unk1C;
    /* 0x20 */ struct AnimMtxList* anim_mtx_list;
    /* 0x24 */ u8 unk24;
    /* 0x28 */ struct DbZone* unk28;
    /* 0x2C */ struct GlPackVtx *unk2C;
    /* 0x30 */ s8 (*unk30)[4];
    /* 0x34 */ struct DbAnim *unk34;
    /* 0x38 */ Mtx *unk38;
} ModelRenderState;

typedef struct {
    /* 0x00 */ u32 cmd;
    /* 0x04 */ s32 next_offset;
} GeoCmd;

void func_800DE2A4(GraphicsBuffers*, GeoCmd*);
void func_800DE318(void);
ModelBin *func_800DE448(f32* position, f32* arg1, f32 scale, f32* arg3, ModelBin *arg4);
ModelBin *func_800DE498(GraphicsBuffers*, f32*, f32*, f32, f32*, ModelBin*);
struct BoneTransformList *func_800DF324(void);
s32 func_800DF33C(s32);
s32 func_800DF350(void);
void func_800DF35C(void);
void func_800DF38C(void);
void func_800DF3E0(void);
void func_800DF410(s32 a0);
void func_800DF41C(struct BoneTransformList *);
f32 func_800DF428(f32);
void func_800DF440(s32);
void func_800DF464(f32);
void func_800DF470(s32);
void func_800DF47C(void (*)(void *), void *);
void func_800DF490(void (*)(void *), void *);
void func_800DF4B0(s32);
void func_800DF4CC(f32*);

void func_800DF500(f32, f32, f32);
void func_800DF540(MtxF*);
void func_800DF574(s32);
void func_800DF580(s32*, s32*);
void func_800DF5D8(s32, s32, s32, s32);
void func_800DF660(s32, s32, struct Unk800B3310 *, s32);
void func_800DF6BC(s32, s32);
void func_800DF714(Mtx *);
void func_800DF720(struct GlPackVtx *);
void func_800DF72C(struct AnimMtxList *);
void func_800DF738(struct UNKfunc_800DBEB0_ARG0 *);
void func_800DF744(s32, s32);
void func_800DF758(s32*);
void func_800DF7C4(s32, s32);
void func_800DF7DC(struct DbTexList *);
void func_800DF7E8(u8);
void func_800DF7F8(s32, f32, f32);
void func_800DF818(struct VertexList *);
void func_800DF824(void*);
void func_800DF830(s32);
void func_800DF83C(void*);
void func_800DF848(void*, void*);
void func_800DF874(void);
struct VertexList *func_800DF8B4(ModelRenderState *);
struct GlPackVtx *func_800DF8BC(ModelRenderState *);
f32 func_800DF8C4(ModelRenderState *);
void *func_800DF8CC(ModelRenderState *);
int func_800DF8D4(ModelRenderState *);
f32* func_800DF8F8(ModelRenderState *);
void func_800DF900(ModelRenderState *);
ModelBin *func_800DF944(GraphicsBuffers* a0, f32* coords, f32 a2, f32 a3, f32* a4, s32 a5, ModelBin *a6);

#endif // __CORE2_1EB5E60_H__
