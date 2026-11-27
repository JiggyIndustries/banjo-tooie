#include "db/anim.h"

void dbanim_entrypoint_0(DbAnim* anim, VertexList *vtxList, AnimMtxList *mtxs)
{
    Vtx* vtxs;
    s16* entry;
    s16* pos;
    s16* src;
    s16* index;
    Vtx* vtx;
    s32 i;

    vtxs = func_800B2190(vtxList);
    entry = anim->data;
    for (i = 0; i < anim->count; i++) {
        pos = func_80100480(4, entry[1]);
        src = &entry[3];
        func_80116568(animMtxList_get(mtxs, entry[0]), src, pos, entry[1]);
        index = src;
        index += entry[1] * 3;
        if (anim->hasNormals) {
            index += entry[2] * 2;
        }
        for (; *index >= -1; index++) {
            if (*index == -1) {
                pos += 3;
            } else {
                vtx = &vtxs[*index];
                vtx->v.ob[0] = pos[0];
                vtx->v.ob[1] = pos[1];
                vtx->v.ob[2] = pos[2];
            }
        }
        entry = index + 1;
    }
    osWritebackDCache(vtxs, func_800B2344(vtxList) * sizeof(Vtx));
}

void dbanim_entrypoint_1(DbAnim* anim, VertexList *vtxList, AnimMtxList *mtxs, s8 normals[][4])
{
    Vtx* vtxs;
    s16* entry;
    s16* pos;
    f32* nrm;
    s16* src;
    s16* index;
    Vtx* vtx;
    s8* n;
    s32 i;
    s32 count;

    vtxs = func_800B2190(vtxList);
    entry = anim->data;
    for (i = 0; i < anim->count; i++) {
        pos = func_80100480(4, entry[1]);
        src = &entry[3];
        func_80116568(animMtxList_get(mtxs, entry[0]), src, pos, entry[1]);
        index = src;
        index += entry[1] * 3;
        nrm = func_80100480(2, entry[2]);
        func_801163B0((s8*)index, animMtxList_get(mtxs, entry[0]), nrm, entry[2]);
        index += entry[2] * 2;
        for (; *index >= -1; index++) {
            if (*index == -1) {
                pos += 3;
            } else {
                vtx = &vtxs[*index];
                vtx->v.ob[0] = pos[0];
                vtx->v.ob[1] = pos[1];
                vtx->v.ob[2] = pos[2];
                n = &normals[*index][0];
                n[0] = nrm[0] * 127.0f;
                n[1] = nrm[1] * 127.0f;
                n[2] = nrm[2] * 127.0f;
                nrm += 3;
            }
        }
        entry = index + 1;
    }
    count = func_800B2344(vtxList);
    osWritebackDCache(vtxs, count * sizeof(Vtx));
    osWritebackDCache(normals, count * 4);
}
