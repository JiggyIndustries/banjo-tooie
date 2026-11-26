#include "vp/flicker.h"

VpFlicker* vpflicker_entrypoint_0(DbVpl* vpl, DbVplEntry* entry)
{
    VpFlicker* flicker;
    DbVplRange* begin;
    DbVplRange* end;
    DbVplRange* range;

    flicker = heap_alloc(vpl->blockCount * 2 + 8);
    begin = entry->ranges;
    end = vpl->blockCount + entry->ranges;
    flicker->count = 0;
    flicker->brightness = 1.0f;
    for (range = begin; range < end; range++) {
        if (range->unk2 != 0) {
            flicker->blockIds[flicker->count] = range - begin;
            flicker->count++;
        }
    }
    return flicker;
}

void vpflicker_entrypoint_1(void* arg0) 
{
    heap_free(arg0);
}
void vpflicker_entrypoint_2(VpFlicker* flicker, DbVpl* vpl)
{
    DbVplBlock* blocks;
    s16* ids;
    s32 i;

    flicker->brightness += rand2_fBounded(-0.04f, 0.04f);
    flicker->brightness = (1.0f < flicker->brightness) ? 1.0f : flicker->brightness;
    flicker->brightness = (flicker->brightness < 0.8f) ? 0.8f : flicker->brightness;
    blocks = (DbVplBlock*)((u8 *) vpl + vpl->blockOffset);
    ids = flicker->blockIds;
    for (i = 0; i < flicker->count; i++) {
        blocks[ids[i]].unk3 = TRUE;
    }
}

void vpflicker_entrypoint_3(VpFlicker* flicker, s32 arg1, Vtx* vtx, s32 count)
{
    Vtx* end;
    f32 brightness;

    brightness = flicker->brightness;
    for (end = vtx + count; vtx < end; vtx++) {
        vtx->v.cn[0] = (u32)vtx->v.cn[0] * brightness;
        vtx->v.cn[1] = (u32)vtx->v.cn[1] * brightness;
        vtx->v.cn[2] = (u32)vtx->v.cn[2] * brightness;
    }
}
