#include "gl/idmake.h"

f32* func_80800000_glidmake(GlIdMake* make)
{
    return ml_vec3f_is_zero(make->position) ? NULL : make->position;
}

void glidmake_entrypoint_0(GlIdMake* make, s32 id, s16 center[3])
{
    s16 lo[3];
    s16 hi[3];

    glidmake_entrypoint_2(make, id, lo, hi);
    center[0] = (lo[0] + hi[0]) / 2;
    center[1] = (lo[1] + hi[1]) / 2;
    center[2] = (lo[2] + hi[2]) / 2;
}

DbId* glidmake_entrypoint_1(GlIdMake* make)
{
    return func_800B274C(asset_load(make->assetId));
}

void glidmake_entrypoint_2(GlIdMake* make, s32 id, s16 lo[3], s16 hi[3])
{
    s16* p;
    s16* end;
    DbIdEntry* entry;
    Vtx* vtx;
    Vtx* v;
    s32 i;
    f32* position;

    ml_vec3s_clear(lo);
    ml_vec3s_clear(hi);
    entry = _dbid_entrypoint_2(func_800B274C(asset_load(make->assetId)), id);
    if (entry != NULL) {
        vtx = func_800B2190(make->vtxList);
        end = entry->count + entry->values;
        for (p = entry->values; p < end; p++) {
            v = &vtx[*p];
            for (i = 0; i < 3; i++) {
                if (p == entry->values) {
                    lo[i] = hi[i] = v->v.ob[i];
                } else {
                    lo[i] = (v->v.ob[i] < lo[i]) ? v->v.ob[i] : lo[i];
                    hi[i] = (hi[i] < v->v.ob[i]) ? v->v.ob[i] : hi[i];
                }
            }
        }
        position = func_80800000_glidmake(make);
        if (position != NULL) {
            ml_vec3s_add_3f(lo, position);
            ml_vec3s_add_3f(hi, position);
        }
    }
}

s32 glidmake_entrypoint_3(GlIdMake* make, s32 id)
{
    DbIdEntry* entry;

    entry = _dbid_entrypoint_2(func_800B274C(asset_load(make->assetId)), id);
    return (entry != NULL) ? entry->count : 0;
}

void glidmake_entrypoint_4(GlIdMake *arg0)
{
    heap_free(arg0);
}

GlIdMake* glidmake_entrypoint_5(s32 assetId, f32 position[3])
{
    DbId* db;
    ModelBin *model;
    GlIdMake* make;
    VertexList *vtxList;
    DbIdEntry* it;
    GlIdMakeEntry* entry;
    s32 size;
    s32 i;
    GlIdMakeRun* run;
    Vtx* dst;
    s32 j;
    s32 start;
    s32 count;

    model = asset_load(assetId);
    db = func_800B274C(model);
    if (db == NULL) {
        return NULL;
    }
    vtxList = modelbin_getVtxList(model);
    size = _dbid_entrypoint_1(db) * sizeof(Vtx) + db->count * sizeof(GlIdMakeEntry) + sizeof(GlIdMake);
    it = db->entries;
    for (i = 0; i < db->count; i++) {
        size += _dbid_entrypoint_0(db, it->id) * sizeof(GlIdMakeRun);
        it = (DbIdEntry*)&it->values[it->count];
    }
    it = db->entries;
    make = heap_alloc(size);
    make->assetId = assetId;
    make->count = db->count;
    if (position != NULL) {
        ml_vec3f_copy(make->position, position);
    } else {
        ml_vec3f_clear(make->position);
    }
    make->vtxList = vtxList;
    make->vtxList2 = NULL;
    entry = (GlIdMakeEntry*)(make + 1);
    for (i = 0; i < db->count; i++) {
        entry->id = it->id;
        entry->runCount = _dbid_entrypoint_0(db, it->id);
        run = (GlIdMakeRun*)(entry + 1);
        dst = (Vtx*)(run + entry->runCount);
        start = it->values[0];
        count = 1;
        aligned4_memcpy(dst, &((Vtx*)((u8 *) vtxList + 0x18))[it->values[0]], sizeof(Vtx));
        dst++;
        for (j = 1; j < it->count; j++) {
            if (it->values[j] != it->values[j - 1] + 1) {
                run->start = start;
                run->count = count;
                count = 0;
                run++;
                start = it->values[j];
            }
            aligned4_memcpy(dst, &((Vtx*)((u8 *) vtxList + 0x18))[it->values[j]], sizeof(Vtx));
            dst++;
            count++;
        }
        run->start = start;
        run->count = count;
        entry->size = (u8*)dst - (u8*)entry;
        it = (DbIdEntry*)&it->values[it->count];
        entry = (GlIdMakeEntry*)dst;
    }
    return make;
}
