#include "gl/id.h"

void glid_entrypoint_0(GlIdMake* make, s32 id, GlIdRunFunc func, void *arg)
{
    Vtx* vtx;
    GlIdMakeEntry* entry;
    GlIdMakeRun* run;
    GlIdMakeRun* end;
    Vtx* src;
    s32 i;

    vtx = func_800B2190(make->vtxList);
    entry = (GlIdMakeEntry*)(make + 1);
    for (i = 0; i < make->count; i++) {
        if (id == entry->id) {
            end = entry->runCount + (GlIdMakeRun*)(entry + 1);
            src = (Vtx*)end;
            for (run = (GlIdMakeRun*)(entry + 1); run < end; run++) {
                func(entry->id, src, &vtx[run->start], run->count, arg);
                src += run->count;
            }
            return;
        }
        entry = (GlIdMakeEntry*)((u8*)entry + entry->size);
    }
}

void glid_entrypoint_1(GlIdMake* make, s32 id, GlIdRunPairFunc func, void* arg)
{
    Vtx* vtx;
    Vtx* vtx2;
    GlIdMakeEntry* entry;
    GlIdMakeRun* run;
    GlIdMakeRun* end;
    Vtx* src;
    Vtx* dst;
    Vtx* dst2;
    s32 i;

    vtx = func_800B2190(make->vtxList);
    vtx2 = func_800B2190(make->vtxList2);
    entry = (GlIdMakeEntry*)(make + 1);
    for (i = 0; i < make->count; i++) {
        if (id == entry->id) {
            end = entry->runCount + (GlIdMakeRun*)(entry + 1);
            src = (Vtx*)end;
            for (run = (GlIdMakeRun*)(entry + 1); run < end; run++) {
                dst = &vtx[run->start];
                dst2 = &vtx2[run->start];
                func(src, dst, dst2, run->count, arg);
                src += run->count;
            }
            return;
        }
        entry = (GlIdMakeEntry*)((u8*)entry + entry->size);
    }
}

void glid_entrypoint_2(GlIdMake* make, s32 id, GlIdVtxFunc func, void *arg)
{
    Vtx* vtx;
    GlIdMakeEntry* entry;
    GlIdMakeRun* run;
    GlIdMakeRun* end;
    Vtx* src;
    Vtx* dst;
    Vtx* dstEnd;
    s32 i;

    vtx = func_800B2190(make->vtxList);
    entry = (GlIdMakeEntry*)(make + 1);
    for (i = 0; i < make->count; i++) {
        if (id == entry->id) {
            end = entry->runCount + (GlIdMakeRun*)(entry + 1);
            src = (Vtx*)end;
            for (run = (GlIdMakeRun*)(entry + 1); run < end; run++) {
                dst = &vtx[run->start];
                dstEnd = dst + run->count;
                for (; dst < dstEnd; dst++) {
                    func(entry->id, src, dst, arg);
                    src++;
                }
            }
            return;
        }
        entry = (GlIdMakeEntry*)((u8*)entry + entry->size);
    }
}

void glid_entrypoint_3(GlIdMake* make, s32 id, GlIdNormalFunc func, Unk80132ED0 *arg)
{
    Vtx* vtx;
    void* normals;
    GlIdMakeEntry* entry;
    GlIdMakeRun* run;
    GlIdMakeRun* end;
    Vtx* src;
    Vtx* dst;
    Vtx* dstEnd;
    s8* normal;
    s32 i;

    vtx = func_800B2190(make->vtxList);
    normals = func_800B27A0(asset_load(make->assetId));
    entry = (GlIdMakeEntry*)(make + 1);
    for (i = 0; i < make->count; i++) {
        if (id == entry->id) {
            end = entry->runCount + (GlIdMakeRun*)(entry + 1);
            src = (Vtx*)end;
            for (run = (GlIdMakeRun*)(entry + 1); run < end; run++) {
                dst = &vtx[run->start];
                dstEnd = dst + run->count;
                normal = _dbvtxnormal_entrypoint_0(normals, run->start);
                for (; dst < dstEnd; dst++) {
                    func(src, dst, arg, normal);
                    src++;
                    normal += 4;
                }
            }
            return;
        }
        entry = (GlIdMakeEntry*)((u8*)entry + entry->size);
    }
}

void glid_entrypoint_4(GlIdMake* make, GlIdVtxFunc func, void* arg)
{
    Vtx* vtx;
    GlIdMakeEntry* entry;
    GlIdMakeRun* run;
    GlIdMakeRun* end;
    s32 i;
    Vtx* src;
    Vtx* dst;
    Vtx* dstEnd;

    vtx = func_800B2190(make->vtxList);
    entry = (GlIdMakeEntry*)(make + 1);
    for (i = 0; i < make->count; i++) {
        end = entry->runCount + (GlIdMakeRun*)(entry + 1);
        src = (Vtx*)end;
        for (run = (GlIdMakeRun*)(entry + 1); run < end; run++) {
            dst = &vtx[run->start];
            dstEnd = dst + run->count;
            for (; dst < dstEnd; dst++) {
                func(entry->id, src, dst, arg);
                src++;
            }
        }
        entry = (GlIdMakeEntry*)((u8*)entry + entry->size);
    }
}

void glid_entrypoint_5(GlIdMake* make, VertexList *vtxList)
{
    make->vtxList = vtxList;
}

void glid_entrypoint_6(GlIdMake* make, VertexList *vtxList)
{
    make->vtxList2 = vtxList;
}
