#include "db/vtxnormal.h"

s8* dbvtxnormal_entrypoint_0(void* arg0, s32 arg1)
{
    return arg1 * 4 + (s8*)arg0;
}

void dbvtxnormal_entrypoint_1(void* arg0) 
{
    heap_free(arg0);
}

void* dbvtxnormal_entrypoint_2(ModelBin *arg0)
{
    void* normals;
    s32 size;

    size = func_800B2344(modelbin_getVtxList(arg0)) * 4;
    normals = heap_alloc(size);
    aligned4_memcpy(normals, func_800B27A0(arg0), size);
    return normals;
}
