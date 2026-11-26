#include "id/flame.h"

IdFlameList B_80800560_idflame;

s32 func_80800000_idflame(IdFlame* flame, s16 x)
{
    s32 i;

    for (i = 0; i < flame->bandCount; i++) {
        if (x < flame->bandStart[i]) {
            break;
        }
    }
    return i;
}

void idflame_entrypoint_0(s32 arg0, Vtx* src, Vtx* dst, s32 count, IdFlame* flame)
{
    Vtx* end;
    s16 scroll;
    s32 band;

    scroll = flame->scroll;
    for (end = src + count; src < end; src++, dst++) {
        dst->v.tc[1] = src->v.tc[1] + scroll;
        band = func_80800000_idflame(flame, src->v.ob[0]);
        dst->v.ob[0] = src->v.ob[0] + flame->waveAmplitude[band] * func_8001395C((flame->wavePhase[band] - src->v.ob[1]) * flame->waveFreq[band]);
    }
}

void idflame_entrypoint_1(s32 arg0, Vtx* src, Vtx* dst, IdFlame* flame)
{
    s16 x;
    s16* p;
    s16* r;
    s16* q;

    x = src->v.ob[0];
    for (p = B_80800560_idflame.start; p < B_80800560_idflame.end; p++) {
        if (x < *p) {
            break;
        }
    }
    if (p == B_80800560_idflame.end) {
        *p = x;
        B_80800560_idflame.end++;
        return;
    }
    r = B_80800560_idflame.end - 1;
    for (q = B_80800560_idflame.end; p < q; q--, r--) {
        *q = *r;
    }
    *p = x;
    B_80800560_idflame.end++;
}

void idflame_entrypoint_2(void *arg0)
{
}
void idflame_entrypoint_3(IdFlame* flame, s32 speed, GlIdMake *arg2, s32 arg3)
{
    f32 diff;
    s32 count;
    f32 h;
    f32 gap;
    f32 w;
    s16 lo[3];
    s16 hi[3];
    s16* p;
    s32 i;
    f32 s;

    count = _glidmake_entrypoint_3(arg2, arg3);
    flame->phase = 0.0f;
    flame->speed = speed;
    _glidmake_entrypoint_2(arg2, arg3, lo, hi);
    B_80800560_idflame.start = heap_alloc(count * sizeof(s16));
    B_80800560_idflame.end = B_80800560_idflame.start;
    B_80800560_idflame.cap = B_80800560_idflame.start + count;
    _glid_entrypoint_2(arg2, arg3, (GlIdVtxFunc) _idflame_entrypoint_1, flame);
    gap = (hi[0] - lo[0]) * 0.11f;
    flame->bandCount = 0;
    for (p = B_80800560_idflame.start + 1; p < B_80800560_idflame.end; p++) {
        diff = p[0] - p[-1];
        if (diff <= gap) {
            continue;
        }
        if (flame->bandCount < 8) {
            flame->bandStart[flame->bandCount] = p[0];
            flame->bandCount++;
        }
    }
    heap_free(B_80800560_idflame.start);
    B_80800560_idflame.start = B_80800560_idflame.end = B_80800560_idflame.cap = NULL;
    h = hi[1] - lo[1];
    w = (hi[0] - lo[0]) * 0.0125f;
    s = speed * h * 0.03125f;
    for (i = 0; i <= flame->bandCount; i++) {
        flame->wavePhase[i] = 0;
        flame->waveFreq[i] = 6.2831855f / rand2_fBounded(h * 0.5f, h);
        flame->waveSpeed[i] = rand2_fBounded(s * 0.5f, s);
        flame->waveAmplitude[i] = rand2_fBounded(w + w, w * 5.0f);
    }
}

void idflame_entrypoint_4(IdFlame* flame, GlIdMake *arg1, s32 arg2)
{
    f32 dt;
    s32 i;
    s32 scroll;

    dt = time_getDelta();
    flame->phase += flame->speed * 64.0f * dt;
    scroll = flame->phase;
    if (scroll > 0x2000) {
        flame->phase -= 8192.0f;
        scroll = flame->phase;
    }
    flame->scroll = scroll;
    for (i = 0; i <= flame->bandCount; i++) {
        flame->wavePhase[i] += flame->waveSpeed[i] * dt;
    }
    _glid_entrypoint_0(arg1, arg2, (GlIdRunFunc) _idflame_entrypoint_0, flame);
}
