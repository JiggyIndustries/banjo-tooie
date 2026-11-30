#include "core2/model/lightnormal.h"

typedef struct {
    /* 0x00 */ ModelRenderState *unk0;
    /* 0x04 */ s32 unk4[3];
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x14 */ LightSet* unk14;
    /* 0x18 */ Unk800B3310Entry* unk18;
    /* 0x1C */ Unk800B3310Entry* unk1C;
} Unk80137060;

Unk80137060 D_80137060;

void func_8010E070(void)
{
    Unk800B3310Entry* entry;
    f32 sum;
    f32 scale;

    D_80137060.unk11 = func_800B3784(D_80137060.unk14);
    func_800B37A4(D_80137060.unk14, &D_80137060.unk18, &D_80137060.unk1C);
    if (!D_80137060.unk10)
    {
        for (entry = D_80137060.unk18; entry < D_80137060.unk1C; entry++)
        {
            func_800192FC(entry->position, entry->position);
            ml_vec3f_set_length(entry->position, 256.0f);
        }
    }
    if (D_80137060.unk11 >= 2)
    {
        sum = 0.0f;
        for (entry = D_80137060.unk18; entry < D_80137060.unk1C; entry++)
        {
            sum += entry->unk18;
        }
        sum = 1.0f / sum;
        for (entry = D_80137060.unk18; entry < D_80137060.unk1C; entry++)
        {
            scale = 1.0f - entry->unk18 * sum;
            entry->unkC[0] = entry->unkC[0] * scale;
            entry->unkC[1] = entry->unkC[1] * scale;
            entry->unkC[2] = entry->unkC[2] * scale;
        }
    }
    func_800B37B8(D_80137060.unk14, D_80137060.unk4);
}

void func_8010E204(ModelRenderState *arg0, s32 arg1, f32 *arg2)
{
    f32 position[3];
    f32 range;
    f32 scale;

    func_800B388C(D_80137060.unk14, (arg1 < 0) ? -arg1 : arg1);
    func_800B237C(func_800DF8B4(arg0), position, &range);
    scale = func_800DF8C4(arg0);
    mlMtx_apply_vec3f(position, position);
    range *= scale;
    func_800B3494(D_80137060.unk14, position, range);
    if (arg1 < 0)
    {
        func_800B3748(D_80137060.unk14);
    }
    func_800B38C8(D_80137060.unk14);
}

void func_8010E2C4(ModelRenderState *arg0, s32 arg1, LightSet* arg2, f32 *arg3)
{
    D_80137060.unk0 = arg0;
    D_80137060.unk10 = func_800DF8D4(arg0);
    if (arg2 != NULL)
    {
        lightset_copy(D_80137060.unk14, arg2);
    }
    else
    {
        func_8010E204(arg0, arg1, arg3);
    }
    func_8010E070();
}

void func_8010E334(void)
{
    D_80137060.unk14 = func_800B3310(4);
}

void func_8010E358(void)
{
    if(D_80137060.unk14)
    {
       D_80137060.unk14 = func_800B38E8(D_80137060.unk14);
    }
}

void func_8010E390(void)
{
    func_800B3370(D_80137060.unk14);
    D_80137060.unk14 = NULL;
}

LightSet* func_8010E3B8(void)
{
    return D_80137060.unk14;
}

void func_8010E3C4(MtxF* mtx, s32* arg1, f32* arg2)
{
    s32 i;
    f32 dist;
    f32 dir[3];

    for (i = 0; i < 3; i++)
    {
        dir[i] = arg2[0] * mtx->m[i][0] + arg2[1] * mtx->m[i][1] + arg2[2] * mtx->m[i][2];
    }
    dist = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
    if (0.0f < dist)
    {
        dist = 256.0f / dist;
        arg1[0] = dir[0] * dist;
        arg1[1] = dir[1] * dist;
        arg1[2] = dir[2] * dist;
    }
    else
    {
        arg1[0] = arg1[1] = arg1[2] = 0;
    }
}

void func_8010E4C4(MtxF* mtx, s32* arg1, s32 arg2)
{
    Vtx* vtx;
    s8* normals;
    s8* n;
    GlPackVtx* pack;
    GlPackVtx* end;
    GlPackVtx* p;
    Unk800B3310Entry* entry;
    s32 r;
    s32 g;
    s32 b;
    s32 cr;
    s32 cg;
    s32 cb;
    s32 x;
    s32 y;
    s32 z;
    s32 dir[3];
    s32 dot;
    s32 c;
    s32 pad[4];

    vtx = (Vtx*)((u8*)func_800DF8B4(D_80137060.unk0) + 0x18) + *arg1;
    normals = (s8*)func_800DF8CC(D_80137060.unk0) + *arg1 * 4;
    pack = func_800DF8BC(D_80137060.unk0) + *arg1;
    end = pack + arg2;
    *arg1 += arg2;
    if (D_80137060.unk11)
    {
        r = D_80137060.unk4[0];
        g = D_80137060.unk4[1];
        b = D_80137060.unk4[2];
        for (p = pack; p < end; p++)
        {
            p->unk0 = r;
            p->unk2 = g;
            p->unk4 = b;
        }
        for (entry = D_80137060.unk18; entry < D_80137060.unk1C; entry++)
        {
            p = pack;
            n = normals;
            if (D_80137060.unk10)
            {
                func_8010E3C4(mtx, dir, entry->position);
                x = dir[0];
                y = dir[1];
                z = dir[2];
            }
            else
            {
                x = entry->position[0];
                y = entry->position[1];
                z = entry->position[2];
            }
            cr = entry->unkC[0];
            cg = entry->unkC[1];
            cb = entry->unkC[2];
            for (; p < end; p++, n += 4)
            {
                dot = x * n[0] + y * n[1] + z * n[2];
                if (dot > 0)
                {
                    p->unk0 += (dot * cr) >> 15;
                    p->unk2 += (dot * cg) >> 15;
                    p->unk4 += (dot * cb) >> 15;
                }
            }
        }
        for (; pack < end; pack++, vtx++)
        {
            c = (pack->color[0] * pack->unk0) >> 8;
            if (c > 0xFF)
            {
                c = 0xFF;
            }
            vtx->v.cn[0] = c;
            c = (pack->color[1] * pack->unk2) >> 8;
            if (c > 0xFF)
            {
                c = 0xFF;
            }
            vtx->v.cn[1] = c;
            c = (pack->color[2] * pack->unk4) >> 8;
            if (c > 0xFF)
            {
                c = 0xFF;
            }
            vtx->v.cn[2] = c;
        }
    }
    else
    {
        r = D_80137060.unk4[0];
        g = D_80137060.unk4[1];
        b = D_80137060.unk4[2];
        for (; pack < end; pack++, vtx++)
        {
            vtx->v.cn[0] = (pack->color[0] * r) >> 8;
            vtx->v.cn[1] = (pack->color[1] * g) >> 8;
            vtx->v.cn[2] = (pack->color[2] * b) >> 8;
        }
    }
}

void func_8010E7F4(void)
{
    D_80137060.unk0 = NULL;
    D_80137060.unk18 = NULL;
    D_80137060.unk1C = NULL;
}
