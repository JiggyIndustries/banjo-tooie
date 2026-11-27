#include "id/twinklecolour.h"

u8 D_80800970_idtwinklecolour[5][3] = {{0xFF, 0xFF, 0xFF}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}};

void idtwinklecolour_entrypoint_0(s32 arg0, Vtx* src, Vtx* dst, IdTwinkleColor* twinkle)
{
    s32 i;
    s32 distSq;
    s32 diff[3];

    if (twinkle->sparkles[twinkle->current].respawn) {
        for (i = 0; i < 3; i++) {
            diff[i] = src->v.ob[i] - twinkle->pos[i];
        }
        distSq = diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2];
        if (distSq <= twinkle->radiusSq) {
            for (i = 0; i < twinkle->count; i++) {
                if (twinkle->sparkles[i].pos[0] == src->v.ob[0] && twinkle->sparkles[i].pos[1] == src->v.ob[1] && twinkle->sparkles[i].pos[2] == src->v.ob[2]) {
                    return;
                }
            }
            twinkle->sparkles[twinkle->current].pos[0] = src->v.ob[0];
            twinkle->sparkles[twinkle->current].pos[1] = src->v.ob[1];
            twinkle->sparkles[twinkle->current].pos[2] = src->v.ob[2];
            twinkle->sparkles[twinkle->current].t = 0.0f;
            twinkle->sparkles[twinkle->current].speed = 10;
            twinkle->sparkles[twinkle->current].unkA = 1;
            twinkle->sparkles[twinkle->current].respawn = FALSE;
            twinkle->sparkles[twinkle->current].color = rand2_iBounded(0, 1);
        }
    }
}

void idtwinklecolour_entrypoint_1(s32 arg0, Vtx* src, Vtx* dst, IdTwinkleColor* twinkle)
{
    if (twinkle->vtxIndex == twinkle->targetVtx) {
        twinkle->pos[0] = src->v.ob[0];
        twinkle->pos[1] = src->v.ob[1];
        twinkle->pos[2] = src->v.ob[2];
    }
    twinkle->vtxIndex++;
}

void idtwinklecolour_entrypoint_2(s32 arg0, Vtx* src, Vtx* dst, s32 count, IdTwinkleColor* twinkle)
{
    Vtx* end;
    s32 i;
    f32 t;
    u8* color;

    for (end = src + count; src < end; src++, dst++) {
        for (i = 0; i < twinkle->count; i++) {
            if (src->v.ob[0] == twinkle->sparkles[i].pos[0] && src->v.ob[1] == twinkle->sparkles[i].pos[1] && src->v.ob[2] == twinkle->sparkles[i].pos[2]) {
                break;
            }
        }
        if (i != twinkle->count) {
            t = twinkle->sparkles[i].t;
            color = D_80800970_idtwinklecolour[twinkle->sparkles[i].color];
            dst->v.cn[0] = src->v.cn[0] + (color[0] - src->v.cn[0]) * t;
            dst->v.cn[1] = src->v.cn[1] + (color[1] - src->v.cn[1]) * t;
            dst->v.cn[2] = src->v.cn[2] + (color[2] - src->v.cn[2]) * t;
        }
    }
}

void func_80800574_idtwinklecolour(IdTwinkleColor* twinkle, GlIdMake *arg1, s32 arg2, s32 index)
{
    s32 radius;

    twinkle->targetVtx = rand2_iBounded(0, twinkle->vtxCount);
    twinkle->vtxIndex = 0;
    twinkle->current = index;
    _glid_entrypoint_2(arg1, arg2, (GlIdVtxFunc) _idtwinklecolour_entrypoint_1, twinkle);
    radius = rand2_iBounded(twinkle->minRadius, twinkle->maxRadius);
    twinkle->radiusSq = radius * radius;
    _glid_entrypoint_2(arg1, arg2, (GlIdVtxFunc) _idtwinklecolour_entrypoint_0, twinkle);
}

void idtwinklecolour_entrypoint_3(IdTwinkleColor* twinkle)
{
    heap_free(twinkle->sparkles);
}

void idtwinklecolour_entrypoint_4(IdTwinkleColor* twinkle, s32 count, GlIdMake *arg2, s32 arg3)
{
    s16 diff[3];
    s32 i;
    s32 distSq;

    distSq = 0;
    _glidmake_entrypoint_2(arg2, arg3, twinkle->lo, twinkle->hi);
    twinkle->vtxCount = _glidmake_entrypoint_3(arg2, arg3);
    for (i = 0; i < 3; i++) {
        diff[i] = twinkle->hi[i] - twinkle->lo[i];
        distSq += diff[i] * diff[i];
    }
    twinkle->maxRadius = (s32)sqrtf(distSq) * 0.25f;
    twinkle->count = count;
    twinkle->minRadius = twinkle->maxRadius * 0.5f;
    if (twinkle->count <= 0 || twinkle->count > 20) {
        twinkle->count = 5;
    }
    twinkle->sparkles = heap_alloc(twinkle->count * sizeof(IdTwinkleColorSparkle));
    bzero(twinkle->sparkles, twinkle->count * sizeof(IdTwinkleColorSparkle));
    for (i = 0; i < twinkle->count; i++) {
        twinkle->sparkles[i].respawn = TRUE;
        func_80800574_idtwinklecolour(twinkle, arg2, arg3, i);
    }
}

void idtwinklecolour_entrypoint_5(IdTwinkleColor* twinkle, GlIdMake *arg1, s32 arg2)
{
    f32 dt;
    s32 i;

    dt = time_getDelta();
    if (viewport_isBoundingBoxInFrustum_vec3s(twinkle->lo, twinkle->hi)) {
        for (i = 0; i < twinkle->count; i++) {
            twinkle->sparkles[i].t += twinkle->sparkles[i].speed * dt;
            if (twinkle->sparkles[i].t >= 1.0f) {
                twinkle->sparkles[i].t = 1.0f;
                twinkle->sparkles[i].speed = -twinkle->sparkles[i].speed;
            } else if (twinkle->sparkles[i].t < 0.0f) {
                twinkle->sparkles[i].t = 0.0f;
                twinkle->sparkles[i].respawn = TRUE;
            }
        }
        _glid_entrypoint_0(arg1, arg2, (GlIdRunFunc) _idtwinklecolour_entrypoint_2, twinkle);
        for (i = 0; i < twinkle->count; i++) {
            if (twinkle->sparkles[i].respawn) {
                func_80800574_idtwinklecolour(twinkle, arg1, arg2, i);
            }
        }
    }
}
