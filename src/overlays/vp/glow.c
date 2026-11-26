#include "vp/glow.h"

VpGlow* vpglow_entrypoint_0(DbVpl* vpl, DbVplEntry* entry)
{
    VpGlow* glow;
    DbVplRange* begin;
    DbVplRange* end;
    DbVplRange* range;

    glow = heap_alloc(vpl->blockCount * 2 + 0xC);
    begin = entry->ranges;
    end = vpl->blockCount + entry->ranges;
    glow->count = 0;
    glow->brightness = 0.5f;
    glow->speed = (entry->id % 100 + 1.0f) * 0.01f;
    for (range = begin; range < end; range++) {
        if (range->unk2 != 0) {
            glow->blockIds[glow->count] = range - begin;
            glow->count++;
        }
    }
    return glow;
}

void vpglow_entrypoint_1(void* arg0) 
{
    heap_free(arg0);
}
void vpglow_entrypoint_2(VpGlow* glow, DbVpl* vpl)
{
    f32 dt;
    DbVplBlock* blocks;
    s16* ids;
    s32 i;

    dt = time_getDelta();
    glow->brightness += glow->speed * dt;
    if (glow->brightness >= 1.0f) {
        glow->brightness = 1.0f;
        glow->speed = -glow->speed;
    } else if (glow->brightness < 0.3f) {
        glow->brightness = 0.3f;
        glow->speed = -glow->speed;
    }
    blocks = (DbVplBlock*)((u8 *) vpl + vpl->blockOffset);
    ids = glow->blockIds;
    for (i = 0; i < glow->count; i++) {
        blocks[ids[i]].unk3 = TRUE;
    }
}

void vpglow_entrypoint_3(VpGlow* glow, s32 arg1, Vtx* vtx, s32 count)
{
    Vtx* end;
    f32 brightness;

    brightness = glow->brightness;
    for (end = vtx + count; vtx < end; vtx++) {
        vtx->v.cn[0] = (u32)vtx->v.cn[0] * brightness;
        vtx->v.cn[1] = (u32)vtx->v.cn[1] * brightness;
        vtx->v.cn[2] = (u32)vtx->v.cn[2] * brightness;
    }
}
