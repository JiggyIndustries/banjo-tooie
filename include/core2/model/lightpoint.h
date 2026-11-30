#ifndef __CORE2_MODEL_LIGHTPOINT_H__
#define __CORE2_MODEL_LIGHTPOINT_H__

#include "common.h"
#include "core1/mlmtx.h"
#include "core2/model/volumelist.h"
#include "core2/vtx/gclights.h"
#include "core2/model/modelRender.h"

typedef struct {
    /* 0x00 */ s32 position[3];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 color[3];
    /* 0x24 */ f32 unk24;
} Unk8010E924;

typedef struct {
    /* 0x00 */ ModelRenderState *unk0;
    /* 0x04 */ s32 unk4[3];
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x14 */ Unk8010E924* unk14;
    /* 0x18 */ Unk8010E924* unk18;
    /* 0x1C */ Unk8010E924 unk1C[9];
    /* 0x184 */ u8 pad184[0xC];
} Unk80137080;

Unk80137080* func_8010E810(void);
Unk8010E924* func_8010E81C(f32);
Unk8010E924* func_8010E924(s32, f32*, f32, f32);
void func_8010EACC(ModelRenderState *, s32, f32 *);
void func_8010EBE4(VertexList *, void *, GlPackVtx *);
void func_8010EECC(ModelRenderState *, s32, void *, f32 *);

#endif
