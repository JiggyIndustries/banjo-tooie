#include "db/morph.h"

// VertexList's dirty bit, read by the halfword.
typedef struct {
    /* 0x00 */ u8 pad0[0x16];
    /* 0x16 */ u16 pad16 : 15;
    /* 0x16 */ u16 dirty : 1;
} DbMorphVtxList;

// func_80800000_dbmorph
DbMorphEntry* __dbmorph_findEntry(DbMorph* morph, s32 id)
{
    DbMorphEntry* entry;
    s32 i;

    entry = morph->entries;
    for (i = 0; i < morph->count; i++) {
        if (id == entry->id) {
            return entry;
        }
        entry = (DbMorphEntry*)((u8*)entry + entry->size);
    }
    return NULL;
}

s32 dbmorph_entrypoint_0(DbMorph* morph)
{
    return morph->unk2;
}

s32 dbmorph_entrypoint_1(DbMorph* morph)
{
    return morph->count;
}

// The number of targets of entry id.
s32 dbmorph_entrypoint_2(DbMorph* morph, s32 id)
{
    return __dbmorph_findEntry(morph, id)->count;
}

// Blends entry id's targets into vtxList by weights, from baseList.
void dbmorph_entrypoint_3(DbMorph* morph, VertexList* vtxList, VertexList *baseList, s32 id, f32* weights)
{
    s32 pad[8];
    DbMorphEntry* entry;
    DbMorphTarget* target;
    Vtx* base;
    Vtx* vtxs;
    Vtx* dst;
    Vtx* src;
    Vtx_t* delta;
    s16* index;
    s32 morphed;
    s32 i;
    f32 w;
    s32 r;
    s32 g;
    s32 b;
    s32 a;
    s16 dx;
    s16 dy;
    s16 dz;
    s16 ds;
    s16 dt;

    morphed = ((DbMorphVtxList *) vtxList)->dirty;
    entry = __dbmorph_findEntry(morph, id);
    base = func_800B2190(baseList);
    vtxs = func_800B2190(vtxList);
    src = &base[entry->vtxStart];
    dst = &vtxs[entry->vtxStart];
    if (morphed) {
        for (i = entry->vtxCount; i != 0; dst++, src++) {
            if (src->v.flag & 0x4000) {
                aligned4_memcpy(dst, src, sizeof(Vtx));
                i--;
            }
        }
        morphed = FALSE;
    }
    target = entry->targets;
    for (i = 0; i < entry->count; i++) {
        w = *weights++;
        if (w != 0.0f) {
            delta = target->vtx;
            index = (s16*)&delta[target->count];
            dx = delta->ob[0] * w;
            dy = delta->ob[1] * w;
            dz = delta->ob[2] * w;
            r = delta->cn[0];
            g = delta->cn[1];
            b = delta->cn[2];
            a = delta->cn[3];
            ds = delta->tc[0] * w;
            dt = delta->tc[1] * w;
            morphed = TRUE;
            for (; *index >= -1; index++) {
                if (*index == -1) {
                    delta++;
                    dx = delta->ob[0] * w;
                    dy = delta->ob[1] * w;
                    dz = delta->ob[2] * w;
                    r = delta->cn[0];
                    g = delta->cn[1];
                    b = delta->cn[2];
                    a = delta->cn[3];
                    ds = delta->tc[0] * w;
                    dt = delta->tc[1] * w;
                } else {
                    dst = &vtxs[*index];
                    src = &base[*index];
                    dst->v.ob[0] += dx;
                    dst->v.ob[1] += dy;
                    dst->v.ob[2] += dz;
                    dst->v.tc[0] += ds;
                    dst->v.tc[1] += dt;
                    dst->v.cn[0] += (r - src->v.cn[0]) * w;
                    dst->v.cn[1] += (g - src->v.cn[1]) * w;
                    dst->v.cn[2] += (b - src->v.cn[2]) * w;
                    dst->v.cn[3] += (a - src->v.cn[3]) * w;
                }
            }
            index++;
        } else {
            index = (s16*)&target->vtx[target->count];
            while (*index++ != -2) {}
        }
        if ((intptr_t) index & 3) {
            index++;
        }
        target = (DbMorphTarget*)index;
    }
    ((DbMorphVtxList *) vtxList)->dirty = morphed;
}

// Moves entry id's vertices by its bone's matrix in mtxs, into vtxList.
void dbmorph_entrypoint_4(DbMorph* morph, VertexList* vtxList, VertexList *baseList, s32 id, AnimMtxList *mtxs)
{
    s32 n;
    s16* p;
    s16* pos;
    s32 count;
    Vtx* vtxs;
    Vtx* vtx;
    DbMorphEntry* entry;

    entry = __dbmorph_findEntry(morph, id);
    count = entry->vtxCount;
    vtxs = func_800B2190(vtxList);
    if (((DbMorphVtxList *) vtxList)->dirty) {
        vtx = &vtxs[entry->vtxStart];
    } else {
        vtx = &func_800B2190(baseList)[entry->vtxStart];
    }
    pos = func_80100480(4, count);
    p = pos;
    for (n = count; n != 0; vtx++) {
        if (vtx->v.flag & 0x4000) {
            *p++ = vtx->v.ob[0];
            *p++ = vtx->v.ob[1];
            *p++ = vtx->v.ob[2];
            n--;
        }
    }
    n = count;
    func_80116568(animMtxList_get(mtxs, entry->bone), pos, pos, count);
    p = pos;
    for (vtx = &vtxs[entry->vtxStart]; n != 0; vtx++) {
        if (vtx->v.flag & 0x4000) {
            vtx->v.ob[0] = *p++;
            vtx->v.ob[1] = *p++;
            vtx->v.ob[2] = *p++;
            n--;
        }
    }
}
