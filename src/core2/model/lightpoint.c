#include "core2/model/lightpoint.h"

Unk80137080 D_80137080;
u8 D_801370C4[0x4];
u8 D_801370C8[0x148];

Unk80137080* func_8010E810(void)
{
    return &D_80137080;
}

Unk8010E924* func_8010E81C(f32 dist)
{
    Unk8010E924* entry;
    s32 size;
    s32* dst;
    s32* src;

    for (entry = D_80137080.unk1C; entry < D_80137080.unk14; entry++)
    {
        if (dist < entry->unk24)
        {
            break;
        }
    }
    if (entry == D_80137080.unk14)
    {
        if (D_80137080.unk14 < D_80137080.unk18)
        {
            D_80137080.unk14++;
            return entry;
        }
        return NULL;
    }
    if (D_80137080.unk14 == D_80137080.unk18)
    {
        D_80137080.unk14--;
    }
    dst = (s32*)(D_80137080.unk14 + 1);
    size = (D_80137080.unk14 - entry) * sizeof(Unk8010E924);
    src = (s32*)D_80137080.unk14;
    dst--;
    src--;
    while (size > 0)
    {
        *dst = *src;
        dst--;
        src--;
        size -= 4;
    }
    D_80137080.unk14++;
    return entry;
}

Unk8010E924* func_8010E924(s32 light, f32* position, f32 range, f32 scale)
{
    Unk8010E924* entry;
    f32 dist;
    f32 diff[3];
    f32 lightPosition[3];
    f32 sp18[2];

    func_800C8800(light, lightPosition);
    func_800C883C(light, sp18);
    diff[0] = lightPosition[0] - position[0];
    diff[1] = lightPosition[1] - position[1];
    diff[2] = lightPosition[2] - position[2];
    dist = sqrtf(diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2]);
    if (sp18[1] + range <= dist)
    {
        return NULL;
    }
    entry = func_8010E81C(dist);
    if (entry == NULL)
    {
        return NULL;
    }
    entry->unk24 = dist;
    mlMtx_apply_vec3f_restricted(diff, lightPosition);
    entry->position[0] = diff[0];
    entry->position[1] = diff[1];
    entry->position[2] = diff[2];
    sp18[0] /= scale;
    sp18[1] /= scale;
    entry->unkC = sp18[0] * 256.0f;
    entry->unk10 = sp18[1] * sp18[1];
    entry->unk14 = 16384.0f / (sp18[1] - sp18[0]);
    func_800C8900(light, entry->color);
    return entry;
}

void func_8010EACC(ModelRenderState *arg0, s32 arg1, f32 *arg2)
{
    s32 count;
    f32 position[3];
    f32 range;
    f32 scale;
    s32 light;

    count = (arg1 < 0) ? -arg1 : arg1;
    D_80137080.unk18 = &D_80137080.unk14[count];
    func_800B237C(func_800DF8B4(arg0), position, &range);
    scale = func_800DF8C4(arg0);
    mlMtx_apply_vec3f(position, position);
    range *= scale;
    func_800DF900(arg0);
    for (light = func_800C8760(0, 1); light != 0; light = func_800C878C(light, 0, 1))
    {
        func_8010E924(light, position, range, scale);
    }
    D_80137080.unk11 = D_80137080.unk14 - D_80137080.unk1C;
    mlMtxPop();
}

// Shades every vertex: ambient plus the falloff-weighted color of each light, times
// the vertex base color, clamped to 255 (fixed point). Vertices with flag 0x1000 are
// skipped. Without lights only the ambient color is applied.
void func_8010EBE4(VertexList *vertex_buf, void *param_1, GlPackVtx *colors)
{
    Vtx *vertex;
    GlPackVtx *colors_end;
    Unk8010E924 *light;
    s32 acc_r, acc_g, acc_b;
    s32 dx, dy, dz;
    s32 dist_sq, falloff, attenuation, dist, value;

    dist_sq = func_800B2344(vertex_buf); // vertex count, reused as squared distance below
    vertex = vertex_buf->vertices;
    colors_end = colors + dist_sq;
    if (D_80137080.unk11) {
        for (; colors < colors_end; colors++, vertex++) {
            if (!(vertex->v.flag & 0x1000)) {
                acc_r = D_80137080.unk4[0];
                acc_g = D_80137080.unk4[1];
                acc_b = D_80137080.unk4[2];
                light = D_80137080.unk1C;
                for (; light < D_80137080.unk14; light++) {
                    dx = light->position[0] - vertex->v.ob[0];
                    dy = light->position[1] - vertex->v.ob[1];
                    dz = light->position[2] - vertex->v.ob[2];
                    dist_sq = dx * dx + dy * dy + dz * dz;
                    if (dist_sq < light->unk10) {
                        dist = sqrtf(dist_sq) * 256.0f;
                        falloff = 0x10000;
                        if (light->unkC < dist) {
                            attenuation =
                                0x4000 - ((light->unk14 * (dist - light->unkC)) >> 8);
                            falloff = attenuation << 16;
                            falloff >>= 14;
                        }
                        acc_r += (light->color[0] * falloff) >> 16;
                        acc_g += (light->color[1] * falloff) >> 16;
                        acc_b += (light->color[2] * falloff) >> 16;
                    }
                }
                value = (colors->color[0] * acc_r) >> 8;
                if (value >= 256)
                    value = 255;
                vertex->v.cn[0] = value;
                value = (colors->color[1] * acc_g) >> 8;
                if (value >= 256)
                    value = 255;
                vertex->v.cn[1] = value;
                value = (colors->color[2] * acc_b) >> 8;
                if (value >= 256)
                    value = 255;
                vertex->v.cn[2] = value;
            }
        }
    } else {
        s32 ambient_r, ambient_g, ambient_b;
        ambient_r = D_80137080.unk4[0];
        ambient_g = D_80137080.unk4[1];
        ambient_b = D_80137080.unk4[2];
        for (; colors < colors_end; colors++, vertex++) {
            if (!(vertex->v.flag & 0x1000)) {
                vertex->v.cn[0] = (colors->color[0] * ambient_r) >> 8;
                vertex->v.cn[1] = (colors->color[1] * ambient_g) >> 8;
                vertex->v.cn[2] = (colors->color[2] * ambient_b) >> 8;
            }
        }
    }
}

void func_8010EECC(ModelRenderState *arg0, s32 arg1, void *arg2, f32 *arg3)
{
    D_80137080.unk0 = arg0;
    D_80137080.unk10 = func_800DF8D4(arg0);
    D_80137080.unk14 = D_80137080.unk1C;
    func_8010EACC(arg0, arg1, arg3);
    func_800C87B8(D_80137080.unk4);
    func_8010EBE4(func_800DF8B4(arg0), func_800DF8CC(arg0), func_800DF8BC(arg0));
}
