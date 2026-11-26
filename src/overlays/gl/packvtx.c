#include "gl/packvtx.h"

GlPackVtx* glpackvtx_entrypoint_0(VertexList *model, u32* palette, s32 tint[3])
{
    GlPackVtx* end;
    GlPackVtx* buf;
    GlPackVtx* p;
    Vtx* vtx;
    s32 count;
    s32 color[4];

    count = func_800B2344(model);
    buf = heap_alloc(count * sizeof(GlPackVtx));
    end = buf + count;
    vtx = func_800B2190(model);
    for (p = buf; p < end; p++) {
        if (palette != NULL) {
            _dbpalette_entrypoint_0(palette, vtx->v.flag & 0x1FF, color);
            p->color[0] = (vtx->v.cn[0] * color[0]) >> 8;
            p->color[1] = (vtx->v.cn[1] * color[1]) >> 8;
            p->color[2] = (vtx->v.cn[2] * color[2]) >> 8;
        } else {
            p->color[0] = vtx->v.cn[0];
            p->color[1] = vtx->v.cn[1];
            p->color[2] = vtx->v.cn[2];
        }
        vtx++;
        if (tint != NULL && (tint[0] != 0xFF || tint[1] != 0xFF || tint[2] != 0xFF)) {
            p->color[0] = (p->color[0] * tint[0]) >> 8;
            p->color[1] = (p->color[1] * tint[1]) >> 8;
            p->color[2] = (p->color[2] * tint[2]) >> 8;
        }
        p->unk0 = p->unk2 = p->unk4 = 0;
    }
    return buf;
}

void glpackvtx_entrypoint_1(GlPackVtx *arg0)
{
    heap_free(arg0);
}
