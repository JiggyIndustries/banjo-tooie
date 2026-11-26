#include "id/twinkle.h"

void idtwinkle_entrypoint_0(s32 arg0, Vtx* src, Vtx* dst, IdTwinkle* twinkle)
{
    s32 i;
    s32 distSq;
    s32 d[3];

    for (i = 0; i < 3; i++) {
        d[i] = src->v.ob[i] - twinkle->center[i];
    }
    distSq = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
    if (distSq <= twinkle->radiusSq) {
        for (i = 0; i < twinkle->pointCount; i++) {
            if (twinkle->points[i].pos[0] == src->v.ob[0] && twinkle->points[i].pos[1] == src->v.ob[1] && twinkle->points[i].pos[2] == src->v.ob[2]) {
                break;
            }
        }
        if (i == twinkle->pointCount && twinkle->pointCount < 10) {
            twinkle->points[twinkle->pointCount].pos[0] = src->v.ob[0];
            twinkle->points[twinkle->pointCount].pos[1] = src->v.ob[1];
            twinkle->points[twinkle->pointCount].pos[2] = src->v.ob[2];
            twinkle->pointCount++;
        }
    }
}

void idtwinkle_entrypoint_1(s32 arg0, Vtx* src, Vtx* dst, IdTwinkle* twinkle)
{
    if (twinkle->vtxIndex == twinkle->centerIndex) {
        twinkle->center[0] = src->v.ob[0];
        twinkle->center[1] = src->v.ob[1];
        twinkle->center[2] = src->v.ob[2];
    }
    twinkle->vtxIndex++;
}

void idtwinkle_entrypoint_2(s32 arg0, Vtx* src, Vtx* dst, s32 count, IdTwinkle* twinkle)
{
    Vtx* end;
    s32 i;
    f32 alpha;

    for (end = src + count; src < end; src++, dst++) {
        for (i = 0; i < twinkle->pointCount; i++) {
            if (src->v.ob[0] == twinkle->points[i].pos[0] && src->v.ob[1] == twinkle->points[i].pos[1] && src->v.ob[2] == twinkle->points[i].pos[2]) {
                break;
            }
        }
        if (i != twinkle->pointCount) {
            alpha = twinkle->points[i].unk0;
            dst->v.cn[0] = src->v.cn[0] + (255 - src->v.cn[0]) * alpha;
            dst->v.cn[1] = src->v.cn[1] + (255 - src->v.cn[1]) * alpha;
            dst->v.cn[2] = src->v.cn[2] + (255 - src->v.cn[2]) * alpha;
        }
    }
}

void func_80800478_idtwinkle(IdTwinkle* twinkle, GlIdMake *arg1, s32 arg2)
{
    s32 i;
    s32 radius;

    twinkle->centerIndex = rand2_iBounded(0, twinkle->vtxCount);
    twinkle->vtxIndex = 0;
    _glid_entrypoint_2(arg1, arg2, (GlIdVtxFunc) _idtwinkle_entrypoint_1, twinkle);
    radius = rand2_iBounded(twinkle->radiusMin, twinkle->radiusMax);
    twinkle->radiusSq = radius * radius;
    twinkle->pointCount = 0;
    _glid_entrypoint_2(arg1, arg2, (GlIdVtxFunc) _idtwinkle_entrypoint_0, twinkle);
    for (i = 0; i < twinkle->pointCount; i++) {
        twinkle->points[i].unk0 = 0.0f;
        twinkle->points[i].unkF = 10;
        twinkle->points[i].unkE = 0;
        twinkle->points[i].unk4 = rand2_fBounded(0.0f, 1.0f);
    }
}

void idtwinkle_entrypoint_3(IdTwinkle* twinkle)
{
    heap_free(twinkle->points);
}

void idtwinkle_entrypoint_4(IdTwinkle* twinkle, s32 arg1, GlIdMake *arg2, s32 arg3)
{
    s16 lo[3];
    s16 hi[3];
    s16 size[3];
    s32 i;
    s32 sum;

    sum = 0;
    _glidmake_entrypoint_2(arg2, arg3, lo, hi);
    twinkle->vtxCount = _glidmake_entrypoint_3(arg2, arg3);
    for (i = 0; i < 3; i++) {
        size[i] = hi[i] - lo[i];
        sum += size[i] * size[i];
    }
    twinkle->radiusMax = (s32)sqrtf(sum) * 0.25f;
    twinkle->radiusMin = twinkle->radiusMax * 0.5f;
    twinkle->timerMax = arg1 * 0.1f + 1.0f;
    twinkle->timer = rand2_fBounded(0.0f, twinkle->timerMax);
    twinkle->points = heap_alloc(10 * sizeof(IdTwinklePoint));
    twinkle->pointCount = 0;
}

void idtwinkle_entrypoint_5(IdTwinkle* twinkle, GlIdMake *arg1, s32 arg2)
{
    f32 dt;
    s32 i;
    s32 done;

    dt = time_getDelta();
    done = 0;
    if (twinkle->timer > 0.0f) {
        twinkle->timer -= dt;
        if (twinkle->timer <= 0.0f) {
            func_80800478_idtwinkle(twinkle, arg1, arg2);
        }
        return;
    }
    for (i = 0; i < twinkle->pointCount; i++) {
        if (twinkle->points[i].unk4 > 0.0f) {
            twinkle->points[i].unk4 -= dt;
        } else if (twinkle->points[i].unkE == 0) {
            twinkle->points[i].unk0 += twinkle->points[i].unkF * dt;
            if (twinkle->points[i].unk0 >= 1.0f) {
                twinkle->points[i].unk0 = 1.0f;
                twinkle->points[i].unkF = -twinkle->points[i].unkF;
            } else if (twinkle->points[i].unk0 < 0.0f) {
                twinkle->points[i].unk0 = 0.0f;
                twinkle->points[i].unkE = 1;
            }
        } else {
            done++;
        }
    }
    _glid_entrypoint_0(arg1, arg2, (GlIdRunFunc) _idtwinkle_entrypoint_2, twinkle);
    if (done == twinkle->pointCount) {
        twinkle->timer = rand2_fBounded(0.0f, twinkle->timerMax);
    }
}

void idtwinkle_entrypoint_6(IdTwinkle* twinkle, IdTwinklePoint** begin, IdTwinklePoint** end)
{
    *begin = twinkle->points;
    *end = twinkle->points + twinkle->pointCount;
}
