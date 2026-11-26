#include "db/vpl.h"

s32* dbvpl_entrypoint_0(DbVpl* vpl, s32 id)
{
    s32 i;
    s32* entry;

    for (i = 0; i < vpl->count; i++) {
        entry = (s32*)(vpl->offsets[i] + (u8 *) vpl);
        if (id == *entry) {
            return entry;
        }
    }
    return NULL;
}

void dbvpl_entrypoint_1(DbVpl *arg0, Vtx* dst, VertexList *vtxList, s32 rgb[3])
{
    Vtx* start;
    Vtx* vtx;
    Vtx* end;
    Vtx* out;
    s32 index;
    s32 j;

    func_800B2324(vtxList, &start, &end);
    for (vtx = start; vtx < end; vtx++) {
        index = vtx->v.flag & 0x7FFF;
        if (index == 0x7FFF) {
            continue;
        }
        out = &dst[index];
        if (rgb[0] != 0xFF || rgb[1] != 0xFF || rgb[2] != 0xFF) {
            for (j = 0; j < 3; j++) {
                vtx->v.cn[j] = (vtx->v.cn[j] * rgb[j]) >> 8;
            }
        }
        aligned8_memcpy(out, vtx, sizeof(Vtx));
        out->v.flag &= 0x8000;
        out->v.flag |= (vtx - start) & 0x7FFF;
    }
}
