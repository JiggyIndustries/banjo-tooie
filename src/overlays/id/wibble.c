#include "id/wibble.h"

IdWibbleConfig D_80800770_idwibble[6] = {
    {400.0f, 20.0f, 20.0f, 10, 1, 0},
    {400.0f, 20.0f, 4.0f, 50, 8, 100},
    {400.0f, 20.0f, 4.0f, 50, 0, 200},
    {400.0f, 20.0f, 4.0f, 0, 8, 300},
    {400.0f, 0.0f, 4.0f, 50, 8, 400},
    {400.0f, -200.0f, -40.0f, 50, 0, 900},
};

f32 func_80800000_idwibble(IdWibble* wibble, Vtx* vtx, f32 scroll[2])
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
    h = ml_sin2f_rad(ml_normalizeAngleRad_f(wibble->frequency * (dist - wibble->phase))) * wibble->amplitude;
    if (wibble->scroll) {
        s = ml_cachedCos2f() * wibble->amplitude * wibble->frequency;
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

void idwibble_entrypoint_0(s32 arg0, Vtx* src, Vtx* dst, s32 count, IdWibble* wibble)
{
    Vtx* end;
    f32 h;
    f32 scroll[2];
    s32 shade;

    for (end = src + count; src < end; src++, dst++) {
        h = func_80800000_idwibble(wibble, src, scroll);
        if (wibble->mode == 1) {
            dst->v.ob[1] = wibble->centerY + h + wibble->offsetY;
        } else if (wibble->mode == 2) {
            dst->v.ob[1] = src->v.ob[1] + h + wibble->offsetY;
        }
        if (wibble->shade == 1) {
            shade = wibble->shadeBase + h * wibble->shadeScale;
            dst->v.cn[0] = (src->v.cn[0] * shade) >> 8;
            dst->v.cn[1] = (src->v.cn[1] * shade) >> 8;
            dst->v.cn[2] = (src->v.cn[2] * shade) >> 8;
        }
        if (wibble->scroll) {
            dst->v.tc[0] = src->v.tc[0] + scroll[0] * wibble->scrollScale;
            dst->v.tc[1] = src->v.tc[1] + scroll[1] * wibble->scrollScale;
        }
    }
}

void idwibble_entrypoint_1(void *arg0) 
{
}
IdWibbleConfig* func_80800324_idwibble(s32 id)
{
    s32 i;

    id -= id % 100;
    for (i = 0; i < 6; i++) {
        if (id == D_80800770_idwibble[i].id) {
            return &D_80800770_idwibble[i];
        }
    }
    return D_80800770_idwibble;
}

void idwibble_entrypoint_2(IdWibble* wibble, s32 id, GlIdMake *arg2, s32 arg3, s32 arg4)
{
    IdWibbleConfig* config;
    s16 lo[3];
    s16 hi[3];
    f32 amplitude;

    config = func_80800324_idwibble(id);
    id %= 100;
    _glidmake_entrypoint_2(arg2, arg3, lo, hi);
    wibble->centerY = (lo[1] + hi[1]) / 2;
    ml_vec3s_to_vec3f(wibble->lo, lo);
    ml_vec3s_to_vec3f(wibble->hi, hi);
    wibble->scrollScale = config->scroll << 6;
    if (config->scroll) {
        wibble->scroll = TRUE;
    } else {
        wibble->scroll = FALSE;
    }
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
    if (wibble->amplitude == 0.0f) {
        wibble->amplitude = 1;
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
    wibble->offsetY = 0;
    switch (arg4) {
        case 1:
        case 2:
            wibble->alwaysDraw = FALSE;
            break;
        default:
            wibble->alwaysDraw = TRUE;
            break;
    }
}

void idwibble_entrypoint_3(IdWibble* wibble, GlIdMake *arg1, s32 arg2)
{
    f32 lo[3];
    f32 hi[3];

    wibble->phase += time_getDelta() * wibble->speed;
    ml_vec3f_copy(lo, wibble->lo);
    ml_vec3f_copy(hi, wibble->hi);
    lo[1] += wibble->offsetY;
    hi[1] += wibble->offsetY;
    if (wibble->alwaysDraw || viewport_isBoundingBoxInFrustum(wibble->lo, wibble->hi)) {
        _glid_entrypoint_0(arg1, arg2, (GlIdRunFunc) _idwibble_entrypoint_0, wibble);
    }
}

void idwibble_entrypoint_4(IdWibble* wibble, GlIdMake *arg1, s32 arg2)
{
    wibble->phase += time_getDelta() * wibble->speed;
    _glid_entrypoint_0(arg1, arg2, (GlIdRunFunc) _idwibble_entrypoint_0, wibble);
}

void idwibble_entrypoint_5(IdWibble* wibble, s16 offsetY)
{
    wibble->offsetY = offsetY;
}
