#include "db/light.h"

void dblight_entrypoint_0(DbLightGroup* group, VertexList *vtxList, s32 rgb[3])
{
    s32 pad[4];
    s16* indices;
    Vtx* vtx;
    s32 i;
    s32 j;
    Vtx* v;

    if (rgb[0] == 0xFF && rgb[1] == 0xFF && rgb[2] == 0xFF) {
        return;
    }
    indices = (s16*)(group->unk10 + group->unk18);
    vtx = func_800B2190(vtxList);
    for (i = 0; i < group->unk14; i++, indices++) {
        v = &vtx[*indices];
        for (j = 0; j < 3; j++) {
            v->v.cn[j] = (v->v.cn[j] * rgb[j]) >> 8;
        }
    }
}

/* vertices with flag 0x8000 are lit from both sides */
void dblight_entrypoint_1(DbLightGroup* group, VertexList *vtxList, void* normals)
{
    s16* index;
    s16* end;
    Vtx* vtx;
    Vtx* vtxs;
    s8* n;
    f32 nx;
    f32 ny;
    f32 nz;
    s32 r;
    s32 g;
    s32 b;
    s32 light;
    f32 dist;
    f32 dir[3];
    f32 radii[3];
    s32 color[3];
    f32 lightPos[3];
    f32 inv;
    f32 dot;
    f32 k;

    vtxs = func_800B2190(vtxList);
    index = (s16*)(group->unk10 + group->unk18);
    end = index + group->unk14;
    for (; index < end; index++) {
        vtx = &vtxs[*index];
        n = _dbvtxnormal_entrypoint_0(normals, *index);
        nx = n[0] * 0.007874015f;
        ny = n[1] * 0.007874015f;
        nz = n[2] * 0.007874015f;
        r = vtx->v.cn[0];
        g = vtx->v.cn[1];
        b = vtx->v.cn[2];
        for (light = func_800C8760(0, 4); light != 0; light = func_800C878C(light, 0, 4)) {
            func_800C8800(light, lightPos);
            dir[0] = lightPos[0] - vtx->v.ob[0];
            dir[1] = lightPos[1] - vtx->v.ob[1];
            dir[2] = lightPos[2] - vtx->v.ob[2];
            dist = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
            func_800C8898(light, radii);
            if (radii[1] < dist) {
                continue;
            }
            func_800C8900(light, color);
            if (dist != 0.0f) {
                inv = 1.0f / dist;
                dir[0] *= inv;
                dir[1] *= inv;
                dir[2] *= inv;
                dot = dir[0] * nx + dir[1] * ny + dir[2] * nz;
                if (dot < 0) {
                    if (!(vtx->v.flag & 0x8000)) {
                        continue;
                    }
                    dot = -dot;
                }
                color[0] = color[0] * dot;
                color[1] = color[1] * dot;
                color[2] = color[2] * dot;
            }
            if (dist <= radii[0]) {
                r += color[0];
                g += color[1];
                b += color[2];
            } else {
                k = 1.0f - (dist - radii[0]) * radii[2];
                r += k * color[0];
                g += k * color[1];
                b += k * color[2];
            }
        }
        if (r >= 0x100) {
            r = 0xFF;
        }
        if (g >= 0x100) {
            g = 0xFF;
        }
        if (b >= 0x100) {
            b = 0xFF;
        }
        vtx->v.cn[0] = r;
        vtx->v.cn[1] = g;
        vtx->v.cn[2] = b;
    }
}
