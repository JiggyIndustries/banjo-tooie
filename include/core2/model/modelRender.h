#ifndef __CORE2_MODEL_MODELRENDER_H__
#define __CORE2_MODEL_MODELRENDER_H__

#include "common.h"
#include "core1/mlmtx.h"
#include "ba/model.h"
#include "core2/gameloop.h"
#include "core2/asset.h"
#include "core2/anim/animtexturecache.h"
#include "core2/vec3farray.h"
#include "core2/model/modelRender.h"
#include "core2/viewport.h"
#include "core2/ml.h"
#include "core2/float_asm.h"
#include "core2/model/envmap.h"
#include "core1/gu_matrix.h"
#include "core2/model/lightnormal.h"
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
struct LightSet;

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
    /* 0x14 */ ModelRenderTexList* textureList;
    /* 0x18 */ GfxList* gfx_list;
    /* 0x1C */ struct VertexList* vertexList;
    /* 0x20 */ struct AnimMtxList* anim_mtx_list;
    /* 0x24 */ u8 animatedTexturesCacheId;
    /* 0x28 */ struct DbZone* cameraAreaList;
    /* 0x2C */ struct GlPackVtx *unk2C;
    /* 0x30 */ s8 (*unk30)[4];
    /* 0x34 */ struct DbAnim *unk34;
    /* 0x38 */ Mtx *unk38;
} ModelRenderState;

typedef struct {
    /* 0x00 */ u32 cmd;
    /* 0x04 */ s32 next_offset;
} GeoCmd;

void modelRender_executeGeoCmds(GraphicsBuffers*, GeoCmd*);
void modelRender_reset(void);
ModelBin *func_800DE448(f32* position, f32* arg1, f32 scale, f32* arg3, ModelBin *arg4);
ModelBin *modelRender_draw(GraphicsBuffers*, f32*, f32*, f32, f32*, ModelBin*);
struct BoneTransformList *modelRender_getBoneTransformList(void);
s32 func_800DF33C(s32);
s32 func_800DF350(void);
void modelRender_free(void);
void modelRender_init(void);
void func_800DF3E0(void);
void modelRender_setAlpha(s32 a0);
void modelRender_setBoneTransformList(struct BoneTransformList *);
f32 func_800DF428(f32);
void func_800DF440(s32);
void func_800DF464(f32);
void func_800DF470(s32);
void modelRender_setPreDrawCallback(void (*)(void *), void *);
void modelRender_setPostDrawCallback(void (*)(void *), void *);
void func_800DF4B0(s32);
void func_800DF4CC(f32*);

void func_800DF500(f32, f32, f32);
void func_800DF540(MtxF*);
void func_800DF574(s32);
void modelRender_setPrimAndEnvColors(s32*, s32*);
void modelRender_setEnvColor(s32, s32, s32, s32);
void func_800DF660(s32, s32, struct LightSet *, s32);
void func_800DF6BC(s32, s32);
void func_800DF714(Mtx *);
void func_800DF720(struct GlPackVtx *);
void func_800DF72C(struct AnimMtxList *);
void modelRender_setRefPoints(struct UNKfunc_800DBEB0_ARG0 *);
void modelRender_setAppendageVisibility(s32, s32);
void func_800DF758(s32*);
void func_800DF7C4(s32, s32);
void modelRender_setTextureList(struct DbTexList *);
void modelRender_setAnimatedTexturesCacheId(u8);
void modelRender_setSecondaryModel(s32, f32, f32);
void modelRender_setVertexList(struct VertexList *);
void func_800DF824(void*);
void modelRender_setDepthMode(s32);
void func_800DF83C(void*);
void func_800DF848(void*, void*);
void modelRender_defrag(void);
struct VertexList *func_800DF8B4(ModelRenderState *);
struct GlPackVtx *func_800DF8BC(ModelRenderState *);
f32 func_800DF8C4(ModelRenderState *);
void *func_800DF8CC(ModelRenderState *);
int func_800DF8D4(ModelRenderState *);
f32* func_800DF8F8(ModelRenderState *);
void func_800DF900(ModelRenderState *);
ModelBin *modelRender_drawOnScreen(GraphicsBuffers* a0, f32* coords, f32 a2, f32 a3, f32* a4, s32 a5, ModelBin *a6);

#endif // __CORE2_MODEL_MODELRENDER_H__
