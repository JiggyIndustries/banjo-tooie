#include "id/water.h"

void idwater_entrypoint_0(s32 arg0, Vtx* src, Vtx* dst, IdWater* water)
{
    dst->v.ob[1] = src->v.ob[1] + water->offsetY;
    dst->v.tc[0] = src->v.tc[0] + water->scroll[0];
    dst->v.tc[1] = src->v.tc[1] + water->scroll[1];
}

s32 idwater_entrypoint_1(IdWater* water)
{
    return water->offsetY;
}

void idwater_entrypoint_2(void *arg0) 
{
}
void idwater_entrypoint_3(IdWater* water, s32 amplitude, GlIdMake *arg2, s32 arg3)
{
    water->scroll[0] = 0;
    water->scroll[1] = 0;
    water->time = rand2_fBounded(0.0f, 1.0f);
    water->amplitude = amplitude;
    water->startY = 0;
    water->targetY = 0;
    water->offsetY = 0;
    water->timer = 0.0f;
    water->prevTimer = 0.0f;
    water->duration = 0.0f;
}

void idwater_entrypoint_4(IdWater* water, GlIdMake *arg1, s32 arg2)
{
    f32 y;
    f32 dt;
    f32 scroll[2];
    f32 bob;
    f32 a;

    dt = time_getDelta();
    water->time += dt;
    a = func_800138D0(water->time * 0.2f * 180.0f);
    scroll[0] = (func_80013970(water->time * 0.08f * 180.0f) * 100.0f + 150.0f * a) * 0.8f;
    a = func_80013970(water->time * 0.5f * 180.0f);
    scroll[1] = (func_800138D0(water->time * 0.22f * 180.0f) * 100.0f + 50.0f * a) * 0.8f;
    if (scroll[0] >= 0.0f) {
        water->scroll[0] = scroll[0] + 0.5f;
    } else {
        water->scroll[0] = scroll[0] - 0.5f;
    }
    if (scroll[1] >= 0.0f) {
        water->scroll[1] = scroll[1] + 0.5f;
    } else {
        water->scroll[1] = scroll[1] - 0.5f;
    }
    a = func_800138D0(water->time * 0.5f * 180.0f);
    bob = func_80013970(water->time * 0.11f * 180.0f) * (water->amplitude * 0.25f) + water->amplitude * 0.75f * a;
    if (water->timer < water->duration) {
        water->prevTimer = water->timer;
        water->timer += dt;
        if (water->duration < water->timer) {
            water->timer = water->duration;
        }
    }
    if (water->timer < water->duration) {
        y = water->startY + water->timer / water->duration * (water->targetY - water->startY);
    } else {
        y = water->targetY;
    }
    y += bob;
    if (y >= 0.0f) {
        water->offsetY = y + 0.5f;
    } else {
        water->offsetY = y - 0.5f;
    }
    _glid_entrypoint_2(arg1, arg2, (GlIdVtxFunc) _idwater_entrypoint_0, water);
}
