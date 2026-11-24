#include "vp/light.h"

typedef struct {
    u8 used;
    u8 n;
    u8 h[14];
} VpCell;
typedef struct {
    u8 pad_0[3];
    u8 dirty;
    u8 pad_4[16];
} VpCellOut;
typedef struct {
    u8 pad_0[0xC];
    u16 width;
    u16 plane;
    u8 pad_10[4];
    s32 count;
    u8 pad_18[4];
    s32 out_offset;
} VpGrid;

VpLight* vplight_entrypoint_0(DbVpl* vpl, DbVplEntry* entry)
{
    VpLight* lights;
    s32 pad[8];
    s32 size;
    s16* cells;
    s16* cell;
    s16* cellEnd;
    DbVplBlock* blocks;
    DbVplRange* begin;
    DbVplRange* end;
    DbVplRange* range;
    VpLight* light;
    s32 i;

    size = vpl->unk10 * 2 + vpl->blockCount * 16;
    lights = heap_alloc(size);
    rare_memset(lights, 0, size);
    cells = (s16*)((s32)lights + vpl->blockCount * sizeof(VpLight));
    cellEnd = vpl->unk10 + cells;
    for (cell = cells; cell < cellEnd; cell++) {
        *cell = -1;
    }
    begin = entry->ranges;
    end = vpl->blockCount + entry->ranges;
    blocks = (DbVplBlock*)((s32)vpl + vpl->blockOffset);
    light = lights;
    for (range = begin; range < end; range++, light++) {
        if (range->unk2 != 0) {
            light->active = TRUE;
            light->count = 0;
            i = range - begin;
            cells[(i + blocks)->unk10] = i;
        }
    }
    return lights;
}

void vplight_entrypoint_1(void* arg0)
{
    heap_free(arg0);
}
void func_80800134_vplight(DbVpl* vpl, f32 pos[3], f32 radius, s32 min[3], s32 max[3])
{
    s32 i;
    f32 lo;
    f32 hi;
    s32 a;
    s32 b;
    s32 vmin;
    s32 vmax;

    for (i = 0; i < 3; i++) {
        lo = pos[i] - radius;
        hi = pos[i] + radius;
        a = vpl->scale * lo;
        b = vpl->scale * hi;
        if (lo < 0.0f) {
            a--;
        }
        if (hi < 0.0f) {
            b--;
        }
        vmin = vpl->min[i];
        vmax = vpl->max[i];
        if (a < vmin) {
            a = vmin;
        }
        if (vmax < a) {
            a = vmax;
        }
        if (b < vmin) {
            b = vmin;
        }
        if (vmax < b) {
            b = vmax;
        }
        min[i] = a - vmin;
        max[i] = b - vmin;
    }
}

// Update: re-bins changed lights into the groups their outer radius overlaps and marks those
// groups dirty.
void vplight_entrypoint_2(VpCell *list, VpGrid *grid)
{
    VpCellOut *out;
    VpCell *group;
    VpCell *end;
    s16 *cell_table;
    s32 handle;
    s32 changed;
    f32 pos[3];
    f32 range[2];
    s32 lo[3];
    s32 hi[3];
    VpCell *target;
    s32 k;
    s32 x;
    s32 y;
    s32 z;
    s32 group_idx;
    s32 cell_idx;
    s32 j;
    VpCell *groups;

    groups = list;
    end = groups + grid->count;
    cell_table = (s16 *) (groups + grid->count);
    out = (VpCellOut *) ((u8 *) grid + grid->out_offset);
    handle = func_800C8760(2, 2);
    if (handle == 0) {
        return;
    }
    do {
        changed = func_800C89D8(handle);
        // Marks groups holding the light dirty; drops the light from them if it changed.
        for (group = groups; group < end; group++) {
            if (group->used != 0 && group->n != 0) {
                for (k = 0; k != 14; k++) {
                    if (group->h[k] == handle) {
                        if (changed) {
                            group->h[k] = 0;
                            group->n--;
                        }
                        out[group - groups].dirty = 1;
                        break;
                    }
                }
            }
        }
        if (changed) {
            func_800C8800(handle, pos);
            func_800C883C(handle, range);
            func_80800134_vplight(grid, pos, range[1], lo, hi);
            for (z = lo[2]; z <= hi[2]; z++) {
                for (y = lo[1]; y <= hi[1]; y++) {
                    for (x = lo[0]; x <= hi[0]; x++) {
                        cell_idx = grid->plane * z + x + y * grid->width;
                        group_idx = cell_table[cell_idx];
                        if (group_idx >= 0) {
                            target = groups + group_idx;
                            if (target->used != 0) {
                                for (j = 0; j != 14; j++) {
                                    if (target->h[j] == 0) {
                                        target->h[j] = handle;
                                        target->n++;
                                        ((VpCellOut *) (group_idx * 20 + (s32) out))->dirty = 1;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        handle = func_800C878C(handle, 2, 2);
    } while (handle != 0);
}

void func_808004B0_vplight(s32 light, s32 pos[3])
{
    f32 tmp[3];

    func_800C8800(light, tmp);
    pos[0] = tmp[0];
    pos[1] = tmp[1];
    pos[2] = tmp[2];
}

void func_80800518_vplight(s32 light, s32 radii[3])
{
    f32 tmp[3];

    func_800C8898(light, tmp);
    radii[0] = tmp[0] * 256.0f;
    radii[1] = tmp[1] * tmp[1];
    radii[2] = tmp[2] * 16384.0f;
}

void vplight_entrypoint_3(VpLight* lights, s32 index, Vtx* vtx, s32 count)
{
    VpLight* entry;
    Vtx* end;
    s32 i;
    s32 pos[3];
    s32 radii[3];
    s32 color[3];
    Vtx* v;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 distSq;
    s32 dist;
    s32 scale;
    s32 falloff;
    s32 c;

    entry = (VpLight*)((s32)lights + index * sizeof(VpLight));
    if (entry->count == 0) {
        return;
    }
    end = vtx + count;
    for (i = 0; i < 14; i++) {
        if (entry->ids[i] != 0) {
            break;
        }
    }
    for (; i < 14; i++) {
        if (!entry->ids[i]) {
            continue;
        }
        func_808004B0_vplight(entry->ids[i], pos);
        func_80800518_vplight(entry->ids[i], radii);
        func_800C8900(entry->ids[i], color);
        for (v = vtx; v < end; v++) {
            dx = pos[0] - v->v.ob[0];
            dy = pos[1] - v->v.ob[1];
            dz = pos[2] - v->v.ob[2];
            distSq = dx * dx + dy * dy + dz * dz;
            dist = distSq;
            if (distSq < radii[1]) {
                if (distSq != 0) {
                    dist = sqrtf(distSq) * 256.0f;
                }
                if (radii[0] < dist) {
                    falloff = 0x4000 - (((dist - radii[0]) * radii[2]) >> 8);
                    scale = falloff * 4;
                } else {
                    scale = 0x10000;
                }
                c = v->v.cn[0] + ((color[0] * scale) >> 16);
                if (c > 0xFF) {
                    c = 0xFF;
                }
                v->v.cn[0] = c;
                c = v->v.cn[1] + ((color[1] * scale) >> 16);
                if (c > 0xFF) {
                    c = 0xFF;
                }
                v->v.cn[1] = c;
                c = v->v.cn[2] + ((color[2] * scale) >> 16);
                if (c > 0xFF) {
                    c = 0xFF;
                }
                v->v.cn[2] = c;
            }
        }
    }
}

void vplight_entrypoint_4(Vtx* vtx, s32 count)
{
    Vtx* end;
    s32 light;
    s32 r;
    s32 g;
    s32 b;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 distSq;
    s32 dist;
    s32 pos[3];
    s32 radii[3];
    s32 color[3];
    s32 scale;
    s32 falloff;

    for (end = vtx + count; vtx < end; vtx++) {
        r = vtx->v.cn[0];
        g = vtx->v.cn[1];
        b = vtx->v.cn[2];
        for (light = func_800C8760(0, 4); light != 0; light = func_800C878C(light, 0, 4)) {
            func_808004B0_vplight(light, pos);
            func_80800518_vplight(light, radii);
            func_800C8900(light, color);
            dx = pos[0] - vtx->v.ob[0];
            dy = pos[1] - vtx->v.ob[1];
            dz = pos[2] - vtx->v.ob[2];
            distSq = dx * dx + dy * dy + dz * dz;
            dist = distSq;
            if (distSq < radii[1]) {
                if (distSq != 0) {
                    dist = sqrtf(distSq) * 256.0f;
                }
                if (radii[0] < dist) {
                    falloff = 0x4000 - (((dist - radii[0]) * radii[2]) >> 8);
                    scale = falloff * 4;
                } else {
                    scale = 0x10000;
                }
                r += (color[0] * scale) >> 16;
                g += (color[1] * scale) >> 16;
                b += (color[2] * scale) >> 16;
            }
        }
        if (r > 0xFF) {
            r = 0xFF;
        }
        if (g > 0xFF) {
            g = 0xFF;
        }
        if (b > 0xFF) {
            b = 0xFF;
        }
        vtx->v.cn[0] = r;
        vtx->v.cn[1] = g;
        vtx->v.cn[2] = b;
    }
}
