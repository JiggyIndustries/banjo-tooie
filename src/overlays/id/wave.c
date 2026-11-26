#include "id/wave.h"

void idwave_entrypoint_0(s32 arg0, Vtx* src, Vtx* dst, s32 count, IdWave* wave)
{
    f32 phaseX;
    f32 phaseZ;
    f32 originX;
    f32 originZ;
    f32 centerY;
    Vtx* end;
    s16 scrollS;
    s16 scrollT;
    f32 a;
    f32 b;
    f32 h;
    s32 shade;

    phaseX = wave->phaseX;
    phaseZ = wave->phaseZ;
    originX = wave->originX;
    originZ = wave->originZ;
    centerY = wave->centerY;
    scrollS = wave->scrollS;
    scrollT = wave->scrollT;
    for (end = src + count; src < end; src++, dst++) {
        a = ml_normalizeAngleRad_f((dst->v.ob[0] - originX) * 200.0f + phaseX);
        b = ml_normalizeAngleRad_f((dst->v.ob[2] - originZ) * 200.0f + phaseZ);
        a = ml_sin_rad(a);
        h = (ml_cos_rad(b) + a) * wave->amplitude;
        dst->v.ob[1] = centerY + h;
        shade = h / wave->range * 50.0f + 205.0f;
        dst->v.cn[0] = src->v.cn[0] * shade / 255;
        dst->v.cn[1] = src->v.cn[1] * shade / 255;
        dst->v.cn[2] = src->v.cn[2] * shade / 255;
        dst->v.tc[0] = src->v.tc[0] + scrollS;
        dst->v.tc[1] = src->v.tc[1] + scrollT;
    }
}

void idwave_entrypoint_1(void *arg0) 
{
}
void idwave_entrypoint_2(IdWave* wave, s32 speed, GlIdMake *arg2, s32 arg3)
{
    s16 lo[3];
    s16 hi[3];

    _glidmake_entrypoint_2(arg2, arg3, lo, hi);
    wave->phaseX = 0.0f;
    wave->phaseZ = 0.0f;
    wave->speed = 1.0f;
    wave->centerY = lo[1] + (hi[1] - lo[1]) * 0.5f;
    wave->originX = lo[0];
    wave->originZ = lo[2];
    wave->amplitude = (hi[1] - lo[1]) * 0.25f;
    wave->scrollS = 0;
    wave->scrollT = 0;
    wave->time = 0.0f;
    wave->range = wave->amplitude + wave->amplitude;
    if (speed >= 0 && speed < 11) {
        wave->speed = speed * 0.1f;
    }
}

void idwave_entrypoint_3(IdWave* wave, GlIdMake *arg1, s32 arg2)
{
    f32 dt;
    f32 scroll[2];
    f32 a;

    dt = time_getDelta();
    wave->time += dt;
    wave->phaseX += dt * wave->speed * 3.0f;
    wave->phaseZ += dt * (wave->speed + 0.01f) * 3.0f;
    a = ml_cos_deg(wave->time * 0.2f * 180.0f);
    scroll[0] = (ml_sin_deg(wave->time * 0.08f * 180.0f) * 100.0f + 150.0f * a) * 0.8f;
    a = ml_sin_deg(wave->time * 0.5f * 180.0f);
    scroll[1] = (ml_cos_deg(wave->time * 0.22f * 180.0f) * 100.0f + 50.0f * a) * 0.8f;
    if (scroll[0] >= 0.0f) {
        wave->scrollS = scroll[0] + 0.5f;
    } else {
        wave->scrollS = scroll[0] - 0.5f;
    }
    if (scroll[1] >= 0.0f) {
        wave->scrollT = scroll[1] + 0.5f;
    } else {
        wave->scrollT = scroll[1] - 0.5f;
    }
    _glid_entrypoint_0(arg1, arg2, (GlIdRunFunc) _idwave_entrypoint_0, wave);
}
