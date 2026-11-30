#include "core2/model/lightadd.h"

typedef struct {
    /* 0x00 */ s32 unk0[3];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18[3];
    /* 0x24 */ s32 unk24;
} Unk80137250;

typedef struct {
    /* 0x00 */ ModelRenderState *unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ Unk80137250* unk8;
    /* 0x0C */ Unk80137250* unkC;
    /* 0x10 */ Unk80137250 unk10[5];
    /* 0xD8 */ u8 padD8[8];
} Unk80137240;

Unk80137240 D_80137240;

// VertexList's dirty bit; the view is needed where it is read.
typedef struct {
    u8 pad0[22];
    u16 unused : 15;
    u16 dirty : 1;
} LocalBuffer_8010F68C;

Unk80137250* func_8010F280(s32 arg0)
{
    Unk80137250* entry;
    s32* dst;
    s32* src;
    s32 n;

    for (entry = D_80137240.unk10; entry < D_80137240.unk8; entry++) {
        if (entry->unk24 < arg0) {
            break;
        }
    }
    if (entry == D_80137240.unk8) {
        if (D_80137240.unk8 < D_80137240.unkC) {
            D_80137240.unk8++;
            return entry;
        }
        return NULL;
    }
    if (D_80137240.unk8 == D_80137240.unkC) {
        D_80137240.unk8--;
    }
    dst = (s32*)(D_80137240.unk8 + 1);
    n = (D_80137240.unk8 - entry) * sizeof(Unk80137250);
    src = (s32*)D_80137240.unk8;
    dst--;
    src--;
    while (n > 0) {
        *dst = *src;
        dst--;
        src--;
        n -= 4;
    }
    D_80137240.unk8++;
    return entry;
}

void func_8010F384(ModelRenderState *arg0, s32 arg1, f32 *arg2)
{
    f32 scale;
    f32 center[3];
    f32 radius;
    s32 light;
    f32 dist;
    s32 key;
    s32 count;
    f32 diff[3];
    f32 pos[3];
    f32 radii[2];
    Unk80137250* entry;
    s32 color[3];

    count = (arg1 < 0) ? -arg1 : arg1;
    D_80137240.unkC = D_80137240.unk8 + count;
    func_800B237C(func_800DF8B4(arg0), center, &radius);
    scale = func_800DF8C4(arg0);
    mlMtx_apply_vec3f(center, center);
    radius *= scale;
    func_800DF900(arg0);
    for (light = func_800C8760(0, 2); light != 0; light = func_800C878C(light, 0, 2)) {
        func_800C8800(light, pos);
        func_800C883C(light, radii);
        diff[0] = pos[0] - center[0];
        diff[1] = pos[1] - center[1];
        diff[2] = pos[2] - center[2];
        dist = sqrtf(diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2]);
        if (dist >= radii[1] + radius) {
            continue;
        }
        func_800C8900(light, color);
        key = (color[0] + color[1] + color[2]) * (1.0f - dist / (radii[1] + radius));
        entry = func_8010F280(key);
        if (entry != NULL) {
            entry->unk24 = key;
            mlMtx_apply_vec3f_restricted(diff, pos);
            entry->unk0[0] = diff[0];
            entry->unk0[1] = diff[1];
            entry->unk0[2] = diff[2];
            radii[0] /= scale;
            radii[1] /= scale;
            entry->unkC = radii[0] * 256.0f;
            entry->unk10 = radii[1] * radii[1];
            entry->unk14 = 16384.0f / (radii[1] - radii[0]);
            ml_vec3i_copy(entry->unk18, color);
        }
    }
    D_80137240.unk4 = D_80137240.unk8 - D_80137240.unk10;
    mlMtxPop();
}

// Adds the light contributions onto the base colours; restores them when no light applies.
void func_8010F68C(VertexList *buffer, GlPackVtx *colors)
{
    Vtx *vertex;
    GlPackVtx *colors_end;
    Unk80137250 *light;
    s32 r, g, b;
    s32 dx, dy, dz;
    s32 dist_sq, weight, dist, falloff_term;
    colors_end = colors + func_800B2344(buffer);
    vertex = buffer->vertices;
    if (D_80137240.unk4) {
        for (; colors < colors_end; colors++, vertex++) {
            if (vertex->v.flag & 0x1000)
                continue;
            r = colors->color[0];
            g = colors->color[1];
            b = colors->color[2];
            for (light = D_80137240.unk10; light < D_80137240.unk8;
                 light++) {
                dx = light->unk0[0] - vertex->v.ob[0];
                dy = light->unk0[1] - vertex->v.ob[1];
                dz = light->unk0[2] - vertex->v.ob[2];
                dist_sq = dx * dx + dy * dy + dz * dz;
                dist = dist_sq;
                if (dist_sq >= light->unk10)
                    continue;
                if (dist_sq)
                    dist = sqrtf(dist_sq) * 256.0f;
                if (light->unkC < dist) {
                    falloff_term =
                        0x4000 - ((light->unk14 * (dist - light->unkC)) >> 8);
                    weight = falloff_term << 2;
                } else
                    weight = 0x10000;
                r += (light->unk18[0] * weight) >> 16;
                g += (light->unk18[1] * weight) >> 16;
                b += (light->unk18[2] * weight) >> 16;
            }
            if (r >= 256)
                r = 255;
            vertex->v.cn[0] = r;
            if (g >= 256)
                g = 255;
            vertex->v.cn[1] = g;
            if (b >= 256)
                b = 255;
            vertex->v.cn[2] = b;
        }
        buffer->dirty = 1;
    } else if (((LocalBuffer_8010F68C *)buffer)->dirty) {
        for (; colors < colors_end; colors++, vertex++) {
            if (vertex->v.flag & 0x1000)
                continue;
            vertex->v.cn[0] = colors->color[0];
            vertex->v.cn[1] = colors->color[1];
            vertex->v.cn[2] = colors->color[2];
        }
        buffer->dirty = 0;
    }
}

void func_8010F950(ModelRenderState *arg0, s32 arg1, void *arg2, f32 *arg3)
{
    D_80137240.unk0 = arg0;
    D_80137240.unk8 = D_80137240.unk10;
    func_8010F384(arg0, arg1, arg3);
    func_8010F68C(func_800DF8B4(D_80137240.unk0), func_800DF8BC(D_80137240.unk0));
}
