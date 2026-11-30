#ifndef __GL_PACKVTX_H__
#define __GL_PACKVTX_H__

#include "common.h"
#include "core1/heap.h"
#include "core2/model/volumelist.h"
#include "db/palette.h"

struct VertexList;

typedef struct GlPackVtx {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ u8 color[3];
} GlPackVtx;

GlPackVtx* _glpackvtx_entrypoint_0(struct VertexList *, u32*, s32[3]);
void _glpackvtx_entrypoint_1(GlPackVtx *);

#endif
