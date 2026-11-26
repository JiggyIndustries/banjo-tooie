#include "db/tex.h"

DbTexList* dbtex_entrypoint_0(DbTexList* src)
{
    DbTexList* dst;
    DbTexEntry* entry;
    DbTexEntry* end;
    u8* data;
    s32 size;

    if (src == NULL) {
        return NULL;
    }
    if (!(src->flags & 0x100)) {
        return NULL;
    }
    size = src->count * 8 + 8;
    dst = heap_alloc_sided(src->dataSize + size, 1);
    rare_memcpy(dst, src, size);
    entry = dst->entries;
    end = entry + dst->count;
    data = (u8*)end;
    for (; entry < end; entry++) {
        func_800E6950(entry->unk0 + 0x1EF6, 0, (ModelBin *) data);
        data += func_800D5944();
    }
    return dst;
}

void dbtex_entrypoint_1(DbTexList* arg0)
{
    if (arg0 != NULL) {
        heap_free(arg0);
    }
}
