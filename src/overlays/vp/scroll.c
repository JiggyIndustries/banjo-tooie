#include "vp/scroll.h"

VpScroll* vpscroll_entrypoint_0(DbVpl* vpl, DbVplEntry* entry)
{
    VpScroll* scroll;
    DbVplRange* begin;
    DbVplRange* end;
    DbVplRange* range;

    scroll = heap_alloc(vpl->blockCount * 2 + 0x10);
    begin = entry->ranges;
    end = vpl->blockCount + entry->ranges;
    scroll->count = 0;
    scroll->scrollT = 0;
    scroll->offset = 0.0f;
    scroll->speed = entry->id % 100;
    for (range = begin; range < end; range++) {
        if (range->unk2 != 0) {
            scroll->blockIds[scroll->count] = range - begin;
            scroll->count++;
        }
    }
    return scroll;
}

void vpscroll_entrypoint_1(void* arg0) 
{
    heap_free(arg0);
}
void vpscroll_entrypoint_2(VpScroll* scroll, DbVpl* vpl)
{
    f32 dt;
    s32 scrollT;
    DbVplBlock* blocks;
    s16* ids;
    s32 i;

    dt = time_getDelta();
    scroll->offset += scroll->speed * 64.0f * dt;
    scrollT = scroll->offset;
    if (scrollT > 0x2000) {
        scroll->offset -= 8192.0f;
        scrollT = scroll->offset;
    }
    scroll->scrollT = scrollT;
    blocks = (DbVplBlock*)((u8 *) vpl + vpl->blockOffset);
    ids = scroll->blockIds;
    for (i = 0; i < scroll->count; i++) {
        blocks[ids[i]].unk3 = TRUE;
    }
}

void vpscroll_entrypoint_3(VpScroll* scroll, s32 arg1, Vtx* vtx, s32 count)
{
    Vtx* end;
    s16 scrollT;

    scrollT = scroll->scrollT;
    for (end = vtx + count; vtx < end; vtx++) {
        vtx->v.tc[1] += scrollT;
    }
}
