#include "vp/wibble.h"

VpWibbleConfig D_80800700_vpwibble[1] = {{4e+02f, 2e+01f, 2e+01f, 0xA, 1, 1200}};
u32 D_80800710_vpwibble[20] = {0x43C80000, 0x41A00000, 0x40800000, 0x32080514, 0x43C80000,
                               0x41A00000, 0x40800000, 0x32000578, 0x43C80000, 0x41A00000,
                               0x40800000, 0x805DC,    0x43C80000, 0x0,        0x40800000,
                               0x32080640, 0x43C80000, 0xC3480000, 0xC2200000, 0x32000834};

VpWibbleConfig* func_80800000_vpwibble(s32 id)
{
    s32 i;

    id -= id % 100;
    for (i = 0; i < 6; i++) {
        if (id == D_80800700_vpwibble[i].id) {
            return &D_80800700_vpwibble[i];
        }
    }
    return D_80800700_vpwibble;
}

void func_808000B0_vpwibble(VpWibble* wibble, s32 id)
{
    VpWibbleConfig* config;
    f32 amplitude;

    config = func_80800000_vpwibble(id);
    id %= 100;
    wibble->scrollScale = config->scroll << 6;
    if (config->scroll) {
        wibble->scroll = TRUE;
    } else {
        wibble->scroll = FALSE;
    }
    wibble->centerY = (wibble->lo[1] + wibble->hi[1]) / 2;
    amplitude = config->amplitude;
    if (amplitude < 0.0f) {
        wibble->amplitude = -amplitude;
        wibble->mode = 2;
    } else if (amplitude > 0.0f) {
        wibble->mode = 0;
        wibble->amplitude = amplitude;
    } else {
        wibble->mode = 1;
        wibble->amplitude = (wibble->hi[1] - wibble->lo[1]) * 0.5f;
    }
    wibble->shadeScale = config->shade / (f32)wibble->amplitude;
    wibble->shadeBase = 0xFF - config->shade;
    if (config->shade) {
        wibble->shade = TRUE;
    } else {
        wibble->shade = FALSE;
    }
    wibble->phase = 0.0f;
    wibble->frequency = 6.2831855f / config->period;
    if (config->speed < 0.0f) {
        wibble->speed = -config->speed;
    } else {
        wibble->speed = id * config->speed;
    }
}

VpWibble* vpwibble_entrypoint_0(DbVpl* vpl, DbVplEntry* entry)
{
    VpWibble* wibble;
    DbVplRange* begin;
    DbVplRange* end;
    DbVplRange* range;

    wibble = heap_alloc(vpl->blockCount * 2 + 0x38);
    begin = entry->ranges;
    end = vpl->blockCount + entry->ranges;
    wibble->count = 0;
    for (range = begin; range < end; range++) {
        if (range->unk2 != 0) {
            wibble->blockIds[wibble->count] = range - begin;
            wibble->count++;
        }
    }
    ml_vec3s_to_vec3f(wibble->lo, entry->lo);
    ml_vec3s_to_vec3f(wibble->hi, entry->hi);
    func_808000B0_vpwibble(wibble, entry->id);
    return wibble;
}

void vpwibble_entrypoint_1(void* arg0) 
{
    heap_free(arg0);
}
void vpwibble_entrypoint_2(VpWibble* wibble, DbVpl* vpl)
{
    DbVplBlock* blocks;
    s16* ids;
    s32 i;

    wibble->phase += time_getDelta() * wibble->speed;
    blocks = (DbVplBlock*)((s32)vpl + vpl->blockOffset);
    ids = wibble->blockIds;
    for (i = 0; i < wibble->count; i++) {
        blocks[ids[i]].unk3 = TRUE;
    }
}

f32 func_808003F0_vpwibble(VpWibble* wibble, Vtx* vtx, f32 scroll[2])
{
    f32 dist;
    f32 h;
    f32 s;
    f32 pos[3];
    f32 t;

    pos[0] = vtx->v.ob[0];
    pos[1] = vtx->v.ob[1];
    pos[2] = vtx->v.ob[2];
    dist = ml_vec3f_magnitude(pos);
    h = func_800137D4(func_800136D0(wibble->frequency * (dist - wibble->phase))) * wibble->amplitude;
    if (wibble->scroll) {
        s = ml_cos2f() * wibble->amplitude * wibble->frequency;
        if (dist > 0.0001f) {
            t = s / dist;
            scroll[0] = pos[0] * t;
            scroll[1] = pos[2] * t;
        } else {
            scroll[0] = pos[0] * s;
            scroll[1] = pos[2] * s;
        }
    }
    return h;
}

void vpwibble_entrypoint_3(VpWibble* wibble, s32 arg1, Vtx* vtx, s32 count)
{
    Vtx* end;
    f32 h;
    f32 scroll[2];
    s32 shade;

    for (end = vtx + count; vtx < end; vtx++) {
        h = func_808003F0_vpwibble(wibble, vtx, scroll);
        if (wibble->mode == 1) {
            vtx->v.ob[1] = wibble->centerY + h;
        } else if (wibble->mode == 2) {
            vtx->v.ob[1] = vtx->v.ob[1] + h;
        }
        if (wibble->shade) {
            shade = wibble->shadeBase + h * wibble->shadeScale;
            vtx->v.cn[0] = (vtx->v.cn[0] * shade) >> 8;
            vtx->v.cn[1] = (vtx->v.cn[1] * shade) >> 8;
            vtx->v.cn[2] = (vtx->v.cn[2] * shade) >> 8;
        }
        if (wibble->scroll) {
            vtx->v.tc[0] = vtx->v.tc[0] + scroll[0] * wibble->scrollScale;
            vtx->v.tc[1] = vtx->v.tc[1] + scroll[1] * wibble->scrollScale;
        }
    }
}
